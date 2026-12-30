// Functions of Scaleform/gfx/as3/obj/system/as3_obj_system_capabilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <cstring>
#include "shared/MemberFnPtr.h"
#include "shared/ThunkInfo.h"

// @f4 0x1422a6ea0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_system_ApplicationDomain {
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

namespace Instances { namespace fl_system {
class ApplicationDomain : public AS3::Instances::fl::Object
{
};
}}

namespace Classes { namespace fl_system {
class ApplicationDomain : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::ApplicationDomain::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_ApplicationDomain)(SPtr<Instances::fl_system::ApplicationDomain>& result);

// src: PC_PDB_2019 0x1422a6ea0
template <>
void ThunkFunc0<Classes::fl_system::ApplicationDomain, 0, SPtr<Instances::fl_system::ApplicationDomain> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Classes::fl_system::ApplicationDomain* obj = static_cast<Classes::fl_system::ApplicationDomain*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_system::ApplicationDomain> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_ApplicationDomain)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_system_ApplicationDomain

// @f4 0x1422a6f50  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SecurityDomain {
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

namespace Instances { namespace fl_system {
class SecurityDomain : public AS3::Instances::fl::Object
{
};
}}

namespace Classes { namespace fl_system {
class SecurityDomain : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::SecurityDomain::*Scaleform_GFx_AS3_ThunkFunc0_Method_SecurityDomain)(SPtr<Instances::fl_system::SecurityDomain>& result);

// src: PC_PDB_2019 0x1422a6f50
template <>
void ThunkFunc0<Classes::fl_system::SecurityDomain, 0, SPtr<Instances::fl_system::SecurityDomain> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Classes::fl_system::SecurityDomain* obj = static_cast<Classes::fl_system::SecurityDomain*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_system::SecurityDomain> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_SecurityDomain)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SecurityDomain

// @f4 0x1422a7000  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_IME_0 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x1422a7000)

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
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_0;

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

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_IME_0(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_0.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_0.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_IME_0

// @f4 0x1422a7100  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IME_1 {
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

namespace Classes { namespace fl_system {
class IME : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::IME::*Scaleform_GFx_AS3_ThunkFunc0_Method_IME_1)(ASString& result);

// src: PC_PDB_2019 0x1422a7100
template <>
void ThunkFunc0<Classes::fl_system::IME, 1, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Classes::fl_system::IME* obj = static_cast<Classes::fl_system::IME*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_IME_1)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IME_1

// @f4 0x1422a7170  Scaleform/gfx/as3/obj/system/as3_obj_system_securitypanel.cpp:74
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_system_SecurityPanelCI;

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

namespace fl_system
{
class SecurityPanel;
}
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class SecurityPanel : public Traits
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

namespace fl_system
{
class SecurityPanel;
}
}

namespace Classes
{
namespace fl_system
{
class SecurityPanel
{
private:
    SecurityPanel(ClassTraits::Traits& traits);
    char data[0x88];

    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityPanel;
};
}
}

namespace ClassTraits
{
namespace fl_system
{
class SecurityPanel : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    SecurityPanel(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace ClassTraits
{
namespace fl_system
{
// src: PC_PDB_2019 0x1422a7170
Pickable<Traits> SecurityPanel::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(SecurityPanel), 0)) SecurityPanel(vm, Scaleform_GFx_AS3_fl_system_SecurityPanelCI));
    InstanceTraits::fl_system::SecurityPanel* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::SecurityPanel), 0))
            InstanceTraits::fl_system::SecurityPanel;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_system_SecurityPanelCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_system::SecurityPanel), 0)) Classes::fl_system::SecurityPanel(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_MakeClassTraits

// @f4 0x1422a7410  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_system_Capabilities {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_Capabilities)(bool& result);

// src: PC_PDB_2019 0x1422a7410
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 0, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_Capabilities)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_system_Capabilities

// @f4 0x1422a74a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_1 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_1)(bool& result);

// src: PC_PDB_2019 0x1422a74a0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 1, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_1)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_1

// @f4 0x1422a7510  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_IME_5 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x1422a7510)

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
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_5;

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

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_IME_5(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_5.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_5.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_IME_5

// @f4 0x1422a7700  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_Capabilities_2 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_2)(bool& result);

// src: PC_PDB_2019 0x1422a7700
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 2, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_2)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_Capabilities_2

// @f4 0x1422a7770  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_Capabilities_3 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_3)(bool& result);

// src: PC_PDB_2019 0x1422a7770
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_3)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_Capabilities_3

// @f4 0x1422a78d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_Capabilities_4 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_4)(bool& result);

// src: PC_PDB_2019 0x1422a78d0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 4, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_Capabilities_4

// @f4 0x1422a7940  Scaleform/gfx/as3/obj/system/as3_obj_system_imeconversionmode.cpp:76
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_system_IMEConversionModeCI;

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

namespace fl_system
{
class IMEConversionMode;
}
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class IMEConversionMode : public Traits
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

namespace fl_system
{
class IMEConversionMode;
}
}

namespace Classes
{
namespace fl_system
{
class IMEConversionMode
{
private:
    IMEConversionMode(ClassTraits::Traits& traits);
    char data[0x90];

    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::IMEConversionMode;
};
}
}

namespace ClassTraits
{
namespace fl_system
{
class IMEConversionMode : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    IMEConversionMode(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace ClassTraits
{
namespace fl_system
{
// src: PC_PDB_2019 0x1422a7940
Pickable<Traits> IMEConversionMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(IMEConversionMode), 0)) IMEConversionMode(vm, Scaleform_GFx_AS3_fl_system_IMEConversionModeCI));
    InstanceTraits::fl_system::IMEConversionMode* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::IMEConversionMode), 0))
            InstanceTraits::fl_system::IMEConversionMode;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_system_IMEConversionModeCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_system::IMEConversionMode), 0)) Classes::fl_system::IMEConversionMode(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_MakeClassTraits

// @f4 0x1422a7a20  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_5 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_5)(bool& result);

// src: PC_PDB_2019 0x1422a7a20
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 5, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_5

// @f4 0x1422a7a90  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_6 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_6)(bool& result);

// src: PC_PDB_2019 0x1422a7a90
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 6, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_6)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_6

// @f4 0x1422a7b00  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_7 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_7)(bool& result);

// src: PC_PDB_2019 0x1422a7b00
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 7, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_7)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_7

// @f4 0x1422a7b70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_8 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_8)(bool& result);

// src: PC_PDB_2019 0x1422a7b70
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 8, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_8)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_8

// @f4 0x1422a7be0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_9 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_9)(bool& result);

// src: PC_PDB_2019 0x1422a7be0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 9, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_9)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_9

// @f4 0x1422a7c50  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_10 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_10)(bool& result);

// src: PC_PDB_2019 0x1422a7c50
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 10, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_10)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_10

// @f4 0x1422a7cc0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_11 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_11)(bool& result);

// src: PC_PDB_2019 0x1422a7cc0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 11, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_11)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_11

// @f4 0x1422a7d30  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_12 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_12)(bool& result);

// src: PC_PDB_2019 0x1422a7d30
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 12, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_12)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_12

// @f4 0x1422a7dc0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_13 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_13)(bool& result);

// src: PC_PDB_2019 0x1422a7dc0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 13, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_13)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_13

// @f4 0x1422a7e30  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_System_1 {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_System_1;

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

// src: PC_PDB_2019 0x1422a7e30
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_System_1(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_System_1.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_System_1.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_System_1

// @f4 0x1422a7ea0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_14 {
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
namespace Classes { namespace fl_system {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Capabilities : public ObjectBase, public ArrayBase {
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
extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_14)(bool& result);   // Method

// src: PC_PDB_2019 0x1422a7ea0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 14, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    Classes::fl_system::Capabilities* self = static_cast<Classes::fl_system::Capabilities*>(obj.GetObject());
    UnboxArgV0<bool> args(vm, result);
    (self->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_14)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_14

// @f4 0x1422a7f80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_15 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_15)(ASString& result);

// src: PC_PDB_2019 0x1422a7f80
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 15, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_15)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_15

// @f4 0x1422a8100  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_16 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_16)(bool& result);

// src: PC_PDB_2019 0x1422a8100
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 16, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_16)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_16

// @f4 0x1422a8190  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_17 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_17)(ASString& result);

// src: PC_PDB_2019 0x1422a8190
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 17, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_17)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_17

// @f4 0x1422a8220  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_18 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_18)(ASString& result);

// src: PC_PDB_2019 0x1422a8220
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 18, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_18)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_18

// @f4 0x1422a8290  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_System_6 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x1422a8290)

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
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_6;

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

void Scaleform_GFx_AS3_ThunkFunc1_Func_System(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_6.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_6.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_System_6

// @f4 0x1422a8390  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_19 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_19)(double& result);

// src: PC_PDB_2019 0x1422a8390
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 19, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_19)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_19

// @f4 0x1422a8400  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_20 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_20)(ASString& result);

// src: PC_PDB_2019 0x1422a8400
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 20, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_20)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_20

// @f4 0x1422a8470  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_21 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_21)(ASString& result);

// src: PC_PDB_2019 0x1422a8470
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 21, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_21)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_21

// @f4 0x1422a84e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_22 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_22)(double& result);

// src: PC_PDB_2019 0x1422a84e0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 22, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_22)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_22

// @f4 0x1422a8550  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_23 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_23)(double& result);

// src: PC_PDB_2019 0x1422a8550
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 23, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_23)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_23

// @f4 0x1422a85c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_24 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_24)(double& result);

// src: PC_PDB_2019 0x1422a85c0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 24, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_24)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_24

// @f4 0x1422a8710  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_25 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_25)(ASString& result);

// src: PC_PDB_2019 0x1422a8710
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 25, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_25)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_25

// @f4 0x1422a8780  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_26 {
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

namespace Classes { namespace fl_system {
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_26)(ASString& result);

// src: PC_PDB_2019 0x1422a8780
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 26, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_26)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Capabilities_26

// @f4 0x1422a87f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_ApplicationDomain_0 {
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

namespace Instances { namespace fl_system {
class ApplicationDomain : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_system::ApplicationDomain::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_ApplicationDomain_0)(SPtr<Instances::fl_system::ApplicationDomain>& result);

// src: PC_PDB_2019 0x1422a87f0
template <>
void ThunkFunc0<Instances::fl_system::ApplicationDomain, 0, SPtr<Instances::fl_system::ApplicationDomain> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_system::ApplicationDomain* obj = static_cast<Instances::fl_system::ApplicationDomain*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_system::ApplicationDomain> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_ApplicationDomain_0)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_ApplicationDomain_0

// @f4 0x1422a88a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_ApplicationDomain_1 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x1422a88a0)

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
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_1;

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

void Scaleform_GFx_AS3_ThunkFunc1_Func_ApplicationDomain(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_1.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_1.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_ApplicationDomain_1

// @f4 0x1422a89a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_ApplicationDomain_2 {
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
namespace fl_system {
class ApplicationDomain;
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
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_2;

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

// src: PC_PDB_2019 0x1422a89a0
template <>
void ThunkFunc1<Instances::fl_system::ApplicationDomain, 2, bool, const ASString&>::Func(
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
        uint8_t* self = static_cast<uint8_t*>(pObj) + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_2.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_2.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_ApplicationDomain_2

// @f4 0x1422a8c10  Scaleform/gfx/as3/obj/system/as3_obj_system_ime.cpp:196
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IME_MakeClassTraits {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x68];
    uint64_t traitsFlags;
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace ClassTraits {
namespace fl_system {
class IME;
} // namespace fl_system
} // namespace ClassTraits

namespace ClassTraits {
namespace fl_events {
class EventDispatcher : public ClassTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace ClassTraits

namespace InstanceTraits {
namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);

public:
    uint8_t eventDispatcherData[0x70];
};
} // namespace fl_events
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo Scaleform_GFx_AS3_fl_system_IMECI;
extern void* Scaleform_GFx_AS3_ClassTraits_fl_system_IME_vftable[];
extern void* Scaleform_GFx_AS3_Classes_fl_system_IME_vftable[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Classes {
namespace fl_system {
// The class object of IME.
class IME : public Class {
public:
    IME(ClassTraits::Traits& traits) : Class(traits)
    {
        vtable = Scaleform_GFx_AS3_Classes_fl_system_IME_vftable;
    }
};
} // namespace fl_system
} // namespace Classes

namespace ClassTraits {
namespace fl_system {
// The class traits of IME.
class IME : public ClassTraits::fl_events::EventDispatcher {
public:
    IME(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_system_IME_vftable;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of IME.  src: PC_PDB_2019 0x1422a8c10
Pickable<Traits> IME::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) IME(vm, Scaleform_GFx_AS3_fl_system_IMECI));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_events::EventDispatcher(vm, Scaleform_GFx_AS3_fl_system_IMECI));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_system::IME(*ctr.pV);
    return ctr;
}
} // namespace fl_system
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IME_MakeClassTraits

// @f4 0x1422a8ee0  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_SecurityDomain {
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

namespace Instances { namespace fl_system {
class SecurityDomain : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422a8ee0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_system::SecurityDomain>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_system::SecurityDomain> from)
{
    to.AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_SecurityDomain

// @f4 0x1422aa310  Scaleform/gfx/as3/obj/system/as3_obj_system_applicationdomain.cpp:86
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_AS3Constructor {
// src: PC_PDB_2019 0x1422aa310
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
class VMAppDomain;
template<int Stat> class RefCountBaseGC {
    char collectorState[32];
    unsigned refs;
    void ReleaseInternal() const;
public:
    void AddRef() { refs = (refs + 1) & 0x8fbfffff; }
    void Release() { if (refs & 0x3fffff) { --refs; ReleaseInternal(); } }
};
template<class T> class SPtr {
    T* ptr;
    void Release() {
        if (ptr) {
            if (reinterpret_cast<uintptr_t>(ptr) & 1)
                ptr = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(ptr) - 1);
            else
                ptr->Release();
        }
    }
public:
    T* operator->() const { return ptr; }
    ~SPtr() { Release(); }
    SPtr& operator=(const SPtr& rhs) {
        if (&rhs != this) {
            if (rhs.ptr) rhs.ptr->AddRef();
            Release();
            ptr = rhs.ptr;
        }
        return *this;
    }
};
class VMAppDomain : public RefCountBaseGC<328> {
public:
    SPtr<VMAppDomain> AddNewChild(VM&);
};
class VM { public: VMAppDomain& GetFrameAppDomain() const; };
struct Traits { char state[128]; VM* vm; };
namespace Instances { namespace fl_system { class ApplicationDomain; } }
struct Value {
    unsigned flags;
    void* bonus;
    Instances::fl_system::ApplicationDomain* object;
    bool IsNullOrUndefined() const {
        unsigned kind = flags & 31;
        return !kind || (((kind >= 12 && kind <= 15) || kind == 10) && !object);
    }
};
namespace Instances { namespace fl_system {
class ApplicationDomain {
    char objectBase[32];
    Traits* traits;
    char instanceState[16];
    SPtr<VMAppDomain> domain;
public:
    virtual void AS3Constructor(unsigned argc, const Value* argv);
};
void ApplicationDomain::AS3Constructor(unsigned argc, const Value* argv) {
    VM& vm = *traits->vm;
    if (argc && !argv->IsNullOrUndefined())
        domain = argv->object->domain->AddNewChild(vm);
    else
        domain = vm.GetFrameAppDomain().AddNewChild(vm);
}
} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_AS3Constructor

// @f4 0x1422aa410  Scaleform/gfx/as3/obj/system/as3_obj_system_loadercontext.cpp:49
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_AS3Constructor {
// ApplicationDomain vftable (no symbol-map name)
extern const void* const Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
                    RefCount &= ~0x70400000;
                }
                void Release()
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
                virtual ~RefCountBaseGC();

                void* unk08[3];
                unsigned RefCount;
            };

            template <class T>
            class Pickable
            {
            public:
                explicit Pickable(T* p) : pV(p) {}
                T* GetPtr() const { return pV; }

                T* pV;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }
                SPtr(const Pickable<T>& v) : pObject(v.GetPtr()) {}
                ~SPtr()
                {
                    if (pObject && !((UPInt)pObject & 1))
                        pObject->Release();
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class VMAppDomain : public RefCountBaseGC<328>
            {
            };

            class VM
            {
            public:
                VMAppDomain& GetFrameAppDomain() const;
            };

            class Traits
            {
            public:
                void* Alloc() const;

                char unk00[0x80];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            class Object : public RefCountBaseGC<328>
            {
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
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
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                bool AsBool() const { return value.VBool; }
                Object* GetObject() const { return (Object*)value.VS.p1; }

                unsigned long Flags;
                void* Bonus;
                union VU
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    bool VBool;
                } value;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);

                    public:
                        InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                        VM& GetVM() const { return *pTraits->pVM; }

                        InstanceTraits::Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_system
                {
                    // the ApplicationDomain vftable has no symbol-map name: stored by hand
                    class __declspec(novtable) ApplicationDomain : public fl::Object
                    {
                    public:
                        __forceinline ApplicationDomain(InstanceTraits::Traits& t)
                            : fl::Object(t), VMDomain((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable, &GetVM().GetFrameAppDomain()))
                        {
                        }

                        SPtr<VMAppDomain> VMDomain;
                    };

                    class LoaderContext : public fl::Object
                    {
                    public:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        SPtr<fl::Object> securityDomain;
                        SPtr<ApplicationDomain> applicationDomain;
                        bool checkPolicyFile;
                    };

                    // src: PC_PDB_2019 0x1422aa410
                    void LoaderContext::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        if (argc > 0 && !argv[0].IsNullOrUndefined())
                            checkPolicyFile = argv[0].AsBool();
                        if (argc > 1 && !argv[1].IsNullOrUndefined())
                        {
                            ApplicationDomain* parentDomain = static_cast<ApplicationDomain*>(argv[1].GetObject());
                            InstanceTraits::Traits& itr = parentDomain->GetInstanceTraits();
                            applicationDomain = SPtr<ApplicationDomain>(Pickable<ApplicationDomain>(new (itr.Alloc()) ApplicationDomain(itr)));
                            applicationDomain->VMDomain.SetPtr(parentDomain->VMDomain.pObject);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_AS3Constructor

// @f4 0x1422aaab0  Scaleform/gfx/as3/obj/system/as3_obj_system_ime.cpp:42
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_conversionModeSet {
namespace Scaleform
{
class RefCountVImpl
{
public:
    void Release();
    virtual void vfn00() = 0;
    virtual void vfn01() = 0;
    virtual void vfn02() = 0;
    virtual void vfn03() = 0;
    virtual void vfn04() = 0;
    virtual void vfn05() = 0;
};

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr(T* apObject) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
        {
            pObject->Release();
        }
    }

    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }
};

class IMEManagerBase : public RefCountVImpl
{
public:
    virtual void SetConversionMode(unsigned int mode) = 0;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;
    bool operator==(const char* apStr) const
    {
        return std::strcmp(pNode->pData, apStr) == 0;
    }
};

class ASString : public ASConstString
{
};

class StateBag
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual IMEManagerBase* GetStateAddRef(unsigned int state) const;
};

class MovieImpl
{
public:
    uint64_t unk00;
    uint64_t unk08;
    StateBag stateBag;
};

namespace AS3
{
class Value
{
public:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value0;
    uint64_t value1;
};

struct MovieHolder
{
    uint64_t unk00;
    uint64_t unk08;
    MovieImpl* pMovie;
};

class VM
{
public:
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
    uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198;
    uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8;
    uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8;
    uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
    uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258;
    uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278;
    uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8;
    uint64_t unk2c0; uint64_t unk2c8;
    MovieHolder* pHolder;
};

class Traits
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    VM* pVM;
};

class Class
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;
};

namespace Classes
{
namespace fl_system
{
class IME : public Class
{
public:
    void conversionModeSet(const Value& result, const ASString& value);
};

// src: PC_PDB_2019 0x1422aaab0
void IME::conversionModeSet(const Value& result, const ASString& value)
{
    (void)result;
    Ptr<IMEManagerBase> pIME(pTraits->pVM->pHolder->pMovie->stateBag.GetStateAddRef(27));
    unsigned int uiMode = 0;
    if (pIME)
    {
        if (value == "ALPHANUMERIC_FULL")
            uiMode = 0;
        if (value == "ALPHANUMERIC_HALF")
            uiMode = 1;
        if (value == "JAPANESE_HIRAGANA")
            uiMode = 4;
        if (value == "JAPANESE_KATAKANA_FULL")
            uiMode = 8;
        if (value == "JAPANESE_KATAKANA_HALF")
            uiMode = 22;
        pIME->SetConversionMode(uiMode);
    }
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_conversionModeSet

// @f4 0x1422aace0  Scaleform/gfx/as3/obj/system/as3_obj_system_ime.cpp:100
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_enabledGet {
namespace Scaleform {
class RefCountVImpl;
}
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::Release

namespace Scaleform { namespace GFx { namespace AS3 {

class Item {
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
    virtual bool GetBool();   // slot 9
};

class ItemRef : public Item {};

class Provider {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual Item* GetItem(unsigned int id);   // slot 3
};

struct Holder {
    char pad00[0x10];
    Provider provider;        // 0x10
};

struct Registry {
    char pad00[0x10];
    Holder* pHolder;          // 0x10
};

struct Owner {
    char pad00[0x2d0];
    Registry* pRegistry;      // 0x2d0
};

struct VM {
    char pad00[0x80];
    Owner* pOwner;            // 0x80
};

class Class {
public:
    char pad00[0x28];
    VM* pVM;                  // 0x28
};

struct Ptr {
    Item* p;
    Ptr(Item* i) : p(i) {}
    ~Ptr() { if (p) Scaleform_RefCountImpl_Release((Scaleform::RefCountVImpl*)p); }
};

namespace Classes { namespace fl_system {

class IME : public Class {
public:
    void enabledGet(bool& result);
};

// src: PC_PDB_2019 0x1422aace0
void IME::enabledGet(bool& result)
{
    Ptr item(pVM->pOwner->pRegistry->pHolder->provider.GetItem(0x1b));
    if (item.p)
        result = item.p->GetBool();
}

}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_enabledGet

// @f4 0x1422aad40  Scaleform/gfx/as3/obj/system/as3_obj_system_ime.cpp:116
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_enabledSet {
namespace Scaleform {

// The reference count of an object with a virtual destructor.
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

    int RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Scaleform_RefCountImpl_Release();                       // RefCountVImpl::Release (no decorated name in the symbol map)
    void Release() { Scaleform_RefCountImpl_Release(); }
};

// A strong reference that adopts the pointer it is given.
template <class C>
class Ptr {
public:
    explicit Ptr(C* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->Release(); }

    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }

    C* pObject;
};

namespace GFx {

// A piece of state a movie hands out by type.
class State : public RefCountVImpl {
public:
    enum StateType { State_IMEManager = 0x1b };   // type name from Scaleform; enumerator named here, value from the call
};

// The input-method editor of a movie; EnableIME is its ninth virtual function.
class IMEManagerBase : public State {
public:
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void EnableIME(bool enable);
};

// Holds a movie's states; GetStateAddRef is its fourth virtual function.
class StateBag {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual State* GetStateAddRef(State::StateType state) const;
};

class Movie : public RefCountImplCore, public StateBag {
};

class MovieImpl : public Movie {
};

// The ActionScript side of a movie.
class MovieRoot {
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    char unk00[0x10];
    MovieImpl* pMovieImpl;   // 10
};

namespace AS3 {

class VM {
public:
    MovieRoot* GetMovieRoot() const { return pMovieRoot; }

    char unk000[0x2d0];
    MovieRoot* pMovieRoot;   // 2d0 (ASVM)
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;   // 80
};

class Value;

class Object {
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char unk00[0x28];
    Traits* pTraits;   // 28
};

class Class : public Object {
public:
    char unk30[0x20];
};

namespace Classes {
namespace fl_system {

// flash.system.IME (layout from the pack: a Class of 0x50 bytes).  src: PC_PDB_2019
class IME : public Class {
public:
    void enabledSet(const Value& result, bool value);
};

// IME.enabled = value: switches the movie's input-method editor on or off, when the movie has one.
// src: PC_PDB_2019 0x1422aad40
void IME::enabledSet(const Value& result, bool value)
{
    MovieImpl* proot = GetVM().GetMovieRoot()->GetMovieImpl();
    Ptr<IMEManagerBase> pIMEManager(static_cast<IMEManagerBase*>(proot->GetStateAddRef(State::State_IMEManager)));
    if (pIMEManager.GetPtr())
        pIMEManager->EnableIME(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_enabledSet

// @f4 0x1422aada0  Scaleform/gfx/as3/obj/system/as3_obj_system_system.cpp:37
namespace ns_Scaleform_GFx_AS3_escapeMultiByteInternal {
namespace Scaleform {

typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };

class MemoryHeap
{
public:
    virtual void UnknownVirtual00();  // placeholder slots, not used here
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void Free(void* p);
};

namespace Memory {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap
}

class StringDataPtr
{
public:
    StringDataPtr(const char* pstr) : pStr(pstr), Size(pstr ? strlen(pstr) : 0) {}

    const char* pStr;
    UPInt       Size;
};

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Scaleform_Memory_pGlobalHeap->Free(this);
        }
        UPInt GetSize() const { return Size & 0x7FFFFFFFFFFFFFFF; }

        UPInt         Size;      // the top bit is a flag
        volatile long RefCount;
        char          Data[1];   // the text follows the header in the same block
    };

    String();
    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<UPInt>(3)); }
    const char* ToCStr() const { return GetData()->Data; }
    UPInt GetSize() const { return GetData()->GetSize(); }

private:
    UPInt HeapTypeBits;   // data pointer, heap type in the low two bits
};

template<class T, int Stat, class Policy>
class ArrayLH_POD
{
public:
    T* Data;
    UPInt Size;
    Policy SizePolicy;
};

template<class T, int Stat, class Policy>
class ArrayLH : public ArrayLH_POD<T, Stat, Policy> {};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayLH_POD<T, Stat, Policy>
{
    MemoryHeap* pHeap;
};

template<class T, int Stat> struct AllocatorPagedCC {};
template<class T, int Shift, int Increment, int Stat>
class ArrayPagedCC
{
    AllocatorPagedCC<T, Stat> Allocator;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
    T DefaultValue;
};

namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }

    const char*            pData;
    class ASStringManager* pManager;
    ASStringNode*          pLower;
    unsigned int           RefCount;
    unsigned int           HashFlags;
    unsigned int           Size;
};

class ASString;
class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, UPInt length);
    ASString CreateString(const char* pstr, UPInt length);
};

class ASConstString
{
public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }

    const char* ToCStr() const { return pNode->pData; }
    unsigned int GetSize() const { return pNode->Size; }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    void operator=(const ASString& src)
    {
        ASStringNode* pnode = src.pNode;
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

inline ASString ASStringManager::CreateString(const char* pstr, UPInt length)
{
    return ASString(CreateStringNode(pstr, length));
}

namespace ASUtils { namespace AS3 {
void Escape(const char* psrc, UPInt length, String& result, bool encodeAll);
} }

namespace AS3 {

template<int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
    uintptr_t CollectorAndFlags; // Tagged collector pointer.
    RefCountBaseGC* Next;
    RefCountBaseGC* Prev;
    mutable unsigned RefCount; // Count and collector flags share this word.
};

typedef RefCountBaseGC<328> GASRefCountBase;

template<class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            uintptr_t bits = reinterpret_cast<uintptr_t>(pObject);
            if (bits & 1)
                pObject = reinterpret_cast<T*>(bits - 1);
            else
                pObject->Release();
        }
    }

    T& operator*() const { return *pObject; }
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

class Value
{
public:
    enum KindType
    {
        kNamespace = 9
    };
    enum { kKindMask = 0x1f };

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

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    union Extra { void* uiUnknown00; /* meaning unknown */ } Bonus;
    union VU {
        double VNumber;
        struct { void* First; void* Second; } ObjectPair;
    } value;
};

class VM;
class VMAbcFile;
class VMAppDomain : public GASRefCountBase {};
class StringManager;
class FlashUI;
class ASRefCountCollector;
class XMLSupport;

namespace Abc { enum MultinameKind { MN_QName = 0 }; }

class Multiname
{
public:
    Multiname(const VM& vm, const StringDataPtr& name);

private:
    Abc::MultinameKind    Kind;
    SPtr<GASRefCountBase> Obj;
    Value                 Name;
};

class Class;

class Slots
{
    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;   // meaning unknown
    unsigned __int64 uiUnknown10;   // meaning unknown
    unsigned __int64 uiUnknown18;   // meaning unknown
    unsigned __int64 uiUnknown20;   // meaning unknown
    unsigned __int64 uiUnknown28;   // meaning unknown
};

class Traits : public GASRefCountBase, public Slots
{
    unsigned __int64 FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    int TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    unsigned __int64 uiUnknown98;   // pVTable (an AutoPtr), not used here
    unsigned __int64 uiUnknownA0;   // pVTable (an AutoPtr), not used here
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits { class Traits; }

namespace ClassTraits {
class Traits : public AS3::Traits
{
public:
    bool IsValid() const { return ITraits.GetPtr() != NULL; }

private:
    SPtr<InstanceTraits::Traits> ITraits;
};
}

class Object : public GASRefCountBase
{
    SPtr<AS3::Traits> pTraits;
    void* DynAttrs;          // a HashLH: one pointer
    void* pUserDataHolder;
};

class Class : public Object
{
    unsigned __int64 uiUnknown40;   // meaning unknown
    unsigned __int64 uiUnknown48;   // meaning unknown
};

namespace Classes { namespace fl_system {
// Guessed name: the class object of flash.system.System (looked up as "flash.utils.System").
class System : public Class
{
public:
    bool useCodePage;   // guessed name: picks the code page escape
};
} }

class ValueStack
{
    struct Page;
    Value* Top;
    Value* Base;
    Page* CurrentPage;
    Page* uiUnknown18; // meaning unknown
};

class ValueRegisterFile
{
    struct Page;
    unsigned short Size;
    Value* Registers;
    unsigned uiUnknown10; // meaning unknown
    Page* CurrentPage;
    Page* uiUnknown20; // meaning unknown
};

class CallFrame
{
    bool uiUnknown00; // meaning unknown
    bool uiUnknown01; // meaning unknown
    UPInt SavedScopeSize;
    UPInt uiUnknown10; // meaning unknown
    ValueRegisterFile* Registers;
    MemoryHeap* Heap;
    VMAbcFile* File;
    int MethodBodyIndex;
    const ArrayDH<Value, 2, ArrayDefaultPolicy>* SavedScope;
    uintptr_t uiUnknown40; // meaning unknown
    ArrayDH<Value, 2, ArrayDefaultPolicy>* ScopeStack;
    Value* SavedTop;
    void* uiUnknown58; // meaning unknown
    Value* SavedBase;
    Value Invoker;
};

// Guessed: the AS3 string manager holds the built-in string nodes, then the GFx string manager.
class StringManager
{
public:
    ASString CreateString(const char* pstr, UPInt length) const
    {
        return GetStringManager()->CreateString(pstr, length);
    }
    ASStringManager* GetStringManager() const { return pStringManager;
    }

    ASStringNode*    Builtins[65];
    ASStringManager* pStringManager;   // at 0x208
};

namespace Instances { namespace fl { class GlobalObject; } }

class VM
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);

private:
    struct GCGuard { ASRefCountCollector* Collector; };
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
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
};

Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(const ClassTraits::Traits& ctr);
void Scaleform_GFx_ASUtils_Escape(const char* psrc, UPInt length, String& result);

// src: PC_PDB_2019 0x1422aada0
void escapeMultiByteInternal(VM& vm, ASString& result, const ASString& value)
{
    bool useCodePage = false;
    Multiname mn(vm, "flash.utils.System");
    const ClassTraits::Traits* ctr = vm.Resolve2ClassTraits(mn, vm.GetCurrentAppDomain());
    if (ctr && ctr->IsValid())
        useCodePage = static_cast<Classes::fl_system::System&>(Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(*ctr)).useCodePage;

    String escapedStr;
    if (useCodePage)
        Scaleform_GFx_ASUtils_Escape(value.ToCStr(), value.GetSize(), escapedStr);
    else
        ASUtils::AS3::Escape(value.ToCStr(), value.GetSize(), escapedStr, false);

    result = vm.GetStringManager().CreateString(escapedStr.ToCStr(), escapedStr.GetSize());
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_escapeMultiByteInternal

// @f4 0x1422aaf60  Scaleform/gfx/as3/obj/system/as3_obj_system_applicationdomain.cpp:67
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_getDefinition {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1422aaf60 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr) : pStr(pstr), Size(pstr ? strlen(pstr) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (member)
        struct ASStringNode
        {
            const char* pData;
        };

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

        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;
            class Object;
            class Class;
            class VMAppDomain;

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

            // src: PDB 1.10.155 (member, destructor, operators, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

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
                    uint8_t unknown000[0x8];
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

                ~Value() { Release(); }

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

                void Assign(Class* v);
                Value& operator=(Class* v)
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
                            ReleaseInternal();
                        }
                    }
                }

                void ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& name);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (base, members, GetVM, GetConstructor)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                Class& GetConstructor();   // Traits::GetConstructor (src: PDB 1.10.155)

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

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
            }

            // src: PDB 1.10.155 (GetClassTrait)
            class VMAppDomain
            {
            public:
                ClassTraits::Traits** GetClassTrait(const Multiname& mn);
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, getClass)
                    class Domain : public Object
                    {
                    public:
                        void getClass(Value& result, const ASString& name);

                        uint8_t unknown030[0x10];
                        SPtr<VMAppDomain> VMDomain;
                    };

                    void Domain::getClass(Value& result, const ASString& name)
                    {
                        // the class registered under the name in this domain, or null
                        ClassTraits::Traits** traits = VMDomain->GetClassTrait(Multiname(GetVM(), name.GetBuffer()));
                        result.SetNull();
                        if (traits != 0)
                        {
                            result = &(*traits)->GetInstanceTraits().GetConstructor();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_getDefinition

// @f4 0x1422ab3f0  Scaleform/gfx/as3/obj/system/as3_obj_system_capabilities.cpp:162
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_manufacturerGet {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;
    uint32_t HashFlags;

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString
{
public:
    ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const char* pstr);
    void Append(const ASString& str);

    ASStringNode* pNode;
};

class ASStringManager
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    ASStringNode EmptyStringNode;
};

namespace AS3 {

class StringManager
{
public:
    ASString Builtins[65];
    ASStringManager* pStringManager;

    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }
};

class VM
{
public:
    uint64_t unk00;
    uint64_t unk08;
    StringManager* pStringManager;

    StringManager& GetStringManager() { return *pStringManager; }
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;

    VM& GetVM() const { return pTraits->GetVM(); }

    void manufacturerGet(ASString& result);
};

// src: PC_PDB_2019 0x1422ab3f0
void Capabilities::manufacturerGet(ASString& result)
{
    result = "Scaleform ";
    ASString osName = GetVM().GetStringManager().CreateEmptyString();
    osName = "Windows";
    result.Append(osName);
}

} // namespace fl_system
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_manufacturerGet

// @f4 0x1422ab830  Scaleform/gfx/as3/obj/system/as3_obj_system_system.cpp:63
namespace ns_Scaleform_GFx_AS3_unescapeMultiByteInternal {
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

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* pStr;
        UPInt Size;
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
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }
            const char* ToCStr() const { return pNode->pData; }
            UPInt GetSize() const { return pNode->Size; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            __forceinline ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
        };

        namespace ASUtils
        {
            void Unescape(const char* psrc, UPInt length, String* pescapedStr);

            namespace AS3
            {
                bool Unescape(const char* psrc, UPInt length, String& unescapedStr, bool useUtf8);
            }
        }

        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void Release()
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
                void* unk00[4];
                unsigned RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            template <class T>
            class SPtr
            {
            public:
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

                T* pObject;
            };

            class Value
            {
            public:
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

                bool IsRefCounted() const { return (int)(Flags & 0x1F) > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class VM;
            class VMAppDomain;
            class Class;

            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& name);

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class Traits
            {
            public:
                // GetConstructor: unnamed in the symbol map
                Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2() const;
                Class& GetConstructor() const { return Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(); }
            };

            namespace ClassTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    bool IsValid() const { return ITraits != 0; }

                    void* unk00[25];
                    void* ITraits;
                };
            }

            class Class
            {
            public:
                void* unk00[10];
                bool useCodePage;
            };

            class StringManager
            {
            public:
                __forceinline ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[49];
                VMAppDomain* CurrentDomain;
            };

            // src: PC_PDB_2019 0x1422ab830
            void unescapeMultiByteInternal(VM& vm, ASString& result, const ASString& value)
            {
                bool useSystemCodePage = false;
                Multiname mn(vm, StringDataPtr("flash.utils.System", 18));
                const ClassTraits::Traits* ctr = vm.Resolve2ClassTraits(mn, vm.GetCurrentAppDomain());
                if (ctr && ctr->IsValid())
                    useSystemCodePage = ctr->GetConstructor().useCodePage;

                String unescapedStr;
                if (useSystemCodePage)
                    ASUtils::Unescape(value.ToCStr(), value.GetSize(), &unescapedStr);
                else if (!ASUtils::AS3::Unescape(value.ToCStr(), value.GetSize(), unescapedStr, false))
                    return;
                result = vm.GetStringManager().CreateString(unescapedStr.ToCStr(), unescapedStr.GetSize());
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_unescapeMultiByteInternal
