// Functions of Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "shared/CheckResult.h"
#include "shared/MemberFnPtr.h"
#include "shared/ThunkInfo.h"

// @f4 0x14220b8e0  Scaleform/gfx/as3/as3_marshalling.h:2626
struct VU_14220b8e0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14220b8e0(uint32_t u) : VUInt(u) {}
};

struct Value_14220b8e0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14220b8e0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14220b8e0(u);
    }
};

struct VM_14220b8e0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14220b8e0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14220b8e0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14220b8e0 Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_10;

struct UnboxResult_14220b8e0 {
    VM_14220b8e0* vm;
    Value_14220b8e0* result;
    uint32_t val;
    UnboxResult_14220b8e0(VM_14220b8e0& v, Value_14220b8e0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14220b8e0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14220b8e0
void Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_10(
    const void*,
    VM_14220b8e0& vm,
    const ThunkInfo_14220b8e0& ti,
    Value_14220b8e0& result
) {
    UnboxResult_14220b8e0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_10.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_10.fn(self, ur.val);
}

// @f4 0x14220b950  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_20 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_20)(bool& result);

// src: PC_PDB_2019 0x14220b950
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 20, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::TouchEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_20)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_20

// @f4 0x14220b9c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_MouseEvent_18 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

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

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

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
    void* value;
    void* value2;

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

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display {
class InteractiveObject : public AS3::Object
{
};
}}

namespace Instances { namespace fl_events {
class MouseEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_18)(Value& result, Instances::fl_display::InteractiveObject* a0);

// src: PC_PDB_2019 0x14220b9c0
template <>
void ThunkFunc1<Instances::fl_events::MouseEvent, 18, const Value, Instances::fl_display::InteractiveObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::MouseEvent* obj = static_cast<Instances::fl_events::MouseEvent*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::InteractiveObject, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_18)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_MouseEvent_18

// @f4 0x14220ba70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_4 {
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

namespace Instances { namespace fl_events {
class AccelerometerEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AccelerometerEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_4)(double& result);

// src: PC_PDB_2019 0x14220ba70
template <>
void ThunkFunc0<Instances::fl_events::AccelerometerEvent, 4, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::AccelerometerEvent* obj = static_cast<Instances::fl_events::AccelerometerEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_4

// @f4 0x14220bae0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_19 {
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

namespace Instances { namespace fl_events {
class GestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_19)(ASString& result);

// src: PC_PDB_2019 0x14220bae0
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 19, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::GestureEvent* obj = static_cast<Instances::fl_events::GestureEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_19)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_19

// @f4 0x14220bb50  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_6 {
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

namespace Instances { namespace fl_events {
class FocusEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::FocusEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_6)(bool& result);

// src: PC_PDB_2019 0x14220bb50
template <>
void ThunkFunc0<Instances::fl_events::FocusEvent, 6, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::FocusEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_6)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_6

// @f4 0x14220bbc0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_16 {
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class GeolocationEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_16)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x14220bbc0
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 16, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_16)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_16

// @f4 0x14220bc70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ProgressEvent_Event {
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class ProgressEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::ProgressEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_Event)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x14220bc70
template <>
void ThunkFunc0<Instances::fl_events::ProgressEvent, 4, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::ProgressEvent* obj = static_cast<Instances::fl_events::ProgressEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_Event)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ProgressEvent_Event

// @f4 0x14220bd20  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_0 {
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

namespace Instances { namespace fl_events {
class Event : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::Event::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_0)(bool& result);

// src: PC_PDB_2019 0x14220bd20
template <>
void ThunkFunc0<Instances::fl_events::Event, 0, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::Event*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_0

// @f4 0x14220bd90  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_2 {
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

namespace Instances { namespace fl_events {
class PressAndTapGestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::PressAndTapGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_2)(double& result);

// src: PC_PDB_2019 0x14220bd90
template <>
void ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, 2, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::PressAndTapGestureEvent* obj = static_cast<Instances::fl_events::PressAndTapGestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_2)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_2

// @f4 0x14220be70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_19 {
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

namespace Instances { namespace fl_events {
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_19)(bool& result);

// src: PC_PDB_2019 0x14220be70
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 19, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::MouseEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_19)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_19

// @f4 0x14220c050  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_17 {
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

namespace Instances { namespace fl_events {
class GeolocationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_17)(ASString& result);

// src: PC_PDB_2019 0x14220c050
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 17, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_17)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_17

// @f4 0x14220c0c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ProgressEvent_5 {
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

namespace Instances { namespace fl_events {
class ProgressEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::ProgressEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_5)(ASString& result);

// src: PC_PDB_2019 0x14220c0c0
template <>
void ThunkFunc0<Instances::fl_events::ProgressEvent, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::ProgressEvent* obj = static_cast<Instances::fl_events::ProgressEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ProgressEvent_5

// @f4 0x14220c130  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_1 {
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

namespace Instances { namespace fl_events {
class Event : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::Event::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_1)(bool& result);

// src: PC_PDB_2019 0x14220c130
template <>
void ThunkFunc0<Instances::fl_events::Event, 1, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::Event*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_1)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_1

// @f4 0x14220c1a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AppLifecycleEvent_Object {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class AppLifecycleEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AppLifecycleEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Object)(SPtr<Instances::fl::Object>& result);

// src: PC_PDB_2019 0x14220c1a0
template <>
void ThunkFunc0<Instances::fl_events::AppLifecycleEvent, 0, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::AppLifecycleEvent* obj = static_cast<Instances::fl_events::AppLifecycleEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Object> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Object)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AppLifecycleEvent_Object

// @f4 0x14220c2e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_12 {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_12;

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

// src: PC_PDB_2019 0x14220c2e0
void Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_12(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_12.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_12.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_12

// @f4 0x14220c350  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_22 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_22)(double& result);

// src: PC_PDB_2019 0x14220c350
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 22, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_22)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_22

// @f4 0x14220c420  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_6 {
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

namespace Instances { namespace fl_events {
class AccelerometerEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AccelerometerEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_6)(double& result);

// src: PC_PDB_2019 0x14220c420
template <>
void ThunkFunc0<Instances::fl_events::AccelerometerEvent, 6, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::AccelerometerEvent* obj = static_cast<Instances::fl_events::AccelerometerEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_6)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_6

// @f4 0x14220c490  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_Event {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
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
    SPtr() {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void* GetObject() const { return VObj; }
    void* VObj0;
    void* VObj1;
    void* VObj;
    void* VObj3;
    void AssignUnsafe(Object* v);   // Value::AssignUnsafe
    __forceinline void Assign(SPtr<Object> v);
};
__forceinline void Value::Assign(SPtr<Object> v) { AssignUnsafe(v.GetPtr()); }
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
namespace Instances { namespace fl_events {
class Event : public Object {};
class FocusEvent : public Event {};
}}
struct ThunkInfo;
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) { r.pObject = 0; }
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_Event)(void* self, SPtr<Instances::fl_events::Event>& result);   // Method (member pointer code)
extern "C" int Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_Event_at_8;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x14220c490
template <>
void ThunkFunc0<Instances::fl_events::FocusEvent, 8, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl_events::Event> > args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_Event(static_cast<char*>(obj.GetObject()) + Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_Event_at_8, args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_Event

// @f4 0x14220c540  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_2_Object {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::Event::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_2_Object)(SPtr<Instances::fl::Object>& result);

// src: PC_PDB_2019 0x14220c540
template <>
void ThunkFunc0<Instances::fl_events::Event, 2, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::Event* obj = static_cast<Instances::fl_events::Event*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Object> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_2_Object)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_2_Object

// @f4 0x14220c5f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AppLifecycleEvent_Event {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class AppLifecycleEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AppLifecycleEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Event)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x14220c5f0
template <>
void ThunkFunc0<Instances::fl_events::AppLifecycleEvent, 1, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::AppLifecycleEvent* obj = static_cast<Instances::fl_events::AppLifecycleEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Event)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AppLifecycleEvent_Event

// @f4 0x14220c6a0  Scaleform/gfx/as3/as3_marshalling.h:2710
namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_fl_events {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct Value;
struct LocalVM;
struct ASString;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* val, CheckResult* cr, int32_t& out);
extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* val);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* val, CheckResult* cr, ASString& out);
extern const Value& Scaleform_GFx_AS3_Value_GetUndefined();
extern void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
extern void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* val);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* val);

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
    __forceinline LocalVU() {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    LocalVU value;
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
struct DefArgs1 {
    ASString d1;
    __forceinline DefArgs1(const ASString& p1) : d1(p1) {}
};
struct DefArgs2 : DefArgs1 {
    Value d2;
    __forceinline DefArgs2(const ASString& p1, const Value& p2) : DefArgs1(p1), d2(p2) {}
};
struct DefArgs3 : DefArgs2 {
    bool d3;
    __forceinline DefArgs3(const ASString& p1, const Value& p2, bool p3) : DefArgs2(p1, p2), d3(p3) {}
};
struct DefArgs4 : DefArgs3 {
    int32_t d4;
    __forceinline DefArgs4(const ASString& p1, const Value& p2, bool p3, int32_t p4) : DefArgs3(p1, p2, p3), d4(p4) {}
};
struct DefArgs5 : DefArgs4 {
    bool d5;
    __forceinline DefArgs5(const ASString& p1, const Value& p2, bool p3, int32_t p4, bool p5) : DefArgs4(p1, p2, p3, p4), d5(p5) {}
};
typedef DefArgs5 DefArgs;

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct EventDispatcher : BaseA, BaseB {};

typedef void (EventDispatcher::*MethodPtr)(Value&, const ASString&, const Value&, bool, int32_t, bool);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc5_Method_fl_events;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    __forceinline UnboxBase(LocalVM& v, Value& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    ASString a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxBase(v, res), a1(defs.d1) {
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
    const Value* a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV1(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3 : UnboxArgV2 {
    bool a3;

    __forceinline UnboxArgV3(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV2(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};
struct UnboxArgV4 : UnboxArgV3 {
    int32_t a4;

    __forceinline UnboxArgV4(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV3(v, res, argc, argv, defs), a4(defs.d4) {
        if (!v.handleException && argc > 3) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Int32(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5 : UnboxArgV4 {
    bool a5;

    __forceinline UnboxArgV5(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV4(v, res, argc, argv, defs), a5(defs.d5) {
        if (!v.handleException && argc > 4) {
            a5 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[4]);
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x14220c6a0
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    EventDispatcher* obj = (EventDispatcher*)_this.value.vptr.p1;
    StringMgrHolder& sm = *vm.strHolder;
    DefArgs def_ags(ASString(&sm.stringMgr->emptyNode, 0), Value(Scaleform_GFx_AS3_Value_GetUndefined()), false, 0, false);
    UnboxArgV5 args(vm, result, argc, argv, def_ags);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc5_Method_fl_events)(*args.result, args.a1, *args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_fl_events

// @f4 0x14220c940  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_4 {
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

namespace Instances { namespace fl_events {
class PressAndTapGestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::PressAndTapGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_4)(double& result);

// src: PC_PDB_2019 0x14220c940
template <>
void ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, 4, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::PressAndTapGestureEvent* obj = static_cast<Instances::fl_events::PressAndTapGestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_4

// @f4 0x14220ca20  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_21 {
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

namespace Instances { namespace fl_events {
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_21)(double& result);

// src: PC_PDB_2019 0x14220ca20
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 21, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::MouseEvent* obj = static_cast<Instances::fl_events::MouseEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_21)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_21

// @f4 0x14220cd80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_9 {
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

namespace Instances { namespace fl_events {
class FocusEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::FocusEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_9)(ASString& result);

// src: PC_PDB_2019 0x14220cd80
template <>
void ThunkFunc0<Instances::fl_events::FocusEvent, 9, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::FocusEvent* obj = static_cast<Instances::fl_events::FocusEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_9)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_9

// @f4 0x14220cdf0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_3 {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_Event_3;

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

// src: PC_PDB_2019 0x14220cdf0
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_events_Event(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_Event_3.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_3.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_3

// @f4 0x14220ce60  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AppLifecycleEvent_2 {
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

namespace Instances { namespace fl_events {
class AppLifecycleEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AppLifecycleEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_2)(ASString& result);

// src: PC_PDB_2019 0x14220ce60
template <>
void ThunkFunc0<Instances::fl_events::AppLifecycleEvent, 2, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::AppLifecycleEvent* obj = static_cast<Instances::fl_events::AppLifecycleEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_2)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AppLifecycleEvent_2

// @f4 0x14220ced0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_EventDispatcher_Event {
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

namespace Instances { namespace fl_events {
class Event;
}}

namespace Instances { namespace fl_events {
class EventDispatcher : public AS3::Object
{
};
}}

}}}

extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_events_EventTI;

namespace Scaleform { namespace GFx { namespace AS3 {

template <>
struct ClassTypeInfo<Instances::fl_events::Event>
{
    static const TypeInfo& Get() { return Scaleform_GFx_AS3_fl_events_EventTI; }
};

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::EventDispatcher::*Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_Event)(bool& result, Instances::fl_events::Event* a0);

// src: PC_PDB_2019 0x14220ced0
template <>
void ThunkFunc1<Instances::fl_events::EventDispatcher, 1, bool, Instances::fl_events::Event*>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
    unsigned argc, const Value* argv)
{
    Instances::fl_events::EventDispatcher* obj = static_cast<Instances::fl_events::EventDispatcher*>(_this.GetObject());
    UnboxArgR1<bool, Instances::fl_events::Event*> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_Event)(args.r, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_EventDispatcher_Event

// @f4 0x14220cfc0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_5 {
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

namespace Instances { namespace fl_events {
class PressAndTapGestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::PressAndTapGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_5)(double& result);

// src: PC_PDB_2019 0x14220cfc0
template <>
void ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, 5, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::PressAndTapGestureEvent* obj = static_cast<Instances::fl_events::PressAndTapGestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_5

// @f4 0x14220d030  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_14 {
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

namespace Instances { namespace fl_events {
class KeyboardEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_14)(bool& result);

// src: PC_PDB_2019 0x14220d030
template <>
void ThunkFunc0<Instances::fl_events::KeyboardEvent, 14, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::KeyboardEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_14)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_14

// @f4 0x14220d0a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_22 {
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

namespace Instances { namespace fl_events {
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_22)(double& result);

// src: PC_PDB_2019 0x14220d0a0
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 22, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::MouseEvent* obj = static_cast<Instances::fl_events::MouseEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_22)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_22

// @f4 0x14220d110  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_24 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_24)(double& result);

// src: PC_PDB_2019 0x14220d110
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 24, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_24)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_24

// @f4 0x14220d180  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_Event {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { ++RefCount; RefCount &= 0x8fbfffff; }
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
    SPtr() : pObject(0) {}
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
class Value {
public:
    void AssignUnsafe(Object* v);   // AssignUnsafe
    template <class U> void Assign(SPtr<U> v) { AssignUnsafe(v.GetPtr()); }
    Object* GetObject() const { return pObj; }
    uint32_t Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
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
namespace Instances { namespace fl_events { class Event : public Object {}; class AccelerometerEvent; } }
struct ThunkInfo;
template <class T, int N, class R> struct ThunkFunc0 { static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv); };

template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) {}
    ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    template <class U> void Assign(SPtr<U> v) { result.AssignUnsafe(v.GetPtr()); }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
}}}

using namespace Scaleform::GFx::AS3;
typedef SPtr<Instances::fl_events::Event> DOPtr;

// The bound method (Instances::fl_events::AccelerometerEvent::*)(SPtr<Event>& result) is stored as a
// 16-byte multiple-inheritance member pointer: code address + this adjustment.
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_Event)(void* self, DOPtr& result);
extern "C" int Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_Event_at_8;

// src: PC_PDB_2019 0x14220d180
template <>
void ThunkFunc0<Instances::fl_events::AccelerometerEvent, 8, DOPtr>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<DOPtr> args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_Event(reinterpret_cast<char*>(obj.GetObject()) + Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_Event_at_8, args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_Event

// @f4 0x14220d230  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_4_Object {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::Event::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_4_Object)(SPtr<Instances::fl::Object>& result);

// src: PC_PDB_2019 0x14220d230
template <>
void ThunkFunc0<Instances::fl_events::Event, 4, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::Event* obj = static_cast<Instances::fl_events::Event*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Object> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_4_Object)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_4_Object

// @f4 0x14220d2e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_Event {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class PressAndTapGestureEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::PressAndTapGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_Event)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x14220d2e0
template <>
void ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, 6, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::PressAndTapGestureEvent* obj = static_cast<Instances::fl_events::PressAndTapGestureEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_Event)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_Event

// @f4 0x14220d390  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_EventDispatcher_2 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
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

struct LocalVU {
    union {
        bool VBool;
        uint64_t ValLo;
    };
    uint64_t ValHi;
    LocalVU() {}
    explicit LocalVU(bool b) : VBool(b) {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    CheckResult Convert2String(ASString& result) const;
    void SetBoolUnsafe(bool b) {
        Flags = (Flags & ~0x1eU) | 1U;
        value = LocalVU(b);
    }
};

struct StringManager {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner {
    uint8_t unk00[0x208];
    StringManager* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Instances {
namespace fl_events {
class EventDispatcher;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr {
    void (*fn)(void*, bool&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_2;

struct ASStringEmpty {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty() { pNode->Release(); }
};

struct BoxArgRetStr {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    bool r;

    BoxArgRetStr(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(false) {}
    ~BoxArgRetStr() {
        if (!vm->ExceptionThrown) {
            result->SetBoolUnsafe(r);
        }
    }
};

struct UnboxArgStr : BoxArgRetStr {
    Scaleform::GFx::ASString a1;

    UnboxArgStr(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].value.ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14220d390
template <>
void ThunkFunc1<Instances::fl_events::EventDispatcher, 2, bool, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.value.ValLo);
    ASStringEmpty def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_2.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_2.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_EventDispatcher_2

// @f4 0x14220d4e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_23 {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class MouseEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_23)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x14220d4e0
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 23, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::MouseEvent* obj = static_cast<Instances::fl_events::MouseEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_23)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_23

// @f4 0x14220d5f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_9 {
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

namespace Instances { namespace fl_events {
class AccelerometerEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AccelerometerEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_9)(ASString& result);

// src: PC_PDB_2019 0x14220d5f0
template <>
void ThunkFunc0<Instances::fl_events::AccelerometerEvent, 9, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::AccelerometerEvent* obj = static_cast<Instances::fl_events::AccelerometerEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_9)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_9

// @f4 0x14220d6f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_5 {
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

namespace Instances { namespace fl_events {
class Event : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::Event::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_5)(ASString& result);

// src: PC_PDB_2019 0x14220d6f0
template <>
void ThunkFunc0<Instances::fl_events::Event, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::Event* obj = static_cast<Instances::fl_events::Event*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_5

// @f4 0x14220d760  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_7 {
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

namespace Instances { namespace fl_events {
class PressAndTapGestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::PressAndTapGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_7)(ASString& result);

// src: PC_PDB_2019 0x14220d760
template <>
void ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, 7, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::PressAndTapGestureEvent* obj = static_cast<Instances::fl_events::PressAndTapGestureEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_7)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_7

// @f4 0x14220d7d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_24 {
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

namespace Instances { namespace fl_events {
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_24)(ASString& result);

// src: PC_PDB_2019 0x14220d7d0
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 24, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::MouseEvent* obj = static_cast<Instances::fl_events::MouseEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_24)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_24

// @f4 0x14220d840  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_16 {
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
				void AddRef()
				{
					++RefCount;
					RefCount &= 0x8FBFFFFF;
				}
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
				namespace fl_events { class Event : public fl::Object {}; class KeyboardEvent; }
			}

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
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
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
				void* GetObjectPtr() const { return pObject; }
				uint8_t unk00[0x10];
				void* pObject;  // 10
				void AssignUnsafe(Instances::fl::Object* obj);  // AssignUnsafe
			};

			class VM
			{
			public:
				bool IsException() const { return HandleException; }
				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			template <class R>
			class UnboxArgV0
			{
			public:
				UnboxArgV0(VM& a_vm, Value& a_result) : vm(a_vm), result(a_result), r() {}
				~UnboxArgV0()
				{
					if (!vm.IsException()) {
						Value& res = result;
						R tmp(r);
						res.AssignUnsafe(tmp.GetPtr());
					}
				}

				VM& vm;          // 00
				Value& result;   // 08
				R r;             // 10
			};

			struct ThunkInfo;

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_16_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_16)(void* self, SPtr<Instances::fl_events::Event>* result);

// src: PC_PDB_2019 0x14220d840
template <>
void ThunkFunc0<Instances::fl_events::KeyboardEvent, 16, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
	char* self = static_cast<char*>(obj.GetObjectPtr());
	UnboxArgV0<SPtr<Instances::fl_events::Event> > args(vm, result);
	Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_16(self + Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_16_at_8, &args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_16

// @f4 0x14220d8f0  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_fl_events {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct Value;
struct LocalVM;
struct ASString;
extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* val);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* val, CheckResult* cr, ASString& out);
extern const Value& Scaleform_GFx_AS3_Value_GetUndefined();
extern void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
extern void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* val);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* val);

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
    __forceinline LocalVU() {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    LocalVU value;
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
    ASString d1;
    Value d2;
    bool d3;
    __forceinline DefArgs(const ASString& p1, const Value& p2, bool p3) : d1(p1), d2(p2), d3(p3) {}
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct EventDispatcher : BaseA, BaseB {};

typedef void (EventDispatcher::*MethodPtr)(Value&, const ASString&, const Value&, bool);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc3_Method_fl_events;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    __forceinline UnboxBase(LocalVM& v, Value& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    ASString a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxBase(v, res), a1(defs.d1) {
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
    const Value* a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV1(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3 : UnboxArgV2 {
    bool a3;

    __forceinline UnboxArgV3(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV2(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x14220d8f0
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    EventDispatcher* obj = (EventDispatcher*)_this.value.vptr.p1;
    StringMgrHolder& sm = *vm.strHolder;
    DefArgs def_ags(ASString(&sm.stringMgr->emptyNode, 0), Value(Scaleform_GFx_AS3_Value_GetUndefined()), false);
    UnboxArgV3 args(vm, result, argc, argv, def_ags);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc3_Method_fl_events)(*args.result, args.a1, *args.a2, args.a3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_fl_events

// @f4 0x14220db10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_26 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_26)(double& result);

// src: PC_PDB_2019 0x14220db10
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 26, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_26)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_26

// @f4 0x14220db80  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:682
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220db80
// Creates TouchEvent AS3 ClassTraits, InstanceTraits, and Classes::fl_events::TouchEvent.

extern uint8_t Scaleform_GFx_AS3_fl_events_TouchEventCI;
extern void* Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_vftable;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_vftable;

namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void vfn08();
        virtual void vfn10();
        virtual void vfn18();
        virtual void vfn20();
        virtual void vfn28();
        virtual void vfn30();
        virtual void vfn38();
        virtual void vfn40();
        virtual void vfn48();
        virtual void* Alloc(size_t size, const void* info = 0);
    };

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
            class VM
            {
            public:
                uint8_t pad00[0x30];
                MemoryHeap* MHeap;
            };

            namespace InstanceTraits
            {
                class Traits
                {
                public:
                    void* vtable;
                };
            }

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    void* vtable;
                    void SetInstanceTraits(Pickable<InstanceTraits::Traits> t);
                };

                namespace fl_events
                {
                    class TouchEvent : public Traits
                    {
                    public:
                        static Pickable<Traits> MakeClassTraits(VM& vm);
                    };
                }
            }

            namespace Classes
            {
                namespace fl_events
                {
                    class TouchEvent
                    {
                        friend class Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent;
                        TouchEvent(ClassTraits::Traits& t);
                    };
                }
            }
        }
    }
}

extern void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* pMem, Scaleform::GFx::AS3::VM& vm, const void* ci);
extern void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* pMem, Scaleform::GFx::AS3::VM& vm, const void* ci);

Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits>
Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.MHeap;

    Traits* ct = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    if (ct)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_events_TouchEventCI);
        ct->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_vftable;
    }
    else
    {
        ct = 0;
    }
    Pickable<Traits> result(ct);

    InstanceTraits::Traits* it = static_cast<InstanceTraits::Traits*>(heap->Alloc(0xf0, 0));
    if (it)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(it, vm, &Scaleform_GFx_AS3_fl_events_TouchEventCI);
        it->vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_vftable;
    }
    else
    {
        it = 0;
    }
    result.pV->SetInstanceTraits(Pickable<InstanceTraits::Traits>(it));

    void* clsMem = heap->Alloc(0x90, 0);
    if (clsMem)
    {
        new (clsMem) Classes::fl_events::TouchEvent(*result.pV);
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_MakeClassTraits

// @f4 0x14220dc60  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_6 {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::Event::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_6)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x14220dc60
template <>
void ThunkFunc0<Instances::fl_events::Event, 6, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::Event* obj = static_cast<Instances::fl_events::Event*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_6)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_6

// @f4 0x14220de20  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_17 {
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

namespace Instances { namespace fl_events {
class KeyboardEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_17)(ASString& result);

// src: PC_PDB_2019 0x14220de20
template <>
void ThunkFunc0<Instances::fl_events::KeyboardEvent, 17, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::KeyboardEvent* obj = static_cast<Instances::fl_events::KeyboardEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_17)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_17

// @f4 0x14220de90  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_27 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_27)(double& result);

// src: PC_PDB_2019 0x14220de90
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 27, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_27)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_27

// @f4 0x14220df00  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_EventDispatcher_4 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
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

struct LocalVU {
    union {
        bool VBool;
        uint64_t ValLo;
    };
    uint64_t ValHi;
    LocalVU() {}
    explicit LocalVU(bool b) : VBool(b) {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    CheckResult Convert2String(ASString& result) const;
    void SetBoolUnsafe(bool b) {
        Flags = (Flags & ~0x1eU) | 1U;
        value = LocalVU(b);
    }
};

struct StringManager {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner {
    uint8_t unk00[0x208];
    StringManager* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Instances {
namespace fl_events {
class EventDispatcher;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr {
    void (*fn)(void*, bool&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_4;

struct ASStringEmpty {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty() { pNode->Release(); }
};

struct BoxArgRetStr {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    bool r;

    BoxArgRetStr(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(false) {}
    ~BoxArgRetStr() {
        if (!vm->ExceptionThrown) {
            result->SetBoolUnsafe(r);
        }
    }
};

struct UnboxArgStr : BoxArgRetStr {
    Scaleform::GFx::ASString a1;

    UnboxArgStr(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].value.ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14220df00
template <>
void ThunkFunc1<Instances::fl_events::EventDispatcher, 4, bool, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.value.ValLo);
    ASStringEmpty def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_4.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_4.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_EventDispatcher_4

// @f4 0x14220e090  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_28 {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_28;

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

// src: PC_PDB_2019 0x14220e090
void Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_28(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_28.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_28.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_28

// @f4 0x14220e1f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_8 {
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

namespace Instances { namespace fl_events {
class Event : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::Event::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_8)(bool& result);

// src: PC_PDB_2019 0x14220e1f0
template <>
void ThunkFunc0<Instances::fl_events::Event, 8, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::Event*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_8)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_8

// @f4 0x14220e260  Scaleform/gfx/as3/obj/events/as3_obj_events_timerevent.cpp:156
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_MakeClassTraits {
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

struct Traits;
struct InstanceTraits;
struct LocalClass;

extern const char Scaleform_GFx_AS3_fl_events_TimerEventCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_vftable;
extern const char Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_vftable;
extern const char Scaleform_GFx_AS3_Classes_fl_events_TimerEvent_vftable;

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* self, VM* machine, const void* classInfo);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits* self, VM* machine, const void* classInfo);
void Scaleform_GFx_AS3_Class_ctor(LocalClass* self, Traits* classTraits);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* self, InstanceTraits* instanceTraits);

// Class traits of this class: the base traits with its own vtable.
struct Traits
{
    const void* vtable;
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

    Traits(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, machine, &Scaleform_GFx_AS3_fl_events_TimerEventCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits of this class.
struct InstanceTraits
{
    const void* vtable;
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

    InstanceTraits(VM* machine)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, machine, &Scaleform_GFx_AS3_fl_events_TimerEventCI);
        vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// The class object: the base class plus the names of its two event types.
struct LocalClass
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    const char* timerName;
    const char* timerCompleteName;

    LocalClass(Traits* classTraits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, classTraits);
        vtable = &Scaleform_GFx_AS3_Classes_fl_events_TimerEvent_vftable;
        timerName = "timer";
        timerCompleteName = "timerComplete";
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    Traits* pointer;

    explicit TraitsPointer(Traits* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) Traits(vm));

    InstanceTraits* instanceTraits = new (heap) InstanceTraits(vm);
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(classTraits.pointer, instanceTraits);

    new (heap) LocalClass(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_MakeClassTraits

// @f4 0x14220e4e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_30 {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class TouchEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_30)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x14220e4e0
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 30, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_30)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_30

// @f4 0x14220e660  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_31 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_31)(ASString& result);

// src: PC_PDB_2019 0x14220e660
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 31, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_31)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_31

// @f4 0x14220e6d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TimerEvent_Event {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_Event)(void* self, void* out);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_Event_at_8;

namespace Scaleform {
namespace GFx {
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

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    SPtr(const SPtr& o) throw() : pObject(o.pObject)
    {
        if (pObject)
        {
            pObject->RefCount = pObject->RefCount + 1;
            pObject->RefCount &= 0x8FBFFFFF;
        }
    }
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p && !((uintptr_t)p & 1) && (p->RefCount & 0x3FFFFF))
        {
            p->RefCount = p->RefCount - 1;
            p->ReleaseInternal();
        }
    }
    T* pObject;
};

namespace Instances {
namespace fl_events {
class Event : public RefCountBaseGC<328>
{
};
class TimerEvent
{
};
}
}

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
    void AssignUnsafe(Instances::fl_events::Event* apObj) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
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

struct UnboxArgV0_Rect
{
    UnboxArgV0_Rect(VM& v, Value& res) throw() : vm(&v), result(&res) {}
    VM* vm;
    Value* result;
    SPtr<Instances::fl_events::Event> r;
};

// src: PC_PDB_2019 0x14220e6d0
template <>
void ThunkFunc0<Instances::fl_events::TimerEvent, 0, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    UnboxArgV0_Rect a(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_Event((char*)obj.object + Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_Event_at_8, &a.r);
    if (!a.vm->HandleException)
    {
        Value* res = a.result;
        SPtr<Instances::fl_events::Event> tmp(a.r);
        res->AssignUnsafe(tmp.pObject);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TimerEvent_Event

// @f4 0x14220e8a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IMEEvent_1 {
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

namespace Instances { namespace fl_events {
class __multiple_inheritance IMEEvent;
} }

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// The method table entry the thunk calls (IMEEvent method 1).
extern void (Instances::fl_events::IMEEvent::* const Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_1)(ASString& result);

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
    (_this->*Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_1)(args.r);
}

// src: PC_PDB_2019 0x14220e8a0
template struct ThunkFunc0<Instances::fl_events::IMEEvent, 1, ASString>;

} } }
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IMEEvent_1

// @f4 0x14220e930  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TimerEvent_1 {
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

namespace Instances { namespace fl_events {
class TimerEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TimerEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_1)(ASString& result);

// src: PC_PDB_2019 0x14220e930
template <>
void ThunkFunc0<Instances::fl_events::TimerEvent, 1, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::TimerEvent* obj = static_cast<Instances::fl_events::TimerEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_1)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TimerEvent_1

// @f4 0x14220e9a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_12 {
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

namespace Instances { namespace fl_events {
class Event : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::Event::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_12)(ASString& result);

// src: PC_PDB_2019 0x14220e9a0
template <>
void ThunkFunc0<Instances::fl_events::Event, 12, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::Event* obj = static_cast<Instances::fl_events::Event*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_12)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Event_12

// @f4 0x14220ea30  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StatusEvent_0 {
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

namespace Instances { namespace fl_events {
class StatusEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::StatusEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_0)(ASString& result);

// src: PC_PDB_2019 0x14220ea30
template <>
void ThunkFunc0<Instances::fl_events::StatusEvent, 0, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::StatusEvent* obj = static_cast<Instances::fl_events::StatusEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StatusEvent_0

// @f4 0x14220ed70  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_StatusEvent_1 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14220ed70)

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
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_1;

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

void Scaleform_GFx_AS3_ThunkFunc1_Func_StatusEvent_1(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_1.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_1.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_StatusEvent_1

// @f4 0x14220ee70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_0 {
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

namespace Instances { namespace fl_events {
class TransformGestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TransformGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_0)(double& result);

// src: PC_PDB_2019 0x14220ee70
template <>
void ThunkFunc0<Instances::fl_events::TransformGestureEvent, 0, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TransformGestureEvent* obj = static_cast<Instances::fl_events::TransformGestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_0

// @f4 0x14220efd0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StatusEvent_2 {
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

namespace Instances { namespace fl_events {
class StatusEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::StatusEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_2)(ASString& result);

// src: PC_PDB_2019 0x14220efd0
template <>
void ThunkFunc0<Instances::fl_events::StatusEvent, 2, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::StatusEvent* obj = static_cast<Instances::fl_events::StatusEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_2)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StatusEvent_2

// @f4 0x14220f1d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IOErrorEvent_0 {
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

namespace Instances { namespace fl_events {
class IOErrorEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::IOErrorEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_0)(ASString& result);

// src: PC_PDB_2019 0x14220f1d0
template <>
void ThunkFunc0<Instances::fl_events::IOErrorEvent, 0, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::IOErrorEvent* obj = static_cast<Instances::fl_events::IOErrorEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IOErrorEvent_0

// @f4 0x14220f240  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_StatusEvent_3 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14220f240)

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
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_3;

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

void Scaleform_GFx_AS3_ThunkFunc1_Func_StatusEvent_3(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_3.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_3.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_StatusEvent_3

// @f4 0x14220f340  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_2 {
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

namespace Instances { namespace fl_events {
class TransformGestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TransformGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_2)(double& result);

// src: PC_PDB_2019 0x14220f340
template <>
void ThunkFunc0<Instances::fl_events::TransformGestureEvent, 2, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TransformGestureEvent* obj = static_cast<Instances::fl_events::TransformGestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_2)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_2

// @f4 0x14220f5a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StatusEvent_Event {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class StatusEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::StatusEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_Event)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x14220f5a0
template <>
void ThunkFunc0<Instances::fl_events::StatusEvent, 4, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::StatusEvent* obj = static_cast<Instances::fl_events::StatusEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_Event)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StatusEvent_Event

// @f4 0x14220f650  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_IOErrorEvent {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14220f650)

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
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_IOErrorEvent;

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

void Scaleform_GFx_AS3_ThunkFunc1_Func_IOErrorEvent(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_IOErrorEvent.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_IOErrorEvent.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_IOErrorEvent

// @f4 0x14220f7e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StatusEvent_5 {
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

namespace Instances { namespace fl_events {
class StatusEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::StatusEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_5)(ASString& result);

// src: PC_PDB_2019 0x14220f7e0
template <>
void ThunkFunc0<Instances::fl_events::StatusEvent, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::StatusEvent* obj = static_cast<Instances::fl_events::StatusEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StatusEvent_5

// @f4 0x14220f850  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IOErrorEvent_Event {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class IOErrorEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::IOErrorEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_Event)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x14220f850
template <>
void ThunkFunc0<Instances::fl_events::IOErrorEvent, 2, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::IOErrorEvent* obj = static_cast<Instances::fl_events::IOErrorEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_Event)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IOErrorEvent_Event

// @f4 0x14220f900  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_4 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Object;

class Value {
public:
    enum { kBoolean = 1, kNumber = 4, kKindMask = 0x1f };
    union VU {
        VU() {}
        VU(bool v) { VB = v; }
        VU(double v) { VNumber = v; }
        bool VB;
        double VNumber;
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
    void SetNumber(double v) {
        SetKind(kNumber);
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

double Scaleform_GFx_NumberUtil_NaN();   // NumberUtil::POSITIVE_INFINITY (folded)

template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& v, Value& res) : vm(v), result(res), r(Scaleform_GFx_NumberUtil_NaN()) {}
    ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetNumber(r);
    }
    VM& vm;
    Value& result;
    R r;
};

namespace Instances { namespace fl_events {
class VectorBase {
public:
    virtual ~VectorBase();
};
class EventData {
public:
    void* pData;
};
class TransformGestureEvent : public VectorBase, public EventData {
};
}}

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*);
};

}}}

extern void (Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_4)(double&);   // ThunkFunc0<TransformGestureEvent,4,double>::Method

// src: PC_PDB_2019 0x14220f900
template <>
void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent, 4, double>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*) {
    Instances::fl_events::TransformGestureEvent* obj = reinterpret_cast<Instances::fl_events::TransformGestureEvent*>(_this.GetObject());
    UnboxArgV0<double> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_4

// @f4 0x14220f970  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IOErrorEvent_3 {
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

namespace Instances { namespace fl_events {
class IOErrorEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::IOErrorEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_3)(ASString& result);

// src: PC_PDB_2019 0x14220f970
template <>
void ThunkFunc0<Instances::fl_events::IOErrorEvent, 3, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::IOErrorEvent* obj = static_cast<Instances::fl_events::IOErrorEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_3)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IOErrorEvent_3

// @f4 0x14220fa70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_0 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_0)(bool& result);

// src: PC_PDB_2019 0x14220fa70
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 0, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::TouchEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_0

// @f4 0x14220fae0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StageOrientationEvent_0 {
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

namespace Instances { namespace fl_events {
class StageOrientationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::StageOrientationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_0)(ASString& result);

// src: PC_PDB_2019 0x14220fae0
template <>
void ThunkFunc0<Instances::fl_events::StageOrientationEvent, 0, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::StageOrientationEvent* obj = static_cast<Instances::fl_events::StageOrientationEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StageOrientationEvent_0

// @f4 0x14220fd40  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_6 {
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

namespace Instances { namespace fl_events {
class TransformGestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TransformGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_6)(double& result);

// src: PC_PDB_2019 0x14220fd40
template <>
void ThunkFunc0<Instances::fl_events::TransformGestureEvent, 6, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TransformGestureEvent* obj = static_cast<Instances::fl_events::TransformGestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_6)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_6

// @f4 0x14220fe10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StageOrientationEvent_1 {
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

namespace Instances { namespace fl_events {
class StageOrientationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::StageOrientationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_1)(ASString& result);

// src: PC_PDB_2019 0x14220fe10
template <>
void ThunkFunc0<Instances::fl_events::StageOrientationEvent, 1, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::StageOrientationEvent* obj = static_cast<Instances::fl_events::StageOrientationEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_1)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StageOrientationEvent_1

// @f4 0x14220fe80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_0 {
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

namespace Instances { namespace fl_events {
class GestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_0)(bool& result);

// src: PC_PDB_2019 0x14220fe80
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 0, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::GestureEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_0

// @f4 0x14220ff80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_2 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_2)(bool& result);

// src: PC_PDB_2019 0x14220ff80
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 2, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::TouchEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_2)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_2

// @f4 0x14220fff0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_0 {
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

namespace Instances { namespace fl_events {
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_0)(bool& result);

// src: PC_PDB_2019 0x14220fff0
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 0, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::MouseEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_0

// @f4 0x142210060  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StageOrientationEvent_Event {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class StageOrientationEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::StageOrientationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_Event)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x142210060
template <>
void ThunkFunc0<Instances::fl_events::StageOrientationEvent, 2, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::StageOrientationEvent* obj = static_cast<Instances::fl_events::StageOrientationEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_Event)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StageOrientationEvent_Event

// @f4 0x142210170  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_8 {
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

namespace Instances { namespace fl_events {
class TransformGestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TransformGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_8)(double& result);

// src: PC_PDB_2019 0x142210170
template <>
void ThunkFunc0<Instances::fl_events::TransformGestureEvent, 8, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TransformGestureEvent* obj = static_cast<Instances::fl_events::TransformGestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_8)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_8

// @f4 0x1422101e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StageOrientationEvent_3 {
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

namespace Instances { namespace fl_events {
class StageOrientationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::StageOrientationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_3)(ASString& result);

// src: PC_PDB_2019 0x1422101e0
template <>
void ThunkFunc0<Instances::fl_events::StageOrientationEvent, 3, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::StageOrientationEvent* obj = static_cast<Instances::fl_events::StageOrientationEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_3)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_StageOrientationEvent_3

// @f4 0x142210310  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_2 {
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

namespace Instances { namespace fl_events {
class GestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_2)(bool& result);

// src: PC_PDB_2019 0x142210310
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 2, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::GestureEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_2)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_2

// @f4 0x142210410  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_4 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_4)(bool& result);

// src: PC_PDB_2019 0x142210410
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 4, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::TouchEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_4

// @f4 0x142210480  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_2 {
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

namespace Instances { namespace fl_events {
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_2)(bool& result);

// src: PC_PDB_2019 0x142210480
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 2, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::MouseEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_2)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_2

// @f4 0x1422104f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetStatusEvent_Object {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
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
    SPtr() {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void* GetObject() const { return VObj; }
    void* VObj0;
    void* VObj1;
    void* VObj;
    void* VObj3;
    void AssignUnsafe(Object* v);   // Value::AssignUnsafe
    __forceinline void Assign(SPtr<Object> v);
};
__forceinline void Value::Assign(SPtr<Object> v) { AssignUnsafe(v.GetPtr()); }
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
namespace Instances { namespace fl { class Object : public AS3::Object {}; }
namespace fl_events { class NetStatusEvent : public AS3::Object {}; } }
struct ThunkInfo;
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) { r.pObject = 0; }
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Object)(void* self, SPtr<Instances::fl::Object>& result);   // Method (member pointer code)
extern "C" int Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Object_at_8;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x1422104f0
template <>
void ThunkFunc0<Instances::fl_events::NetStatusEvent, 0, SPtr<Instances::fl::Object> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Object(static_cast<char*>(obj.GetObject()) + Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Object_at_8, args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetStatusEvent_Object

// @f4 0x142210600  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_0 {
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

namespace Instances { namespace fl_events {
class GeolocationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_0)(double& result);

// src: PC_PDB_2019 0x142210600
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 0, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_0

// @f4 0x142210670  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_10 {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class TransformGestureEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TransformGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_10)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x142210670
template <>
void ThunkFunc0<Instances::fl_events::TransformGestureEvent, 10, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::TransformGestureEvent* obj = static_cast<Instances::fl_events::TransformGestureEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_10)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_10

// @f4 0x1422108e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_NetStatusEvent {
struct AS3Value;

extern "C" {
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const AS3Value* v);
void Scaleform_GFx_AS3_Value_AddRefInternal(const AS3Value* v);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(AS3Value* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(AS3Value* v);
const AS3Value& Scaleform_GFx_AS3_Value_GetUndefined();
}

struct LocalVU {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value(const AS3Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                Scaleform_GFx_AS3_Value_AddRefWeakRef(&other);
            } else {
                Scaleform_GFx_AS3_Value_AddRefInternal(&other);
            }
        }
    }
    ~AS3Value();
};

AS3Value::~AS3Value() {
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
    void (*fn)(void*, AS3Value&, const AS3Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_NetStatusEvent;

static inline AS3Value GetDef() {
    return Scaleform_GFx_AS3_Value_GetUndefined();
}

static inline const AS3Value& PassRef(const AS3Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    AS3Value* result;

    UnboxArgV0(LocalVM& v, AS3Value& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1 : public UnboxArgV0 {
    const AS3Value* v1;

    UnboxArgV1(LocalVM& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, const AS3Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422108e0
void Scaleform_GFx_AS3_ThunkFunc1_Func_NetStatusEvent(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    AS3Value& result,
    uint32_t argc,
    const AS3Value* argv
) {
    void* obj = ti.obj;
    AS3Value def_ags(PassRef(GetDef()));
    UnboxArgV1 args(vm, result, argc, argv, def_ags);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_NetStatusEvent.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_NetStatusEvent.fn(self, *args.result, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_NetStatusEvent

// @f4 0x142210a20  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_4 {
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

namespace Instances { namespace fl_events {
class GestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_4)(bool& result);

// src: PC_PDB_2019 0x142210a20
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 4, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::GestureEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_4

// @f4 0x142210c10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_11 {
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

namespace Instances { namespace fl_events {
class TransformGestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TransformGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_11)(ASString& result);

// src: PC_PDB_2019 0x142210c10
template <>
void ThunkFunc0<Instances::fl_events::TransformGestureEvent, 11, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::TransformGestureEvent* obj = static_cast<Instances::fl_events::TransformGestureEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_11)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TransformGestureEvent_11

// @f4 0x142210d80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_6 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_6)(bool& result);

// src: PC_PDB_2019 0x142210d80
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 6, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::TouchEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_6)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_6

// @f4 0x142210df0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_4 {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_4;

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

// src: PC_PDB_2019 0x142210df0
void Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_4(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_4.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_4.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_4

// @f4 0x142210e60  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetStatusEvent_Event {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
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
    SPtr() {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void* GetObject() const { return VObj; }
    void* VObj0;
    void* VObj1;
    void* VObj;
    void* VObj3;
    void AssignUnsafe(Object* v);   // Value::AssignUnsafe
    __forceinline void Assign(SPtr<Object> v);
};
__forceinline void Value::Assign(SPtr<Object> v) { AssignUnsafe(v.GetPtr()); }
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
namespace Instances { namespace fl_events {
class Event : public Object {};
class NetStatusEvent : public Event {};
}}
struct ThunkInfo;
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) { r.pObject = 0; }
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Event)(void* self, SPtr<Instances::fl_events::Event>& result);   // Method (member pointer code)
extern "C" int Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Event_at_8;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x142210e60
template <>
void ThunkFunc0<Instances::fl_events::NetStatusEvent, 2, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl_events::Event> > args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Event(static_cast<char*>(obj.GetObject()) + Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Event_at_8, args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetStatusEvent_Event

// @f4 0x142211070  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_2 {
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

namespace Instances { namespace fl_events {
class GeolocationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_2)(double& result);

// src: PC_PDB_2019 0x142211070
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 2, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_2)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_2

// @f4 0x1422111d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_5 {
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

namespace Instances { namespace fl_events {
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_5)(bool& result);

// src: PC_PDB_2019 0x1422111d0
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 5, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::MouseEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_5

// @f4 0x1422112a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetStatusEvent_3 {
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

namespace Instances { namespace fl_events {
class NetStatusEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::NetStatusEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_3)(ASString& result);

// src: PC_PDB_2019 0x1422112a0
template <>
void ThunkFunc0<Instances::fl_events::NetStatusEvent, 3, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::NetStatusEvent* obj = static_cast<Instances::fl_events::NetStatusEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_3)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetStatusEvent_3

// @f4 0x1422113f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_6 {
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
    enum { kKindMask = 0x1f, kBoolean = 1, kUInt = 3 };
    union V {
        V() {}
        V(bool v) { VB = v; }
        V(uint32_t v) { VU = v; }
        bool VB;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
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
namespace Instances { namespace fl_events {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class GestureEvent : public ObjectBase, public ArrayBase {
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
            result.SetBool(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_events::GestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_6)(bool& result);   // Method

// src: PC_PDB_2019 0x1422113f0
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 6, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    Instances::fl_events::GestureEvent* self = static_cast<Instances::fl_events::GestureEvent*>(obj.GetObject());
    UnboxArgV0<bool> args(vm, result);
    (self->*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_6)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_6

// @f4 0x142211600  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_8 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_8)(bool& result);

// src: PC_PDB_2019 0x142211600
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 8, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::TouchEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_8)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_8

// @f4 0x142211830  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_4 {
namespace Scaleform
{
	namespace GFx
	{
		double Scaleform_GFx_NumberUtil_NaN();  // NumberUtil::POSITIVE_INFINITY

		namespace AS3
		{
			struct ThunkInfo;
			namespace Instances { namespace fl_events { class GeolocationEvent; } }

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

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_4_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_4)(void* self, double* result);

// src: PC_PDB_2019 0x142211830
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 4, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
	char* self = static_cast<char*>(obj.value.VPair.first);
	UnboxArgV0<double> args(vm, result);
	Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_4(self + Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_4_at_8, &args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_4

// @f4 0x1422118a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_7 {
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

namespace Instances { namespace fl_events {
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_7)(bool& result);

// src: PC_PDB_2019 0x1422118a0
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 7, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::MouseEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_7)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_7

// @f4 0x142211970  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_8 {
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

namespace Instances { namespace fl_events {
class GestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_8)(double& result);

// src: PC_PDB_2019 0x142211970
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 8, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GestureEvent* obj = static_cast<Instances::fl_events::GestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_8)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_8

// @f4 0x142211a70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_0 {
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
    enum { kKindMask = 0x1f, kBoolean = 1, kUInt = 3 };
    union V {
        V() {}
        V(bool v) { VB = v; }
        bool VB;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void SetBool(bool v) {
        Flags = (Flags & ~kKindMask) | kBoolean;
        value = V(v);
    }
    void* GetObject() const { return value.VS.p1; }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
namespace Instances { namespace fl_events {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class KeyboardEvent : public ObjectBase, public ArrayBase {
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
            result.SetBool(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_0)(void* self, bool& result);   // Method (member pointer code)
extern "C" int Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_0_at_8;                                 // Method (this adjustment)

// src: PC_PDB_2019 0x142211a70
template <>
void ThunkFunc0<Instances::fl_events::KeyboardEvent, 0, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<bool> args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_0(static_cast<char*>(obj.GetObject()) + Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_0_at_8, args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_0

// @f4 0x142211ae0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ErrorEvent_long {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_long;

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

// src: PC_PDB_2019 0x142211ae0
void Scaleform_GFx_AS3_ThunkFunc0_Func_ErrorEvent(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_long.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_long.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ErrorEvent_long

// @f4 0x142211b50  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_10 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_10)(bool& result);

// src: PC_PDB_2019 0x142211b50
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 10, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::TouchEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_10)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_10

// @f4 0x142211cb0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_6 {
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

namespace Instances { namespace fl_events {
class GeolocationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_6)(double& result);

// src: PC_PDB_2019 0x142211cb0
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 6, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_6)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_6

// @f4 0x142211ea0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ErrorEvent_Event {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class ErrorEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::ErrorEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_Event)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x142211ea0
template <>
void ThunkFunc0<Instances::fl_events::ErrorEvent, 1, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::ErrorEvent* obj = static_cast<Instances::fl_events::ErrorEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_Event)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ErrorEvent_Event

// @f4 0x142211f50  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_9 {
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

namespace Instances { namespace fl_events {
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_9)(bool& result);

// src: PC_PDB_2019 0x142211f50
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 9, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::MouseEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_9)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_9

// @f4 0x142212020  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_10 {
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

namespace Instances { namespace fl_events {
class GestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_10)(double& result);

// src: PC_PDB_2019 0x142212020
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 10, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GestureEvent* obj = static_cast<Instances::fl_events::GestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_10)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_10

// @f4 0x142212090  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TextEvent_0 {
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

namespace Instances { namespace fl_events {
class TextEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TextEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_0)(ASString& result);

// src: PC_PDB_2019 0x142212090
template <>
void ThunkFunc0<Instances::fl_events::TextEvent, 0, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::TextEvent* obj = static_cast<Instances::fl_events::TextEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TextEvent_0

// @f4 0x142212190  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_ulong {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_ulong;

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

// src: PC_PDB_2019 0x142212190
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_events_KeyboardEvent(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_ulong.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_ulong.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_ulong

// @f4 0x142212200  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ErrorEvent_2 {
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

namespace Instances { namespace fl_events {
class ErrorEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::ErrorEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_2)(ASString& result);

// src: PC_PDB_2019 0x142212200
template <>
void ThunkFunc0<Instances::fl_events::ErrorEvent, 2, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::ErrorEvent* obj = static_cast<Instances::fl_events::ErrorEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_2)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ErrorEvent_2

// @f4 0x142212270  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_12 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_12)(double& result);

// src: PC_PDB_2019 0x142212270
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 12, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_12)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_12

// @f4 0x1422124e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_8 {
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

namespace Instances { namespace fl_events {
class GeolocationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_8)(double& result);

// src: PC_PDB_2019 0x1422124e0
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 8, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_8)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_8

// @f4 0x142212550  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextEvent {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x142212550)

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
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_TextEvent;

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

void Scaleform_GFx_AS3_ThunkFunc1_Func_TextEvent(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_TextEvent.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextEvent.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextEvent

// @f4 0x1422126c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_11 {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_11;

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

// src: PC_PDB_2019 0x1422126c0
void Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_11(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_11.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_11.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_11

// @f4 0x1422127c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_12 {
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

namespace Instances { namespace fl_events {
class GestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_12)(ASString& result);

// src: PC_PDB_2019 0x1422127c0
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 12, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::GestureEvent* obj = static_cast<Instances::fl_events::GestureEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_12)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_12

// @f4 0x142212830  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TextEvent_Event {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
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
    SPtr() {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void* GetObject() const { return VObj; }
    void* VObj0;
    void* VObj1;
    void* VObj;
    void* VObj3;
    void AssignUnsafe(Object* v);   // Value::AssignUnsafe
    __forceinline void Assign(SPtr<Object> v);
};
__forceinline void Value::Assign(SPtr<Object> v) { AssignUnsafe(v.GetPtr()); }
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
namespace Instances { namespace fl_events {
class Event : public Object {};
class TextEvent : public Event {};
}}
struct ThunkInfo;
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) { r.pObject = 0; }
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_Event)(void* self, SPtr<Instances::fl_events::Event>& result);   // Method (member pointer code)
extern "C" int Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_Event_at_8;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x142212830
template <>
void ThunkFunc0<Instances::fl_events::TextEvent, 2, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl_events::Event> > args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_Event(static_cast<char*>(obj.GetObject()) + Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_Event_at_8, args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TextEvent_Event

// @f4 0x142212970  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_4 {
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

namespace Instances { namespace fl_events {
class KeyboardEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_4)(bool& result);

// src: PC_PDB_2019 0x142212970
template <>
void ThunkFunc0<Instances::fl_events::KeyboardEvent, 4, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::KeyboardEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_4

// @f4 0x1422129e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_14 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_14)(double& result);

// src: PC_PDB_2019 0x1422129e0
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 14, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_14)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_14

// @f4 0x142212ac0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GestureEvent_13 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x142212ac0)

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
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_13;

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

void Scaleform_GFx_AS3_ThunkFunc1_Func_GestureEvent_13(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_13.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_13.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GestureEvent_13

// @f4 0x142212bc0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_0 {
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

namespace Instances { namespace fl_events {
class FocusEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::FocusEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_0)(ASString& result);

// src: PC_PDB_2019 0x142212bc0
template <>
void ThunkFunc0<Instances::fl_events::FocusEvent, 0, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::FocusEvent* obj = static_cast<Instances::fl_events::FocusEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_0

// @f4 0x142212c30  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TextEvent_3 {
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

namespace Instances { namespace fl_events {
class TextEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TextEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_3)(ASString& result);

// src: PC_PDB_2019 0x142212c30
template <>
void ThunkFunc0<Instances::fl_events::TextEvent, 3, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::TextEvent* obj = static_cast<Instances::fl_events::TextEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_3)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TextEvent_3

// @f4 0x142212ca0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_10 {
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

namespace Instances { namespace fl_events {
class GeolocationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_10)(double& result);

// src: PC_PDB_2019 0x142212ca0
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 10, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_10)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_10

// @f4 0x142212d70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_13 {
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

namespace Instances { namespace fl_events {
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_13)(double& result);

// src: PC_PDB_2019 0x142212d70
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 13, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::MouseEvent* obj = static_cast<Instances::fl_events::MouseEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_13)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_13

// @f4 0x142212e70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_0 {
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

namespace Instances { namespace fl_events {
class AccelerometerEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AccelerometerEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_0)(double& result);

// src: PC_PDB_2019 0x142212e70
template <>
void ThunkFunc0<Instances::fl_events::AccelerometerEvent, 0, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::AccelerometerEvent* obj = static_cast<Instances::fl_events::AccelerometerEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_0

// @f4 0x142212fd0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_14 {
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

namespace Instances { namespace fl_events {
class GestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_14)(bool& result);

// src: PC_PDB_2019 0x142212fd0
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 14, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::GestureEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_14)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_14

// @f4 0x142213040  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusEvent_1 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x142213040)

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
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_1;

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

void Scaleform_GFx_AS3_ThunkFunc1_Func_FocusEvent_1(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_1.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_1.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusEvent_1

// @f4 0x1422131d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_6 {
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

namespace Instances { namespace fl_events {
class KeyboardEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_6)(bool& result);

// src: PC_PDB_2019 0x1422131d0
template <>
void ThunkFunc0<Instances::fl_events::KeyboardEvent, 6, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::KeyboardEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_6)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_6

// @f4 0x142213240  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_16 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_16)(double& result);

// src: PC_PDB_2019 0x142213240
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 16, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_16)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_TouchEvent_16

// @f4 0x1422133a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_ulong {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_ulong;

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

// src: PC_PDB_2019 0x1422133a0
void Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_ulong.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_ulong.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_ulong

// @f4 0x142213410  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_12 {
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

namespace Instances { namespace fl_events {
class GeolocationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_12)(double& result);

// src: PC_PDB_2019 0x142213410
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 12, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_12)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_12

// @f4 0x142213480  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ProgressEvent_0 {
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

namespace Instances { namespace fl_events {
class ProgressEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::ProgressEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_0)(double& result);

// src: PC_PDB_2019 0x142213480
template <>
void ThunkFunc0<Instances::fl_events::ProgressEvent, 0, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::ProgressEvent* obj = static_cast<Instances::fl_events::ProgressEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ProgressEvent_0

// @f4 0x142213550  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_15 {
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

namespace Instances { namespace fl_events {
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_15)(double& result);

// src: PC_PDB_2019 0x142213550
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 15, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::MouseEvent* obj = static_cast<Instances::fl_events::MouseEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_15)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_15

// @f4 0x1422136e0  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:298
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_MakeClassTraits {
extern char Scaleform_GFx_AS3_fl_events_FocusEventCI;
extern void* Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_vftable;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_vftable;
extern void* Scaleform_GFx_AS3_Classes_fl_events_FocusEvent_vftable;

namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void* Alloc(size_t size, void* allocInfo = 0);
};

template <class T>
class Pickable {
public:
    Pickable() : pV(0) {}
    explicit Pickable(T* p) : pV(p) {}

    T* pV;
};

namespace GFx {
namespace AS3 {

class VM {
public:
    virtual ~VM();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* MHeap;
};

namespace InstanceTraits {

class Traits {
public:
    void* vtable;
};

namespace fl_events {

class FocusEvent : public Traits {
public:
    FocusEvent(VM& vm, const void* ci);

    uint64_t f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8, fD0, fD8, fE0, fE8;
};

}  // namespace fl_events
}  // namespace InstanceTraits

namespace ClassTraits {

class Traits {
public:
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);

    void* vtable;
};

namespace fl_events {

class FocusEvent : public Traits {
public:
    FocusEvent(VM& vm, const void* ci);
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint64_t f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8;
};

}  // namespace fl_events
}  // namespace ClassTraits

class Class {
public:
    explicit Class(ClassTraits::Traits& t);

    void* vtable;
    uint64_t f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48;
};

namespace Classes {
namespace fl_events {

class FocusEvent : public Class {
public:
    explicit FocusEvent(ClassTraits::Traits& t)
        : Class(t) {
        vtable = &Scaleform_GFx_AS3_Classes_fl_events_FocusEvent_vftable;
        FOCUS_IN = "focusIn";
        FOCUS_OUT = "focusOut";
        KEY_FOCUS_CHANGE = "keyFocusChange";
        MOUSE_FOCUS_CHANGE = "mouseFocusChange";
    }

    const char* FOCUS_IN;
    const char* FOCUS_OUT;
    const char* KEY_FOCUS_CHANGE;
    const char* MOUSE_FOCUS_CHANGE;
};

}  // namespace fl_events
}  // namespace Classes

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* self, Scaleform::GFx::AS3::VM* vm, const void* ci);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* self, Scaleform::GFx::AS3::VM* vm, const void* ci);

namespace Scaleform {
namespace GFx {
namespace AS3 {

inline ClassTraits::fl_events::FocusEvent::FocusEvent(VM& vm, const void* ci) {
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, &vm, ci);
    vtable = &Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_vftable;
}

inline InstanceTraits::fl_events::FocusEvent::FocusEvent(VM& vm, const void* ci) {
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, &vm, ci);
    vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_vftable;
}

namespace ClassTraits {
namespace fl_events {

// src: PC_PDB_2019 0x1422136e0
Pickable<Traits> FocusEvent::MakeClassTraits(VM& vm) {
    MemoryHeap* m = vm.MHeap;
    Pickable<Traits> result(
        ::new (m->Alloc(sizeof(FocusEvent), 0)) FocusEvent(vm, &Scaleform_GFx_AS3_fl_events_FocusEventCI));
    Pickable<InstanceTraits::Traits> it(
        ::new (m->Alloc(sizeof(InstanceTraits::fl_events::FocusEvent), 0))
            InstanceTraits::fl_events::FocusEvent(vm, &Scaleform_GFx_AS3_fl_events_FocusEventCI));
    result.pV->SetInstanceTraits(it);
    ::new (m->Alloc(sizeof(Classes::fl_events::FocusEvent), 0))
        Classes::fl_events::FocusEvent(*result.pV);
    return result;
}

}  // namespace fl_events
}  // namespace ClassTraits
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_MakeClassTraits

// @f4 0x1422137f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_16 {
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

namespace Instances { namespace fl_events {
class GestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_16)(double& result);

// src: PC_PDB_2019 0x1422137f0
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 16, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GestureEvent* obj = static_cast<Instances::fl_events::GestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_16)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_16

// @f4 0x1422139f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_8 {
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

namespace Instances { namespace fl_events {
class KeyboardEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_8)(bool& result);

// src: PC_PDB_2019 0x1422139f0
template <>
void ThunkFunc0<Instances::fl_events::KeyboardEvent, 8, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::KeyboardEvent*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_8)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_KeyboardEvent_8

// @f4 0x142213b60  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_18_InteractiveObject {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_display {
class InteractiveObject : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class TouchEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_18_InteractiveObject)(SPtr<Instances::fl_display::InteractiveObject>& result);

// src: PC_PDB_2019 0x142213b60
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 18, SPtr<Instances::fl_display::InteractiveObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::InteractiveObject> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_18_InteractiveObject)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_18_InteractiveObject

// @f4 0x142213ca0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_2 {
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

namespace Instances { namespace fl_events {
class AccelerometerEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AccelerometerEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_2)(double& result);

// src: PC_PDB_2019 0x142213ca0
template <>
void ThunkFunc0<Instances::fl_events::AccelerometerEvent, 2, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::AccelerometerEvent* obj = static_cast<Instances::fl_events::AccelerometerEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_2)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AccelerometerEvent_2

// @f4 0x142213d10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_17 {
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
    enum { kKindMask = 0x1f, kBoolean = 1, kUInt = 3, kNumber = 4 };
    union V {
        V() {}
        V(bool v) { VB = v; }
        V(double v) { VNumber = v; }
        double VNumber;
        bool VB;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void SetBool(bool v) {
        Flags = (Flags & ~kKindMask) | kBoolean;
        value = V(v);
    }
    void SetNumber(double v) {
        Flags = (Flags & ~kKindMask) | kNumber;
        value = V(v);
    }
    void* GetObject() const { return value.VS.p1; }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
double Scaleform_GFx_NumberUtil_NaN();   // NumberUtil::POSITIVE_INFINITY (folded)
namespace Instances { namespace fl_events {
class GestureEvent { public: virtual ~GestureEvent(); };
}}
namespace Instances { namespace fl_events {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class KeyboardEvent : public ObjectBase, public ArrayBase {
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
            result.SetBool(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_17)(void* self, double& result);   // Method (member pointer code)
extern "C" int Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_17_at_8;                                   // Method (this adjustment)
template <>
class UnboxArgV0<double> {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(Scaleform_GFx_NumberUtil_NaN()) {}
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetNumber(r);
    }
    VM& vm;
    Value& result;
    double r;
};

// src: PC_PDB_2019 0x142213d10
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 17, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    void* self = obj.GetObject();
    UnboxArgV0<double> args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_17(static_cast<char*>(self) + Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_17_at_8, args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_17

// @f4 0x142213d80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_InteractiveObject {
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
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AssignUnsafe(SPtr<T>(v).GetPtr());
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

namespace Instances { namespace fl_display {
class InteractiveObject : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class FocusEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::FocusEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_InteractiveObject)(SPtr<Instances::fl_display::InteractiveObject>& result);

// src: PC_PDB_2019 0x142213d80
template <>
void ThunkFunc0<Instances::fl_events::FocusEvent, 4, SPtr<Instances::fl_display::InteractiveObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::FocusEvent* obj = static_cast<Instances::fl_events::FocusEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::InteractiveObject> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_InteractiveObject)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_FocusEvent_InteractiveObject

// @f4 0x142213e30  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_14 {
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

namespace Instances { namespace fl_events {
class GeolocationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_14)(double& result);

// src: PC_PDB_2019 0x142213e30
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 14, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_14)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GeolocationEvent_14

// @f4 0x142213ea0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ProgressEvent_2 {
// The VM and the generated thunk support are not in the shared headers yet:
// only the pieces this function reaches are declared here.

double Scaleform_GFx_NumberUtil_NaN();

// The interpreter's pending-exception byte, and the native method the thunk
// dispatches to (its address-adjusted entry and this-adjustment).
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_2_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_2)(void*, double*);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class VM;

namespace Instances
{
namespace fl_events
{
class ProgressEvent : public Object
{
};
}
}

struct ThunkInfo
{
    void* Method;
    const void* ArgType;
    const char* Name;
    const char* NamespaceName;
    unsigned long long Flags;
    const void* DefArgValue;
};

class Value
{
public:
    typedef double Number;

    // The value-kind bits of Flags.
    enum
    {
        KindMask = 0x1B,
        NumberKind = 4
    };

    Object* GetObject() const
    {
        return value.VS._1.VObj;
    }

    void SetNumberUnsafe(Number v)
    {
        Flags = (Flags & ~KindMask) | NumberKind;
        value = v;
    }

private:
    union Extra
    {
        void* pWeakProxy;
    };
    union V1U
    {
        Object* VObj;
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
        VU()
        {
        }
        VU(Number v)
        {
            VNumber = v;
        }
        Number VNumber;
        VStruct VS;
    };

    unsigned Flags;
    Extra Bonus;
    VU value;
};

inline bool IsException(const VM& vm)
{
    return *(reinterpret_cast<const char*>(&vm) + 0xa8);
}

template <typename R>
class UnboxArgV0
{
public:
    UnboxArgV0(const VM& vm, Value& result)
        : Vm(vm), Result(result), r(Scaleform_GFx_NumberUtil_NaN())
    {
    }
    ~UnboxArgV0()
    {
        if (IsException(Vm))
            return;
        Result.SetNumberUnsafe(r);
    }

private:
    const VM& Vm;
    Value& Result;

public:
    R r;
};

template <typename T, int N, typename R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

// src: PC_PDB_2019 0x142213ea0
template <typename T, int N, typename R>
void ThunkFunc0<T, N, R>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    T* pthis = static_cast<T*>(obj.GetObject());
    UnboxArgV0<R> args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_2(pthis + Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_2_at_8, &args.r);
}

template struct ThunkFunc0<Instances::fl_events::ProgressEvent, 2, double>;

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ProgressEvent_2

// @f4 0x142213f10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_0 {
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

namespace Instances { namespace fl_events {
class PressAndTapGestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::PressAndTapGestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_0)(double& result);

// src: PC_PDB_2019 0x142213f10
template <>
void ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, 0, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::PressAndTapGestureEvent* obj = static_cast<Instances::fl_events::PressAndTapGestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_PressAndTapGestureEvent_0

// @f4 0x142213fe0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_InteractiveObject {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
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
    SPtr() {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void* GetObject() const { return VObj; }
    void* VObj0;
    void* VObj1;
    void* VObj;
    void* VObj3;
    void AssignUnsafe(Object* v);   // Value::AssignUnsafe
    __forceinline void Assign(SPtr<Object> v);
};
__forceinline void Value::Assign(SPtr<Object> v) { AssignUnsafe(v.GetPtr()); }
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
namespace Instances { namespace fl_display { class InteractiveObject : public Object {}; }
namespace fl_events { class MouseEvent : public Object {}; } }
struct ThunkInfo;
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) { r.pObject = 0; }
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_InteractiveObject)(void* self, SPtr<Instances::fl_display::InteractiveObject>& result);   // Method (member pointer code)
extern "C" int Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_InteractiveObject_at_8;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x142213fe0
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 17, SPtr<Instances::fl_display::InteractiveObject> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl_display::InteractiveObject> > args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_InteractiveObject(static_cast<char*>(obj.GetObject()) + Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_InteractiveObject_at_8, args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MouseEvent_InteractiveObject

// @f4 0x142214090  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TouchEvent_19 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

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

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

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
    void* value;
    void* value2;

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

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display {
class InteractiveObject : public AS3::Object
{
};
}}

namespace Instances { namespace fl_events {
class TouchEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_19)(Value& result, Instances::fl_display::InteractiveObject* a0);

// src: PC_PDB_2019 0x142214090
template <>
void ThunkFunc1<Instances::fl_events::TouchEvent, 19, const Value, Instances::fl_display::InteractiveObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::InteractiveObject, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_19)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TouchEvent_19

// @f4 0x1422144a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_18 {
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

namespace Instances { namespace fl_events {
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events {
class GestureEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GestureEvent::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_18)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x1422144a0
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 18, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::GestureEvent* obj = static_cast<Instances::fl_events::GestureEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_18)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GestureEvent_18

// @f4 0x142214550  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusEvent_InteractiveObject {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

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

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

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
    void* value;
    void* value2;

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

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display {
class InteractiveObject : public AS3::Object
{
};
}}

namespace Instances { namespace fl_events {
class FocusEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
extern void (Instances::fl_events::FocusEvent::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_InteractiveObject)(Value& result, Instances::fl_display::InteractiveObject* a0);

// src: PC_PDB_2019 0x142214550
template <>
void ThunkFunc1<Instances::fl_events::FocusEvent, 5, const Value, Instances::fl_display::InteractiveObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::FocusEvent* obj = static_cast<Instances::fl_events::FocusEvent*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::InteractiveObject, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_InteractiveObject)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusEvent_InteractiveObject

// @f4 0x142214c10  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_fl_events {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
class Object;
struct TypeInfo;
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    Value() : Flags(0), Bonus(0) {}
    ~Value() { Release(); }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
private:
    void ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
};
namespace Instances { namespace fl_events { class Event; } }
template <class To, class From> void Convert(VM& vm, To& to, const From& from);
namespace Impl { void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value); }
}}}
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_events_EventTI;   // fl_events::EventTI

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142214c10
template <>
void Scaleform::GFx::AS3::Convert<Instances::fl_events::Event*, Value>(VM& vm, Instances::fl_events::Event*& to, const Value& from) {
    Value v;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_events_EventTI, v, from);
    to = reinterpret_cast<Instances::fl_events::Event*>(v.GetObject());
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_fl_events

// @f4 0x142214c70  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_InteractiveObject {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_display {
class InteractiveObject;
} // namespace fl_display
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a InteractiveObject object, coercing it to that type first.  src: PC_PDB_2019 0x142214c70
template <>
void Convert<Instances::fl_display::InteractiveObject*, Value>(VM& vm, Instances::fl_display::InteractiveObject*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, v, from);
    to = static_cast<Instances::fl_display::InteractiveObject*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Convert_InteractiveObject

// @f4 0x1422156d0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_InteractiveObject {
// src: PC_PDB_2019 0x1422156d0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM;
class Value;
struct TypeInfo;

namespace Instances
{
namespace fl_display
{
class InteractiveObject;
}
}

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& typeInfo, Value& value, const Value& v);
}

extern TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    Value()
        : Flags(0), Bonus(0)
    {
    }

    ~Value()
    {
        if ((Flags & 0x1F) > 9)
        {
            bool weakRef = ((unsigned)Flags >> 9) & 1;
            if (weakRef)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    int Flags;
    unsigned __int64 Bonus;
    union
    {
        void* m_object;
        unsigned __int64 m_bits[2];
    } value;

private:
    void ReleaseWeakRef();
};

template <typename T>
void ReadArg(VM& vm, unsigned n, T& result, unsigned argc, const Value* argv)
{
    if (argc <= n)
        return;
    Value value;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, value, argv[n]);
    result = (T)value.value.m_object;
}

template void ReadArg<Instances::fl_display::InteractiveObject*>(
    VM& vm, unsigned n, Instances::fl_display::InteractiveObject*& result, unsigned argc, const Value* argv);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_InteractiveObject

// @f4 0x142215c20  Scaleform/gfx/as3/as3_marshalling.h:999
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_events {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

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

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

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
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_events_EventTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_events {
class Event;
}}

// src: PC_PDB_2019 0x142215c20
template <>
Impl::Coerce<Value, Instances::fl_events::Event*>::Coerce(VM& vm, Instances::fl_events::Event*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_events_EventTI, v, from);
    to = static_cast<Instances::fl_events::Event*>(v.GetObject());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_events

// @f4 0x142215ca0  Scaleform/gfx/as3/as3_marshalling.h:999
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_InteractiveObject {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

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

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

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
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_display {
class InteractiveObject;
}}

// src: PC_PDB_2019 0x142215ca0
template <>
Impl::Coerce<Value, Instances::fl_display::InteractiveObject*>::Coerce(VM& vm, Instances::fl_display::InteractiveObject*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, v, from);
    to = static_cast<Instances::fl_display::InteractiveObject*>(v.GetObject());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_InteractiveObject

// @f4 0x142215d20  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Event {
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

namespace Instances { namespace fl_events {
class Event : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142215d20
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_events::Event>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_events::Event> from)
{
    to.AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Event

// @f4 0x142215d90  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_InteractiveObject {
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

namespace Instances { namespace fl_display {
class InteractiveObject : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142215d90
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_display::InteractiveObject>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_display::InteractiveObject> from)
{
    to.AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_InteractiveObject

// @f4 0x142216770  Scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.cpp:45
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_ctor {
// AS3::Instances::fl_events::Event vftable
extern const void* const Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
// AS3::Instances::fl_events::AppLifecycleEvent vftable
extern const void* const Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_vftable[];

namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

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

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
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

                typedef double Number;

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus() {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus() { value.VBool = v; }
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

                void Assign(const Value& other);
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
                void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    VUType v;
                    v.VObj = NULL;
                    value = v;
                }
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                ASString AsString() const { return ASString(value.VStr); }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    void* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union VUType
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    ASStringNode* VStr;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }
                ASStringNode* GetEmptyStringNode() const { return pStringManager->GetEmptyStringNode(); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<Instances::fl::Namespace> Ns;
                };
            }

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);
                    };
                }

                namespace fl_events
                {
                    // The game's Event vftable (Scaleform_GFx_AS3_Instances_fl_events_Event_vftable) has no symbol-map name, so the ctor stores it by hand.
                    class __declspec(novtable) Event : public fl::Object
                    {
                    public:
                        Event(InstanceTraits::Traits& t)
                        : fl::Object(t)
                        , Type((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable, GetVM().GetStringManager().GetEmptyStringNode()))
                        , Phase(2)
                        , Bubbles(false)
                        , Cancelable(false)
                        , DefaultPrevented(false)
                        , PropagationStopped(false)
                        , ImmPropagationStopped(false)
                        , WasDispatched(false)
                        {
                        }
                        // used by derived events: their vftable (also unnamed) is stored once the event fields are set
                        Event(InstanceTraits::Traits& t, const void* const* vt)
                        : fl::Object(t)
                        , Type((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable, GetVM().GetStringManager().GetEmptyStringNode()))
                        , Phase(2)
                        , Bubbles(false)
                        , Cancelable(false)
                        , DefaultPrevented(false)
                        , PropagationStopped(false)
                        , ImmPropagationStopped(false)
                        , WasDispatched(false)
                        {
                            *reinterpret_cast<const void* const**>(this) = vt;
                        }

                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // The game's AppLifecycleEvent vftable (Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_vftable) has no symbol-map name, so the ctor stores it by hand.
                    class __declspec(novtable) AppLifecycleEvent : public Event
                    {
                    protected:
                        AppLifecycleEvent(InstanceTraits::Traits& t);

                    public:
                        Value Status;
                    };

                    // src: PC_PDB_2019 0x142216770
                    AppLifecycleEvent::AppLifecycleEvent(InstanceTraits::Traits& t)
                    : Event(t, Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_vftable)
                    {
                        Status.SetNull();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_ctor

// @f4 0x142217e10  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.cpp:47
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_ctor {
// AS3::Instances::fl_events::Event vftable
extern const void* const Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
// AS3::Instances::fl_events::AppLifecycleEvent vftable
extern const void* const Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_vftable[];

namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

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

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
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

                typedef double Number;

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus() {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus() { value.VBool = v; }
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

                void Assign(const Value& other);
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
                void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    VUType v;
                    v.VObj = NULL;
                    value = v;
                }
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                ASString AsString() const { return ASString(value.VStr); }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    void* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union VUType
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    ASStringNode* VStr;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }
                ASStringNode* GetEmptyStringNode() const { return pStringManager->GetEmptyStringNode(); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<Instances::fl::Namespace> Ns;
                };
            }

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);
                    };
                }

                namespace fl_events
                {
                    // The game's Event vftable (Scaleform_GFx_AS3_Instances_fl_events_Event_vftable) has no symbol-map name, so the ctor stores it by hand.
                    class __declspec(novtable) Event : public fl::Object
                    {
                    public:
                        Event(InstanceTraits::Traits& t)
                        : fl::Object(t)
                        , Type((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable, GetVM().GetStringManager().GetEmptyStringNode()))
                        , Phase(2)
                        , Bubbles(false)
                        , Cancelable(false)
                        , DefaultPrevented(false)
                        , PropagationStopped(false)
                        , ImmPropagationStopped(false)
                        , WasDispatched(false)
                        {
                        }
                        // used by derived events: their vftable (also unnamed) is stored once the event fields are set
                        Event(InstanceTraits::Traits& t, const void* const* vt)
                        : fl::Object(t)
                        , Type((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable, GetVM().GetStringManager().GetEmptyStringNode()))
                        , Phase(2)
                        , Bubbles(false)
                        , Cancelable(false)
                        , DefaultPrevented(false)
                        , PropagationStopped(false)
                        , ImmPropagationStopped(false)
                        , WasDispatched(false)
                        {
                            *reinterpret_cast<const void* const**>(this) = vt;
                        }

                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // The game's StageOrientationEvent vftable (Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_vftable) has no symbol-map name, so the ctor stores it by hand.
                    class __declspec(novtable) StageOrientationEvent : public Event
                    {
                    protected:
                        StageOrientationEvent(InstanceTraits::Traits& t);

                    public:
                        Value BeforeOrientation;
                        Value AfterOrientation;
                    };

                    // src: PC_PDB_2019 0x142217e10
                    StageOrientationEvent::StageOrientationEvent(InstanceTraits::Traits& t)
                    : Event(t, Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_vftable)
                    {
                        BeforeOrientation.SetNull();
                        AfterOrientation.SetNull();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_ctor

// @f4 0x142218f20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_dtor {
// src: PC_PDB_2019 0x142218f20

namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned Size>
class RefCountBaseGC;

namespace ClassTraits { namespace fl_events { class ErrorEvent; } }

// Reference-counted base of every ActionScript object. The low 22 bits of RefCount hold the count,
// the upper bits the collector state.
template <unsigned Size>
class RefCountBaseGC
{
public:
    const void* vfptr;      // 0x00
    void*       unk08;      // 0x08
    void*       unk10;      // 0x10
    void*       unk18;      // 0x18
    unsigned    RefCount;   // 0x20
    unsigned    unk24;      // 0x24

private:
    void ReleaseInternal() const;
    friend class ClassTraits::fl_events::ErrorEvent;
};

class Global;

// Common base of the class-traits and instance-traits objects.
class Traits
{
public:
    virtual ~Traits();

    void*     unk08;
    void*     unk10;
    void*     unk18;
    void*     unk20;
    void*     unk28;
    void*     unk30;
    void*     unk38;
    void*     unk40;
    void*     unk48;
    void*     unk50;
    void*     unk58;
    void*     unk60;
    void*     unk68;
    void*     unk70;
    void*     unk78;
    Global*   pGlobal;      // 0x80
};

namespace ClassTraits { namespace fl
{
class Object : public Scaleform::GFx::AS3::Traits
{
};

class Event : public Object
{
};
}}

namespace ClassTraits { namespace fl_events
{
class TextEvent : public ClassTraits::fl::Event
{
};

// The class-traits object of a class is destroyed by its type's own destructor; its vfptr is set by
// the constructor that lives in its type's unit, so this unit never writes it.
class __declspec(novtable) ErrorEvent : public TextEvent
{
public:
    virtual ~ErrorEvent();

    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    RefCountBaseGC<328>* pInstanceTraits;   // 0xC8
};

// A static instance-traits reference is stored with its low bit set, so dropping it only takes the bit
// off the pointer. A counted reference decrements the count and releases the object at zero.
ErrorEvent::~ErrorEvent()
{
    RefCountBaseGC<328>* pobj = pInstanceTraits;
    if (pobj)
    {
        if ((uintptr_t)pobj & 1)
            pInstanceTraits = (RefCountBaseGC<328>*)((uintptr_t)pobj - 1);
        else if (pobj->RefCount & 0x3fffff)
        {
            pobj->RefCount = pobj->RefCount - 1;
            pobj->ReleaseInternal();
        }
    }
}

}}

} } }
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_dtor

// @f4 0x142219480
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_dtor {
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
namespace InstanceTraits { namespace fl_events { class GesturePhase : public Object {}; } }
namespace ClassTraits { namespace fl_events {
class __declspec(novtable) GesturePhase : public Traits {
public:
    virtual ~GesturePhase();
    SPtr<InstanceTraits::fl_events::GesturePhase> pInstanceTraits;   // c8
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142219480
ClassTraits::fl_events::GesturePhase::~GesturePhase() {
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_dtor

// @f4 0x14221b7f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_scalar_deleting_dtor {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* ptr);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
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
class Object : public RefCountBaseGC<328> {};
template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};
class Traits {
public:
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    virtual ~Traits();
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
namespace ClassTraits { namespace fl_events {
class __declspec(novtable) IMEEvent : public Traits {
public:
    void* Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_scalar_deleting_dtor(unsigned int flags);
    SPtr<Object> spClass;   // c8
};
}}
}}}

using Scaleform::GFx::AS3::ClassTraits::fl_events::IMEEvent;

// src: PC_PDB_2019 0x14221b7f0 (IMEEvent::`scalar deleting destructor')
void* IMEEvent::Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_scalar_deleting_dtor(unsigned int flags) {
    this->IMEEvent::~IMEEvent();
    if (flags & 1)
        IMEEvent::operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_scalar_deleting_dtor

// @f4 0x14221c910
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_scalar_deleting_dtor {
namespace Scaleform {

// The engine's global heap; Free is the thirteenth virtual function.
class MemoryHeap {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void Free(void* p) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace GFx { namespace AS3 {

// The garbage-collected reference count of AS3 objects.
template <int Stat>
class RefCountBaseGC {
public:
    enum { Mask_RefCount = 0x3fffff };

    void Release() const
    {
        if ((RefCount & Mask_RefCount) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

    char unk000[0x20];
    mutable uint32_t RefCount;   // 0x20

private:
    void ReleaseInternal() const;
};

// A strong reference to a collected object; a set low bit marks a pointer that holds no reference.
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        if (pObject) {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

namespace Instances {

namespace fl_display {
class InteractiveObject : public RefCountBaseGC<328> {};
}

namespace fl_events {

// src: PC_PDB_2019 (Event: 0x60 bytes with its vtable)
class Event {
public:
    Event();
    virtual ~Event();

    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

    char unk008[0x58];
};

// src: PC_PDB_2019 0x14221c910
class TouchEvent : public Event {
public:
    bool AltKey;              // 0x60
    bool CtrlKey;             // 0x61
    bool ShiftKey;            // 0x62
    bool CommandKey;          // 0x63
    bool ControlKey;          // 0x64
    SPtr<fl_display::InteractiveObject> RelatedObj;   // 0x68
    double LocalX;            // 0x70
    double LocalY;            // 0x78
    double SizeX;             // 0x80
    double SizeY;             // 0x88
    double StageX;            // 0x90
    double StageY;            // 0x98
    double Pressure;          // 0xa0
    long TouchPointID;        // 0xa8
    bool PrimaryPoint;        // 0xac
    bool LocalInitialized;    // 0xad
};

} }   // namespace Instances::fl_events

template <class T> T* Create() { return new T; }
template Instances::fl_events::TouchEvent* Create<Instances::fl_events::TouchEvent>();

} }   // namespace GFx::AS3
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_scalar_deleting_dtor

// @f4 0x14221cd40  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:289
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_AS3Constructor {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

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

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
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

                typedef double Number;

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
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

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                ASString AsString() const { return ASString(value.VStr); }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    ASStringNode* VStr;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    class Event : public fl::Object
                    {
                    public:
                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    class GestureEvent : public Event
                    {
                    public:
                        enum PhaseType
                        {
                            PhaseNone,
                            PhaseAll,
                            PhaseBegin,
                            PhaseEnd,
                            PhaseUpdate
                        };

                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        void phaseSet(const Value& result, const ASString& value)
                        {
                            if (value.IsNull())
                                Phase = PhaseNone;
                            else if (value == "all")
                                Phase = PhaseAll;
                            else if (value == "begin")
                                Phase = PhaseBegin;
                            else if (value == "end")
                                Phase = PhaseEnd;
                            else if (value == "update")
                                Phase = PhaseUpdate;
                            else
                                Phase = PhaseNone;
                        }
                        void localXSet(const Value& result, Value::Number value)
                        {
                            LocalInitialized = true;
                            LocalX = PixelsToTwips(value);
                        }
                        void localYSet(const Value& result, Value::Number value)
                        {
                            LocalInitialized = true;
                            LocalY = PixelsToTwips(value);
                        }

                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                        bool CommandKey;
                        bool ControlKey;
                        double LocalX;
                        double LocalY;
                        double StageX;
                        double StageY;
                        PhaseType Phase;
                        bool LocalInitialized;
                    };

                    // src: PC_PDB_2019 0x14221cd40
                    void GestureEvent::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        Event::AS3Constructor(argc, argv);

                        if (argc >= 4)
                        {
                            Value r;
                            phaseSet(r, argv[3].AsString());
                        }
                        if (argc >= 5)
                        {
                            Value::Number v;
                            argv[4].Convert2Number(v);
                            LocalInitialized = true;
                            LocalX = PixelsToTwips(v);
                        }
                        if (argc >= 6)
                        {
                            Value::Number v;
                            argv[5].Convert2Number(v);
                            LocalInitialized = true;
                            LocalY = PixelsToTwips(v);
                        }
                        if (argc >= 7)
                            CtrlKey = argv[6].Convert2Boolean();
                        if (argc >= 8)
                            AltKey = argv[7].Convert2Boolean();
                        if (argc >= 9)
                            ShiftKey = argv[8].Convert2Boolean();
                        if (argc >= 10)
                            CommandKey = argv[9].Convert2Boolean();
                        if (argc >= 11)
                            ControlKey = argv[10].Convert2Boolean();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_AS3Constructor

// @f4 0x14221f4d0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1381
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateGeolocationEventObject {
// src: PC_PDB_2019 0x14221f4d0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base)
        class ASString : public ASConstString
        {
        };

        // src: PDB 1.10.155 (layout)
        class EventId
        {
        public:
            uint8_t unknown000[0x14];
        };

        // src: PDB 1.10.155 (base, members)
        class GeolocationEventId : public EventId
        {
        public:
            int IdGeo;
            double Latitude;
            double Longitude;
            double Altitude;
            double HAccuracy;
            double VAccuracy;
            double Speed;
            double Heading;
            double Timestamp;
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;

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

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, KindType, constructor, destructor, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                explicit Value(const ASString& v);
                ~Value() { Release(); }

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

            // src: PDB 1.10.155 (layout)
            class VM
            {
            public:
                uint8_t unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (member, conversion)
            template <>
            class SPtr<Class>
            {
            public:
                operator Class*() const { return pObject; }

                Class* pObject;
            };

            // src: PDB 1.10.155 (base, member, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown2d0[0xb8];
                SPtr<Class> GeolocationEventClass;
                uint8_t unknown390[0x38];

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl::Object>
            {
            public:
                SPtr& operator=(Instances::fl::Object* p) { return SetPtr(p); }
                SPtr& SetPtr(Instances::fl::Object* p);

                Instances::fl::Object* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                    };

                    // src: PDB 1.10.155 (base, members)
                    class GeolocationEvent : public Event
                    {
                    public:
                        double latitude;
                        double longitude;
                        double altitude;
                        double hAccuracy;
                        double vAccuracy;
                        double speed;
                        double heading;
                        double timestamp;
                    };
                }
            }

            // src: PDB 1.10.155 (member, constructor, operator->)
            template <>
            class SPtr<Instances::fl_events::GeolocationEvent>
            {
            public:
                SPtr() : pObject(0) {}

                Instances::fl_events::GeolocationEvent* operator->() const { return pObject; }

                Instances::fl_events::GeolocationEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateGeolocationEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::GeolocationEvent> CreateGeolocationEventObject(
                            const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                    };

                    // a geolocation event of the given type aimed at the target, with the reading copied from the id
                    SPtr<Instances::fl_events::GeolocationEvent> EventDispatcher::CreateGeolocationEventObject(
                        const EventId& evtId, const ASString& type, Instances::fl::Object* target)
                    {
                        SPtr<Instances::fl_events::GeolocationEvent> result;
                        const GeolocationEventId& reading = static_cast<const GeolocationEventId&>(evtId);
                        Value v(type);
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        vm.ConstructInstance(result, vm.GeolocationEventClass, 1, &v);
                        result->Target = target;
                        result->Bubbles = true;
                        result->Cancelable = false;
                        result->latitude = reading.Latitude;
                        result->longitude = reading.Longitude;
                        result->altitude = reading.Altitude;
                        result->hAccuracy = reading.HAccuracy;
                        result->vAccuracy = reading.VAccuracy;
                        result->speed = reading.Speed;
                        result->heading = reading.Heading;
                        result->timestamp = reading.Timestamp;
                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateGeolocationEventObject

// @f4 0x14221fad0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1246
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateMouseEventObject {
// src: PC_PDB_2019 0x14221fad0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, IsShiftPressed, IsCtrlPressed, IsAltPressed)
    class KeyModifiers
    {
    public:
        // one bit each: shift, control, alt
        bool IsShiftPressed() const { return (States & 0x1) != 0; }
        bool IsCtrlPressed() const { return (States & 0x2) != 0; }
        bool IsAltPressed() const { return (States & 0x4) != 0; }

        unsigned char States;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, copy constructor)
        template <class T>
        class Point
        {
        public:
            Point(const Point& p) : x(p.x), y(p.y) {}

            T x;
            T y;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, IdCode values)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_RollOver = 0x2000,
                Event_RollOut = 0x4000,
                Event_MouseOver = 0x100000a,
                Event_MouseOut = 0x100000b
            };

            unsigned long Id;
            uint8_t unknown004[0x8];
            unsigned char ButtonId;
            uint8_t unknown00d[0x3];
            unsigned char RollOverCnt;
            char MouseIndex;
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (members, GetLastPosition, GetButtonsState, GetPrevButtonsState)
        class MouseState
        {
        public:
            Render::Point<float> GetLastPosition() const { return LastPosition; }
            unsigned int GetButtonsState() const { return CurButtonsState; }
            unsigned int GetPrevButtonsState() const { return PrevButtonsState; }

            uint8_t unknown000[0x30];
            unsigned int CurButtonsState;
            unsigned int PrevButtonsState;
            Render::Point<float> LastPosition;
            uint8_t unknown040[0x10];
        };

        // src: PDB 1.10.155 (member, GetMouseState)
        class MovieImpl
        {
        public:
            const MouseState* GetMouseState(unsigned int mouseIndex) const
            {
                // only one mouse is supported
                if (mouseIndex >= 1)
                {
                    return 0;
                }
                return &mMouseState[mouseIndex];
            }

            uint8_t unknown000[0x21d0];
            MouseState mMouseState[1];
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            uint8_t unknown018[0x10];
        };

        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;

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

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (member, conversion)
            template <>
            class SPtr<Class>
            {
            public:
                operator Class*() const { return pObject; }

                Class* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, constructor, release helpers)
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

                explicit Value(const ASString& v);
                ~Value() { Release(); }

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

            class VM
            {
                uint8_t unknown000[0x2d0];
            };

            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, members, GetMovieRoot, GetMovieImpl, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieImpl* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); }

                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                MovieRoot* pMovieRoot;
                uint8_t unknown2d8[0x38];
                SPtr<Class> MouseEventClass;
                SPtr<Class> MouseEventExClass;
                uint8_t unknown320[0xa0];
                bool ExtensionsEnabled;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl::Object>
            {
            public:
                SPtr& operator=(Instances::fl::Object* object) { return SetPtr(object); }

                SPtr& SetPtr(Instances::fl::Object* object);

                Instances::fl::Object* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                    };

                    // src: PDB 1.10.155 (base, members, SetStageCoords)
                    class MouseEvent : public Event
                    {
                    public:
                        void SetStageCoords(const Render::Point<float>& p);

                        int Delta;
                        uint8_t unknown064[0x1c];
                        unsigned int ButtonsMask;
                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, members, SetMouseIdx, SetButtonIdx, SetNestingIdx)
                    class MouseEventEx : public fl_events::MouseEvent
                    {
                    public:
                        void SetMouseIdx(unsigned int index) { mouseIdx = index; }
                        void SetButtonIdx(unsigned int index) { buttonIdx = index; }
                        void SetNestingIdx(unsigned int index) { nestingIdx = index; }

                        unsigned long mouseIdx;
                        unsigned long buttonIdx;
                        unsigned long nestingIdx;
                    };
                }
            }

            // src: PDB 1.10.155 (member, constructor, operator->, GetPtr)
            template <>
            class SPtr<Instances::fl_events::MouseEvent>
            {
            public:
                SPtr(Instances::fl_events::MouseEvent* object = 0) : pObject(object) {}

                Instances::fl_events::MouseEvent* operator->() const { return pObject; }
                Instances::fl_events::MouseEvent* GetPtr() const { return pObject; }

                Instances::fl_events::MouseEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateMouseEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::MouseEvent> CreateMouseEventObject(const EventId& evtId, const ASString& type,
                                                                                      Instances::fl::Object* target);
                    };

                    SPtr<Instances::fl_events::MouseEvent> EventDispatcher::CreateMouseEventObject(const EventId& evtId,
                                                                                                   const ASString& type,
                                                                                                   Instances::fl::Object* target)
                    {
                        SPtr<Instances::fl_events::MouseEvent> mouseEvent;
                        Value v(type);
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        vm.ConstructInstance(mouseEvent, vm.ExtensionsEnabled ? vm.MouseEventExClass : vm.MouseEventClass, 1, &v);

                        mouseEvent->Target = target;
                        // roll-over and roll-out do not bubble
                        if (evtId.Id == EventId::Event_RollOver || evtId.Id == EventId::Event_RollOut)
                        {
                            mouseEvent->Bubbles = false;
                        }
                        else
                        {
                            mouseEvent->Bubbles = true;
                        }
                        mouseEvent->Cancelable = false;
                        mouseEvent->AltKey = evtId.KeysState.IsAltPressed();
                        mouseEvent->CtrlKey = evtId.KeysState.IsCtrlPressed();
                        mouseEvent->ShiftKey = evtId.KeysState.IsShiftPressed();
                        mouseEvent->Delta = evtId.MouseWheelDelta;

                        if (vm.ExtensionsEnabled)
                        {
                            Instances::fl_gfx::MouseEventEx* extended = static_cast<Instances::fl_gfx::MouseEventEx*>(mouseEvent.GetPtr());
                            extended->SetMouseIdx(evtId.MouseIndex);
                            extended->SetNestingIdx(evtId.RollOverCnt);
                            extended->SetButtonIdx(evtId.ButtonId);
                        }

                        const MouseState* state = static_cast<ASVM&>(GetVM()).GetMovieImpl()->GetMouseState(evtId.MouseIndex);
                        mouseEvent->SetStageCoords(state->GetLastPosition());

                        // entering or leaving an object reports the buttons as they were before this event
                        if (evtId.Id == EventId::Event_RollOver || evtId.Id == EventId::Event_RollOut ||
                            evtId.Id == EventId::Event_MouseOver || evtId.Id == EventId::Event_MouseOut)
                        {
                            mouseEvent->ButtonsMask = state->GetPrevButtonsState();
                        }
                        else
                        {
                            mouseEvent->ButtonsMask = state->GetButtonsState();
                        }

                        return mouseEvent;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateMouseEventObject

// @f4 0x142220130  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:514
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_EventId {
// src: PC_PDB_2019 0x142220130 (function name, parameter names, local names efe and me)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pObject, the conversion to the pointer)
    template <class Pointee>
    class Ptr
    {
    public:
        // the library's own force-inline marker
        __forceinline operator Pointee*() const { return pObject; }

    private:
        Pointee* pObject;
    };

    template <class Picked>
    class Pickable;

    // src: PDB 1.10.155 (class, member States)
    class KeyModifiers
    {
    public:
        unsigned char States;
    };

    namespace GFx
    {
        class ASStringManager;
        struct ASStringNode;

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (class, base)
        class ASString : public ASConstString
        {
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

            // a built-in node holder read as the string it holds
            const ASString& GetBuiltin(Builtin type) const
            {
                return (const ASString&)GetBuiltinNodeHolder(type);
            }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        // src: PDB 1.10.155 (class, the IdCode enumerators of the events dispatched below, members Id, WcharCode,
        // KeyCode, AsciiCode, ButtonId, TouchID, RollOverCnt, ControllerIndex, MouseIndex, KeyboardIndex, KeysState and
        // MouseWheelDelta)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_EnterFrame = 0x2,
                Event_MouseMove = 0x8,
                Event_MouseDown = 0x10,
                Event_MouseUp = 0x20,
                Event_KeyDown = 0x40,
                Event_KeyUp = 0x80,
                Event_RollOver = 0x2000,
                Event_RollOut = 0x4000,
                Event_MouseOver = 0x100000a,
                Event_MouseOut = 0x100000b,
                Event_Click = 0x100000c,
                Event_DoubleClick = 0x100000d,
                Event_MouseWheel = 0x100000e,
                Event_Activate = 0x1000011,
                Event_Deactivate = 0x1000012,
                Event_Render = 0x1000013,
                Event_Resize = 0x1000014,
                Event_GamePadAnalogChange = 0x1000023,
                Event_AccelerometerUpdate = 0x1000024,
                Event_GeolocationUpdate = 0x1000025,
                Event_Status = 0x1000026
            };

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                unsigned char ButtonId;
                unsigned int TouchID;
            };
            unsigned char RollOverCnt;
            union
            {
                char ControllerIndex;
                char MouseIndex;
                char KeyboardIndex;
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (class, member AvmObjOffset, GetAvmObjImpl); the members before it are one gap
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            AvmDisplayObjBase* GetAvmObjImpl();

        private:
            unsigned char unknown008[0x65];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (function name)
        // the AS-side object sits AvmObjOffset four-byte words into the display object (the library's own
        // force-inline marker)
        __forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
        {
            return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
        }

        // src: PDB 1.10.155 (class, base, member Flags, SetExecutionAborted); the execution-aborted flag is 0x20 (a
        // literal, the PDB lacks the enumerator); the members before Flags are one gap
        class DisplayObject : public DisplayObjectBase
        {
        public:
            void SetExecutionAborted() { Flags |= 0x20; }

        private:
            unsigned char unknown070[0x18];
            unsigned short Flags;
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (class, first slot)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            // src: PDB 1.10.155 (class template, member RefCount, the States enumeration, the first three virtual slots,
            // Increment, Decrement, IsRefCntZero, SetState, AddRef, Release, ReleaseInternal); the reference count is the
            // low 22 bits, the state the three bits from bit 28 and the to-be-finalized flag 0x400000 (literals, the PDB
            // lacks those enumerators); the collector links before the count are one gap; the strong pointer is a
            // friend, as in the library
            template <int Id>
            class RefCountBaseGC
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }

                void SetState(States state) const
                {
                    RefCount = (RefCount & ~(0x7u << 28)) | ((static_cast<unsigned long>(state) & 0x7u) << 28);
                }

                void ReleaseInternal() const;

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines Release after the class (a private member, as in the library)
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the copy constructor,
            // the destructor, operator= from a pointer, SetPtr, operator->, operator*, GetPtr, the conversion to the
            // pointer, AddRef, Release); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr(Pointee* object = 0) : pObject(object)
                {
                    AddRef();
                }
                SPtr(const SPtr<Pointee>& source) : pObject(source.pObject)
                {
                    AddRef();
                }
                ~SPtr()
                {
                    Release();
                }

                SPtr<Pointee>& operator=(Pointee* object)
                {
                    return SetPtr(object);
                }

                SPtr<Pointee>& SetPtr(Pointee* object)
                {
                    if (object != pObject)
                    {
                        if (object)
                            object->AddRef();
                        Release();

                        pObject = object;
                    }

                    return *this;
                }

                Pointee* operator->() const { return pObject; }
                Pointee& operator*() const { return *pObject; }
                Pointee* GetPtr() const { return pObject; }
                operator Pointee*() const { return pObject; }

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
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable Pointee* pObject;
            };

            class Class;
            class VM;

            // src: PDB 1.10.155 (class, base, member pVM, GetVM, GetConstructor); the members before pVM are one gap
            class Traits : public GASRefCountBase
            {
            public:
                // Traits::GetConstructor (src: PDB 1.10.155); the shared map has no name for it
                Class& GetConstructor();

                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, GetClass); the members after pTraits
            // are one gap
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                Traits& GetTraits() { return *pTraits; }

                VM& GetVM() const;
                Class& GetClass();

            private:
                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (function name)
            // the library defines both after the traits class
            inline Class& Object::GetClass()
            {
                // Traits::GetConstructor (src: PDB 1.10.155)
                return GetTraits().GetConstructor();
            }

            // src: PDB 1.10.155 (function name)
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (enumeration, the built-in names of the events dispatched below)
            enum BuiltinType
            {
                AS3Builtin_activate = 0x1c,
                AS3Builtin_deactivate = 0x21,
                AS3Builtin_enterFrame = 0x22,
                AS3Builtin_render = 0x2c,
                AS3Builtin_resize = 0x2d,
                AS3Builtin_click = 0x2f,
                AS3Builtin_doubleClick = 0x30,
                AS3Builtin_mouseDown = 0x31,
                AS3Builtin_mouseMove = 0x32,
                AS3Builtin_mouseOut = 0x33,
                AS3Builtin_mouseOver = 0x34,
                AS3Builtin_mouseUp = 0x35,
                AS3Builtin_mouseWheel = 0x36,
                AS3Builtin_rollOut = 0x37,
                AS3Builtin_rollOver = 0x38,
                AS3Builtin_keyDown = 0x39,
                AS3Builtin_keyUp = 0x3a,
                AS3Builtin_gamePadAnalogChange = 0x3b,
                AS3Builtin_update = 0x3c,
                AS3Builtin_status = 0x3d
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members BuiltinsMgr and mMouseState, the nested MouseState with its member
            // LastMouseOverObj, GetBuiltinsMgr, GetAS3MouseState); the gaps are named by offset
            class MovieRoot
            {
            public:
                struct MouseState
                {
                    unsigned char unknown000[0x18];
                    Ptr<InteractiveObject> LastMouseOverObj;
                    unsigned char unknown020[0xc0];
                };

                const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }

                // one mouse is supported: the length of the state array (a literal, the PDB lacks the constant)
                const MouseState* GetAS3MouseState(unsigned mouseIndex) const
                {
                    if (mouseIndex >= 1)
                        return 0;
                    return &mMouseState[mouseIndex];
                }

            protected:
                unsigned char unknown000[0x160];
                StringManager BuiltinsMgr;
                unsigned char unknown378[0x8];
                MouseState mMouseState[1];
            };

            // src: PDB 1.10.155 (class); its members are one gap
            class VM
            {
            private:
                unsigned char unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot, GetMovieRoot, GetBuiltin)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                inline const ASString& GetBuiltin(BuiltinType type) const;

            protected:
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (function name)
            // the library defines it after the movie root
            inline const ASString& ASVM::GetBuiltin(BuiltinType type) const
            {
                return GetMovieRoot()->GetBuiltinsMgr().GetBuiltin(type);
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    class Event;

                    // src: PDB 1.10.155 (class, base, Dispatch, DoDispatchEvent, DispatchSingleEvent); its members are
                    // left out
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool Dispatch(const EventId& evtId, DisplayObject* dispObject);

                    protected:
                        void DoDispatchEvent(Event*, DisplayObject*);
                        bool DispatchSingleEvent(Event*, bool);
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class InteractiveObject : public DisplayObject
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target, Phase and the six flag bits,
                    // IsDefaultPrevented)
                    class Event : public fl::Object
                    {
                    public:
                        bool IsDefaultPrevented() const { return DefaultPrevented; }

                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // src: PDB 1.10.155 (class, base, members Delta and RelatedObj); the members after them are left out
                    class MouseEvent : public Event
                    {
                    public:
                        int Delta;
                        SPtr<fl_display::InteractiveObject> RelatedObj;
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class KeyboardEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class AccelerometerEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class GeolocationEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class StatusEvent : public Event
                    {
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class GamePadAnalogEvent : public fl_events::Event
                    {
                    };
                }
            }

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, the event factories called below); its members are left out
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles = false, bool cancelable = false);
                        SPtr<Instances::fl_events::MouseEvent> CreateMouseEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::KeyboardEvent> CreateKeyboardEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_gfx::GamePadAnalogEvent> CreateGamePadAnalogEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::StatusEvent> CreateStatusEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::AccelerometerEvent> CreateAccelerometerEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::GeolocationEvent> CreateGeolocationEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                inline Instances::fl_display::DisplayObject* GetAS3Obj() const;

            private:
                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
            };

            // src: PC_PDB_2019 0x1420d89e0 (function name; kept copy)
            // the AS-side display object of a display object (the library's own force-inline marker)
            __forceinline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* display)
            {
                if (!display)
                    return 0;
                return static_cast<AvmDisplayObj*>(display->GetAvmObjImpl());
            }

            // src: PDB 1.10.155 (function name)
            // the script object: the raw pointer, else the collectible one, without the low marker bit (the library's
            // own force-inline marker)
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* object;
                } held;
                held.object = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                if (held.bits & 1)
                    held.bits -= 1;
                return held.object;
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // Written after the Scaleform GFx 4.3 source: builds the event object for a player event and sends it
                    // to this object. The four plain events are sent at once to this object alone (a failed delivery
                    // marks the display object's script execution as aborted); the keyboard, mouse, game pad and device
                    // events go through the full dispatch. The result is false when a listener prevented the default.
                    bool EventDispatcher::Dispatch(const EventId& evtId, GFx::DisplayObject* dispObject)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        Classes::fl_events::EventDispatcher& factory = static_cast<Classes::fl_events::EventDispatcher&>(GetClass());

                        SPtr<Event> created;
                        switch (evtId.Id)
                        {
                        case EventId::Event_Activate:
                        case EventId::Event_Deactivate:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(
                                    (evtId.Id == EventId::Event_Activate) ? machine.GetBuiltin(AS3Builtin_activate) : machine.GetBuiltin(AS3Builtin_deactivate), false, false);
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_EnterFrame:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(machine.GetBuiltin(AS3Builtin_enterFrame));
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_Render:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(machine.GetBuiltin(AS3Builtin_render));
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_Resize:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(machine.GetBuiltin(AS3Builtin_resize));
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_KeyDown:
                            {
                                created = factory.CreateKeyboardEventObject(evtId, machine.GetBuiltin(AS3Builtin_keyDown), this).GetPtr();
                                break;
                            }
                        case EventId::Event_KeyUp:
                            {
                                created = factory.CreateKeyboardEventObject(evtId, machine.GetBuiltin(AS3Builtin_keyUp), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseOver:
                            {
                                SPtr<MouseEvent> me = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseOver), this);
                                created = me.GetPtr();
                                const MovieRoot::MouseState* mouse = machine.GetMovieRoot()->GetAS3MouseState(evtId.MouseIndex);
                                if (mouse && mouse->LastMouseOverObj)
                                    me->RelatedObj = static_cast<fl_display::InteractiveObject*>(ToAvmDisplayObj(mouse->LastMouseOverObj)->GetAS3Obj());
                                else
                                    me->RelatedObj = 0;
                                break;
                            }
                        case EventId::Event_MouseOut:
                            {
                                SPtr<MouseEvent> me = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseOut), this).GetPtr();
                                created = me.GetPtr();
                                const MovieRoot::MouseState* mouse = machine.GetMovieRoot()->GetAS3MouseState(evtId.MouseIndex);
                                if (mouse && mouse->LastMouseOverObj)
                                    me->RelatedObj = static_cast<fl_display::InteractiveObject*>(ToAvmDisplayObj(mouse->LastMouseOverObj)->GetAS3Obj());
                                else
                                    me->RelatedObj = 0;
                                // the object left is this one itself: no related object
                                if (me->RelatedObj == this)
                                    me->RelatedObj = 0;
                                break;
                            }
                        case EventId::Event_RollOver:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_rollOver), this).GetPtr();
                                // a roll-over event does not bubble
                                created->Bubbles = false;
                                break;
                            }
                        case EventId::Event_RollOut:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_rollOut), this).GetPtr();
                                // a roll-out event does not bubble
                                created->Bubbles = false;
                                break;
                            }
                        case EventId::Event_MouseMove:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseMove), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseDown:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseDown), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseUp:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseUp), this).GetPtr();
                                break;
                            }
                        case EventId::Event_Click:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_click), this).GetPtr();
                                break;
                            }
                        case EventId::Event_DoubleClick:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_doubleClick), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseWheel:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseWheel), this).GetPtr();
                                break;
                            }
                        case EventId::Event_GamePadAnalogChange:
                            {
                                created = factory.CreateGamePadAnalogEventObject(evtId, machine.GetBuiltin(AS3Builtin_gamePadAnalogChange), this).GetPtr();
                                break;
                            }
                        case EventId::Event_AccelerometerUpdate:
                            {
                                created = factory.CreateAccelerometerEventObject(evtId, machine.GetBuiltin(AS3Builtin_update), this).GetPtr();
                                break;
                            }
                        case EventId::Event_GeolocationUpdate:
                            {
                                created = factory.CreateGeolocationEventObject(evtId, machine.GetBuiltin(AS3Builtin_update), this).GetPtr();
                                break;
                            }
                        case EventId::Event_Status:
                            {
                                created = factory.CreateStatusEventObject(evtId, machine.GetBuiltin(AS3Builtin_status), this).GetPtr();
                                break;
                            }
                        default:
                            return true;
                        }
                        DoDispatchEvent(created, dispObject);
                        return !created->IsDefaultPrevented();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_EventId

// @f4 0x142221250  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:929
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchToTarget {
// src: PC_PDB_2019 0x142221250 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (Release)
    class RefCountImpl
    {
    public:
        void Release();   // RefCountImpl::Release (src: PDB 1.10.155)
    };

    template <class T> class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (member, ToCStr)
        struct ASStringNode
        {
            const char* pData;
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

        class ASString : public ASConstString
        {
        };

        class LogState;

        template <class Owner>
        class LogBase;

        // src: PDB 1.10.155 (base)
        class State : public RefCountImpl
        {
        public:
            uint8_t unknown000[0x18];
        };

        // src: PDB 1.10.155 (LogScriptError)
        template <>
        class LogBase<LogState>
        {
        public:
            void LogScriptError(const char* format, ...) const;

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
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        operator GFx::LogState*() const { return pObject; }

        GFx::LogState* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (GetLogState)
        class StateBag
        {
        public:
            Ptr<LogState> GetLogState() const;

            uint8_t unknown000[0x10];
        };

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

        // src: PDB 1.10.155 (bases)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        };

        // src: PDB 1.10.155 (base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (member, Flags, SetExecutionAborted)
        class DisplayObject
        {
        public:
            // 0x20: execution stopped by a script exception
            void SetExecutionAborted() { Flags |= 0x20; }

            uint8_t unknown000[0x88];
            unsigned short Flags;
        };

        namespace AS3
        {
            class Class;

            // src: PDB 1.10.155 (member, IsException)
            class VM
            {
            public:
                bool IsException() const { return HandleException; }

                uint8_t unknown000[0xa8];
                bool HandleException;
                uint8_t unknown0a9[0x227];
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                Class& GetConstructor();   // Traits::GetConstructor (src: PDB 1.10.155)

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

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetClass)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                Class& GetClass() const { return GetTraits().GetConstructor(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (member, GetMovieImpl, GetLogState)
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }
                LogState* GetLogState() const { return GetMovieImpl()->GetLogState(); }

                uint8_t unknown000[0x10];
                MovieImpl* pMovieImpl;
            };

            // src: PDB 1.10.155 (base, member, GetLogState)
            class ASVM : public VM
            {
            public:
                LogState* GetLogState() const { return pMovieRoot->GetLogState(); }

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
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl::Object>
            {
            public:
                SPtr& operator=(Instances::fl::Object* p) { return SetPtr(p); }
                SPtr& SetPtr(Instances::fl::Object* p);

                Instances::fl::Object* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members, IsDefaultPrevented)
                    class Event : public fl::Object
                    {
                    public:
                        bool IsDefaultPrevented() const { return DefaultPrevented; }

                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };
                }
            }

            // src: PDB 1.10.155 (member, destructor, operator->, conversion)
            template <>
            class SPtr<Instances::fl_events::Event>
            {
            public:
                // a pointer with its lowest bit set is not counted
                ~SPtr()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_events::Event*>(
                                reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Instances::fl_events::Event* operator->() const { return pObject; }
                operator Instances::fl_events::Event*() const { return pObject; }

                Instances::fl_events::Event* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles,
                                                                           bool cancelable);
                    };
                }
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members, DispatchSingleEvent, DispatchToTarget)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool DispatchToTarget(const ASString& type, fl::Object* target, bool useCapture,
                                              DisplayObject* dispObject);

                        VM& VMRef;
                        void* pImpl;

                    protected:
                        bool DispatchSingleEvent(Event* evtObj, bool useCapture);
                    };

                    bool EventDispatcher::DispatchToTarget(const ASString& type, fl::Object* target, bool useCapture,
                                                           DisplayObject* dispObject)
                    {
                        // nobody listens yet
                        if (!pImpl)
                        {
                            return true;
                        }

                        // a pending exception blocks dispatching; say so in the log
                        if (GetVM().IsException())
                        {
                            ASVM& machine = static_cast<ASVM&>(GetVM());
                            if (machine.GetLogState())
                            {
                                machine.GetLogState()->LogScriptError("Can't dispatch '%s' - exception is not cleared",
                                                                 type.ToCStr());
                            }
                            return true;
                        }

                        Classes::fl_events::EventDispatcher& dispatcherClass =
                            static_cast<Classes::fl_events::EventDispatcher&>(GetClass());
                        SPtr<Event> evtObj = dispatcherClass.CreateEventObject(type, false, false);
                        evtObj->Target = target;
                        evtObj->CurrentTarget = target;
                        if (!DispatchSingleEvent(evtObj, useCapture) && dispObject)
                        {
                            dispObject->SetExecutionAborted();
                        }
                        return !evtObj->IsDefaultPrevented();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchToTarget

// @f4 0x142224330  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:628
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_MakeObject {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object {};

class Value {
public:
    void Pick(Object* v);
};

class Traits {
public:
    virtual ~Traits();
    void* Alloc() const;
};

namespace InstanceTraits {

class Traits : public AS3::Traits {
public:
    virtual void Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_MakeObject(Value& result, Traits& t) = 0;
};

namespace fl_events {

class GestureEvent : public Traits {
};

class TransformGestureEvent : public GestureEvent {
public:
    virtual void Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_MakeObject(Value& result, Traits& t);
};

} // namespace fl_events
} // namespace InstanceTraits

namespace Instances {
namespace fl_events {

class TouchEvent : public Object {
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent;
protected:
    TouchEvent(InstanceTraits::Traits& t);
};

} // namespace fl_events
} // namespace Instances

namespace InstanceTraits {
namespace fl_events {

// src: PC_PDB_2019 0x142224330
void TransformGestureEvent::Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_MakeObject(Value& result, Traits& t) {
    void* mem = t.Alloc();
    Instances::fl_events::TouchEvent* obj = mem ? new (mem) Instances::fl_events::TouchEvent(t) : 0;
    result.Pick(obj);
}

} // namespace fl_events
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_MakeObject

// @f4 0x142224370  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:363
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_MakeObject {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object { public: virtual ~Object(); };
class Traits {
public:
    void* Alloc() const;
};
namespace InstanceTraits { class Traits : public AS3::Traits {}; }
class Value {
public:
    void Pick(Object* v);
};
namespace InstanceTraits { namespace fl_events { class TransformGestureEvent; } }
namespace Instances { namespace fl_events {
class TransformGestureEvent : public Object {
    friend class InstanceTraits::fl_events::TransformGestureEvent;
protected:
    TransformGestureEvent(InstanceTraits::Traits& t);
};
}}
namespace InstanceTraits { namespace fl_events {
class GestureEvent : public InstanceTraits::Traits {
public:
    virtual ~GestureEvent();
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
class TransformGestureEvent : public GestureEvent {
public:
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142224370
void InstanceTraits::fl_events::TransformGestureEvent::MakeObject(Value& result, InstanceTraits::Traits& t) {
    result.Pick(new (t.Alloc()) Instances::fl_events::TransformGestureEvent(t));
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_MakeObject

// @f4 0x142224470  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:313
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_NeedsCloning {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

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
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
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

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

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

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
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

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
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

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    class Event : public fl::Object
                    {
                    public:
                        bool NeedsCloning() const;
                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // src: PC_PDB_2019 0x142224470
                    bool Event::NeedsCloning() const
                    {
                        if (WasDispatched)
                            return true;

                        if (GetTraits().IsUserDefined())
                        {
                            Multiname targetPropName(GetVM().GetPublicNamespace(), GetVM().GetStringManager().CreateConstString("target"));
                            Value targetProp;
                            if (const_cast<Event*>(this)->GetProperty(targetPropName, targetProp) && targetProp.IsObject())
                                return Target.GetPtr() != targetProp.GetObject();
                        }
                        return false;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_NeedsCloning

// @f4 0x1422251b0  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:137
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_SetCode_AS3_Obj_Events_All_2 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
    void ReleaseNode();

    const char* pData;        // +0x00
    void* pManager;           // +0x08
    ASStringNode* pLower;     // +0x10
    uint32_t RefCount;        // +0x18
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const wchar_t* pstr, __int64 length);
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASString& operator=(const ASString& other) {
        AssignNode(other.pNode);
        return *this;
    }
    void AssignNode(ASStringNode* node) {
        node->AddRef();
        pNode->Release();
        pNode = node;
    }

    ASStringNode* pNode;
};

namespace AS3 {

class StringManager {
public:
    // The engine's string manager sits behind the builtin string table.
    ASStringManager* GetStringManager() const {
        return *reinterpret_cast<ASStringManager* const*>(reinterpret_cast<const char*>(this) + 0x208);
    }
    ASString CreateString(const wchar_t* pstr, size_t length) const {
        return ASString(GetStringManager()->CreateStringNode(pstr, static_cast<__int64>(length)));
    }
};

class VM {
public:
    StringManager& GetStringManager() const { return *StringManagerRef; }

    const void* const* vtable;       // +0x00
    bool Initialized;                // +0x08
    bool InDestructor;               // +0x09
    bool LoadingAbcFile;             // +0x0A
    StringManager* StringManagerRef; // +0x10
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* unk10;               // +0x10
    void* unk18;               // +0x18
    uint32_t RefCount;         // +0x20
    void* unk28;               // +0x28
    void* unk30;               // +0x30
    void* unk38;               // +0x38
    void* unk40;               // +0x40
    void* unk48;               // +0x48
    void* unk50;               // +0x50
    void* unk58;               // +0x58
    void* unk60;               // +0x60
    void* unk68;               // +0x68
    void* unk70;               // +0x70
    void* unk78;               // +0x78
    VM* pVM;                   // +0x80
};

class Object {
public:
    VM& GetVM() const { return pTraits->GetVM(); }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* unk10;               // +0x10
    void* unk18;               // +0x18
    uint32_t RefCount;         // +0x20
    Traits* pTraits;           // +0x28
};

namespace Instances {
namespace fl_events {

class Event : public Object {
public:
    void* unk30; // +0x30
    void* unk38; // +0x38
    void* unk40; // +0x40
    void* unk48; // +0x48
    void* unk50; // +0x50
    void* unk58; // +0x58
};

class StatusEvent : public Event {
public:
    void SetCode(wchar_t ch);

    ASString Code;  // +0x60
    ASString Level; // +0x68
};

// Sets the status code to the one-character string ch.
void StatusEvent::SetCode(wchar_t ch) // src: PC_PDB_2019 0x1422251b0
{
    Code = GetStringManager().CreateString(&ch, 1);
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_SetCode_AS3_Obj_Events_All_2

// @f4 0x1422252e0  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:150
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_SetLevel_AS3_Obj_Events_All {
namespace Scaleform { namespace GFx {
struct ASStringNode {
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
    ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
    ASString& operator=(const ASString& src) { AssignNode(src.pNode); return *this; }
    ASStringNode* pNode;
};
class ASStringManager {
public:
    ASStringNode* CreateStringNode(const wchar_t* pwstr, int64_t len);
    ASString CreateString(const wchar_t* pwstr, int64_t len = -1) { return ASString(CreateStringNode(pwstr, len)); }
};
namespace AS3 {
enum BuiltinType { AS3Builtin_comma = 14 };
class StringManager {
public:
    const ASString& GetBuiltin(BuiltinType btype) const { return Builtins[btype]; }
    ASString CreateString(const wchar_t* pwstr) const { return pStringManager->CreateString(pwstr); }
    ASString Builtins[15];   // 00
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
    ASStringManager* pStringManager;   // 208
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
namespace Instances { namespace fl_events {
class StatusEvent : public Object {
public:
    void SetLevel(const wchar_t* pwstr);
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    ASString Level;   // 68
};
}}
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3::Instances::fl_events;

// src: PC_PDB_2019 0x1422252e0
void StatusEvent::SetLevel(const wchar_t* pwstr) {
    Level = GetStringManager().CreateString(pwstr);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_SetLevel_AS3_Obj_Events_All

// @f4 0x142225860  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:84
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_addEventListener {
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.cpp:83 (EventDispatcher::addEventListener), preprocessed text reduced by tools/sfreduce (library text, Shipping x64)
// config: game build has GFX_MAX_KEYBOARD_SUPPORTED 1 and GFX_MAX_MICE_SUPPORTED 1 (KeyboardStates[1] below); layouts: ready/sflayout/shadow_kept patches
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Events/AS3_Obj_Events_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
// this one function needs)
// src: PC_PDB_2019 0x142225860
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t UPInt;
typedef ptrdiff_t SPInt; }
namespace Scaleform {
typedef unsigned char UInt8;
typedef UInt8 UByte;
typedef unsigned short UInt16;
typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UInt64; }
namespace Scaleform {
typedef double Double; }
namespace Scaleform {
enum StatBasicValues {
StatGroup_Default = 0,
StatGroup_Core = 16,
Stat_Mem = StatGroup_Default + 1,
Stat_Default_Mem = Stat_Mem + 1,
StatHeap_Start = StatGroup_Core,
Stat_MaxId = 64 << 6,
Stat_EntryCount = 512, HeapId_Default = 1 }; enum StatGroup {
StatGroup_Renderer = 1 << 6,
StatGroup_RenderGen = 2 << 6,
StatGroup_GFxFontCache = 3 << 6,
StatGroup_GFxMovieData = 4 << 6,
StatGroup_GFxMovieView = 5 << 6,
StatGroup_GFxRenderCache = 6 << 6,
StatGroup_GFxPlayer = 7 << 6,
StatGroup_GFxIME = 8 << 6,
StatGroup_GFxAmp = 9 << 6,
Stat_Image_Mem = Stat_Default_Mem + 1, Stat_String_Mem, Stat_Debug_Mem, Stat_DebugHUD_Mem,
Stat_DebugTracker_Mem, Stat_StatBag_Mem, }; }
namespace Scaleform { template<class T> struct ListNode { union { T* pPrev; void* pVoidPrev; }; union { T* pNext; void* pVoidNext; }; };
template<class T, class B = T> class List { private: ListNode<B> Root; }; }
namespace Scaleform { class SysAllocBase { };
class SysAllocPaged : public SysAllocBase { }; }
namespace Scaleform { struct AllocInfo { }; }
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> { public: struct HeapDesc { }; struct LimitHandler { }; protected:
virtual ~MemoryHeap() ; public:
virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
virtual void DestroyArena(UPInt arena) = 0;
virtual bool ArenaIsEmpty(UPInt arena) = 0;
virtual MemoryHeap* CreateHeap(const char* name,
const HeapDesc& desc) = 0;
virtual void SetLimitHandler(LimitHandler* handler) = 0;
virtual void SetLimit(UPInt newLimit) = 0;
virtual void AddRef() = 0;
virtual void Release() = 0;
virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0; }; }
namespace Scaleform { class Memory { public:
static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size) { return heap->Alloc(size); } };
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr; template<int Stat>
class NewOverrideBase { public:
void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; } void operator delete(void *p, Scaleform::MemoryHeap*) ;
}; }
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH { };
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH { };
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH { }; template<class T>
class ConstructorPOD { }; template<class T>
class ConstructorMov { };
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH : AllocatorBaseDH<SID>, ConstructorMov<T> {}; }
namespace Scaleform {
struct ArrayDefaultPolicy {
ArrayDefaultPolicy() : Capacity(0) {} private: UPInt Capacity; };
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
typedef T ValueType; ArrayDataBase()
: Data(0), Size(0), Policy() {} ValueType* Data; UPInt Size; SizePolicy Policy; };
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> {
const MemoryHeap* pHeap; };
template<class T, class Allocator, class SizePolicy> struct ArrayDataCC :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class ArrayData> class ArrayBase { public:
typedef typename ArrayData::ValueType ValueType;
void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; } void operator delete(void *p, Scaleform::MemoryHeap*) ;
UPInt GetSize() const { return Data.Size; }
ValueType& operator [] (UPInt index) {
return Data.Data[index]; }
void InsertAt(UPInt index, const ValueType& val = ValueType()); protected: ArrayData Data; };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > { }; }
namespace Scaleform { template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T> { };
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T> { };
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator { public:
typedef T ValueType; private: UPInt Size; UPInt NumPages; UPInt MaxPages; T** Pages; };
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > { private:
ValueType DefaultValue; }; }
namespace Scaleform { template<class C> class IdentityHash { };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
class Allocator = AllocatorGH<C>,
class Entry = HashsetCachedEntry<C, HashF> > class HashSetBase { public:
HashSetBase() : pTable(0) { }
template<class CRef>
inline void Add(void* pmemAddr, const CRef& key) {
UPInt hashValue = HashF()(key);
add(pmemAddr, key, hashValue); } template<class K>
C* GetAlt(const K& key) {
SPInt index = findIndexAlt(key); if (index >= 0)
return &E(index).Value; return 0; } private: template<class K>
SPInt findIndexAlt(const K& key) const { if (pTable == 0) return -1;
UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
return findIndexCore(key, hashValue); } template<class K>
SPInt findIndexCore(const K& key, UPInt hashValue) const {
UPInt index = hashValue;
const Entry* e = &E(index);
if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index)) return -1; while(1) {
if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key) { return index; }
index = e->NextInChain;
if (index == (UPInt)-1) break; e = &E(index); } return -1; }
template<class CRef>
void add(void* pmemAddr, const CRef& key, UPInt hashValue);
Entry& E(UPInt index) {
return *(((Entry*) (pTable + 1)) + index); }
const Entry& E(UPInt index) const {
return *(((Entry*) (pTable + 1)) + index); } struct TableType { UPInt EntryCount; UPInt SizeMask; }; TableType* pTable; };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
class Allocator = AllocatorGH<C>,
class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> { public:
typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
template<class CRef>
inline void Add(const CRef& key) {
BaseType::Add(this, key); } };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
int SID = Stat_Default_Mem,
class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> { };
template<class C, class U, class HashF> struct HashNode { C First; U Second; struct NodeRef { const C* pFirst; const U* pSecond;
NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
inline UPInt GetHash() const { return HashF()(*pFirst); } }; template<class K>
bool operator == (const K& src) const { return (First == src); } template<class K>
static UPInt CalcHash(const K& data) { return HashF()(data); }
inline UPInt GetHash() const { return HashF()(First); } struct NodeHashF { template<class K>
UPInt operator()(const K& data) const { return data.GetHash(); } }; struct NodeAltHashF { template<class K>
UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); } }; };
template<class C, class HashF>
class HashsetNodeEntry { public: SPInt NextInChain; C Value;
bool IsEmpty() const { return NextInChain == -2; }
UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; } };
template<class C, class HashF>
class HashsetCachedNodeEntry { };
template<class C, class U,
class HashF = FixedSizeHash<C>,
class Allocator = AllocatorGH<C>,
class HashNode = Scaleform::HashNode<C,U,HashF>,
class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
class Container = HashSet<HashNode, typename HashNode::NodeHashF,
typename HashNode::NodeAltHashF, Allocator, Entry> > class Hash { public: Container mHash; public:
inline void Add(const C& key, const U& value) {
typename HashNode::NodeRef e(key, value); mHash.Add(e); }
inline U* Get(const C& key) {
HashNode* p = mHash.GetAlt(key);
return p ? &p->Second : 0; } };
template<class C, class U,
class HashF = FixedSizeHash<C>,
int SID = Stat_Default_Mem,
class HashNode = Scaleform::HashNode<C,U,HashF>,
class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> > class HashLH
: public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> { };
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
: public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > { };
template<class C, class U, int SID = Stat_Default_Mem, class HashF = IdentityHash<C> >
class HashIdentityLH
: public HashUncachedLH<C, U, HashF, SID> { }; }
namespace Scaleform { class WeakPtrProxy;
class RefCountImplCore { protected: int RefCount; public:
virtual ~RefCountImplCore(); };
class RefCountNTSImplCore { };
class RefCountImpl : public RefCountImplCore { };
class RefCountVImpl : public RefCountImplCore { };
class RefCountNTSImpl : public RefCountNTSImplCore { };
class RefCountWeakSupportImpl : public RefCountNTSImpl { };
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base { };
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> { }; template<class C> class Ptr { protected: C *pObject; public:
inline operator C* () const { return pObject; } }; template<class C> class WeakPtr { private:
mutable Ptr<WeakPtrProxy> pProxy; }; }
namespace Scaleform { namespace GFx { enum StatMovieView {
StatMV_Default = StatGroup_GFxMovieView, StatMV_Mem,
StatMV_MovieClip_Mem,
StatMV_ActionScript_Mem,
StatMV_ASString_Mem, StatMV_Text_Mem, StatMV_XML_Mem, StatMV_Other_Mem, StatMV_VM, StatMV_VM_VM_Mem,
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
StatMV_VM_Tracer_Mem, StatMV_Tks, StatMV_Advance_Tks, StatMV_Action_Tks, StatMV_Seek_Tks,
StatMV_Timeline_Tks, StatMV_Input_Tks, StatMV_Mouse_Tks,
StatMV_ScriptCommunication_Tks,
StatMV_GetVariable_Tks,
StatMV_SetVariable_Tks, StatMV_Invoke_Tks,
StatMV_InvokeAction_Tks, StatMV_Display_Tks,
StatMV_FontThrash_Tks,
StatMV_GradientGen_Tks,
StatMV_FontMiss_Tks, StatMV_Counters, StatMV_Invoke_Cnt,
StatMV_MCAdvance_Cnt,
StatMV_Tessellate_Cnt }; }}
namespace Scaleform { namespace GFx { class ASString;
class ASStringManager; struct ASStringNode { const char* pData;
ASStringManager* pManager; union {
ASStringNode* pLower;
ASStringNode* pNextAlloc; }; UInt32 RefCount; UInt32 HashFlags; void AddRef() { RefCount++; } void Release() {
if (--RefCount == 0) ReleaseNode(); } void ReleaseNode(); };
struct ASStringNodeHolder {
ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
ASStringNode* pNode; };
class ASConstString : protected ASStringNodeHolder { public:
explicit ASConstString(const ASString& other); public:
unsigned GetHashFlags() const { return pNode->HashFlags; }
ASStringNode* GetNode() const { return pNode; } };
class ASString : public ASConstString { public:
ASString(const ASString& src)
: ASConstString(src) { pNode->AddRef(); } ~ASString() { pNode->Release(); }
bool operator == (const ASString& str) const {
return pNode == str.pNode; } }; inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode()) { }
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT {
ASStringNodeHolder Builtins[Builtin_Count]; public:
const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin_Type btype) const { return Builtins[btype]; }
const ASString& GetBuiltin(Builtin_Type btype) const { return (const ASString&)GetBuiltinNodeHolder(btype); } };
struct ASStringHashFunctor {
inline UPInt operator() (const ASString& str) const {
return str.GetHashFlags(); } };
template<class U, class BaseType>
class ASStringHashBase : public BaseType { }; template <class U>
class ASStringHash : public ASStringHashBase<U, HashUncachedLH<ASString, U, ASStringHashFunctor, StatMV_ASString_Mem> > { }; }}
namespace Scaleform { namespace GFx { namespace AS3 { enum BuiltinType { AS3Builtin_empty_,
AS3Builtin_undefined, AS3Builtin_null, AS3Builtin_void, AS3Builtin_true, AS3Builtin_false, AS3Builtin_boolean, AS3Builtin_number, AS3Builtin_string,
AS3Builtin_function, AS3Builtin_object, AS3Builtin_xml, AS3Builtin_unknown, AS3Builtin_hitArea, AS3Builtin_comma, AS3Builtin_zero, AS3Builtin_NaN,
AS3Builtin_Infinity,
AS3Builtin_minusInfinity_,
AS3Builtin_objPrefix,
AS3Builtin_squareBracketClose,
AS3Builtin_namespace, AS3Builtin_global, AS3Builtin_length,
AS3Builtin_toString, AS3Builtin_valueOf, AS3Builtin_Class, AS3Builtin_Date,
AS3Builtin_activate, AS3Builtin_added,
AS3Builtin_addedToStage, AS3Builtin_removed,
AS3Builtin_removedFromStage,
AS3Builtin_deactivate,
AS3Builtin_enterFrame,
AS3Builtin_frameConstructed,
AS3Builtin_exitFrame, AS3Builtin_timer,
AS3Builtin_timerComplete,
AS3Builtin_complete,
AS3Builtin_progress,
AS3Builtin_socketData, AS3Builtin_open, AS3Builtin_init, AS3Builtin_render, AS3Builtin_resize,
AS3Builtin_mouseCursorChange, AS3Builtin_click,
AS3Builtin_doubleClick,
AS3Builtin_mouseDown,
AS3Builtin_mouseMove,
AS3Builtin_mouseOut,
AS3Builtin_mouseOver, AS3Builtin_mouseUp,
AS3Builtin_mouseWheel, AS3Builtin_rollOut,
AS3Builtin_rollOver, AS3Builtin_keyDown, AS3Builtin_keyUp,
AS3Builtin_gamePadAnalogChange, AS3Builtin_update, AS3Builtin_status,
AS3Builtin_textInput, AS3Builtin_change, AS3Builtin_scroll,
AS3BuiltinConst_Count_ }; class StringManager
: public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_> { }; }}} namespace Scaleform {
enum { Mem_Stat = GFx::StatMV_VM }; }
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class Class; class VM; class VMAppDomain;
template <typename T> class SPtr { public: typedef T ObjType; public:
operator ObjType*() const { return pObject; } private:
mutable ObjType* pObject; };
namespace ClassTraits { class Traits; } namespace Abc { class MbiInd { }; } }}}
namespace Scaleform { class Key { public: enum Code { None = 0, A = 65, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z, Num0 = 48,
Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9, KP_0 = 96, KP_1, KP_2, KP_3, KP_4, KP_5, KP_6, KP_7, KP_8, KP_9, KP_Multiply, KP_Add, KP_Enter,
KP_Subtract, KP_Decimal, KP_Divide, F1 = 112, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12, F13, F14, F15, Backspace = 8, Tab, Clear = 12, Return, Shift = 16,
Control, Alt, Pause, CapsLock = 20, Escape = 27, Space = 32, PageUp, PageDown, End = 35, Home, Left, Up, Right, Down, PrintScreen = 44, Insert = 45, Delete,
Help, NumLock = 144, ScrollLock = 145, LeftShift = 160, RightShift, LeftControl, RightControl, LeftAlt, RightAlt, Semicolon = 186, Equal = 187, Comma = 188,
Minus = 189, Period = 190, Slash = 191, Bar = 192, BracketLeft = 219, Backslash = 220, BracketRight = 221, Quote = 222, OEM_AX = 0xE1, OEM_102 = 0xE2,
ICO_HELP = 0xE3, ICO_00 = 0xE4, KeyCount }; }; }
namespace Scaleform { namespace GFx {
class Event : public NewOverrideBase<Stat_Default_Mem> { public: enum EventType { Unknown, MouseMove, MouseDown, MouseUp, MouseWheel, KeyDown, KeyUp,
SceneResize, SetFocus, KillFocus, TouchBegin, TouchEnd, TouchMove, TouchTap, GestureBegin, Gesture, GestureEnd, GestureSimple, GamePadAnalog,
OrientationChanged, AppLifecycle, DoShowMouse, DoHideMouse, DoSetMouseCursor, EnableClipping, DisableClipping, Accelerometer, Geolocation, Status, Char, IME };
};
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem> { public: class IListener { public:
virtual ~IListener() ; }; protected:
IListener* pListener; class KeyQueue { private:
enum { KeyQueueSize = 100 }; struct KeyRecord { UInt32 wcharCode; short code;
Event::EventType event; UByte ascii;
} Buffer[KeyQueueSize]; unsigned PutIdx; unsigned GetIdx; unsigned Count; public: } KeyQueue;
UByte Keymap[Key::KeyCount / 8 + 1]; }; }}
namespace Scaleform { namespace Render { template <class T> class Point { public: T x; T y; }; template <class T> class RectData { }; template <class T>
class Rect : public RectData<T> { };
typedef Point<float> PointF;
typedef Rect<float> RectF; template<>
class RectData<float> { public:
__declspec(align(16)) float x1; }; }}
namespace Scaleform { namespace Render { class Color { }; }}
namespace Scaleform { namespace Render {
template <typename T> class Matrix2x4Data { public:
static const unsigned Rows = 2; T M[Rows][4]; };
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> { };
typedef Matrix2x4<float> Matrix2F; }}
namespace Scaleform { enum GStatRenderer {
StatRender_Default = StatGroup_Renderer, StatRender_Mem,
StatRender_MeshStaging_Mem,
StatRender_RenderPipeline_Mem,
StatRender_MeshCacheMgmt_Mem,
StatRender_Context_Mem,
StatRender_NodeData_Mem,
StatRender_TreeCache_Mem,
StatRender_TextureManager_Mem,
StatRender_MatrixPool_Mem,
StatRender_Text_Mem, StatRender_Font_Mem }; }
namespace Scaleform { namespace Render {
template <typename T> class Matrix3x4Data { public:
static const unsigned Rows = 3; T M[Rows][4]; };
template <typename T>
class Matrix3x4 : public Matrix3x4Data<T> { };
typedef Matrix3x4<float> Matrix3F; }}
namespace Scaleform { namespace Render {
template <typename T> class Matrix4x4Data { public:
static const unsigned Rows = 4; T M[Rows][4]; };
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T> { };
typedef Matrix4x4<float> Matrix4F; }}
namespace Scaleform { namespace GFx {
using Render::Color;
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
template <UInt32 mask>
inline void G_SetFlag(UInt32& pvalue, bool state) {
(state) ? (pvalue |= mask) : (pvalue &= (~mask)); } }}
namespace Scaleform { namespace GFx { namespace AS3 { class Traits; class WeakProxy; namespace Instances { class Function;
class ThunkFunction; }
namespace Instances { namespace fl { class GlobalObject; class Namespace; } }
namespace InstanceTraits { class Traits; } struct ThunkInfo { }; class Value { public:
typedef Double Number; enum KindType { kUndefined = 0, kBoolean, kInt, kUInt, kNumber, kThunk, kMethodInd, kVTableInd, kInstanceTraits, kClassTraits, kString,
kNamespace, kObject, kClass, kFunction, kThunkFunction, kThunkClosure, kVTableIndClosure, }; public: inline
Value(const Value& other)
: Flags(other.Flags)
, Bonus(other.Bonus)
, value(other.value) { other.AddRef(); } ~Value() { Release(); } public:
bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
bool IsValidWeakRef() const; bool MakeWeakRef(); public:
enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 }; inline
KindType GetKind() const {
return static_cast<KindType>(Flags & kindMask); } public:
static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
bool IsRefCounted() const { return IsRefCounted(GetKind()); } private:
void AddRefInternal() const;
void ReleaseInternal();
void AddRefWeakRef() const;
void ReleaseWeakRef(); inline void AddRef() const { if (IsRefCounted()) { if (IsWeakRef()) AddRefWeakRef(); else AddRefInternal(); } } inline void Release() {
if (IsRefCounted()) { if (IsWeakRef()) ReleaseWeakRef(); else ReleaseInternal(); } } private: union Extra {
Extra() : pWeakProxy(0) {}
Extra(WeakProxy* v) : pWeakProxy(v) {}
WeakProxy* pWeakProxy; }; union V1U { bool VBool; SInt32 VInt; UInt32 VUInt; ASStringNode* VStr; Object* VObj; Class* VClass;
Instances::Function* VFunct;
const ThunkInfo* VThunk;
Instances::ThunkFunction* VThunkFunct;
Instances::fl::Namespace* VNs;
InstanceTraits::Traits* ITr;
ClassTraits::Traits* CTr; }; union V2U { Object* VObj;
const Traits* pTraits; }; struct VStruct { V1U _1; V2U _2; }; union VU { public: VU() {}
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
VU(Object* p, const ThunkInfo& f) { VS._2.VObj = p; VS._1.VThunk = &f; }
VU(Object* p, SInt32 v) { VS._2.VObj = p; VS._1.VInt = v; }
VU(SInt32 v, const Traits& tr) {
VS._2.pTraits = &tr; VS._1.VInt = v; } public:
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
const Traits& GetTraits() const { return *VS._2.pTraits; } public: double VNumber; VStruct VS; }; private: UInt32 Flags; Extra Bonus; VU value; };
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value> ValueArrayDH;
typedef ValueArrayDH ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
bool StrictEqual(const Value& x, const Value& y); }}}
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex { }; }}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem> { }; }
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat> { public:
typedef class RefCountCollector<Stat> Collector; private: union {
mutable Collector* _pRCC;
mutable UPInt pRCCRaw; }; union {
mutable const RefCountBaseGC* pNext;
mutable const RefCountBaseGC* pNextRoot; }; union {
mutable const RefCountBaseGC* pPrev;
mutable const RefCountBaseGC* pPrevRoot; };
mutable UInt32 RefCount; };
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat> { };
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType { }; }}}
namespace Scaleform { namespace GFx { namespace AS3 { class VMAbcFile; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem> TOpCode;
typedef const TOpCode::ValueType* TOpCodeVTP;
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { }; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { class SlotInfo { }; }}}
namespace Scaleform {
template<class T> class AutoPtr { public:
AutoPtr<T>& operator=(T* p);
T* operator->() const { return pObject; }
operator bool(void) const { return pObject != 0; } private: T* pObject; bool Owner; }; }
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinTraitsType { Traits_Unknown, Traits_Boolean, Traits_SInt, Traits_UInt, Traits_Number, Traits_String, Traits_Namespace, Traits_Array, Traits_Date,
Traits_Function, Traits_Dictionary,
Traits_Vector_object, Traits_QName, Traits_XML, Traits_XMLList, Traits_Activation, Traits_Catch,
Traits_DisplayObject_Begin,
Traits_DisplayObject = Traits_DisplayObject_Begin,
Traits_InteractiveObject, Traits_Shape, Traits_MorphShape, Traits_AVM1Movie, Traits_Bitmap,
Traits_SimpleButton,
Traits_DisplayObjectContainer, Traits_Sprite, Traits_MovieClip, Traits_Stage, Traits_Loader,
Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String }; namespace Instances {
namespace fl {
class GlobalObjectCPP; } }
class Object : public GASRefCountBase { public: struct DynAttrsKey { struct HashFunctor { }; };
typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType; public: virtual ~Object(); public:
const Traits& GetTraits() const { return *pTraits; } VM& GetVM() const;
BuiltinTraitsType GetTraitsType() const; protected:
struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem> { }; private:
SPtr<Traits> pTraits;
DynAttrsType DynAttrs;
UserDataHolder* pUserDataHolder; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc { }; class Slots { public:
typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType; private: struct Pair { };
typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
UPInt FirstOwnSlotNum;
const Slots* Parent; VArrayType VArray; SetType Set; };
namespace ClassTraits { class ClassClass; class Function; }
class Traits : public GASRefCountBase, public Slots { public:
BuiltinTraitsType GetTraitsType() const { return TraitsType; }
virtual ASString GetName() const = 0; public:
bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; } public: VM& GetVM() const { return *pVM; } protected:
AbsoluteIndex FirstOwnSlotInd;
UPInt FixedValueSlotNumber; private: enum {
ArrayLikeOffset = 0,
ObjectTypeOffset = 1,
IsInterfaceOffset = 2, HasTailOffset = 3,
IsAbcObjectOffset = 4, IsClassOffset = 5, IsFinalOffset = 6, TmpBitOffset = 7, }; enum {
ArrayLikeMask = 1 << ArrayLikeOffset,
ObjectTypeMask = 1 << ObjectTypeOffset,
IsInterfaceMask = 1 << IsInterfaceOffset,
HasTailMask = 1 << HasTailOffset,
IsAbcObjectMask = 1 << IsAbcObjectOffset,
IsClassMask = 1 << IsClassOffset,
IsFinalMask = 1 << IsFinalOffset,
TmpBitMask = 1 << TmpBitOffset, }; unsigned MemSize;
mutable SPInt Flags;
BuiltinTraitsType TraitsType; VM* pVM; };
namespace ClassTraits {
class Traits : public AS3::Traits { }; } inline
BuiltinTraitsType Object::GetTraitsType() const {
return GetTraits().GetTraitsType(); } inline
VM& Object::GetVM() const {
return GetTraits().GetVM(); } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
class Traits : public AS3::Traits { };
class CTraits : public Traits { }; }
class Instance : public AS3::Object { }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
class Object : public Instance { }; }}
namespace ClassTraits { namespace fl {
class Object : public Traits { }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { class Function; } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
class Namespace : public fl::Object { }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 { class FlashUI { public:
enum StateType {sError, sBreakpoint, sPreStep, sStep}; public:
virtual ~FlashUI() ; protected: StateType State; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 { class VSBase { public:
typedef Value ValueType; protected:
ValueType* pCurrent; ValueType* pStack; };
class ValueStack : public VSBase { public: struct Page { }; private: Page* pCurrentPage; Page* pReserved; }; class VRFBase { public:
typedef Value ValueType; protected: UInt16 ReservedNum; ValueType* pRF; };
class ValueRegisterFile : public VRFBase { public: struct Page { }; private:
UInt16 MaxAllocatedPageSize; Page* pCurrentPage; Page* pReserved; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl { class Boolean; class Number; class int_; class uint; class String; class Array; class Catch; class QName; class Domain; }
namespace fl_vec { class Vector; class Vector_int; class Vector_uint;
class Vector_double;
class Vector_String; } namespace fl_system {
class ApplicationDomain; } }
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> { private: bool DiscardResult;
UPInt ScopeStackBaseInd;
mutable Abc::TOpCodeVTP CP;
RegistersType* pRegisterFile; MemoryHeap* pHeap; VMAbcFile* pFile;
Abc::MbiInd MBIIndex;
const ScopeStackType* pSavedScope;
const Traits* OriginationTraits;
ScopeStackType* pScopeStack;
Value* PrevInitialStackPos;
SPtr<Instances::fl::Namespace> DefXMLNamespace;
Value* PrevFirstStackPos; Value Invoker; };
class XMLSupport : public GASRefCountBase { };
namespace InstanceTraits { namespace fl { class GlobalObject; } }
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
friend class MovieRoot; public: virtual ~VM(); public:
typedef ValueStack OpStackType;
typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType; public:
StringManager& GetStringManager() const {
return StringManagerRef; } public:
MemoryHeap* GetMemoryHeap() const { return MHeap; } private: class GCGuard { }; private: bool InDestructor;
AS3::StringManager& StringManagerRef; GCGuard GC; FlashUI& UI; int InInitializer;
MemoryHeap* const MHeap;
SPtr<XMLSupport> XMLSupport_;
OpStackType OpStack;
RegistersType RegisterFile;
ScopeStackType ScopeStack;
bool HandleException; Value ExceptionObj;
TGlobalObjects GlobalObjects;
CallStackType CallStack;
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
SPtr<ClassTraits::fl::QName> TraitsQName;
SPtr<ClassTraits::fl::Catch> TraitsCatch;
SPtr<ClassTraits::fl_vec::Vector> TraitsVector;
SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
SPtr<ClassTraits::fl_system::ApplicationDomain> TraitsApplicationDomain;
SPtr<ClassTraits::fl::Domain> TraitsDomain;
SPtr<InstanceTraits::Traits> TraitsNull;
SPtr<InstanceTraits::Traits> TraitsVoid;
SPtr<InstanceTraits::Function> NoFunctionTraits;
SPtr<Instances::fl::Namespace> DefXMLNamespace;
SPtr<InstanceTraits::fl::GlobalObject> TraitaGlobalObject;
SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
Value GlobalObjectValue;
ArrayLH_POD<VMAbcFile*, StatMV_VM_VM_Mem> VMAbcFilesWeak; }; }}}
namespace Scaleform { namespace GFx {
class FileTypeConstants { }; }}
namespace Scaleform { namespace GFx { class MovieDefImpl; }}
namespace Scaleform { namespace GFx {
class State : public RefCountBase<State, Stat_Default_Mem> { };
class UserEventHandler : public State { };
class FSCommandHandler : public State { };
class ASSupport : public State { };
class StateBag : public FileTypeConstants { protected:
virtual StateBag* GetStateBagImpl() const ; }; }}
namespace Scaleform { namespace GFx {
template<class Derived> class LogBase { }; }}
namespace Scaleform { namespace Render {
namespace ContextImpl { class Context;
template <class C, class B> class ContextData_ImplMixin;
template <class C> class DisplayHandle; }
using ContextImpl::Context;
using ContextImpl::DisplayHandle; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class RTHandle { }; template<class C>
class DisplayHandle : public RTHandle { }; class Entry { }; class Context { public:
typedef ContextImpl::Entry Entry; }; }}}
namespace Scaleform { namespace Render { class Viewport { public:
int BufferWidth, BufferHeight; int Left, Top; int Width, Height;
int ScissorLeft, ScissorTop;
int ScissorWidth, ScissorHeight; unsigned Flags; }; }}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry { };
class TreeContainer : public TreeNode { };
class TreeRoot : public TreeContainer { }; }}
namespace Scaleform { namespace GFx {
class ASMovieRootBase;
class Viewport : public Render::Viewport { public: float Scale; float AspectRatio; };
class MemoryContext : public RefCountBase<MemoryContext, Stat_Default_Mem> { };
class Value : public ListNode<Value> {
friend class MovieImpl; protected:
class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem> { }; };
class ExternalInterface : public State { };
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag { public:
Ptr<ASMovieRootBase> pASMovieRoot; enum ScaleModeType { SM_NoScale, SM_ShowAll, SM_ExactFit, SM_NoBorder }; };
class ExternalLibPtr { }; }}
namespace Scaleform { namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem> { protected:
MovieImpl* pMovieImpl;
Ptr<ASSupport> pASSupport; UByte AVMVersion; public:
inline MovieImpl* GetMovieImpl() const { return pMovieImpl; } }; }}
namespace Scaleform { namespace GFx {
class AvmDisplayObjBase { };
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
public LogBase<DisplayObjectBase> { };
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem> { };
class DisplayObject : public DisplayObjectBase { }; }}
namespace Scaleform { namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>, public StateBag,
public LogBase<StateBagImpl> { }; }}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject { };
class AvmInteractiveObjBase : public AvmDisplayObjBase { }; }}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject { }; }}
namespace Scaleform { namespace GFx {
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag { }; }}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry { public: enum QueueEntryType { QE_Mouse, QE_Key, QE_Touch, QE_Gesture, QE_AnalogGamePad, QE_Accelerometer, QE_Geolocation,
QE_Status } t; struct MouseEntry { }; struct KeyEntry { };
struct GamePadAnalogEntry { }; struct TouchEntry { }; struct GestureEntry { };
struct AccelerometerEntry { };
struct GeolocationEntry { int IdGeo;
double Latitude, Longitude, Altitude;
double HAccuracy, VAccuracy, Speed, Heading, Timestamp; }; struct StatusEntry { }; union Entry {
MouseEntry mouseEntry; KeyEntry keyEntry;
TouchEntry touchEntry;
GestureEntry gestureEntry;
GamePadAnalogEntry gamepadAnalogEntry;
AccelerometerEntry accelerometerEntry;
GeolocationEntry geolocationEntry;
StatusEntry statusEntry; } u; };
class InputEventsQueue { public:
typedef InputEventsQueueEntry QueueEntry; protected: enum { Queue_Length = 100 };
QueueEntry Queue[Queue_Length]; UPInt StartPos; UPInt UsedEntries;
PointF LastMousePos[1];
UInt32 LastMousePosMask; }; class MouseState { protected:
mutable WeakPtr<InteractiveObject> TopmostEntity;
mutable WeakPtr<InteractiveObject> PrevTopmostEntity;
mutable WeakPtr<InteractiveObject> ActiveEntity;
mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
unsigned CurButtonsState;
unsigned PrevButtonsState;
PointF LastPosition;
unsigned mPresetCursorType; int WheelDelta; bool MouseMoved :1; }; class EventId { public: enum IdCode { Event_Invalid,
Event_Load = 0x000001,
Event_EnterFrame = 0x000002,
Event_Unload = 0x000004,
Event_MouseMove = 0x000008,
Event_MouseDown = 0x000010,
Event_MouseUp = 0x000020,
Event_KeyDown = 0x000040,
Event_KeyUp = 0x000080,
Event_Data = 0x000100,
Event_Initialize = 0x000200,
Event_Press = 0x000400,
Event_Release = 0x000800,
Event_ReleaseOutside = 0x001000,
Event_RollOver = 0x002000,
Event_RollOut = 0x004000,
Event_DragOver = 0x008000,
Event_DragOut = 0x010000,
Event_KeyPress = 0x020000,
Event_Construct = 0x040000,
Event_PressAux = 0x080000,
Event_ReleaseAux = 0x100000,
Event_ReleaseOutsideAux = 0x200000,
Event_DragOverAux = 0x400000,
Event_DragOutAux = 0x800000,
Event_AuxEventMask = 0xF80000,
Event_ButtonEventsMask = 0xFBFC00,
Event_LastCombined = Event_DragOutAux,
Event_NextAfterCombined = (Event_LastCombined << 1),
Event_LoadStart = Event_NextAfterCombined, Event_LoadError, Event_LoadProgress, Event_LoadInit, Event_SockClose, Event_SockConnect, Event_SockData,
Event_SockXML, Event_XMLLoad, Event_XMLData, Event_MouseOver, Event_MouseOut, Event_Click, Event_DoubleClick, Event_MouseWheel, Event_Added, Event_Removed,
Event_Activate, Event_Deactivate, Event_Render, Event_Resize,
Event_FrameConstructed, Event_ExitFrame, Event_TouchBegin, Event_TouchEnd, Event_TouchMove, Event_TouchTap, Event_TouchOver, Event_TouchOut,
Event_TouchRollOver, Event_TouchRollOut, Event_GestureBegin, Event_GestureEnd,
Event_GestureUpdate, Event_GestureAll,
Event_GamePadAnalogChange,
Event_AccelerometerUpdate,
Event_GeolocationUpdate, Event_Status, Event_End,
Event_COUNT = 20 + (Event_End - Event_NextAfterCombined) + 5 }; }; }}
namespace Scaleform { namespace Render { class ScreenToWorld { private: float Sx, Sy; float LastX, LastY; Matrix4F MatProj; Matrix3F MatView; Matrix3F MatWorld;
Matrix4F MatInvProj; }; }}
namespace Scaleform { namespace GFx {
class ASIntervalTimerIntf : public RefCountBase<ASIntervalTimerIntf, StatMV_ActionScript_Mem> { };
struct FocusGroupDescr {
ArrayDH<Ptr<InteractiveObject>, StatMV_Other_Mem> TabableArray;
mutable WeakPtr<InteractiveObject> LastFocused;
Ptr<CharacterHandle> ModalClip;
UInt32 LastFocusKeyCode;
RectF LastFocusedRect;
bool FocusRectShown; };
class MovieImpl : public Movie { public:
typedef Matrix2F Matrix; struct LevelInfo { };
struct ReturnValueHolder : public NewOverrideBase<StatMV_ActionScript_Mem> { }; class DragState { public:
InteractiveObject* pCharacter;
InteractiveObject* pTopmostEntity; bool LockCenter; PointF BoundLT; PointF BoundRB; PointF CenterDelta; };
struct StickyVarNode : public NewOverrideBase<StatMV_ActionScript_Mem> { }; enum FlagsType {
Flag_ViewportSet = 0x0001,
Flag_CachedLogFlag = 0x0002,
Flag_VerboseAction = 0x0004,
Flag_LogRootFilenames = 0x0008,
Flag_LogChildFilenames = 0x0010,
Flag_LogLongFilenames = 0x0020,
Flag_SuppressActionErrors = 0x0040,
Flag_NeedMouseUpdate = 0x0080,
Flag_LevelClipsChanged = 0x0100,
Flag_AdvanceCalled = 0x0200,
Flag_HasChanges = 0x0400,
Flag_NoInvisibleAdvanceFlag = 0x0800,
Flag_SetCursorTypeFuncOverloaded = 0x1000,
Flag_ContinueAnimation = 0x2000,
Flag_StageAutoOrients = 0x4000,
Flag_OnEventLoadProgressCalled = 0x8000,
Flag_DisableFocusAutoRelByClick = 0x010000,
Flag_BackgroundSetByTag = 0x020000,
Flag_MovieIsFocused = 0x040000,
Flag_OptimizedAdvanceListInvalid = 0x080000,
Flag_Paused = 0x100000,
Flag_ExitRequested = 0x200000,
Shift_DisableFocusAutoRelease = 22,
Shift_AlwaysEnableFocusArrowKeys = 24,
Shift_AlwaysEnableKeyboardPress = 26,
Shift_DisableFocusRolloverEvent = 28,
Shift_DisableFocusKeys = 30 };
LoadQueueEntry* pLoadQueueHead;
UInt32 LastLoadQueueEntryCnt;
void InvalidateOptAdvanceList() { G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags, true); } public:
Value::ObjectInterface* pObjectInterface; MemoryHeap* pHeap;
Ptr<MovieDefImpl> pMainMovieDef;
InteractiveObject* pMainMovie;
ArrayLH<LevelInfo, StatMV_Other_Mem> MovieLevels;
List<MovieDefRootNode> RootMovieDefNodes;
Ptr<StateBagImpl> pStateBag;
Ptr<Render::TreeRoot> pRenderRoot;
MovieDisplayHandle hDisplayRoot;
Ptr<Render::TreeContainer> pTopMostRoot;
GFx::Viewport mViewport; float PixelScale;
float ViewScaleX, ViewScaleY;
float ViewOffsetX, ViewOffsetY;
ScaleModeType ViewScaleMode;
RectF VisibleFrameRect; RectF SafeRect;
Matrix ViewportMatrix;
Render::ScreenToWorld ScreenToWorld;
mutable Ptr<Log> pCachedLog;
Ptr<UserEventHandler> pUserEventHandler;
Ptr<FSCommandHandler> pFSCommandHandler;
Ptr<ExternalInterface> pExtIntfHandler;
Ptr<FontManagerStates> pFontManagerStates;
ExternalLibPtr* pXMLObjectManager; UInt64 TimeElapsed;
float TimeRemainder; float FrameTime;
unsigned ForceFrameCatchUp;
GFx::InputEventsQueue			InputEventsQueue;
Color BackgroundColor;
MouseState mMouseState[1];
unsigned MouseCursorCount; void* UserData;
KeyboardState KeyboardStates[1]; protected:
ReturnValueHolder* pRetValHolder; public:
UInt32 InstanceNameCount;
DragState CurrentDragStates[1];
ASStringHash<StickyVarNode*> StickyVariables;
ArrayLH<Ptr<InteractiveObject>, StatMV_Other_Mem> TopmostLevelCharacters;
UInt64 StartTickMs, PauseTickMs;
ArrayLH<Ptr<ASIntervalTimerIntf> ,StatMV_Other_Mem> IntervalTimers;
int LastIntervalTimerId;
Ptr<Render::TreeContainer> FocusRectContainerNode;
FocusGroupDescr FocusGroups[16];
unsigned FocusGroupsCnt;
UInt8 FocusGroupIndexes[16];
InteractiveObject* pPlayListHead;
InteractiveObject* pPlayListOptHead;
InteractiveObject* pUnloadListHead; UInt32 Flags; }; }}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
class EventDispatcher : public Instances::fl::Object { public: struct Listener { unsigned Priority; Value mFunction;
Listener(unsigned p, const Value& v):Priority(p), mFunction(v) {} };
typedef ArrayLH<Listener> ListenersArray;
struct ListenersHash : ASStringHash<ListenersArray*> { };
struct EventDispatcherImpl : public NewOverrideBase<StatMV_ActionScript_Mem> {
ListenersHash CaptureListeners;
ListenersHash Listeners; enum {
Flag_EnterFrame = 0x1,
Flag_Activate = 0x2,
Flag_Deactivate = 0x4, Flag_Render = 0x8,
Flag_Resize				= 0x10,
Flag_FrameConstructed = 0x20,
Flag_ExitFrame = 0x40 }; UInt16 Flags;
UInt8 CaptureButtonHandlersCnt;
UInt8 ButtonHandlersCnt;
EventDispatcherImpl() : Flags(0),
CaptureButtonHandlersCnt(0), ButtonHandlersCnt(0) {} }; public:
void addEventListener(const Value& result, const ASString& type, const Value& listener, bool useCapture, SInt32 priority, bool useWeakReference);
AS3::VM& VMRef;
AutoPtr<EventDispatcherImpl> pImpl; }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances {
namespace fl_display { class LoaderInfo; } }
namespace Instances { namespace fl_display {
class DisplayObject : public Instances::fl_events::EventDispatcher { public:
SPtr<LoaderInfo> pLoaderInfo;
Ptr<GFx::DisplayObject> pDispObj; }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 {
class MemoryContextImpl : public MemoryContext { };
class ASVM : public VM { protected:
MovieRoot* pMovieRoot; public:
MovieRoot* GetMovieRoot() const { return pMovieRoot; }
inline GFx::MovieImpl* GetMovieImpl() const; }; class EventChains { public:
typedef ArrayLH<WeakPtr<DisplayObject> > Chain; public:
void AddToChain(EventId::IdCode evtId, DisplayObject* obj); };
class MovieRoot : public ASMovieRootBase, public FlashUI,
public KeyboardState::IListener { protected:
struct MemContextPtr : public Ptr<MemoryContextImpl> { };
MemContextPtr MemContext; AutoPtr<ASVM> pAVM; public: enum ActionLevel { AL_Highest = 0, AL_High, AL_EnterFrame, AL_Frame,
AL_ControllerEvents, AL_Render, AL_Count_,
AL_Lowest = AL_Count_ - 1,
AL_Manual = AL_Count_, AL_Total };
Value ExternalIntfRetVal; protected:
unsigned NumAdvancesSinceCollection;
ASStringHash<Value>* pInvokeAliases; public:
struct ActionEntry : public NewOverrideBase<StatMV_ActionScript_Mem> { }; protected:
struct ActionQueueEntry {
ActionEntry* pActionRoot;
ActionEntry* pInsertEntry;
ActionEntry* pLastEntry; };
struct ActionQueueType {
ActionQueueEntry Entries[AL_Total]; int ModId;
ActionEntry* pFreeEntry;
unsigned FreeEntriesCount; MemoryHeap* pHeap; };
ActionQueueType ActionQueue;
EventChains mEventChains; public:
void AddToEventChain(EventId::IdCode evtId, DisplayObject* obj) {
mEventChains.AddToChain(evtId, obj); } };
GFx::MovieImpl* ASVM::GetMovieImpl() const {
return pMovieRoot->GetMovieImpl(); } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
void EventDispatcher::addEventListener(const Value& result, const ASString& type, const Value& listener, bool useCapture, SInt32 priority, bool useWeakReference)
{
(result);(type);(listener);(useCapture); (priority);(useWeakReference); if (!pImpl)
pImpl = new(GetVM().GetMemoryHeap()) EventDispatcherImpl;
ASStringHash<ListenersArray*>& listeners = (useCapture) ? pImpl->CaptureListeners : pImpl->Listeners;
ListenersArray** pplistenersArr = listeners.Get(ASString(type));
ListenersArray* plistenersArr;
if (!pplistenersArr) {
plistenersArr = new(GetVM().GetMemoryHeap()) ListenersArray;
listeners.Add(ASString(type), plistenersArr); } else
plistenersArr = *pplistenersArr;
bool installed = false; UPInt i = 0;
for (UPInt n = plistenersArr->GetSize(); i < n; ++i) {
const Value& func = (*plistenersArr)[i].mFunction;
if (func.IsValidWeakRef()) {
if (StrictEqual(func, listener)) { installed = true; break; } }
if (priority > (int)(*plistenersArr)[i].Priority) break; } if (!installed) {
for (UPInt j = i, n = plistenersArr->GetSize(); j < n; ++j) {
const Value& func = (*plistenersArr)[j].mFunction;
if (func.IsValidWeakRef()) {
if (StrictEqual(func, listener)) { installed = true; break; } } } } if (!installed) {
ASVM& vm = static_cast<ASVM&>(GetVM());
const StringManager& sm = GetVM().GetStringManager();
ASString evtType(type);
EventId::IdCode evtId = EventId::Event_End;
if (evtType == sm.GetBuiltin(AS3Builtin_enterFrame)) {
evtId = EventId::Event_EnterFrame;
vm.GetMovieImpl()->InvalidateOptAdvanceList();
pImpl->Flags |= EventDispatcherImpl::Flag_EnterFrame; }
else if (evtType == sm.GetBuiltin(AS3Builtin_frameConstructed)) {
evtId = EventId::Event_FrameConstructed;
pImpl->Flags |= EventDispatcherImpl::Flag_FrameConstructed; }
else if (evtType == sm.GetBuiltin(AS3Builtin_exitFrame)) {
evtId = EventId::Event_ExitFrame;
pImpl->Flags |= EventDispatcherImpl::Flag_ExitFrame; }
else if (evtType == sm.GetBuiltin(AS3Builtin_activate)) {
evtId = EventId::Event_Activate;
pImpl->Flags |= EventDispatcherImpl::Flag_Activate; }
else if (evtType == sm.GetBuiltin(AS3Builtin_deactivate)) {
evtId = EventId::Event_Deactivate;
pImpl->Flags |= EventDispatcherImpl::Flag_Deactivate; }
else if (evtType == sm.GetBuiltin(AS3Builtin_render)) {
evtId = EventId::Event_Render;
pImpl->Flags |= EventDispatcherImpl::Flag_Render; }
else if (evtType == sm.GetBuiltin(AS3Builtin_resize)) {
evtId = EventId::Event_Resize;
pImpl->Flags |= EventDispatcherImpl::Flag_Resize; }
if (evtId != EventId::Event_End) {
if (plistenersArr->GetSize() == 0) {
BuiltinTraitsType btt = GetTraitsType();
if (btt >= Traits_DisplayObject_Begin && btt <= Traits_DisplayObject_End && GetTraits().IsInstanceTraits()) {
fl_display::DisplayObject* dobj = static_cast<fl_display::DisplayObject*>(this);
vm.GetMovieRoot()->AddToEventChain(evtId, dobj->pDispObj); } } } else {
if (sm.GetBuiltin(AS3Builtin_mouseDown) == evtType ||
sm.GetBuiltin(AS3Builtin_mouseUp) == evtType ||
sm.GetBuiltin(AS3Builtin_click) == evtType ||
sm.GetBuiltin(AS3Builtin_doubleClick) == evtType ||
sm.GetBuiltin(AS3Builtin_mouseOver) == evtType ||
sm.GetBuiltin(AS3Builtin_mouseOut) == evtType ||
sm.GetBuiltin(AS3Builtin_rollOver) == evtType ||
sm.GetBuiltin(AS3Builtin_rollOut) == evtType) { if (useCapture) {
if (pImpl->CaptureButtonHandlersCnt < 255)
++pImpl->CaptureButtonHandlersCnt; } else {
if (pImpl->ButtonHandlersCnt < 255)
++pImpl->ButtonHandlersCnt; } } }
plistenersArr->InsertAt(i, Listener(priority, listener));
if (useWeakReference)
(*plistenersArr)[i].mFunction.MakeWeakRef(); } } }} }}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_addEventListener

// @f4 0x1422260f0  Scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.cpp:59
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_clone_SPtr {
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::clone
// src: PDB 1.10.155


namespace Scaleform { namespace GFx { namespace AS3 {

// Reference-counted base of the engine's GC objects.  The count sits at
// offset 0x20 and the low 22 bits hold the number of owners; the flags in
// the upper bits are left alone by a release.
template <int Stat>
class RefCountBaseGC
{
public:
    RefCountBaseGC() : RefCount(0) {}

    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();

    void*    pHeap;
    void*    pAllocator;
    uint32_t StatId;
    uint32_t Flags;

    mutable uint32_t RefCount;
};

// Smart pointer that keeps an AS3 object alive.  A pointer with bit 0 set
// points at a static object and is not reference counted.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    ~SPtr()
    {
        if (pObject && (reinterpret_cast<uintptr_t>(pObject) & 1) == 0)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    SPtr<T>& SetPtr(T* p);

private:
    T* pObject;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 {

// The shared base of the ActionScript object instances.
class AS3Object : public RefCountBaseGC<328>
{
public:
    virtual ~AS3Object();
    virtual void GetClass() const = 0;
    virtual void GetBaseClass() const = 0;
    virtual bool IsInstanceOf(const AS3Object* rhs) const = 0;
    virtual void GetObjectType() const = 0;
    virtual void SetObjectType(unsigned int type) = 0;
    virtual void ToString() const = 0;
    virtual void ToNumber() const = 0;
    virtual void ToBoolean() const = 0;
    virtual void ToPrimitive() const = 0;
    virtual void GetProperty(unsigned int index) const = 0;
    virtual void SetProperty(unsigned int index) = 0;
    virtual void DeleteProperty(unsigned int index) = 0;
    virtual bool HasProperty(unsigned int index) const = 0;
    virtual void Call(unsigned int argc) = 0;
    virtual void Construct(unsigned int argc) = 0;
    virtual void GetSlot(unsigned int index) const = 0;
    virtual void SetSlot(unsigned int index) = 0;
    virtual void GetVtable() const = 0;
    virtual void Resolve(unsigned int index) const = 0;
    virtual void GetNamespace() const = 0;
    virtual void Coerce() const = 0;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

class Event : public AS3Object
{
public:
    virtual ~Event();

    // Returns a fresh event object of this event's runtime type.
    virtual SPtr<Event> CreateCopy() const;
};

class AppLifecycleEvent : public Event
{
public:
    void clone(SPtr<Event>& result) const;
};

}}}}}

void Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::clone(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>& result) const
{
    result.SetPtr(this->CreateCopy().GetPtr());
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_clone_SPtr

// @f4 0x142226140  Scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.cpp:82
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_clone_AS3_Obj_Events_All {
// Scaleform GFx AS3 event clone.
// src: PDB 1.10.155 0x142226140


namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Instances
{
namespace fl_events
{
class Event;
}
}

// Base of every AS3 instance: reference count with a tag bit.
template <unsigned int Stat>
class RefCountBaseGC
{
public:
    virtual void Destroy();

    void AddRef() const;

    void Release() const
    {
        if ((reinterpret_cast<uintptr_t>(this) & 1) == 0)
        {
            if ((RefCount & 0x3FFFFF) != 0)
            {
                --RefCount;
                ReleaseInternal();
            }
        }
    }

private:
    void ReleaseInternal() const;

    void* pHeap;
    void* pGCNext;
    void* pGCInfo;
    mutable unsigned int RefCount;
};

// Smart pointer with a tagged pointer and an intrusive count.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    SPtr& operator=(const SPtr& src) { return SetPtr(src.pObject); }

    SPtr& SetPtr(T* p);

    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

namespace Instances
{
namespace fl_events
{

class Event : public RefCountBaseGC<328>
{
public:
    virtual void GetType();
    virtual void GetBubbles();
    virtual void GetCancelable();
    virtual void GetTarget();
    virtual void GetCurrentTarget();
    virtual void GetEventPhase();
    virtual void StopPropagation();
    virtual void StopImmediatePropagation();
    virtual void PreventDefault();
    virtual void IsDefaultPrevented();
    virtual void GetText();
    virtual void GetId();
    virtual void GetKeyCode();
    virtual void GetCharCode();
    virtual void GetKeyLocation();
    virtual void GetCtrlKey();
    virtual void GetShiftKey();
    virtual void GetAltKey();
    virtual void GetRelatedObject();
    virtual void GetDelta();
    virtual void GetLocalX();

    virtual SPtr<Event> Clone() const;
};

class ErrorEvent : public Event
{
public:
    SPtr<Event> clone() const;
};

SPtr<Event> ErrorEvent::clone() const
{
    SPtr<Event> result;
    result = this->Clone();
    return result;
}

} // namespace fl_events
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_clone_AS3_Obj_Events_All

// @f4 0x1422261a0  Scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.cpp:57
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_clone_SPtr {
// src: PC_PDB_2019 0x1422261a0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct Event {
	char pad[0x20];
	unsigned int RefCount;

	void Release()
	{
		if (RefCount & 0x3fffff) {
			RefCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	Event *pObject;
};

struct TempSPtr {
	Event *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class ErrorEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
public:
    void clone(SPtrStub *result);
};

void ErrorEvent::clone(SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_clone_SPtr

// @f4 0x1422261f0  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:115
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_clone {
// src: PC_PDB_2019 0x1422261f0
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
public:
    void AddRef() const
    {
        ++RefCount;
        RefCount &= 0x8FBFFFFF;
    }
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
public:
    virtual void V0();
    char pad[0x18];
    mutable unsigned int RefCount; // 0x20
};

template <class T> class SPtr
{
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (T*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
        }
    }
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
            {
                if ((unsigned __int64)pObject & 1)
                    pObject = (T*)((unsigned __int64)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event : public RefCountBaseGC<328>
{
public:
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21();
    virtual SPtr<Event> Clone() const; // slot 22 (+0xb0)
    void clone(SPtr<Event>& result);
};

void Event::clone(SPtr<Event>& result)
{
    SPtr<Event> e = Clone();
    result = e;
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_clone

// @f4 0x142226290  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:158
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142226290
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class FocusEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_clone_AS3_Obj_Events_All(FocusEvent *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
	return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_clone_AS3_Obj_Events_All

// @f4 0x1422262f0  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:124
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_clone_SPtr {
// src: PC_PDB_2019 0x1422262f0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct Event {
	char pad[0x20];
	unsigned int RefCount;

	void Release()
	{
		if (RefCount & 0x3fffff) {
			RefCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	Event *pObject;
};

struct TempSPtr {
	Event *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class FocusEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
public:
    void clone(SPtrStub *result);
};

void FocusEvent::clone(SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_clone_SPtr

// @f4 0x142226420  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:282
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142226420
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class GestureEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_clone_AS3_Obj_Events_All(GestureEvent *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
	return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_clone_AS3_Obj_Events_All

// @f4 0x142226480  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:239
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_clone_SPtr {
// src: PC_PDB_2019 0x142226480
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct Event {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	Event *pObject;
};

struct TempSPtr {
	Event *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class GestureEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
public:
    void clone(SPtrStub *result);
};

void GestureEvent::clone(SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_clone_SPtr

// @f4 0x1422264f0  Scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.cpp:92
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x1422264f0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class IOErrorEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_clone_AS3_Obj_Events_All(IOErrorEvent *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
	return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_clone_AS3_Obj_Events_All

// @f4 0x142226550  Scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.cpp:68
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_clone_SPtr {
// src: PC_PDB_2019 0x142226550
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct Event {
	char pad[0x20];
	unsigned int RefCount;

	void Release()
	{
		if (RefCount & 0x3fffff) {
			RefCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	Event *pObject;
};

struct TempSPtr {
	Event *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class IOErrorEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
public:
    void clone(SPtrStub *result);
};

void IOErrorEvent::clone(SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_clone_SPtr

// @f4 0x1422265a0  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:235
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x1422265a0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class KeyboardEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_clone_AS3_Obj_Events_All(KeyboardEvent *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
	return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_clone_AS3_Obj_Events_All

// @f4 0x142226600  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:196
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_clone_SPtr {
// src: PC_PDB_2019 0x142226600
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct Event {
	char pad[0x20];
	unsigned int RefCount;

	void Release()
	{
		if (RefCount & 0x3fffff) {
			RefCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	Event *pObject;
};

struct TempSPtr {
	Event *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class KeyboardEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
public:
    void clone(SPtrStub *result);
};

void KeyboardEvent::clone(SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_clone_SPtr

// @f4 0x142226650  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:344
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142226650
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class MouseEvent {
public:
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
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clone_AS3_Obj_Events_All(MouseEvent *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
	return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clone_AS3_Obj_Events_All

// @f4 0x1422266b0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:295
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clone_SPtr {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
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
    SPtr() : pObject(0) {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject && (reinterpret_cast<uintptr_t>(pObject) & 1) == 0)
            pObject->Release();
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    SPtr& operator=(const SPtr& o) { return SetPtr(o.pObject); }
    SPtr& SetPtr(T* p);
    T* GetPtr() const { return pObject; }
    T* pObject;
};
namespace Instances { namespace fl_events {
class Event : public Object {
public:
    virtual SPtr<Event> Clone() const;   // b0
};
class MouseEvent : public Event {
public:
    void clone(SPtr<Event>& result);
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_events;

// src: PC_PDB_2019 0x1422266b0
void MouseEvent::clone(SPtr<Event>& result) {
    result = Clone();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clone_SPtr

// @f4 0x142226700  Scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.cpp:105
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142226700
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class NetStatusEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_clone_AS3_Obj_Events_All(NetStatusEvent *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
	return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_clone_AS3_Obj_Events_All

// @f4 0x142226760  Scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.cpp:80
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_clone_SPtr {
// src: PC_PDB_2019 0x142226760
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct Event {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	Event *pObject;
};

struct TempSPtr {
	Event *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class NetStatusEvent {
public:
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
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
public:
    void clone(SPtrStub *result);
};

void NetStatusEvent::clone(SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_clone_SPtr

// @f4 0x1422267b0  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:148
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x1422267b0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class PressAndTapGestureEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_clone_AS3_Obj_Events_All(PressAndTapGestureEvent *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
	return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_clone_AS3_Obj_Events_All

// @f4 0x142226810  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:111
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_clone_SPtr {
// src: PC_PDB_2019 0x142226810
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct Event {
	char pad[0x20];
	unsigned int RefCount;

	void Release()
	{
		if (RefCount & 0x3fffff) {
			RefCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	Event *pObject;
};

struct TempSPtr {
	Event *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class PressAndTapGestureEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
public:
    void clone(SPtrStub *result);
};

void PressAndTapGestureEvent::clone(SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_clone_SPtr

// @f4 0x142226860  Scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.cpp:113
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_clone_AS3_Obj_Events_All {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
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
    SPtr() : pObject(0) {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject && (reinterpret_cast<uintptr_t>(pObject) & 1) == 0)
            pObject->Release();
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    SPtr& operator=(const SPtr& o) { return SetPtr(o.pObject); }
    SPtr& SetPtr(T* p);
    T* GetPtr() const { return pObject; }
    T* pObject;
};
namespace Instances { namespace fl_events {
class Event : public Object {
public:
    virtual SPtr<Event> Clone() const;   // b0
};
class ProgressEvent : public Event {
public:
    SPtr<Event> clone();
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_events;

// src: PC_PDB_2019 0x142226860
SPtr<Event> ProgressEvent::clone() {
    SPtr<Event> r;
    r = Clone();
    return r;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_clone_AS3_Obj_Events_All

// @f4 0x1422268c0  Scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.cpp:86
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_clone_SPtr {
// src: PC_PDB_2019 0x1422268c0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct Event {
	char pad[0x20];
	unsigned int RefCount;

	void Release()
	{
		if (RefCount & 0x3fffff) {
			RefCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	Event *pObject;
};

struct TempSPtr {
	Event *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class ProgressEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
public:
    void clone(SPtrStub *result);
};

void ProgressEvent::clone(SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_clone_SPtr

// @f4 0x142226910  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.cpp:96
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142226910
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class StageOrientationEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_clone_AS3_Obj_Events_All(StageOrientationEvent *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
	return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_clone_AS3_Obj_Events_All

// @f4 0x142226970  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.cpp:69
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_clone_SPtr {
// src: PC_PDB_2019 0x142226970
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct Event {
	char pad[0x20];
	unsigned int RefCount;

	void Release()
	{
		if (RefCount & 0x3fffff) {
			RefCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	Event *pObject;
};

struct TempSPtr {
	Event *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class StageOrientationEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
public:
    void clone(SPtrStub *result);
};

void StageOrientationEvent::clone(SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_clone_SPtr

// @f4 0x1422269c0  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:115
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x1422269c0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class StatusEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_clone_AS3_Obj_Events_All(StatusEvent *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
	return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_clone_AS3_Obj_Events_All

// @f4 0x142226a70  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.cpp:94
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142226a70
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class TextEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *Scaleform_GFx_AS3_Instances_fl_events_TextEvent_clone_AS3_Obj_Events_All(TextEvent *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
	return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_clone_AS3_Obj_Events_All

// @f4 0x142226ad0  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.cpp:68
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_clone_SPtr {
// src: PC_PDB_2019 0x142226ad0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *object) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void *sptr, void *object) throw();

struct Event {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	Event *pObject;
};

struct TempSPtr {
	Event *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class TextEvent {
public:
	virtual void ForEachChild_GC();
	virtual void Slot1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual void GetEventName();
	virtual void GetEventClass();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
public:
    void clone(SPtrStub *result);
};

void TextEvent::clone(SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = MakeEvent(&temp);
	Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, made->pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_clone_SPtr

// @f4 0x142226f30  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:233
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dispatchEvent {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.cpp:232 (EventDispatcher::dispatchEvent);
//      Src/GFx/AS3/AS3_Value.h, AS3_GC.h, Abc/AS3_Abc_Type.h (SPtr), AS3_Object.h (Multiname), AS3_Traits.h, AS3_VM.h,
//      Src/GFx/GFx_ASString.h, Obj/Events/AS3_Obj_Events_Event.h
// src: PC_PDB_2019 0x142226f30
namespace Scaleform {
typedef unsigned long    UInt32;
typedef unsigned __int64 UPInt;
typedef __int64          SPInt;

template <class T>
class Pickable
{
    T* pV;
public:
    T* GetPtr() const { return pV; }
};

extern "C" UPInt strlen(const char* str);
inline UPInt SFstrlen(const char* str) { return strlen(str); }

namespace GFx {

class ASStringManager;
struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pNextAlloc;
    int              RefCount;
    UInt32           HashFlags;
    UInt32           Size;
    void AddRef()  { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
    ASString CreateConstString(const char* pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
};

class DisplayObject;

namespace AS3 {

class VM;
class Traits;
class Object;
namespace ClassTraits { class Traits; }
namespace Instances { namespace fl { class Namespace; } }

// Memory stat id of the AS3 heap objects (StatMV_ActionScript_Mem; 0x148 in the game's decorated names)
enum { StatMV_ActionScript_Mem = 0x148 };

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:66
template <int Stat = StatMV_ActionScript_Mem>
class RefCountBaseGC
{
    template <typename T> friend class SPtr;
    enum
    {
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount      = 0x03FFFFF,
        Mask_State         = 0x7,
        Shift_State        = 28,
        State_InUse        = 0
    };
public:
    virtual ~RefCountBaseGC() {}
private:
    UPInt          pRCCRaw;
    const void*    pNext;
    const void*    pPrev;
    mutable UInt32 RefCount;

    void SetState(UInt32 c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) | ((c & Mask_State) << Shift_State);
    }
    void AddRef() const
    {
        ++RefCount;
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    void ReleaseInternal() const;
    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Type.h:134
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;

    SPtr(ObjType* v = 0) : pObject(v) { AddRef(); }
    ~SPtr() { Release(); }

    SelfType& operator =(const SelfType& other) { return Set(other); }
    SelfType& operator =(ObjType* p) { return SetPtr(p); }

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
    ObjType& operator*() const  { return *pObject; }
    operator ObjType*() const   { return pObject; }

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

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h:250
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
        kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    Value() : Flags(kUndefined) {}
    Value(const ASString& v);
    ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    bool IsWeakRef() const   { return (Flags & weakRefMask) != 0; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    Object* GetObject() const { return value.VObj; }

private:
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

    class WeakProxy;
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    struct VU
    {
        Object* VObj;
        void*   VSecond;
    };

    UInt32 Flags;
    Extra  Bonus;
    VU     value;
};

// Q14: Value::Value(Object*) is called by address; the kit binds no name for 0x142065d50.
Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h:97
class Multiname
{
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name);
private:
    UInt32                   Kind;
    SPtr<RefCountBaseGC<> >  Obj;
    Value                    Name;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h (CheckResult)
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h:401
class Traits
{
public:
    enum { IsAbcObjectMask = 0x10, IsClassMask = 0x20 };
    UPInt  Unknown00[14];   // +0x00 (fields this function does not use)
    SPInt  Flags;           // +0x70
    int    TraitsType;      // +0x78
    VM*    pVM;             // +0x80

    bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
    bool IsAbcObject() const      { return (Flags & IsAbcObjectMask) != 0; }
    bool IsUserDefined() const    { return IsAbcObject(); }
    int  GetTraitsType() const    { return TraitsType; }
    VM&  GetVM() const            { return *pVM; }
};

enum BuiltinTraitsType
{
    Traits_DisplayObject_Begin = 0x11,
    Traits_DisplayObject_End   = 0x1d
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h
class Object : public RefCountBaseGC<>
{
public:
    virtual void        VirtualSlot01();
    virtual void        VirtualSlot02();
    virtual void        VirtualSlot03();
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    Traits& GetTraits() const    { return *pTraits; }
    VM&     GetVM() const        { return pTraits->GetVM(); }
    int     GetTraitsType() const { return GetTraits().GetTraitsType(); }

    SPtr<Traits> pTraits;       // +0x28
    UPInt        Unknown30[2];  // +0x30 (fields this function does not use)
};

namespace ClassTraits {
class Traits : public AS3::Traits
{
};
}

class Class : public Object
{
public:
    ClassTraits::Traits& GetClassTraits() const { return static_cast<ClassTraits::Traits&>(GetTraits()); }
};

class StringManager
{
public:
    UPInt            Unknown00[65];    // +0x000 builtin strings (unused here)
    ASStringManager* pStringManager;   // +0x208
    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h
class VM
{
public:
    enum ErrorID
    {
        eConvertNullToObjectError = 1009,
        eNullPointerError         = 2007
    };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
    private:
        ErrorID  ID;
        ASString Message;
    };

    // The kit binds the game's VM::ThrowTypeError as ThrowUninitializedError (shifted map names).
    void ThrowUninitializedError(const Error& e);
    void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }
    bool IsOfType(const Value& v, const ClassTraits::Traits& ctr) const;

    StringManager& GetStringManager() const { return *StringManagerRef; }
    bool IsException() const { return HandleException; }
    Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc,
                               const Value* argv, bool discard_result = false);
public:
    UPInt                               Unknown00[2];
    StringManager*                      StringManagerRef;   // +0x10
    UPInt                               Unknown18[18];
    bool                                HandleException;    // +0xa8
    UPInt                               UnknownB0[31];
    SPtr<Instances::fl::Namespace>      PublicNamespace;    // +0x1a8
};

class ASVM : public VM
{
public:
    UPInt       Unknown1B0[43];
    SPtr<Class> EventClass;     // +0x308
};

namespace Instances {
namespace fl {
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Object.h
class Object : public AS3::Object
{
};
}

namespace fl_events {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Events/AS3_Obj_Events_Event.h:66
class Event : public Instances::fl::Object
{
public:
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual SPtr<Event> Clone() const;

    bool IsDefaultPrevented() const { return DefaultPrevented; }
    bool NeedsCloning() const;

    ASString      Type;
    SPtr<Object>  CurrentTarget;
    SPtr<Object>  Target;
    unsigned      Phase;
    bool          Bubbles             :1;
    bool          Cancelable          :1;
    bool          DefaultPrevented    :1;
    bool          PropagationStopped  :1;
    bool          ImmPropagationStopped :1;
    bool          WasDispatched       :1;
};

}}

namespace Instances {
namespace fl_display { class DisplayObject; }
namespace fl_events {

class EventDispatcher : public Instances::fl::Object
{
public:
    void dispatchEvent(bool& result, Event* event);
protected:
    void DoDispatchEvent(Event* evt, GFx::DisplayObject* dispObj);
    UPInt Unknown40[3];   // +0x40 VMRef, pImpl (unused here)
};

}

namespace fl_display {
class DisplayObject : public fl_events::EventDispatcher
{
public:
    UPInt               Unknown58;  // +0x58 (field this function does not use)
    GFx::DisplayObject* pDispObj;   // +0x60
};
}

namespace fl_events {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.cpp:232
void EventDispatcher::dispatchEvent(bool& result, Instances::fl_events::Event* event)
{
    if (!event)
    {
        GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
        return;
    }

    SPtr<Instances::fl_events::Event> newEvent;

    if (event->NeedsCloning())
    {
        if (event->GetTraits().IsUserDefined())
        {
            Value _this = Scaleform_GFx_AS3_Value_ctor_Object(event);
            Value result;
            Value cloneMethod;
            Multiname cloneMethodName(GetVM().GetPublicNamespace(), GetVM().GetStringManager().CreateConstString("clone"));
            if (event->GetProperty(cloneMethodName, cloneMethod))
            {
                GetVM().ExecuteUnsafe(cloneMethod, _this, result, 0, 0);
                if (GetVM().IsException())
                    return;
                ASVM& vm = static_cast<ASVM&>(GetVM());
                if (result.IsObject() && GetVM().IsOfType(result, vm.EventClass->GetClassTraits()))
                {
                    newEvent = static_cast<Instances::fl_events::Event*>(result.GetObject());
                }
            }
        }
        else
        {
            newEvent = event->Clone();
        }
    }
    else
        newEvent = event;
    if (!newEvent)
    {
        Value v(GetVM().GetStringManager().CreateConstString("event"));
        GetVM().ThrowUninitializedError(VM::Error(VM::eNullPointerError, GetVM()));
        return;
    }
    newEvent->Target = this;
    int tt = GetTraitsType();
    if (tt >= Traits_DisplayObject_Begin && tt <= Traits_DisplayObject_End && GetTraits().IsInstanceTraits())
    {
        Instances::fl_display::DisplayObject* dobj = static_cast<Instances::fl_display::DisplayObject*>(this);
        DoDispatchEvent(newEvent, dobj->pDispObj);
    }
    else
        DoDispatchEvent(newEvent, 0);

    result = !newEvent->IsDefaultPrevented();
}

}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dispatchEvent

// @f4 0x1422278c0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:302
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_hasEventListener {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }

        SPInt NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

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
                    return index;
                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;
                e = &E(index);
            }
            return -1;
        }

        template <class K>
        SPInt findIndexAlt(const K& key) const
        {
            if (!pTable)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        const C* GetAlt(const K& key) const
        {
            SPInt index = findIndexAlt(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }

        TableType* pTable;
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
            UPInt operator()(const HashNode& data) const { return HashF()(data.First); }
        };
        struct NodeAltHashF
        {
            template <class K>
            UPInt operator()(const K& data) const { return HashF()(data); }
        };

        template <class K>
        bool operator==(const K& key) const { return First == key; }

        C First;
        U Second;
    };

    template <class C, class U, class HashF>
    class HashLH
    {
    public:
        typedef HashNode<C, U, HashF> NodeType;
        typedef HashSetBase<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, HashsetNodeEntry<NodeType, typename NodeType::NodeHashF> > ContainerType;

        const U* Get(const C& key) const
        {
            const NodeType* p = mHash.GetAlt(key);
            if (p)
                return &p->Second;
            return 0;
        }

        ContainerType mHash;
    };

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

            const char* pData;
            void* pManager;
            void* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& str) const { return pNode == str.pNode; }
            UPInt GetHash() const { return pNode->HashFlags; }

            ASStringNode* pNode;
        };

        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.GetHash(); }
        };

        namespace AS3
        {
            class VM;
            class Traits;

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_events
                {
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        template <class T>
                        class ArrayLH
                        {
                        public:
                            UPInt GetSize() const { return Size; }

                            T* Data;
                            UPInt Size;
                            UPInt Policy;
                        };

                        typedef ArrayLH<void*> ListenerArr;
                        typedef HashLH<ASString, ListenerArr*, ASStringHashFunctor> ListenersHash;

                        struct EventDispatcherImpl
                        {
                            ListenersHash CaptureListeners;
                            ListenersHash Listeners;
                        };

                        bool HasEventHandler(const ASString& type, bool useCapture) const
                        {
                            if (!pImpl)
                                return false;
                            const ListenersHash& hash = useCapture ? pImpl->CaptureListeners : pImpl->Listeners;
                            ListenerArr* const* parr = hash.Get(type);
                            return parr && *parr && (*parr)->GetSize() > 0;
                        }
                        void hasEventListener(bool& result, const ASString& type);

                        VM* VMRef;
                        EventDispatcherImpl* pImpl;
                    };

                    // src: PC_PDB_2019 0x1422278c0
                    void EventDispatcher::hasEventListener(bool& result, const ASString& type)
                    {
                        result = HasEventHandler(ASString(type), false);
                        if (!result)
                            result = HasEventHandler(ASString(type), true);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_hasEventListener

// @f4 0x142227c70  Scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.cpp:64
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_infoSet {
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* self);
extern void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
namespace Scaleform { namespace GFx {
struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};
class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char*);
};
class ASString {
    ASStringNode* pNode;
public:
    ASString(ASStringManager& manager, const char* name) : pNode(manager.CreateStringNode(name)) { ++pNode->RefCount; }
    ~ASString() { ASStringNode* node = pNode; if (!--node->RefCount) Scaleform_GFx_ASStringNode_ReleaseNode(node); }
};
namespace AS3 {
class CheckResult {
    bool Result;
public:
    CheckResult(bool b) : Result(b) {}
    operator bool() const { return Result; }
};
class Object;
extern void Scaleform_GFx_AS3_Value_ctor_ASString(void*, const ASString&);
class Value {
public:
    unsigned long Flags;
    void* Bonus;
    union { Object* object; void* words[2]; } value;
    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& name) { Scaleform_GFx_AS3_Value_ctor_ASString(this,name); }
    CheckResult Convert2String(ASString&) const;
    ~Value() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};
template<int Stat> class RefCountBaseGC {
    void* links[4];
    mutable unsigned RefCount;
    void ReleaseInternal() const;
public:
    void Release() const {
        if (RefCount & 0x3fffff) { --RefCount; ReleaseInternal(); }
    }
};
template<class T> struct SPtr {
    T* pObject;
    ~SPtr() {
        if (pObject) {
            uintptr_t addr = reinterpret_cast<uintptr_t>(pObject);
            if (addr & 1) pObject = reinterpret_cast<T*>(addr - 1);
            else pObject->Release();
        }
    }
};
namespace Instances { namespace fl { class Namespace; } }
class Multiname {
    unsigned Kind;
    SPtr<RefCountBaseGC<328> > Obj;
    Value Name;
public:
    Multiname(Instances::fl::Namespace&, const Value&);
};
class Object {
public:
    virtual ~Object();
    virtual void AddRef();
    virtual void Release();
    virtual void SetProperty();
    virtual CheckResult GetProperty(const Multiname&, Value&);
};
struct StringManager { void* builtins[65]; ASStringManager* pStringManager; };
struct VM {
    void* runtimeHeader[2];
    StringManager& strings;
    char vmState[400];
    Instances::fl::Namespace* publicNamespace;
};
struct Traits { char traitState[128]; VM* pVM; };
namespace Instances { namespace fl_events {
class NetStatusEvent {
    char objectState[40];
    Traits* pTraits;
    char eventState[48];
    ASString Code, Level;
public:
    void infoSet(const Value& result, const Value& value);
};
// src: PC_PDB_2019 0x142227c70
void NetStatusEvent::infoSet(const Value& result, const Value& value)
{
    Object* object = value.value.object;
    StringManager& strings = pTraits->pVM->strings;
    Multiname mnCode(*pTraits->pVM->publicNamespace, Value(ASString(*strings.pStringManager, "code")));
    Multiname mnLevel(*pTraits->pVM->publicNamespace, Value(ASString(*strings.pStringManager, "level")));
    Value prop;
    if (object->GetProperty(mnCode, prop)) prop.Convert2String(Code);
    if (object->GetProperty(mnLevel, prop)) prop.Convert2String(Level);
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_infoSet
