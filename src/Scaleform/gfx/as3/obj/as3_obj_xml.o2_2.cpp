// Functions of Scaleform/gfx/as3/obj/as3_obj_xml in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <new>
#include <string.h>
#include <stdarg.h>
#include <intrin.h>
#include <atomic>
#include "shared/CreatedObject.h"
#include "shared/ThunkInfo.h"
#include "shared/StringBuffer.h"
#include "shared/Local.h"
#include "shared/RefObj.h"
#include "shared/Container.h"
#include "enums/Scaleform_GFx_AS3.h"

// @f4 0x142183030  Scaleform/gfx/as3/obj/as3_obj_string.cpp:1089
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_Compare {
namespace Scaleform {

namespace UTF8Util {

// Returns the next UTF-8 character and advances the buffer past it.
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);

// Same as DecodeNextChar_Advance0, but leaves the buffer on the terminating
// zero character instead of stepping over it.
inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
    if (ch == 0)
        (*putf8Buffer)--;
    return ch;
}

}  // namespace UTF8Util

namespace GFx {

class ASStringNode
{
public:
    const char* pData;
    unsigned    Size;
    unsigned    HashFlags;
    int         RefCount;
};

class ASString;

class ASConstString
{
protected:
    ASStringNode* pNode;

public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) {}

    const char* ToCStr() const { return pNode->pData; }

    bool operator == (const ASConstString& str) const { return pNode == str.pNode; }
    bool operator != (const ASConstString& str) const { return pNode != str.pNode; }
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    bool operator == (const ASString& str) const { return pNode == str.pNode; }
    bool operator != (const ASString& str) const { return pNode != str.pNode; }
};

namespace AS3 {
namespace InstanceTraits {
namespace fl {

class String
{
public:
    static long Compare(Scaleform::GFx::ASString& l, Scaleform::GFx::ASString& r);
};

// src: PC_PDB_2019 0x142183030
long String::Compare(Scaleform::GFx::ASString& l, Scaleform::GFx::ASString& r)
{
    long result = 0;

    if (l == r)
        return 0;

    const char* l_str = l.ToCStr();
    const char* r_str = r.ToCStr();

    // Character by character, since the difference in character values is
    // part of the result.
    unsigned long l_char = Scaleform::UTF8Util::DecodeNextChar(&l_str);
    unsigned long r_char = Scaleform::UTF8Util::DecodeNextChar(&r_str);

    while (!result && l_char && r_char)
    {
        result = r_char - l_char;

        if (!result)
        {
            l_char = Scaleform::UTF8Util::DecodeNextChar(&l_str);
            r_char = Scaleform::UTF8Util::DecodeNextChar(&r_str);
        }
    }

    if (!result && l_char != r_char)
    {
        // Equal so far, but one of the strings ended here.
        if (r_char == 0)
            result = -1;
        else
            result = 1;
    }

    return result;
}

}  // namespace fl
}  // namespace InstanceTraits
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_Compare

// @f4 0x142183180  Scaleform/gfx/as3/obj/as3_obj_boolean.cpp:147
namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_Construct {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142183180
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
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
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class StringDataPtr
{
};
}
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
}
namespace Scaleform {
class RefCountImplCore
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
template <typename T>
class Pickable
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
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
}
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
    void SetBool(bool v)
    {
        Release();
        SetKind(kBoolean);
        value = v;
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
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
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
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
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
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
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
namespace Classes { namespace fl
{
    class Boolean : public Class
    {
    public:
        virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Classes { namespace fl
{
    void Boolean::Construct(Value& result, unsigned argc, const Value* argv, bool )
    {
        if (argc > 0)
            result.SetBool(argv[0].Convert2Boolean());
        else
            result.SetBool(false);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_Construct

// @f4 0x142183220  Scaleform/gfx/as3/obj/as3_obj_function.cpp:104
namespace ns_Scaleform_GFx_AS3_Classes_Function_Construct {
namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x1421aca00; reference count layout inferred from its callers.
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    int RefCount;

    void ReleaseNode();
};

// src: reasoned name for the string handle owned by VM::Error.
class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0) {
            node->ReleaseNode();
        }
    }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Value;

// src: PC_PDB_2019 0x14205fb80
class VM
{
public:
    // src: reasoned name for rejecting arguments to the Function constructor.
    enum ErrorID {
        FunctionConstructorArgumentsError = 0x42a
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID Id;
        ASString Message;
    };
};

extern "C" void Scaleform_GFx_AS3_VM_ThrowEvalError(VM* vm, const VM::Error& error);

// src: reasoned partial layout through the owning virtual machine.
class Traits
{
public:
    virtual ~Traits();

    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    VM* pVM;
};

// src: PC_PDB_2019 0x1420863e0; traits member inferred from the access to the virtual machine.
class Class
{
public:
    virtual void Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall);

protected:
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    Traits* pTraits;
};

namespace Classes {

class Function : public Class
{
public:
    virtual void Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall);
};

// src: PC_PDB_2019 0x142183220
void Function::Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall)
{
    if (argc > 0) {
        VM& vm = *pTraits->pVM;
        Scaleform_GFx_AS3_VM_ThrowEvalError(&vm, VM::Error(VM::FunctionConstructorArgumentsError, vm));
        return;
    }
    Class::Construct(_this, argc, argv, extCall);
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_Construct

// @f4 0x142183290  Scaleform/gfx/as3/obj/as3_obj_function.cpp:277
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_Construct {
namespace Scaleform {
template <class T> class Pickable
{
public:
    T* pV;
    Pickable(T* v) : pV(v) {}
    Pickable(const Pickable& s) : pV(s.pV) {}
};
namespace GFx {
namespace AS3 {

class Object;
class Value
{
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* value[2];
    void Pick(Object* v);
};

class VM;
class Traits_1
{
public:
    char pad[0x80];
    VM* pVM;
};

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
    virtual void v8();
    virtual void v9();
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
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);
    virtual void v21(Value& result, unsigned int argc, const Value* argv, bool);
    char pad[0x20];
    Traits_1* pTraits;
};

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
}

class VM
{
public:
    Pickable<Instances::fl::Object> MakeObject() const;
};

namespace Instances {
class FunctionBase : public fl::Object
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);
};

// src: PC_PDB_2019 0x142183290
void FunctionBase::Construct(Value& result, unsigned int argc, const Value* argv, bool)
{
    Traits_1* t = pTraits;
    VM& vm = *t->pVM;
    result.Pick(vm.MakeObject().pV);
    v21(result, argc, argv, true);
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_Construct

// @f4 0x142183310  Scaleform/gfx/as3/obj/as3_obj_global.cpp:118
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_Construct {

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct TempResult
{
    void* unk00;
    RefCounted* unk08;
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
    void* unk80;
};

struct GlobalObject
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    Traits* pTraits;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(Local*,int,void*);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* obj, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObj*);

void Scaleform_GFx_AS3_Instances_fl_GlobalObject_Construct(GlobalObject* self)
{
    Traits* holder = self->pTraits;
    void* obj = holder->unk80;
    TempResult temp;
    void* result = Scaleform_GFx_AS3_VM_Error_ctor((Local*)&temp, 0x3ef, obj);
    Scaleform_GFx_AS3_VM_ThrowTypeError(obj, result);
    RefCounted* ref = temp.unk08;
    if (--ref->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObj*)ref);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_Construct

// @f4 0x142183360  Scaleform/gfx/as3/obj/as3_obj_math.cpp:240
namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_Construct {

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct ObjectHandle {
    void* unk00;
    RefCounted* refObj;
};

struct Traits {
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
    void* pVM;
};

struct Math {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    Traits* pTraits;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(Local*,int,void*);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObj*);

void Scaleform_GFx_AS3_Classes_fl_Math_Construct(Math* object)
{
    Traits* inner = object->pTraits;
    void* unk80 = inner->pVM;

    ObjectHandle local;
    void* result = Scaleform_GFx_AS3_VM_Error_ctor((Local*)&local, 0x434, unk80);
    Scaleform_GFx_AS3_VM_ThrowTypeError(unk80, result);

    RefCounted* refObj = local.refObj;
    if (--refObj->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObj*)refObj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Math_Construct

// @f4 0x1421835d0  Scaleform/gfx/as3/obj/as3_obj_number.cpp:330
namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_Construct {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct Value
{
    int Flags;                 // 0x00
    unsigned __int64 Bonus;    // 0x08
    union VU
    {
        VU(double v) { VNumber = v; }
        double VNumber;        // 0x10
        struct
        {
            unsigned __int64 _1; // 0x10
            double _2;           // 0x18
        } VS;
    } value;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::CheckResult
struct CheckResult
{
    bool Result;
};

struct ASStringNode
{
    unsigned char pad00[0x18];
    int RefCount;              // 0x18
};

struct VM;

struct Traits
{
    unsigned char pad00[0x80];
    VM* pVM;                   // 0x80
};

namespace Classes
{
namespace fl
{

// src: PC_PDB_2019 0x1421835d0
class Number
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool formal);

private:
    unsigned char pad08[0x20];
    Traits* pTraits;           // 0x28
};

}
}
}
}
}

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* value);                                            // Value::ReleaseInternal
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* value);                                            // Value::ReleaseWeakRef
Scaleform::GFx::AS3::CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const Scaleform::GFx::AS3::Value* value,
                                                Scaleform::GFx::AS3::CheckResult* result,
                                                double& outNumber);                              // Value::Convert2Number
void Scaleform_GFx_AS3_Value_SetNumber(Scaleform::GFx::AS3::Value* value, double number);                             // Value::SetNumber
void* Scaleform_GFx_AS3_VM_Error_ctor(void* error, unsigned int errorId, void* vm);                                 // VM::Error::Error
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* vm, void* error);                                                        // VM::ThrowError
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::GFx::AS3::ASStringNode* node);                                      // ASStringNode::ReleaseNode
}

struct VMError
{
    int id;
    int pad;
    Scaleform::GFx::AS3::ASStringNode* pNode;
};


// src: PC_PDB_2019 0x1421835d0
void Scaleform::GFx::AS3::Classes::fl::Number::Construct(
    Scaleform::GFx::AS3::Value& result, unsigned int argc,
    const Scaleform::GFx::AS3::Value* argv, bool)
{
    if (argc == 0)
    {
        int flags = result.Flags;
        if ((flags & 0x1f) > 9)
        {
            unsigned char weakRef = static_cast<unsigned char>(static_cast<unsigned int>(flags) >> 9);
            if ((weakRef & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
        }
        result.Flags = (result.Flags & static_cast<int>(0xffffffe4u)) | 4;
        result.value = 0.0;
    }
    else if (argc == 1)
    {
        double v;
        Scaleform::GFx::AS3::CheckResult check;
        if (Scaleform_GFx_AS3_Value_Convert2Number(argv, &check, v)->Result)
            Scaleform_GFx_AS3_Value_SetNumber(&result, v);
    }
    else
    {
        Scaleform::GFx::AS3::VM* vm = this->pTraits->pVM;
        VMError err;
        void* pErr = Scaleform_GFx_AS3_VM_Error_ctor(&err, 0x427, vm);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(vm, pErr);
        Scaleform::GFx::AS3::ASStringNode* node = err.pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_Construct

// @f4 0x1421837b0  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:407
namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_Construct {
void Scaleform_GFx_AS3_Value_Assign_AS3_All(__int64, __int64);
void Scaleform_GFx_AS3_Class_Construct(__int64, __int64, int, __int64, unsigned char);
__int64 Scaleform_GFx_AS3_VM_GetValueTraits(__int64, __int64);

void Scaleform_GFx_AS3_Classes_fl_QName_Construct(__int64 obj, __int64 _this, unsigned int argc, __int64 argv, bool extCall)
{
    __int64 value4;
    __int64 ptr;
    if (argc == (unsigned int)1) {
        value4 = *(__int64*)((char*)*(__int64*)(obj + 0x28) + 0x80);
        ptr = Scaleform_GFx_AS3_VM_GetValueTraits(value4, argv);
        if (*(int*)(ptr + 0x78) == 12) {
            if (((unsigned char)(unsigned int)argc & (unsigned char)~(unsigned char)((unsigned char)(unsigned int)*(unsigned char*)(ptr + 0x70) >> 5)) != 0) {
                Scaleform_GFx_AS3_Value_Assign_AS3_All(_this, argv);
                return;
            }
        }
    }
    Scaleform_GFx_AS3_Class_Construct(obj, _this, (unsigned int)argc, argv, (unsigned char)(unsigned int)extCall);
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_Construct

// @f4 0x142183d30  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1952
namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_Construct {
void Scaleform_GFx_AS3_Value_Assign_AS3_All(__int64, __int64);
void Scaleform_GFx_AS3_Class_Construct(__int64, __int64, int, __int64, unsigned char);
__int64 Scaleform_GFx_AS3_VM_GetValueTraits(__int64, __int64);

void Scaleform_GFx_AS3_Classes_fl_XMLList_Construct(__int64 obj, __int64 _this, unsigned int argc, __int64 argv, bool extCall)
{
    __int64 value4;
    __int64 ptr;
    if (argc == (unsigned int)1) {
        value4 = *(__int64*)((char*)*(__int64*)(obj + 0x28) + 0x80);
        ptr = Scaleform_GFx_AS3_VM_GetValueTraits(value4, argv);
        if (*(int*)(ptr + 0x78) == 14) {
            if (((unsigned char)(unsigned int)argc & (unsigned char)~(unsigned char)((unsigned char)(unsigned int)*(unsigned char*)(ptr + 0x70) >> 5)) != 0) {
                Scaleform_GFx_AS3_Value_Assign_AS3_All(_this, argv);
                return;
            }
        }
    }
    Scaleform_GFx_AS3_Class_Construct(obj, _this, (unsigned int)argc, argv, (unsigned char)(unsigned int)extCall);
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_Construct

// @f4 0x142183dc0  Scaleform/gfx/as3/obj/as3_obj_int.cpp:299
namespace ns_Scaleform_GFx_AS3_Classes_fl_int_Construct {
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
        unsigned int uiValue;
        double dValue;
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

namespace Classes
{
namespace fl
{
class int_
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);

    unsigned char m_pad_0008[0x20];         // +0x08
};
}
}
}
}
}

extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, int* apiValue);
extern "C" void Scaleform_GFx_AS3_Value_SetSInt32(void* apValue, int aiValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142183dc0
void Scaleform::GFx::AS3::Classes::fl::int_::Construct(
    Scaleform::GFx::AS3::Value& result, unsigned int argc, const Scaleform::GFx::AS3::Value* argv, bool)
{
    if (argc != 0)
    {
        int v;
        CheckResult check;
        if (*reinterpret_cast<unsigned char*>(Scaleform_GFx_AS3_Value_Convert2Int32(&argv[0], &check, &v)) == 0)
            return;
        Scaleform_GFx_AS3_Value_SetSInt32(&result, v);
        return;
    }
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xffffffe2;
    result.Flags |= 2;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.iValue = 0;
    result.value = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_int_Construct

// @f4 0x142183e40  Scaleform/gfx/as3/obj/as3_obj_uint.cpp:299
namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_Construct {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    bool operator!() const throw() { return !Result; }
    bool Result;
};

class Value;
}}}
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* v) throw();
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    void SetUInt32(unsigned long v);

    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
private:
    void ReleaseWeakRef() throw();
public:

    void ReleaseOld() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    union VU
    {
        unsigned long VUInt;
        void* ptr;
        double d;
        char raw[16];
    };

    unsigned long Flags;
    char pad04[4];
    void* Bonus;
    VU value;
};

namespace Classes { namespace fl {

class uint
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);
};

// src: PC_PDB_2019 0x142183e40
void uint::Construct(Value& result, unsigned int argc, const Value* argv, bool)
{
    if (argc)
    {
        unsigned long v;
        if (!argv->Convert2UInt32(v))
            return;
        result.SetUInt32(v);
    }
    else
    {
        result.ReleaseOld();
        result.Flags = (result.Flags & 0xffffffe3) | 3;
        Value::VU vu;
        vu.VUInt = 0;
        result.value = vu;
    }
}

} }

}}}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_Construct

// @f4 0x142184040  Scaleform/gfx/as3/obj/as3_obj_string.cpp:965
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_CreateStringFromCStr {
struct RefCounted {
    uint8_t pad[0x18];
    long refCount;
};

struct Owner {
    uint8_t pad[0x208];
    RefCounted* table;
};

RefCounted* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(RefCounted* table, const char* str, intptr_t length);

RefCounted** Scaleform_GFx_AS3_InstanceTraits_fl_CreateStringFromCStr(RefCounted** out, Owner* sm, const char* start, const char* end)
{
    int length;
    if (end == 0)
        length = (int)strlen(start);
    else
        length = (int)(end - start);
    if (length >= 1)
    {
        RefCounted* result = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(sm->table, start, length);
        *out = result;
        ++result->refCount;
        return out;
    }
    RefCounted* empty = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(sm->table) + 0x40);
    *out = empty;
    ++empty->refCount;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_CreateStringFromCStr

// @f4 0x1421843a0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:599
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_CutMultipleAt {
struct SparseArray;
struct Object2;
struct Object3;

struct SparseArray
{
    unsigned __int64 m0;
    uint8_t pad8[0x8];
    unsigned __int64 m10;
    uint8_t pad18[0x20];
    unsigned __int64 m38;
    unsigned __int64 m40;
    void CutMultipleAt(unsigned __int64 apArg2, unsigned __int64 apArg3, Object2* apArg4);
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x27];
    unsigned char m38;
    uint8_t pad39[0x7];
    void* __restrict m40;
    uint8_t pad48[0x10];
    unsigned char m58;
    uint8_t pad59[0x7];
    void* __restrict m60;
};

struct Object3
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    unsigned __int64 m8;
};

extern "C" void Scaleform_ArrayDataDH_PushBack_AS3_Value(void*, unsigned __int64);
extern "C" void Scaleform_HashSetBase_Set_uint64(void*, void*, void*);
extern "C" void Scaleform_GFx_AS3_Impl_SparseArray_CutHash(SparseArray*, void*, void*, void*);
extern "C" void Scaleform_ArrayBase_RemoveMultipleAt_GFx(void*, void*, unsigned __int64);

void SparseArray::CutMultipleAt(unsigned __int64 pos, unsigned __int64 count, Object2* deleted)
{
    StackObj20 tmp;
    if (count)
    {
        if (pos < m40)
        {
            auto t2 = m40;
            auto t1 = m40;
            unsigned __int64 value11 = count < t1 - pos ? count : t2 - pos;
            if (0 != deleted)
            {
                unsigned __int64 value9;
                value9 = value11;
                unsigned __int64 value10 = value11 + pos;
                if (pos < value10)
                {
                    unsigned __int64 value = value11;
                    unsigned __int64 cur = pos << 5;
                    unsigned __int64 value2 = value10 - pos;
                    unsigned __int64 cur2 = value2;
                    do
                    {
                        void* old = deleted->m0;
                        unsigned __int64 item;
                        item = (m38) + cur;
                        if (old == deleted->m40)
                        {
                            Scaleform_ArrayDataDH_PushBack_AS3_Value(&deleted->m38, item);
                        }
                        else
                        {
                            Object3* sub = (Object3*)&deleted->m10;
                            (&sub->m0)[0] = old;
                            tmp.m8 = item;
                            tmp.m0 = sub;
                            Scaleform_HashSetBase_Set_uint64(&deleted->m58, (deleted->m60), &tmp);
                        }
                        ++(*(__int64*)&deleted->m0);
                        cur = cur + 0x20;
                        cur2 = cur2 - 1;
                    } while (0 != cur2);
                    value9 = value;
                }
                value11 = value9;
            }
            Scaleform_ArrayBase_RemoveMultipleAt_GFx(&m38, (void *)(pos), value11);
        }
        Scaleform_GFx_AS3_Impl_SparseArray_CutHash(this, (void *)(pos), (void *)(count), deleted);
        m0 = m10 != 0 ? m10 + 1 : m40;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_CutMultipleAt

// @f4 0x1421844c0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:785
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DateFromTime {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    static double YearFromTime(double time);
    static int MonthFromYearDay(int year, int day);
    static int DateFromTime(double time);
    static bool IsLeapYear(int year)
    {
        return (year % 4 == 0) && ((year % 100 != 0) || (year % 400 == 0));
    }
};
}}}}}

// Cumulative day counts at the end of each month, normal year then leap year
// (read-only table in the executable, not bound to a name).
extern const int Scaleform_GFx_AS3_Instances_fl_Date_Months[2][12];

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

// src: PC_PDB_2019 0x1421844c0
int Date::DateFromTime(double time)
{
    double year = YearFromTime(time);
    double day = floor(time / 86400000.0);
    double dayFromYear = 365.0 * (year - 1970.0) + floor((year - 1969.0) * 0.25)
                       - floor((year - 1901.0) / 100.0) + floor((year - 1601.0) / 400.0);
    int dayInYear = (int)(day - dayFromYear);
    int y = (int)year;
    int leap = IsLeapYear(y);
    int month = MonthFromYearDay(y, dayInYear);
    dayInYear++;
    if (month > 0)
        dayInYear -= Scaleform_GFx_AS3_Instances_fl_Date_Months[leap != 0][month - 1];
    return dayInYear;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DateFromTime

// @f4 0x142184620  Scaleform/gfx/as3/obj/as3_obj_date.cpp:729
double Scaleform_GFx_AS3_Instances_fl_Date_DayFromYear(double year)
{
    double a = floor((year - 1969.0) * 0.25);
    double b = (year - 1970.0) * 365.0;
    double c = floor((year - 1901.0) / 100.0);
    double d = floor((year - 1601.0) / 400.0);
    return a + b - c + d;
}

// @f4 0x1421846c0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:697
namespace ns_Scaleform_GFx_AS3_XMLParser_DeclExpatCallback {
namespace Scaleform { namespace GFx { namespace AS3 { class XMLParser { public: enum Kind { Kind4 = 4 }; void SetKind4() { SetNodeKind(Kind4); } private: void SetNodeKind(Kind); }; }}}

void Scaleform_GFx_AS3_XMLParser_DeclExpatCallback(Scaleform::GFx::AS3::XMLParser* userData)
{
    userData->SetKind4();
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_DeclExpatCallback

// @f4 0x1421846d0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4270
extern void Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_Traits(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_XML_DeepCopy(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_Traits((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument1 + 0x40), (uint64_t)(argument3));
  return argument2;
}

// @f4 0x142184700  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3029
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_DeepCopy {
struct Object;
struct Object2;
struct Object3;
struct MemoryHeap;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    void* m50; // +0x50
    unsigned char m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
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
    virtual void* vf10(int, int);
};

struct Object5
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Instances_fl_XMLAttr_ctor(void*, void*, void*, void*, void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_XMLAttr_DeepCopy(Object* apArg1, Object5* apArg2, void* parent)
{
    void* value = apArg1->m28;
    void* value2 = apArg1->m50;
    void* result = apArg1->m28->m80->m30->vf10(0 + 0x60, 0);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_XMLAttr_ctor(result, value, value2, &apArg1->m40, &apArg1->m58, parent);
        apArg2->m0 = result2;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_DeepCopy

// @f4 0x1421847a0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3110
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_DeepCopy {
// src: PC_PDB_2019 type names and XML layout, with inferred fields for the allocator and reference counts.
namespace Scaleform
{
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct RootStats;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void getUserDebugStats(RootStats* stats) const;
    virtual void releaseCachedMem();
    virtual void ultimateCheck();
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};

class ASString
{
public:
    ASString(const ASString& text) : pNode(text.pNode)
    {
        ++pNode->RefCount;
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class VM
{
    uintptr_t VMFlags;
    void* File;
    void* Movie;
    void* UI;
    void* StringManager;
    void* Collector;

public:
    MemoryHeap* pHeap;
};

namespace InstanceTraits
{
class Traits
{
    void* VirtualMethods;
    void* GCNext;
    void* GCPrev;
    void* Collector;
    uintptr_t RefCount;
    void* Parent;
    void* Name;
    void* Namespace;
    void* Constructor;
    void* Slots;
    void* VTable;
    void* Interfaces;
    void* TypeInfo;
    uintptr_t Flags;
    uintptr_t FixedMemSize;
    void* Class;

public:
    VM* pVM;
};
}

class Instance
{
public:
    Instance(InstanceTraits::Traits& traits) throw();
    virtual ~Instance();

    void AddRef() const
    {
        const unsigned refCountMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & refCountMask;
    }

protected:
    void* GCNext;
    void* GCPrev;
    void* Collector;
    mutable unsigned RefCount;
    InstanceTraits::Traits* pTraits;
    void* Prototype;
    void* DynamicSlots;
};

template <class T>
class SPtr
{
public:
    explicit SPtr(T* value) : pObject(value)
    {
        if (pObject)
            pObject->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: XML and XMLComment dispatch tables.
extern const void* const Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
extern const void* const Scaleform_GFx_AS3_Instances_fl_XMLComment_vftable[];

class Object : public Instance
{
protected:
    Object(InstanceTraits::Traits& traits) : Instance(traits) {}
};

class XML : public Object
{
public:
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    XML(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : Object(traits), Text(InitializeText(text)), Parent(parent)
    {
    }

    const ASString& InitializeText(const ASString& text)
    {
        const void* table = Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        memcpy(this, &table, sizeof(table));
        return text;
    }

    ASString Text;
    SPtr<XML> Parent;
};

class XMLComment : public XML
{
public:
    XMLComment(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : XML(traits, text, parent)
    {
        const void* table = Scaleform_GFx_AS3_Instances_fl_XMLComment_vftable;
        memcpy(this, &table, sizeof(table));
    }

    virtual Pickable<XML> DeepCopy(XML* parent);

    static void operator delete(void* memory, MemoryHeap* heap);

    static void* operator new(size_t size, MemoryHeap* heap) throw()
    {
        return heap->Alloc(size, nullptr);
    }
};

// src: PC_PDB_2019 0x1421847a0
Pickable<XML> XMLComment::DeepCopy(XML* parent)
{
    InstanceTraits::Traits& traits = *pTraits;
    return Pickable<XML>(new (traits.pVM->pHeap) XMLComment(traits, Text, parent));
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_DeepCopy

// @f4 0x142184860  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1724
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeepCopy {
namespace Scaleform {

// src: PC_PDB_2019 0x142184860
template <class T>
class Pickable {
public:
    Pickable(T* pointer) : pV(pointer) {}
    T* GetPtr() const { return pV; }

private:
    T* pV;
};

// src: PC_PDB_2019 0x14210ebf0
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};

struct AllocInfo;
struct HeapDesc;
class MemoryHeap {
public:
    // src: reasoned names for heap services and unconfirmed virtual slots
    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimit(size_t);
    virtual void SetLimitHandler(void*);
    virtual void AddRef();
    virtual void Release();
    virtual void HeapService6();
    virtual void HeapService7();
    virtual void HeapService8();
    virtual void HeapService9();
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    size_t Capacity; // src: size policy follows the array's data and size
};

// src: PC_PDB_2019 0x1420cbbf0
template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    void ResizeNoConstruct(const void* heapAddress, size_t size);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

template <class T, int Stat, class SizePolicy>
class ArrayLH {
public:
    size_t GetSize() const { return Storage.Size; }
    const T& operator[](size_t index) const { return Storage.Data[index]; }
    void PushBack(const T& item)
    {
        Storage.ResizeNoConstruct(this, Storage.Size + 1);
        new (&Storage.Data[Storage.Size - 1]) T(item);
    }

private:
    ArrayDataBase<T, AllocatorLH<T, Stat>, SizePolicy> Storage;
};

namespace GFx {

class ASStringManager;

// src: PC_PDB_2019 0x1421aca00, layout inferred from string reference operations
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode();

private:
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    void Release() { pNode->Release(); }

    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->AddRef();
        pNode->Release();
        pNode = node;
        return *this;
    }

private:
    ASStringNode* pNode;
};

// src: reasoned names for the string manager and its embedded empty node
class ASStringManager {
public:
    ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

private:
    MemoryHeap* pHeap;
    void* pStringSet;
    void* pNodePages;
    void* pTextPages;
    void* pFreeNodes;
    void* pFreeText;
    uintptr_t ReservedManagerState;
    uintptr_t ReservedPageState;
    ASStringNode EmptyStringNode;
};

namespace AS3 {

class VM;
class Class;
namespace Instances {
namespace fl {
class XML;
class XMLAttr;
class Namespace;
}
}

namespace Abc {
enum NamespaceKind { NS_Public };
}

// src: PC_PDB_2019 0x142063980, built-in string count from the constructor specialization
class StringManager {
public:
    ASString CreateEmptyString() const { return pManager->CreateEmptyString(); }

private:
    ASStringNode* Builtins[65];
    ASStringManager* pManager;
};

// src: PC_PDB_2019 0x142080fd0
class Value {
public:
    static const Value& GetUndefined();
    void Assign(const Value& other);

private:
    uint64_t Flags;
    uint64_t Payload;
};

// src: PC_PDB_2019 0x1420b77d0, other member names inferred from use
class VM {
public:
    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix) const;
    StringManager& GetStringManager() const { return *pStringManager; }
    MemoryHeap* GetHeap() const { return pHeap; }

private:
    uintptr_t ReservedVMState;
    uintptr_t ReservedExecutionState;
    StringManager* pStringManager;
    void* pUI;
    void* pCollector;
    void* pFileLoader;
    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x1420c6790, count and tag meanings inferred from reference operations
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() const
    {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
    void Release() const
    {
        if ((reinterpret_cast<uintptr_t>(this) & 1) == 0 && (RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

protected:
    virtual ~RefCountBaseGC();
    virtual void ForEachChild_GC() const;
    virtual void Finalize_GC();

private:
    void ReleaseInternal() const;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    void* pCollector;
    mutable unsigned RefCount;
    unsigned RootIndex;
};

template <class T>
class SPtr {
public:
    template <class U>
    SPtr(const Pickable<U>& pointer) : pObject(static_cast<T*>(pointer.GetPtr())) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

private:
    T* pObject;
};

namespace InstanceTraits {

// src: PC_PDB_2019 0x142168280, VM member inferred from heap access
class Traits {
public:
    VM& GetVM() const { return *pVM; }

private:
    uintptr_t ReservedLifetimeState;
    uintptr_t ReservedCollectorLink;
    uintptr_t ReservedCollectorOwner;
    uintptr_t ReservedRootState;
    uintptr_t ReservedClassState;
    uintptr_t ReservedSlotState;
    uintptr_t ReservedSlotStorage;
    uintptr_t ReservedSlotCapacity;
    uintptr_t ReservedPropertyState;
    uintptr_t ReservedPropertyStorage;
    uintptr_t ReservedPropertyCapacity;
    uintptr_t ReservedNamespaceState;
    uintptr_t ReservedParentState;
    uintptr_t ReservedTypeState;
    uintptr_t ReservedMemberState;
    uintptr_t ReservedTraitState;
    VM* pVM;
};
}

namespace Classes {
namespace fl {

// src: reasoned names based on the XML settings used to filter copied children
class XML {
public:
    uintptr_t ReservedLifetimeState;
    uintptr_t ReservedCollectorLink;
    uintptr_t ReservedCollectorOwner;
    uintptr_t ReservedRootState;
    uintptr_t ReservedClassState;
    uintptr_t ReservedTraitState;
    uintptr_t ReservedSlotState;
    uintptr_t ReservedPrototypeState;
    uintptr_t ReservedConstructorState;
    uintptr_t ReservedMemberState;
    bool IgnoreComments;
    bool IgnoreProcessingInstructions;
};
}
}

namespace Instances {
namespace fl {

// src: PC_PDB_2019 0x14216cb90, names inferred from namespace assignment
class Namespace : public RefCountBaseGC<328> {
public:
    Namespace& operator=(const Namespace& other)
    {
        if (this != &other) {
            Prefix.Assign(other.Prefix);
            Uri = other.Uri;
            Kind = other.Kind;
            if (other.pOwner)
                other.pOwner->AddRef();
            if (pOwner)
                pOwner->Release();
            pOwner = other.pOwner;
        }
        return *this;
    }

private:
    uint64_t Kind : 4;
    uint64_t NamespaceFlags : 60;
    void* pFactory;
    ASString Uri;
    RefCountVImpl* pOwner;
    Value Prefix;
};

// src: PC_PDB_2019 XML hierarchy. Names of unused virtual slots are provisional.
class Object : public RefCountBaseGC<328> {
protected:
    virtual void AS3Constructor();
    virtual void Call();
    virtual void GetNextDynPropIndex();
    virtual void GetNextPropertyName();
    virtual void GetNextPropertyValue();
    virtual void GetDynamicProperty();
    virtual void FindDynamicSlot();
    virtual void AddDynamicSlotValuePair();
    virtual void InitializeOnDemand();
    virtual void HasProperty();
    virtual void GetProperty();
    virtual void SetProperty();
    virtual void DeleteProperty();
    virtual void ExecutePropertyUnsafe();
    virtual void GetDescendants();
    virtual void ObjectService18();
    virtual void ObjectService19();
    virtual void ObjectService20();
    virtual void ObjectService21();
    virtual void ObjectService22();
    virtual void ObjectService23();
    virtual void ObjectService24();
    virtual void ObjectService25();

    InstanceTraits::Traits* pTraits;
    void* pSlots;
    void* pVTable;
};

class XML : public Object {
public:
    enum Kind { kComment = 3, kProcessingInstruction = 4 };

    virtual Kind GetKind() const;
    virtual void GetName();
    virtual void GetNamespace();
    virtual void GetInScopeNamespaces();
    virtual void FindNamespaceByPrefix();
    virtual void FindNamespaceByURI();
    virtual void GetChildIndex();
    virtual void GetAttributes();
    virtual void ToXMLString();
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLAttr : public XML {};

class XMLElement : public XML {
public:
    XMLElement(InstanceTraits::Traits& traits, Namespace& ns, const ASString& text, XML* parent);
    virtual Pickable<XML> DeepCopy(XML* parent);

    void* operator new(size_t size, MemoryHeap* heap)
    {
        return heap->Alloc(size, 0);
    }
    void operator delete(void* memory, MemoryHeap* heap);
    void operator delete(void* memory);

private:
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

extern Classes::fl::XML& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(const InstanceTraits::Traits* traits);

namespace Instances {
namespace fl {

extern XMLElement* Scaleform_GFx_AS3_Instances_fl_XMLElement_ctor(void* memory, InstanceTraits::Traits& traits, Namespace& ns, const ASString& text,
                                 XML* parent);

// src: PC_PDB_2019 0x142184860
Pickable<XML> XMLElement::DeepCopy(XML* parent)
{
    Namespace& ns = *Ns;
    InstanceTraits::Traits& traits = *pTraits;
    void* memory = traits.GetVM().GetHeap()->Alloc(sizeof(XMLElement), 0);
    XMLElement* copy = memory ? Scaleform_GFx_AS3_Instances_fl_XMLElement_ctor(memory, traits, ns, Text, parent) : 0;

    const size_t attrCount = Attrs.GetSize();
    for (size_t i = 0; i < attrCount; ++i) {
        SPtr<XMLAttr> attr = Attrs[i]->DeepCopy(copy);
        copy->Attrs.PushBack(attr);
        attr.Release();
    }

    const size_t childCount = Children.GetSize();
    for (size_t i = 0; i < childCount; ++i) {
        const Classes::fl::XML& settings = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(&traits);
        if (Children[i]->GetKind() == kComment && settings.IgnoreComments)
            continue;
        if (Children[i]->GetKind() == kProcessingInstruction && settings.IgnoreProcessingInstructions)
            continue;

        SPtr<XML> child = Children[i]->DeepCopy(copy);
        copy->Children.PushBack(child);
        child.Release();
    }

    for (size_t i = 0; i < Namespaces.GetSize(); ++i) {
        VM& vm = pTraits->GetVM();
        ASString uri = vm.GetStringManager().CreateEmptyString();
        Pickable<Namespace> ns = vm.MakeNamespace(Abc::NS_Public, uri, Value::GetUndefined());
        uri.Release();
        SPtr<Namespace> entry = ns;
        *entry = *Namespaces[i];
        copy->Namespaces.PushBack(entry);
        entry.Release();
    }

    return Pickable<XML>(copy);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeepCopy

// @f4 0x142184cc0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3052
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_DeepCopy {
struct Object;
struct Object2;
struct Object3;
struct MemoryHeap;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    MemoryHeap* m30; // +0x30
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
    virtual void* vf10(int, int);
};

struct Object5
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_ctor(void*, void*, void*, void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_DeepCopy(Object* apArg1, Object5* apArg2, void* parent)
{
    void* value = apArg1->m28;
    void* result = apArg1->m28->m80->m30->vf10(0 + 0x58, 0);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_ctor(result, value, &apArg1->m40, &apArg1->m50, parent);
        apArg2->m0 = result2;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_DeepCopy

// @f4 0x142184d40  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2920
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_DeepCopy {
// src: PC_PDB_2019 type names and XML layout, with inferred fields for the allocator and reference counts.
namespace Scaleform
{
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct RootStats;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void getUserDebugStats(RootStats* stats) const;
    virtual void releaseCachedMem();
    virtual void ultimateCheck();
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};

class ASString
{
public:
    ASString(const ASString& text) : pNode(text.pNode)
    {
        ++pNode->RefCount;
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class VM
{
    uintptr_t VMFlags;
    void* File;
    void* Movie;
    void* UI;
    void* StringManager;
    void* Collector;

public:
    MemoryHeap* pHeap;
};

namespace InstanceTraits
{
class Traits
{
    void* VirtualMethods;
    void* GCNext;
    void* GCPrev;
    void* Collector;
    uintptr_t RefCount;
    void* Parent;
    void* Name;
    void* Namespace;
    void* Constructor;
    void* Slots;
    void* VTable;
    void* Interfaces;
    void* TypeInfo;
    uintptr_t Flags;
    uintptr_t FixedMemSize;
    void* Class;

public:
    VM* pVM;
};
}

class Instance
{
public:
    Instance(InstanceTraits::Traits& traits) throw();
    virtual ~Instance();

    void AddRef() const
    {
        const unsigned refCountMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & refCountMask;
    }

protected:
    void* GCNext;
    void* GCPrev;
    void* Collector;
    mutable unsigned RefCount;
    InstanceTraits::Traits* pTraits;
    void* Prototype;
    void* DynamicSlots;
};

template <class T>
class SPtr
{
public:
    explicit SPtr(T* value) : pObject(value)
    {
        if (pObject)
            pObject->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: XML and XMLText dispatch tables.
extern const void* const Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
extern const void* const Scaleform_GFx_AS3_Instances_fl_XMLText_vftable[];

class Object : public Instance
{
protected:
    Object(InstanceTraits::Traits& traits) : Instance(traits) {}
};

class XML : public Object
{
public:
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    XML(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : Object(traits), Text(InitializeText(text)), Parent(parent)
    {
    }

    const ASString& InitializeText(const ASString& text)
    {
        const void* table = Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        memcpy(this, &table, sizeof(table));
        return text;
    }

    ASString Text;
    SPtr<XML> Parent;
};

class XMLText : public XML
{
public:
    XMLText(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : XML(traits, text, parent)
    {
        const void* table = Scaleform_GFx_AS3_Instances_fl_XMLText_vftable;
        memcpy(this, &table, sizeof(table));
    }

    virtual Pickable<XML> DeepCopy(XML* parent);

    static void operator delete(void* memory, MemoryHeap* heap);

    static void* operator new(size_t size, MemoryHeap* heap) throw()
    {
        return heap->Alloc(size, nullptr);
    }
};

// src: PC_PDB_2019 0x142184d40
Pickable<XML> XMLText::DeepCopy(XML* parent)
{
    InstanceTraits::Traits& traits = *pTraits;
    return Pickable<XML>(new (traits.pVM->pHeap) XMLText(traits, Text, parent));
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_DeepCopy

// @f4 0x142184e00  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:792
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_XMLParser_DefaultExpatCallback()
{
}

// @f4 0x142184e10  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4316
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_DeleteByIndex() {
}

// @f4 0x142184e20  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2548
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteByIndex {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(UPInt index) throw();
};

template <class T, int Stat, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, SizePolicy> >
{
public:
    UPInt GetSize() const { return this->Size; }
    T& operator[](UPInt index) { return this->Data[index]; }
};

namespace GFx { namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x18];
public:
    virtual ~RefCountBaseGC() throw();
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        if (pObject)
            Release();
    }
    void SetNull() throw()
    {
        T* old = pObject;
        if (old)
        {
            if ((uintptr_t)old & 1)
                pObject = (T*)((uintptr_t)old - 1);
            else if (old->RefCount & 0x3FFFFF)
            {
                old->RefCount = old->RefCount - 1;
                old->ReleaseInternal();
            }
            pObject = 0;
        }
    }
    void Release() throw()
    {
        T* p = pObject;
        if ((uintptr_t)p & 1)
            pObject = (T*)((uintptr_t)p - 1);
        else if (p->RefCount & 0x3FFFFF)
        {
            p->RefCount = p->RefCount - 1;
            p->ReleaseInternal();
        }
    }
    T* pObject;
};

namespace Instances { namespace fl {

class XML : public RefCountBaseGC<328>
{
public:
    char pad24[0x48 - 0x28];
    SPtr<XML> pParent;          // 0x48
};

class XMLElement : public XML
{
public:
    virtual void DeleteByIndex(UPInt ind);

    char pad50[0x88 - 0x50];
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;     // 0x88
};

// src: PC_PDB_2019 0x142184e20
void XMLElement::DeleteByIndex(UPInt ind)
{
    if (ind < Children.GetSize())
    {
        XML* pChild = Children[ind].pObject;
        if (pChild)
            pChild->pParent.SetNull();
        Children.RemoveAt(ind);
    }
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteByIndex

// @f4 0x142184ea0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4311
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_DeleteChildren() {
}

// @f4 0x142184eb0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2513
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteChildren {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142184eb0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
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
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p);
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    RemoveAt(UPInt index);
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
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
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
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
    typedef SPtr<T> SelfType;
public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
public:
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
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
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
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
private:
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
};
template <int Stat> class RefCountCollector;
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
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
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
private:
    struct Pair
    {
    };
};
class Traits : public GASRefCountBase, public Slots
{
};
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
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
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances
{
    namespace fl
    {
        class XMLAttr;
    }
}
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        typedef ArrayLH<SPtr<Namespace> > NamespaceH;
    public:
        void SetParent(XML* parent) { Parent = parent;}
    protected:
        ASString    Text;
        SPtr<XML>   Parent;
    };
}}
namespace Instances { namespace fl
{
    class XMLElement : public XML
    {
    public:
        virtual void DeleteChildren(XML* child);
    private:
        SPtr<Namespace>         Ns;
        NamespaceH              Namespaces;
        ArrayLH<SPtr<XMLAttr> > Attrs;
        ArrayLH<SPtr<XML> >     Children;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void XMLElement::DeleteChildren(XML* child)
    {
        const UPInt size = Children.GetSize();
        if (child)
        {
            for (UPInt i = 0; i < size; ++i)
            {
                XML* xml = Children[i];
                if (xml == child)
                {
                    if (xml)
                        xml->SetParent(0);
                    Children.RemoveAt(i);
                    break;
                }
            }
        }
        else
        {
            for (UPInt i = 0; i < size; ++i)
            {
                XML* xml = Children[i];
                if (xml)
                    xml->SetParent(0);
            }
            Children.Clear();
        }
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteChildren

// @f4 0x142184fe0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1990
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_DeleteProperty {
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

namespace Impl {

class SparseArray
{
public:
    enum OP { opInsert, opRemove };
    void RemoveMultipleAt(unsigned long long ind, unsigned long long num, OP op);

    unsigned long long Length;
};

}

class Object
{
public:
    virtual void vfn0();
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    char pad[0x38];
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
public:
};

class Array : public Object
{
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    Impl::SparseArray SA;   // 0x40
};

// src: PC_PDB_2019 0x142184fe0
CheckResult Array::DeleteProperty(const Multiname& prop_name)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind).Result)
    {
        if (ind >= SA.Length)
            return false;
        SA.RemoveMultipleAt(ind, 1, Impl::SparseArray::opRemove);
        return true;
    }
    return AS3::Object::DeleteProperty(prop_name);
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_DeleteProperty

// @f4 0x142185080  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4601
void Scaleform_GFx_AS3_Object_DeleteProperty(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_XML_DeleteProperty(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_Object_DeleteProperty(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1421850a0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2073
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteProperty {
// src: PC_PDB_2019 0x1421850a0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        void RemoveAt(unsigned __int64 index);

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                bool Result;
            };

            // src: PDB 1.10.155 (member, GetKind, IsAttr)
            class Multiname
            {
            public:
                Abc::MultinameKind GetKind() const { return Kind; }
                // 8: the attribute flag of the kind
                bool IsAttr() const { return (static_cast<unsigned int>(GetKind()) & 0x8) != 0; }

                Abc::MultinameKind Kind;
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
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

            // src: PDB 1.10.155 (member, operator=, SetPtr, Release, conversion)
            template <class T>
            class SPtr
            {
            public:
                SPtr& operator=(T* p) { return SetPtr(p); }

                SPtr& SetPtr(T* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                        {
                            p->AddRef();
                        }
                        Release();
                        pObject = p;
                    }
                    return *this;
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

                operator T*() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (base, slots, layout)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknownVirtual028();
                virtual void unknown030();
                virtual void unknown038();

            protected:
                virtual CheckResult DeleteProperty(const Multiname& prop_name);

            public:
                uint8_t unknown028[0x18];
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

                    // src: PDB 1.10.155 (base, members, SetParent, Matches)
                    class XML : public Object
                    {
                    public:
                        void SetParent(XML* parent) { Parent = parent; }
                        bool Matches(const Multiname& prop_name) const;

                        uint8_t unknown040[0x8];
                        SPtr<XML> Parent;
                    };

                    class XMLAttr : public XML
                    {
                    };

                    // src: PDB 1.10.155 (base, members, GetAttr, DeleteProperty)
                    class XMLElement : public XML
                    {
                    public:
                        XMLAttr* GetAttr(unsigned __int64 index) const { return Attrs[index]; }

                        uint8_t unknown050[0x20];
                        ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;

                    protected:
                        virtual CheckResult DeleteProperty(const Multiname& prop_name);
                    };

                    CheckResult XMLElement::DeleteProperty(const Multiname& prop_name)
                    {
                        // an attribute name deletes matching attributes
                        if (prop_name.IsAttr())
                        {
                            // removing one moves the rest down, so the index only advances past a kept one
                            for (unsigned __int64 index = 0; index < Attrs.GetSize();)
                            {
                                XMLAttr* attribute = GetAttr(index);
                                if (attribute->Matches(prop_name))
                                {
                                    attribute->SetParent(0);
                                    Attrs.RemoveAt(index);
                                }
                                else
                                {
                                    ++index;
                                }
                            }
                            return true;
                        }

                        // any other name deletes matching children
                        for (unsigned __int64 index = 0; index < Children.GetSize();)
                        {
                            XML* node = Children[index];
                            if (node->Matches(prop_name))
                            {
                                node->SetParent(0);
                                Children.RemoveAt(index);
                            }
                            else
                            {
                                ++index;
                            }
                        }
                        return true;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_DeleteProperty

// @f4 0x142185460  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_Triple {
namespace Scaleform {

namespace GFx {

struct ASStringNode
{
    void ReleaseNode();

    char pad00[0x18];
    uint32_t RefCount;      // 0x18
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

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

namespace Impl {

template <class T1, class T2, class T3>
struct Triple
{
    T1 first;
    T2 second;
    T3 third;
};

}
}
}

template <class T> struct ConstructorMov { static void DestructArray(T* p, size_t count); };

// src: PC_PDB_2019 0x142185460
template <>
void ConstructorMov<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long> >::DestructArray(
    GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long>* p, size_t count)
{
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p)
        p->~Triple();
}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Triple

// @f4 0x1421854b0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_XMLAttr {
struct RefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

void Scaleform_ConstructorMov_DestructArray_XMLAttr(uint64_t* p, uint64_t count)
{
    uint64_t* slot = p + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                LocalRefCounted* object = (LocalRefCounted*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_XMLAttr

// @f4 0x1421855f0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:745
namespace ns_Scaleform_GFx_AS3_XMLParser_EndDoctypeDeclExpatCallback {
namespace Scaleform {

struct ArrayDefaultPolicy;
template <class T, int StatId> struct AllocatorDH_POD;

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    void Resize(uint64_t newSize);

    T* pData;
    uint64_t size;
};

namespace GFx { namespace AS3 {

class XMLParser
{
public:
    enum Kind { Kind_Unknown };
    typedef ArrayDataDH<Kind, AllocatorDH_POD<Kind, 2>, ArrayDefaultPolicy> KindStack;

    void EndDoctypeDecl() { elementKinds.Resize(elementKinds.size - 1); }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    KindStack elementKinds;     // 0x48: what the parser is inside of, innermost last
};

} }

}

// expat calls this at the end of the document type declaration: the parser leaves it again.
void Scaleform_GFx_AS3_XMLParser_EndDoctypeDeclExpatCallback(void* userData)
{
    static_cast<Scaleform::GFx::AS3::XMLParser*>(userData)->EndDoctypeDecl();
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_EndDoctypeDeclExpatCallback

// @f4 0x142185600  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:625
namespace ns_Scaleform_GFx_AS3_XMLParser_EndElementExpatCallback {
struct RefCounted;

struct Object2
{
    const char* text;
};

struct XMLParser
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    XMLParser* head;
    uint32_t refCount;
    uint8_t unk24[0x1c];
    Object2* name;
    XMLParser* next;
    uint64_t count;
};

void Scaleform_GFx_AS3_XMLParser_SetNodeKind(XMLParser* object, int value);
void Scaleform_ArrayDataDH_Resize_AS3(XMLParser** list, uint64_t index);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

static inline void IncRef(XMLParser* object)
{
    uint32_t count = object->refCount;
    object->refCount = (count + 1) & 0x8fbfffff;
}

static inline void Release(XMLParser* object)
{
    uint32_t count = object->refCount;
    if ((count & 0x3fffff) == 0)
        return;
    object->refCount = count - 1;
    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
}

void Scaleform_GFx_AS3_XMLParser_EndElementExpatCallback(XMLParser* local, const char* name)
{
    Scaleform_GFx_AS3_XMLParser_SetNodeKind(local, 1);
    Scaleform_ArrayDataDH_Resize_AS3(&local->next, local->count - 1);

    XMLParser** slot = &local->head;
    while (*slot != 0)
    {
        XMLParser* node = *slot;
        XMLParser* next = node->next;
        if (next == 0)
            break;

        IncRef(next);
        if (&local != slot)
        {
            IncRef(next);
            XMLParser* old = *slot;
            if (old != 0)
            {
                if (((uintptr_t)old & 1) != 0)
                    *slot = (XMLParser*)((uintptr_t)old - 1);
                else
                    Release(old);
            }
            *slot = next;
        }

        if (strcmp(node->name->text, name) == 0)
        {
            if (((uintptr_t)next & 1) == 0)
                Release(next);
            return;
        }
        if (((uintptr_t)next & 1) == 0)
            Release(next);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_EndElementExpatCallback

// @f4 0x142185750  Scaleform/gfx/as3/obj/as3_obj_array.h:140
int Scaleform_GFx_AS3_Impl_CompareAsString_Compare();

bool Scaleform_GFx_AS3_Impl_CompareAsString_Equal()
{
    return (Scaleform_GFx_AS3_Impl_CompareAsString_Compare() == 0);
}

// @f4 0x142185770  Scaleform/gfx/as3/obj/as3_obj_array.h:216
namespace ns_Scaleform_GFx_AS3_Impl_CompareOn_Equal {
namespace Scaleform
{
    template<class T1, class T2>
    struct Pair
    {
        T1 First;
        T2 Second;
    };

    struct ArrayDefaultPolicy;

    template<class T, int SID, class SizePolicy>
    class ArrayDH;

    namespace GFx { namespace AS3
    {
        typedef double Number;

        class Value;
        class VM;

        namespace Impl
        {
            class CompareOn
            {
            public:
                bool Equal(const Pair<const Value*, unsigned long>& a, const Pair<const Value*, unsigned long>& b) const;

            private:
                Number Compare(const Value& a, const Value& b) const;

                VM&                                                Vm;
                const ArrayDH<Value, 2, ArrayDefaultPolicy>&         Fields;
                const ArrayDH<unsigned long, 2, ArrayDefaultPolicy>& Flags;
            };

            // src: PC_PDB_2019 0x142185770
            bool CompareOn::Equal(const Pair<const Value*, unsigned long>& a, const Pair<const Value*, unsigned long>& b) const
            {
                return Compare(*a.First, *b.First) == 0;
            }
        }
    } }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_CompareOn_Equal

// @f4 0x1421857a0  Scaleform/gfx/as3/obj/as3_obj_array.h:173
namespace ns_Scaleform_GFx_AS3_Impl_CompareValuePtr_Equal {
// src: PC_PDB_2019 0x1421857a0
namespace Scaleform
{
	template <class T1, class T2>
	struct Pair
	{
		T1	first;
		T2	second;
	};

	namespace GFx
	{
		namespace AS3
		{
			class Value;
			class VM;

			namespace Impl
			{
				// Orders a pair of values; a result of zero means the two values are equal.
				struct CompareValuePtr
				{
					const bool	Desc;
					VM&			Vm;
					const Value& Func;

					bool	Equal(const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& a,
								const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& b) const;

				private:
					int		Compare(const Value& a, const Value& b) const;
				};

				bool CompareValuePtr::Equal(const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& a,
											const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& b) const
				{
					return Compare(*a.first, *b.first) == 0;
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_CompareValuePtr_Equal

// @f4 0x1421859b0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4231
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EqualsInternal {
struct XML
{
    virtual int unk00();
    virtual int unk08();
    virtual int unk10();
    virtual int unk18();
    virtual int unk20();
    virtual int unk28();
    virtual int unk30();
    virtual int unk38();
    virtual int unk40();
    virtual int unk48();
    virtual int unk50();
    virtual int unk58();
    virtual int unk60();
    virtual int unk68();
    virtual int unk70();
    virtual int unk78();
    virtual int unk80();
    virtual int unk88();
    virtual int unk90();
    virtual int unk98();
    virtual int unka0();
    virtual int unka8();
    virtual int unkb0();
    virtual int unkb8();
    virtual int unkc0();
    virtual int unkc8();
    virtual int unkd0();

    uint8_t field08[0x38];
    void* field40;
};

int Scaleform_GFx_AS3_Instances_fl_XML_EqualsInternal(XML* a, XML* other)
{
    if (a == other)
        return Scaleform::GFx::AS3::true3;

    int bKind = other->unkd0();
    int aKind = a->unkd0();
    if (aKind != bKind)
        return Scaleform::GFx::AS3::false3;

    return a->field40 != other->field40 ? 2 : 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EqualsInternal

// @f4 0x142185a30  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3014
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_EqualsInternal {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            enum Boolean3
            {
                boolean_undefined = 0,
                boolean_true = 1,
                boolean_false = 2
            };

            namespace Instances
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        virtual Boolean3 EqualsInternal(const XML& other);

                        uint8_t unknown008[0x50];
                        uint64_t unknown058;
                    };

                    class XMLAttr : public XML
                    {
                    };
                }
            }
        }
    }
}

Scaleform::GFx::AS3::Boolean3 Scaleform_GFx_AS3_Instances_fl_XMLAttr_EqualsInternal(
    Scaleform::GFx::AS3::Instances::fl::XMLAttr* object,
    const Scaleform::GFx::AS3::Instances::fl::XML& other)
{
    Scaleform::GFx::AS3::Boolean3 result =
        object->Scaleform::GFx::AS3::Instances::fl::XML::EqualsInternal(other);
    if (result == Scaleform::GFx::AS3::boolean_undefined)
    {
        result = (object->unknown058 == other.unknown058)
            ? Scaleform::GFx::AS3::boolean_true
            : Scaleform::GFx::AS3::boolean_false;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_EqualsInternal

// @f4 0x142185a70  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3148
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_EqualsInternal {
int Scaleform_GFx_AS3_Instances_fl_XML_EqualsInternal();

int Scaleform_GFx_AS3_Instances_fl_XMLComment_EqualsInternal()
{
    int result = Scaleform_GFx_AS3_Instances_fl_XML_EqualsInternal();
    return (result == 0 ? 1 : result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_EqualsInternal

// @f4 0x142185a90  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1525
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_EqualsInternal {
namespace Scaleform {

// src: PC_PDB_2019 array type; capacity follows the size.
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PC_PDB_2019 type of the XML element arrays.
template <class T, int Stat, class Policy>
class ArrayLH
{
public:
    const T& operator[](size_t index) const { return Data[index]; }
    size_t GetSize() const { return Size; }
    const T* GetDataPtr() const { return Data; }

private:
    T* Data;
    size_t Size;
    Policy PolicyData;
};

namespace GFx {

struct ASStringNode;

// src: PC_PDB_2019 type name; equality compares interned string nodes.
class ASString
{
public:
    bool operator==(const ASString& other) const { return pNode == other.pNode; }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Traits;
class VM;

// src: reasoned names for the common object state preceding the XML fields.
class Object
{
public:
    virtual ~Object();

private:
    Object* pNext;
    Object* pPrev;
    uintptr_t RefCount;
    VM* pVM;
    Traits* pTraits;
    Object* pPrototype;
    void* pDynamicSlots;
};

// src: PC_PDB_2019 enum type; values inferred from the comparison paths.
enum Boolean3
{
    Boolean3_Undefined,
    Boolean3_True,
    Boolean3_False
};

// src: PC_PDB_2019 pointer type in the XML layouts.
template <class T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }

private:
    T* pObject;
};

// src: PC_PDB_2019 return type of AbstractEqual.
class CheckResult
{
public:
    explicit CheckResult(bool succeeded) : Succeeded(succeeded) {}

private:
    bool Succeeded;
};

// src: PC_PDB_2019 member names; type and weak-reference masks identify retained values.
class Value
{
public:
    Value() : Flags(0), pWeakProxy(0) {}

    ~Value()
    {
        const uint32_t flags = Flags;
        const int kind = flags & KindMask;
        if (kind > LastPrimitiveKind)
        {
            const unsigned char weakRef = static_cast<unsigned char>(flags >> WeakRefShift);
            if (weakRef & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    void AssignUnsafe(Object* object) throw(); // Q14: These operations use the runtime's nonthrowing path.

private:
    enum
    {
        LastPrimitiveKind = 9,
        KindMask = 0x1f,
        WeakRefShift = 9
    };

    void ReleaseWeakRef() throw(); // Q14: These operations use the runtime's nonthrowing path.
    void ReleaseInternal() throw(); // Q14: These operations use the runtime's nonthrowing path.

    uint32_t Flags;
    void* pWeakProxy;
    uint64_t ValueData;
    uint64_t ExtraData;
};

CheckResult AbstractEqual(bool& result, const Value& left, const Value& right) throw(); // Q14: These operations use the runtime's nonthrowing path.

namespace Instances {
namespace fl {

// src: PC_PDB_2019 XML base class.
class Object : public AS3::Object
{
};

// src: PC_PDB_2019 type name; namespace equality compares the URI and kind.
class Namespace
{
public:
    bool operator==(const Namespace& other) const
    {
        return Uri == other.Uri && ((Flags ^ other.Flags) & KindMask) == 0;
    }

private:
    enum { KindMask = 0xf };

    virtual ~Namespace();

    Namespace* pNext;
    Namespace* pPrev;
    uintptr_t RefCount;
    VM* pVM;
    unsigned char Flags;
    unsigned UriHash;
    void* pFactory;
    ASString Uri;
};

// src: PC_PDB_2019 layout
class XML : public Object
{
public:
    virtual Boolean3 EqualsInternal(const XML& other);

protected:
    ASString Text;
    SPtr<XML> Parent;
};

// src: PC_PDB_2019 type name; content equality compares the name, namespace and text.
class XMLAttr : public XML
{
public:
    bool operator==(const XMLAttr& other) const
    {
        return Text == other.Text &&
               ((!Ns.GetPtr() && Ns.GetPtr() == other.Ns.GetPtr()) ||
                (Ns.GetPtr() && other.Ns.GetPtr() && *Ns == *other.Ns)) &&
               Data == other.Data;
    }

private:
    SPtr<Namespace> Ns;
    ASString Data;
};

// src: PC_PDB_2019 layout
class XMLElement : public XML
{
public:
    virtual Boolean3 EqualsInternal(const XML& other);

private:
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

// src: PC_PDB_2019 0x142185a90
Boolean3 XMLElement::EqualsInternal(const XML& other)
{
    Boolean3 result = XML::EqualsInternal(other);
    if (result == Boolean3_Undefined)
    {
        const XMLElement& element = static_cast<const XMLElement&>(other);
        if (!(*Ns == *element.Ns))
            return Boolean3_False;

        const size_t attrCount = Attrs.GetSize();
        if (attrCount != element.Attrs.GetSize())
            return Boolean3_False;
        const size_t childCount = Children.GetSize();
        if (childCount != element.Children.GetSize())
            return Boolean3_False;

        for (size_t index = 0; index < attrCount; ++index)
        {
            const XMLAttr& attr = *Attrs[index];
            bool found = false;
            for (size_t match = 0; match < attrCount; ++match)
            {
                if (attr == *element.Attrs[match])
                {
                    found = true;
                    break;
                }
            }

            if (!found)
                return Boolean3_False;
        }

        for (size_t childIndex = 0; childIndex < childCount; ++childIndex)
        {
            bool r;
            {
                Value right;
                right.AssignUnsafe(element.Children[childIndex].GetPtr());
                Value left;
                left.AssignUnsafe(Children[childIndex].GetPtr());
                AbstractEqual(r, left, right);
            }
            if (!r)
                return Boolean3_False;
        }

        result = Boolean3_True;
    }
    return result;

}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_EqualsInternal

// @f4 0x142185c90  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3088
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_EqualsInternal {
namespace Scaleform { namespace GFx { namespace AS3 {
enum Boolean3 { undefined3, true3, false3 };
namespace Instances { namespace fl {
class XML {
public:
    virtual ~XML();
    virtual Boolean3 EqualsInternal(const XML& other);
};
class XMLProcInstr : public XML {
public:
    virtual Boolean3 EqualsInternal(const XML& other);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* Target;   // 50 (ASString node)
};
}}
}}}

// src: PC_PDB_2019 0x142185c90
Scaleform::GFx::AS3::Boolean3 Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::EqualsInternal(const XML& other) {
    Boolean3 result = XML::EqualsInternal(other);
    if (result == undefined3)
        result = Target == static_cast<const XMLProcInstr&>(other).Target ? true3 : false3;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_EqualsInternal

// @f4 0x142185cd0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4477
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EscapeAttributeValue {
struct ASStringNode
{
    const char* data;
    uint8_t unk08[0x18];
    uint32_t length;
};

struct ASString
{
    ASStringNode* text;
};

struct XmlOutput;

uint32_t Scaleform_UTF8Util_DecodeNextChar_Advance0(const char** position);
void Scaleform_StringBuffer_AppendString_char(XmlOutput* output, const char* entity, uint32_t length);
void Scaleform_StringBuffer_AppendChar(XmlOutput* output, uint32_t codepoint);

void Scaleform_GFx_AS3_Instances_fl_XML_EscapeAttributeValue(XmlOutput* buf, ASString* source)
{
    const ASStringNode* text = source->text;
    const char* position = text->data;
    const char* end = position + text->length;

    while (position < end)
    {
        uint32_t codepoint = Scaleform_UTF8Util_DecodeNextChar_Advance0(&position);
        switch (codepoint)
        {
        case 9:
            Scaleform_StringBuffer_AppendString_char(buf, "&#x9;", 5);
            break;
        case 10:
            Scaleform_StringBuffer_AppendString_char(buf, "&#xA;", 5);
            break;
        case 13:
            Scaleform_StringBuffer_AppendString_char(buf, "&#xD;", 5);
            break;
        case 60:
            Scaleform_StringBuffer_AppendString_char(buf, "&lt;", 4);
            break;
        case 34:
            Scaleform_StringBuffer_AppendString_char(buf, "&quot;", 6);
            break;
        case 39:
            Scaleform_StringBuffer_AppendString_char(buf, "&apos;", 6);
            break;
        case 38:
            Scaleform_StringBuffer_AppendString_char(buf, "&amp;", 5);
            break;
        default:
            Scaleform_StringBuffer_AppendChar(buf, codepoint);
            break;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EscapeAttributeValue

// @f4 0x142185e50  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4446
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EscapeElementValue {
namespace Scaleform {

class StringBuffer
{
public:
    void AppendChar(unsigned long uchar);
    void AppendString(const char* putf8str, long long lenInBytes = -1);
};

namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
}

namespace GFx {

struct ASStringNode
{
    const char* pData;
    char pad08[0x18];
    unsigned long Size;
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

namespace AS3 { namespace Instances { namespace fl {

class XML
{
public:
    static void EscapeElementValue(StringBuffer& buf, const ASString& v);
};

}}}}}

// src: PC_PDB_2019 0x142185e50
void Scaleform::GFx::AS3::Instances::fl::XML::EscapeElementValue(Scaleform::StringBuffer& buf, const Scaleform::GFx::ASString& v)
{
    const char* psrc = v.pNode->pData;
    const char* pend = psrc + v.pNode->Size;
    while (psrc < pend)
    {
        unsigned long c = Scaleform::UTF8Util::DecodeNextChar_Advance0(&psrc);
        switch (c)
        {
        case '"':
            buf.AppendString("&quot;", 6);
            break;
        case '&':
            buf.AppendString("&amp;", 5);
            break;
        case '\'':
            buf.AppendString("&apos;", 6);
            break;
        case '<':
            buf.AppendString("&lt;", 4);
            break;
        case '>':
            buf.AppendString("&gt;", 4);
            break;
        default:
            buf.AppendChar(c);
            break;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EscapeElementValue

// @f4 0x142185f20  Scaleform/gfx/as3/obj/as3_obj_function.cpp:511
namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_Execute {
struct CheckTypeTF;
struct Class;
struct Traits;
struct Object4;

struct CheckTypeTF
{
    uint8_t pad0[0x28];
    Traits* pTraits;
    uint8_t pad30[0x20];
    Class* DataTypeClass;
};

struct Class
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Traits
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object4* m8;
};

extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
extern "C" void* Scaleform_GFx_AS3_VM_GetClassTraits(void*, void*);
extern "C" bool Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf(void*, void*);
extern "C" void Scaleform_GFx_AS3_VM_ThrowTypeError(void*, void*);
extern "C" void Scaleform_GFx_AS3_Instances_ThunkFunction_Execute(CheckTypeTF*, void*, int, void*, bool);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_Instances_CheckTypeTF_Execute(CheckTypeTF* apArg1, void* _this, unsigned int argc, void* argv, bool discard_result)
{
    StackObj30 tmp;
    Class* dataType = apArg1->DataTypeClass;
    void* value = dataType->m28;
    Traits* vmHolder = apArg1->pTraits;
    void* vm = vmHolder->m80;
    void* traits = Scaleform_GFx_AS3_VM_GetClassTraits(vm, _this);
    bool result2 = Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf(value, traits);
    if (!result2)
    {
        Traits* vmHolder2 = apArg1->pTraits;
        void* vm2 = vmHolder2->m80;
        void* result3 = Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x40a, vm2);
        Scaleform_GFx_AS3_VM_ThrowTypeError(vm2, result3);
        Object4* ref = tmp.m8;
        if (--ref->m18 != 0)
        {
            return;
        }
        Scaleform_GFx_ASStringNode_ReleaseNode(ref);
    }
    else
    {
        Scaleform_GFx_AS3_Instances_ThunkFunction_Execute(apArg1, _this, argc, argv, discard_result);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_Execute

// @f4 0x142186310  Scaleform/gfx/as3/obj/as3_obj_function.cpp:189
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_FunctionBase_Execute() {
}

// @f4 0x142186320  Scaleform/gfx/as3/obj/as3_obj_global.cpp:136
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_GlobalObject_Execute() {
}

// @f4 0x1421866b0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:470
namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_Execute {
struct ThunkFunction;
struct Object2;
struct Object3;

struct ThunkFunction
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x18];
    void* m48;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct ValueA
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

struct ValueB
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(void*);
extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(void*);
extern "C" void Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(void*, void*, void*, void*, int, void*, unsigned char);
extern "C" void* Scaleform_GFx_AS3_Value_GetUndefined();
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);

void Scaleform_GFx_AS3_Instances_ThunkFunction_Execute(ThunkFunction* this_, void* _this, unsigned int argc, void* argv, bool discard_result)
{
    ValueB tmp;
    ValueA tmp2;
    void* thunk = this_->m48;
    tmp.m0 = 5;
    tmp.m8 = 0;
    tmp.m10 = thunk;
    void* vm = this_->m28->m80;
    ValueA* result = (ValueA*)Scaleform_GFx_AS3_Value_GetUndefined();
    tmp2.m0 = result->m0;
    tmp2.m8 = result->m8;
    tmp2.m10 = result->m10;
    tmp2.m18 = result->m18;
    uint32_t flags = result->m0;
    if ((int)(flags & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags >> 9);
        if ((shifted & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(result);
        }
        else
        {
            Scaleform_GFx_AS3_Value_AddRefInternal(result);
        }
    }
    bool notDiscard = !discard_result;
    Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(vm, &tmp, _this, &tmp2, argc, argv, notDiscard);
    uint32_t flags2 = tmp2.m0;
    if ((int)(flags2 & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags2 >> 9);
        if ((shifted & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&tmp2);
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&tmp2);
        }
    }
    uint32_t flags3 = tmp.m0;
    if ((int)(flags3 & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags3 >> 9);
        if ((shifted & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&tmp);
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&tmp);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_Execute

// @f4 0x1421867d0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:491
namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_ExecuteUnsafe {
struct CheckTypeTF;
struct Object2;
struct Traits;
struct Object4;
struct Object5;

struct CheckTypeTF
{
    uint8_t pad0[0x28];
    Traits* pTraits_pObject;
    uint8_t pad30[0x20];
    Object2* DataTypeClass;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Traits
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object4* m8;
};

extern "C" void* Scaleform_GFx_AS3_VM_GetClassTraits(void*, void*);
extern "C" unsigned char Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf(void*, void*);
extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
extern "C" void Scaleform_GFx_AS3_VM_ThrowTypeError(void*, void*);
extern "C" void Scaleform_GFx_AS3_Instances_ThunkFunction_ExecuteUnsafe(CheckTypeTF*, void*, void*, int, void*);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_Instances_CheckTypeTF_ExecuteUnsafe(CheckTypeTF* apArg1, void* _this, void* apArg3, unsigned int argc, void* argv)
{
    StackObj30 tmp;
    void* value = apArg1->DataTypeClass->m28;
    void* vm = apArg1->pTraits_pObject->m80;
    void* result = Scaleform_GFx_AS3_VM_GetClassTraits(vm, _this);
    unsigned char result2 = Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf(value, result);
    if (result2 == 0)
    {
        void* value4 = apArg1->pTraits_pObject->m80;
        void* result3 = Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x40a, value4);
        Scaleform_GFx_AS3_VM_ThrowTypeError(value4, result3);
        Object4* ref = tmp.m8;
        if (--ref->m18 != 0)
        {
            return;
        }
        Scaleform_GFx_ASStringNode_ReleaseNode(ref);
    }
    else
    {
        Scaleform_GFx_AS3_Instances_ThunkFunction_ExecuteUnsafe(apArg1, _this, apArg3, argc, argv);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_ExecuteUnsafe

// @f4 0x142186890  Scaleform/gfx/as3/obj/as3_obj_function.cpp:415
namespace ns_Scaleform_GFx_AS3_Instances_Function_ExecuteUnsafe {
struct Function;
struct Object2;
struct Object3;

struct Function
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf4();
    virtual void vf6();
    virtual void vf3();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void* vf21(void*, int, void*, unsigned char) throw();
    uint8_t pad8[0x18];
    int m20; // +0x20
    uint8_t pad24[0x4];
    Object2* m28; // +0x28
    void Scaleform_GFx_AS3_Instances_Function_ExecuteUnsafe(void* apArg2, void* apArg3, unsigned int apArg4, void* apArg5);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0xa8];
    bool ma8; // +0xa8
};

void* Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Function*);
void* Scaleform_GFx_AS3_Instances_FunctionBase_RetrieveResult(Function*, void*);

void Function::Scaleform_GFx_AS3_Instances_Function_ExecuteUnsafe(void* _this, void* result, unsigned int argc, void* argv)
{
    this->vf21(_this, argc, argv, 0);
    if (this->m28->m80->ma8 == 0)
    {
        this->m20 = 0x8fbfffff & ((&this->m20)[0] + 1);
        Scaleform_GFx_AS3_VM_ExecuteCode((&this->m28->m80)[0], 1);
        if (!this->m28->m80->ma8)
        {
            Scaleform_GFx_AS3_Instances_FunctionBase_RetrieveResult(this, result);
        }
        if ((((unsigned __int64)this) & 1) == 0 && (0x3fffff & this->m20) != 0)
        {
            auto t1 = this->m20;
            this->m20 = t1 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_ExecuteUnsafe

// @f4 0x142186940  Scaleform/gfx/as3/obj/as3_obj_function.cpp:184
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_FunctionBase_ExecuteUnsafe() {
}

// @f4 0x142186950  Scaleform/gfx/as3/obj/as3_obj_function.cpp:464
namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_ExecuteUnsafe {
struct StackObj40
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

struct ThunkFunction;
struct Object2;

struct ThunkFunction
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x18];
    void* m48;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

void Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(void*, void*, void*, void*, int, void*, unsigned char);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);

void Scaleform_GFx_AS3_Instances_ThunkFunction_ExecuteUnsafe(ThunkFunction* apArg1, void* _this, void* result, unsigned int argc, void* argv)
{
    StackObj40 tmp;
    Object2* value = apArg1->m28;
    tmp.m10 = apArg1->m48;
    tmp.m0 = 5;
    tmp.m8 = 0;
    Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(value->m80, &tmp, _this, result, argc, argv, 0);
    unsigned int val = tmp.m0;
    int ty = val & 0x1f;
    if (ty > 9)
    {
        uint8_t shifted = (uint8_t)(val >> 9);
        if (shifted & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&tmp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&tmp);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_ExecuteUnsafe

// @f4 0x1421869d0  Scaleform/kernel/sf_hash.h:1387
void Scaleform_HashSetBase_FindAlt_Object(void*, void*);

void* Scaleform_Hash_Find_AS3(void* apArg1, void* apArg2)
{
    Scaleform_HashSetBase_FindAlt_Object(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1421869f0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:46
namespace ns_Scaleform_GFx_AS3_NamespaceArray_Find {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
    uint8_t unknown000[0x48];
};

bool StrictEqual(const Value& left, const Value& right);

struct NamespaceEntry
{
    uint8_t unknown000[0x38];
    const void* type;
    uint8_t unknown040[0x8];
    Value value;
};

struct NamespaceArray
{
    NamespaceEntry** entries;
    uint64_t count;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

struct Namespace
{
    uint8_t unknown000[0x38];
    const void* type;
    uint8_t unknown040[0x8];
    Value value;
};

}}}}}

bool Scaleform_GFx_AS3_NamespaceArray_Find(const Scaleform::GFx::AS3::NamespaceArray* object, const Scaleform::GFx::AS3::Instances::fl::Namespace& ns)
{
    uint64_t count = object->count;
    for (uint64_t index = 0; index < count; ++index)
    {
        Scaleform::GFx::AS3::NamespaceEntry* entry = object->entries[index];
        if (entry->type == ns.type && Scaleform::GFx::AS3::StrictEqual(entry->value, ns.value))
            return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_NamespaceArray_Find

// @f4 0x142186b20  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:66
namespace ns_Scaleform_GFx_AS3_NamespaceArray_FindByPrefix {
// src: PC_PDB_2019 0x142186b20
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    unsigned int RefCount;
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }
    ASStringNode* pNode;
};

namespace AS3 {

class Value
{
public:
    enum KindType { kUndefined = 0, kNamespace = 10, kObject = 12 };
    unsigned int Flags;
    void* Bonus;
    void* pValue;
    KindType GetKind() const { return (KindType)(Flags & 0x1F); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNull() const
    {
        unsigned int k = GetKind();
        return ((k - kObject) <= 3 || k == kNamespace) && pValue == 0;
    }
    ASStringNode* GetStringNode() const { return (ASStringNode*)pValue; }
};

namespace Instances { namespace fl {
class Namespace
{
public:
    char pad[0x48];
    Value Prefix; // +0x48
    const Value& GetPrefix() const { return Prefix; }
};
} }

class NamespaceArray
{
public:
    Instances::fl::Namespace** Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void* pHeap;

    bool FindByPrefix(const ASString& pref) const;
};

bool NamespaceArray::FindByPrefix(const ASString& pref) const
{
    bool found = false;
    const unsigned __int64 size = Size;
    unsigned __int64 i = 0;
    do
    {
        if (i >= size)
            break;
        const Value& prefix = Data[i]->GetPrefix();
        if (!prefix.IsUndefined() && !prefix.IsNull())
            found = (ASString(prefix.GetStringNode()) == pref);
        ++i;
    } while (!found);
    return found;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_NamespaceArray_FindByPrefix

// @f4 0x142186f30  Scaleform/gfx/as3/as3_object.h:887
namespace ns_Scaleform_GFx_AS3_Object_FindFixedSlot_ASString {
// src: PC_PDB_2019 0x142186f30

namespace Scaleform
{
    namespace GFx
    {
        class ASString;

        namespace AS3
        {
            class SlotInfo;
            class Traits;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    };
                }
            }

            class Object;

            // The fixed-slot lookup shared by every object.
            SlotInfo const* FindFixedSlot(const Traits& traits, ASString const& name,
                                          Instances::fl::Namespace const& ns, unsigned __int64& index,
                                          Object* pObject);

            class Object
            {
            public:
                SlotInfo const* FindFixedSlot(ASString const& name, Instances::fl::Namespace const& ns,
                                             unsigned __int64& index);

            private:
                uint8_t m_reserved[0x28];
                Traits* pTraits;
            };

            // src: PC_PDB_2019 0x142186f30
            SlotInfo const* Object::FindFixedSlot(ASString const& name, Instances::fl::Namespace const& ns,
                                                 unsigned __int64& index)
            {
                return Scaleform::GFx::AS3::FindFixedSlot(*pTraits, name, ns, index, this);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Object_FindFixedSlot_ASString

// @f4 0x142186f50  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4362
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_FindNamespaceByPrefix {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
};

class ASString {
public:
    ASStringNode* pNode;
};

namespace AS3 {

namespace Instances {
namespace fl {
class Namespace;
}
}

class VM {
public:
    uint8_t pad0[0x1C8];
    Instances::fl::Namespace* XMLNamespace;
};

class Traits {
public:
    uint8_t pad0[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl {

class XML {
public:
    uint8_t pad0[0x20];
    Traits* pTraits;
    uint8_t pad30[0x18];
    XML* Parent;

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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual Namespace* FindNamespaceByPrefix(const ASString& prefix, XML* lp) const;
};

// src: PC_PDB_2019 0x142186f50
Namespace* XML::FindNamespaceByPrefix(const ASString& prefix, XML* lp) const {
    if (Parent != lp) {
        return Parent->FindNamespaceByPrefix(prefix, lp);
    }

    if (strcmp(prefix.pNode->pData, "xml") == 0) {
        return pTraits->pVM->XMLNamespace;
    }

    return 0;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_FindNamespaceByPrefix

// @f4 0x1421870d0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4373
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_FindNamespaceByURI {
struct XML {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void* unk180(void* arg2, void* arg3);
};

struct ASStringNode {
    const uint8_t* text;
};

struct ASString {
    ASStringNode* holder;
};

struct VM {
    uint8_t unk000[0x1c8];
    void* result;
};

struct Traits {
    uint8_t unk000[0x80];
    VM* unk80;
};

struct Owner {
    uint8_t unk000[0x28];
    Traits* unk28;
    uint8_t unk030[0x18];
    XML* unk48;
};

extern const char* Scaleform_GFx_AS3_NS_XML;

// src: PC_PDB_2019 0x1421870d0
void* Scaleform_GFx_AS3_Instances_fl_XML_FindNamespaceByURI(Owner* owner, ASString* uri, void* lp)
{
    XML* field = owner->unk48;
    if (field != lp)
        return field->unk180(uri, lp);

    ASStringNode* holder = uri->holder;
    const char* str2 = Scaleform_GFx_AS3_NS_XML;
    const char* str1 = (const char*)holder->text;

    if (strcmp(str1, str2) == 0)
        return owner->unk28->unk80->result;

    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_FindNamespaceByURI

// @f4 0x142187130  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2638
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_FindNamespaceByURI {
namespace Scaleform
{
template <class T>
class ArrayLH
{
public:
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const { return Size; }
    const T& operator[](size_t index) const { return Data[index]; }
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

    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const ASConstString& other) const { return pNode == other.pNode; }
    bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }
};

class ASString : public ASConstString
{
};

namespace AS3
{
template <class T>
class SPtr
{
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Instances
{
namespace fl
{
class Namespace;
class XML;
}
}

class VM
{
public:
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
    Instances::fl::Namespace* pXMLNamespace;

    Instances::fl::Namespace* GetXMLNamespace() const { return pXMLNamespace; }
};

class Traits
{
public:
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
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Instances
{
namespace fl
{
class Namespace
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ASString Uri;

    const ASString& GetUri() const { return Uri; }
};

class XML
{
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lp) const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
    ASString Text;
    SPtr<XML> Parent;

    VM& GetVM() const { return pTraits->GetVM(); }
};

class XMLElement : public XML
{
public:
    virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lp) const;

    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace> > Namespaces;

    const SPtr<Namespace>* FindNamespace(const ASString& uri) const
    {
        for (size_t i = 0; i < Namespaces.GetSize(); ++i)
        {
            if (Namespaces[i]->GetUri() == uri)
            {
                return &Namespaces[i];
            }
        }
        return 0;
    }
};

// src: PC_PDB_2019 0x142187130
Namespace* XMLElement::FindNamespaceByURI(const ASString& uri, XML* lp) const
{
    Namespace* result = 0;
    const SPtr<Namespace>* pNs = FindNamespace(uri);
    if (pNs)
    {
        result = pNs->GetPtr();
    }
    else if (Parent != lp)
    {
        result = Parent->FindNamespaceByURI(uri, lp);
    }
    else if (uri == "xml")
    {
        result = GetVM().GetXMLNamespace();
    }
    return result;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_FindNamespaceByURI

// @f4 0x1421871f0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1591
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_FindNamespaceByURI {
struct NodeVtable {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
};

struct Node : NodeVtable {
    uint8_t unk08[0x30];
    void* unk38;
    Node* unk40;
    uint8_t unk48[8];
    Node* unk50;
    uint8_t unk58[0x128];
    virtual void* unk180(void* arg, int flags);
};

struct XMLList {
    uint8_t unk00[0x40];
    Node* node;
    void* FindNamespaceByURI(void** key);
};

bool Scaleform_GFx_AS3_IsXMLObject_Object(Node* node);
bool Scaleform_GFx_AS3_IsXMLListObject_Object(Node* node);

void* XMLList::FindNamespaceByURI(void** uri)
{
    Node* node = this->node;
    while (node)
    {
        if (Scaleform_GFx_AS3_IsXMLObject_Object(node))
            return node->unk180(uri, 0);

        if (!Scaleform_GFx_AS3_IsXMLListObject_Object(node))
            continue;

        Node* candidate = node->unk50;
        if (candidate && candidate->unk38 == *uri)
            return candidate;

        node = node->unk40;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_FindNamespaceByURI

// @f4 0x142187270  Scaleform/gfx/as3/obj/as3_obj_array.cpp:876
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_ForEach {
// src: PC_PDB_2019 0x142187270

typedef unsigned long long UPInt;
typedef unsigned int UInt32;
typedef long long SPInt;

namespace Scaleform { namespace GFx { namespace AS3 {

class Value {
public:
    unsigned int Flags;
    unsigned int Pad;
    unsigned __int64 D0, D1, D2;
};

namespace Impl {

class ArrayFunc {
public:
    virtual ~ArrayFunc() {}
    virtual void operator()(UInt32 ind, const Value& v) = 0;
};

typedef struct { size_t EntryCount; size_t SizeMask; } TableType;

struct HashNode {
    unsigned __int64 First;
    Value Second;
};

struct Entry {
    size_t NextInChain;
    size_t CachedHash;
    HashNode Val;
    bool IsEmpty() const { return NextInChain == (size_t)-2; }
};

class ValueArray {
public:
    Value* Data;
    UPInt Size;
    UPInt Capacity;
    UPInt pad;
    UPInt GetSize() const { return Size; }
    const Value& operator[](UPInt i) const { return Data[i]; }
};

class ValueHash {
public:
    TableType* pTable;
    const Entry& E(SPInt index) const { return ((Entry*)(pTable + 1))[index]; }

    struct ConstIterator {
        const ValueHash* pHash;
        SPInt Index;

        const HashNode* operator->() const { return &pHash->E(Index).Val; }

        bool IsEnd() const {
            return (pHash == NULL) || (pHash->pTable == NULL) ||
                   (Index > (SPInt)pHash->pTable->SizeMask);
        }

        void operator++() {
            if (Index <= (SPInt)pHash->pTable->SizeMask) {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        ConstIterator() : pHash(NULL), Index(0) {}
        ConstIterator(const ValueHash* h, SPInt index) : pHash(h), Index(index) {}
    };

    struct Iterator : ConstIterator {
        Iterator(const ValueHash* h, SPInt index) : ConstIterator(h, index) {}
    };

    Iterator Begin() {
        if (pTable == 0)
            return Iterator(NULL, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return Iterator(this, i0);
    }
    ConstIterator Begin() const { return const_cast<ValueHash*>(this)->Begin(); }
};

class SparseArray {
    UPInt Length;
    UPInt ValueHLowInd;
    UPInt ValueHHighInd;
    char pad_default[32];
    ValueArray ValueA;
    ValueHash ValueH;
public:
    void ForEach(ArrayFunc& f) const;
};

void SparseArray::ForEach(ArrayFunc& f) const
{
    const UPInt sizeA = ValueA.GetSize();
    for (UInt32 i = 0; i < sizeA; ++i)
        f(i, ValueA[i]);

    ValueHash::ConstIterator it = ValueH.Begin();
    while (!it.IsEnd())
    {
        f(static_cast<UInt32>(it->First), it->Second);
        ++it;
    }
}

}}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_ForEach

// @f4 0x1421873a0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2178
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachAttr {
// src: PC_PDB_2019 0x1421873a0
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname
{
public:
    char pad[0x10];
    unsigned int Kind;
    bool IsAttr() const { return (Kind & 0x1f) == 10; }
};

namespace Instances { namespace fl {

class XML
{
public:
    bool Matches(const Multiname& prop_name) const;
};

class XMLElement : public XML
{
public:
    class CallBack
    {
    public:
        virtual ~CallBack();
        virtual bool Call(unsigned __int64 pos); // slot 1 (+0x08)
    };
    char pad[0x70];
    XML** AttrsData;                  // +0x70
    unsigned __int64 AttrsSize;       // +0x78

    unsigned long ForEachAttr(const Multiname& prop_name, CallBack& cb);
};

unsigned long XMLElement::ForEachAttr(const Multiname& prop_name, CallBack& cb)
{
    unsigned long res = 0;
    if (prop_name.IsAttr())
    {
        const unsigned __int64 size = AttrsSize;
        for (unsigned __int64 i = 0; i < size; ++i)
        {
            XML* attr = AttrsData[i];
            if (attr->Matches(prop_name))
            {
                ++res;
                if (!cb.Call(i))
                    break;
            }
        }
    }
    return res;
}

} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachAttr

// @f4 0x142187920  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1814
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_ForEachChild_GC {
struct Array;

struct Array
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void Scaleform_GFx_AS3_Object_ForEachChild_GC(void*, void*, void*);
void Scaleform_GFx_AS3_Impl_SparseArray_ForEachChild_GC(void*, void*, void*);

void Scaleform_GFx_AS3_Instances_fl_Array_ForEachChild_GC(Array* apArg1, void* prcc, void* op)
{
    Scaleform_GFx_AS3_Object_ForEachChild_GC(apArg1, prcc, op);
    Scaleform_GFx_AS3_Impl_SparseArray_ForEachChild_GC(&apArg1->m40, prcc, op);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_ForEachChild_GC

// @f4 0x142187960  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:186
namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_Domain_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(self + 0x40) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x40));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_ForEachChild_GC

// @f4 0x1421879a0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:1005
namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_ForEachChild_GC {
// src: PC_PDB_2019 0x1421879a0

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct RefCountBaseGC {};
struct RefCountCollector {};

typedef void (*GCOp)(RefCountCollector*, const RefCountBaseGC**);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC(void* self, RefCountCollector* prcc, GCOp op);

struct Function {
    char reserved[0xd0];
    const RefCountBaseGC* ThunkTraits;
    const RefCountBaseGC* ThunkFunctionTraits;
    const RefCountBaseGC* MethodIndTraits;
    const RefCountBaseGC* VTableTraits;
};

extern "C" void Scaleform_GFx_AS3_ClassTraits_Function_ForEachChild_GC(Function* self, RefCountCollector* prcc, GCOp op)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC(self, prcc, op);
    if (self->ThunkTraits)
        op(prcc, &self->ThunkTraits);
    if (self->ThunkFunctionTraits)
        op(prcc, &self->ThunkFunctionTraits);
    if (self->MethodIndTraits)
        op(prcc, &self->MethodIndTraits);
    if (self->VTableTraits)
        op(prcc, &self->VTableTraits);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_ForEachChild_GC

// @f4 0x142187a20  Scaleform/gfx/as3/obj/as3_obj_function.cpp:779
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_ForEachChild_GC {
struct Function
{
    uint8_t unk00[0xf8];
    void* unkF8;
    void* unk100;
};

typedef void (*Callback)(void* context, void** field);

void Scaleform_GFx_AS3_InstanceTraits_Traits_ForEachChild_GC(Function* object, void* context, Callback callback);

void Scaleform_GFx_AS3_InstanceTraits_Function_ForEachChild_GC(Function* object, void* prcc, Callback op)
{
    Scaleform_GFx_AS3_InstanceTraits_Traits_ForEachChild_GC(object, prcc, op);
    if (object->unkF8 != 0)
        op(prcc, &object->unkF8);
    if (object->unk100 != 0)
        op(prcc, &object->unk100);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_ForEachChild_GC

// @f4 0x142187a80  Scaleform/gfx/as3/obj/as3_obj_function.cpp:447
namespace ns_Scaleform_GFx_AS3_Instances_Function_ForEachChild_GC {
struct Function;

struct Function
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

void Scaleform_GFx_AS3_ForEachChild_GC_ArrayDH(void*, void*, void*);
void Scaleform_GFx_AS3_Object_ForEachChild_GC(void*, void*, void*);

void Scaleform_GFx_AS3_Instances_Function_ForEachChild_GC(Function* apArg1, void* prcc, void* op)
{
    Scaleform_GFx_AS3_Object_ForEachChild_GC(apArg1, prcc, op);
    Scaleform_GFx_AS3_ForEachChild_GC_ArrayDH(prcc, &apArg1->m48, op);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_ForEachChild_GC

// @f4 0x142187ac0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:357
namespace ns_Scaleform_GFx_AS3_Instances_FunctionAOT_ForEachChild_GC {
struct FunctionAOT;

struct FunctionAOT
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void Scaleform_GFx_AS3_ForEachChild_GC_ArrayDH(void*, void*, void*);
void Scaleform_GFx_AS3_Object_ForEachChild_GC(void*, void*, void*);

void Scaleform_GFx_AS3_Instances_FunctionAOT_ForEachChild_GC(FunctionAOT* apArg1, void* prcc, void* op)
{
    Scaleform_GFx_AS3_Object_ForEachChild_GC(apArg1, prcc, op);
    Scaleform_GFx_AS3_ForEachChild_GC_ArrayDH(prcc, &apArg1->m50, op);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionAOT_ForEachChild_GC

// @f4 0x142187b00  Scaleform/gfx/as3/obj/as3_obj_global.cpp:505
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  uint64_t value1;
  uint64_t index;

  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  value1 = *(uint64_t *)(self + 0xd0);
  index = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(self + 200) + index * 8) != 0) {
        (*op)((uint64_t)(prcc), (uint64_t)(*(int64_t *)(self + 200) + index * 8));
      }
      index = index + 1;
    } while (index < value1);
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_ForEachChild_GC

// @f4 0x142187b80  Scaleform/gfx/as3/obj/as3_obj_global.cpp:1167
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_ForEachChild_GC {
struct Node
{
    char unk00[0xf0];
    void* unkF0;
};

void Scaleform_GFx_AS3_InstanceTraits_CTraits_ForEachChild_GC(Node* node);

void Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_ForEachChild_GC(Node* node, void* prcc, void (*op)(void*, void**))
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ForEachChild_GC(node);
    void** slot = &node->unkF0;
    if (*slot != 0)
        op(prcc, slot);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_ForEachChild_GC

// @f4 0x142187bc0  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:344
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_ForEachChild_GC {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <unsigned int N>
class RefCountBaseGC;

template <unsigned int N>
class RefCountCollector;

class Value
{
public:
    unsigned long Flags;                    // +0x00
    unsigned char m_rest[0x1C];             // +0x04
};

void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& value,
                              void (*callback)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

namespace Instances
{
namespace fl
{
class Namespace
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                                 void (*callback)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

    unsigned char m_pad_0008[0x40];         // +0x08
    Value Prefix;                           // +0x48
};

// src: PC_PDB_2019 0x142187bc0
void Namespace::ForEachChild_GC(RefCountCollector<328>* prcc,
                                void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const
{
    const unsigned int flags = Prefix.Flags;
    const bool bIsGCObject = ((flags >> 9) & 1) != 0;
    if (static_cast<int>(flags & 0x1F) > 0xA && !bIsGCObject)
        ForEachChild_GC_Internal(prcc, Prefix, op);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_ForEachChild_GC

// @f4 0x142187bf0  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:163
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_QName_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(self + 0x48) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x48));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_ForEachChild_GC

// @f4 0x142187c30  Scaleform/gfx/as3/obj/as3_obj_array.cpp:827
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_ForEachChild_GC {
// src: PC_PDB_2019 0x142187c30

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N> class RefCountCollector;
template <int N> class RefCountBaseGC;

typedef void (*GCOp)(RefCountCollector<328>*, RefCountBaseGC<328> const**);

struct Value {
    uint32_t flags;
    uint8_t data[28];
};

struct HashNode {
    uint64_t key;
    uint64_t link;
    uint64_t spare;
    Value value;
};

struct HashData {
    void* table;
    uint64_t count;
    HashNode nodes[1];
};

struct Hash {
    HashData* data;
    uint64_t reserved;

    struct Iterator {
        Hash* hash;
        int64_t index;

        Iterator() : hash(0), index(0) {}
        Iterator(const Iterator& other) : hash(other.hash), index(other.index) {}
        bool Valid() const;
        const Value& ValueAt() const;
        void Next();
    };

    Iterator Begin() const;
};

inline Hash::Iterator Hash::Begin() const
{
    Iterator it;
    uint64_t index = 0;
    if (!data) {
        it.hash = 0;
    } else {
        const uint64_t count = data->count;
        const uint8_t* node = (const uint8_t*)data + 0x10;
        do {
            if (*(const uint64_t*)node != (uint64_t)-2)
                break;
            ++index;
            node += 0x38;
        } while (index <= count);
        it.hash = (Hash*)this;
    }
    it.index = (int64_t)index;
    return it;
}

inline bool Hash::Iterator::Valid() const
{
    return hash != 0 && hash->data != 0 && index <= (int64_t)hash->data->count;
}

inline const Value& Hash::Iterator::ValueAt() const
{
    return hash->data->nodes[index].value;
}

inline void Hash::Iterator::Next()
{
    const uint64_t count = hash->data->count;
    if (index > (int64_t)count)
        return;
    ++index;
    if ((uint64_t)index > count)
        return;
    const uint64_t offset = (uint64_t)index * 0x38 + 0x10;
    uint8_t* node = (uint8_t*)hash->data + offset;
    do {
        if (*(uint64_t*)node != (uint64_t)-2)
            break;
        ++index;
        node += 0x38;
    } while ((uint64_t)index <= count);
}

namespace Impl {

class SparseArray {
public:
    uint64_t Length;
    uint64_t ValueHLowInd;
    uint64_t ValueHHighInd;
    Value DefaultValue;
    uint8_t ValueA[32];
    Hash ValueH;

    void ForEachChild_GC(RefCountCollector<328>* prcc, GCOp op) const;
};

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform_GFx_AS3_ForEachChild_GC_ArrayDH(void* prcc, const void* values, void* op);
void Scaleform_GFx_AS3_ForEachChild_GC_Internal(void* prcc, const void* value, void* op);

// src: PC_PDB_2019 0x142187c30
void Scaleform::GFx::AS3::Impl::SparseArray::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    Scaleform::GFx::AS3::GCOp op) const
{
    Scaleform_GFx_AS3_ForEachChild_GC_ArrayDH(prcc, ValueA, op);

    Hash::Iterator it;
    it = ValueH.Begin();
    while (it.Valid()) {
        const Value& value = it.ValueAt();
        const uint32_t word = value.flags;
        const int kind = (int)(word & 0x1f);
        const uint8_t shifted = (uint8_t)(word >> 9);
        if (kind > 10 && (shifted & 1) == 0)
            Scaleform_GFx_AS3_ForEachChild_GC_Internal(prcc, &value, op);
        it.Next();
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_ForEachChild_GC

// @f4 0x142187d40  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:279
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_ForEachChild_GC {
struct UserDefined;
struct Object2;

struct UserDefined
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

struct Object2
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC(void*, void*, void*);

void Scaleform_GFx_AS3_ClassTraits_UserDefined_ForEachChild_GC(UserDefined* apArg1, void* prcc, void* op)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC(apArg1, prcc, op);
    Object2* sub = (Object2*)&apArg1->md0;
    if (sub->m0 != 0)
    {
        ((void* (*)(void*, Object2*))op)(prcc, sub);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_ForEachChild_GC

// @f4 0x142187d80  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:459
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_ForEachChild_GC {
struct UserDefined;
struct Object2;

struct UserDefined
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_InstanceTraits_Traits_ForEachChild_GC(void*, void*, void*);

void Scaleform_GFx_AS3_InstanceTraits_UserDefined_ForEachChild_GC(UserDefined* apArg1, void* prcc, void* op)
{
    Scaleform_GFx_AS3_InstanceTraits_Traits_ForEachChild_GC(apArg1, prcc, op);
    Object2* sub = (Object2*)&apArg1->md8;
    if (sub->m0 != 0)
    {
        ((void (*)(void*, Object2*))op)(prcc, sub);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_ForEachChild_GC

// @f4 0x142187dc0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4155
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_XML_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(self + 0x48) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x48));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ForEachChild_GC

// @f4 0x142187ec0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:919
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  uint64_t value1;
  uint64_t index;
  uint64_t index2;

  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(self + 0x48) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x48));
  }
  if (*(int64_t *)(self + 0x50) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x50));
  }
  value1 = *(uint64_t *)(self + 0x60);
  index = 0;
  index2 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(self + 0x58) + index2 * 8) != 0) {
        (*op)((uint64_t)(prcc), (uint64_t)(*(int64_t *)(self + 0x58) + index2 * 8));
      }
      index2 = index2 + 1;
    } while (index2 < value1);
  }
  value1 = *(uint64_t *)(self + 0x78);
  index2 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(self + 0x70) + index2 * 8) != 0) {
        (*op)((uint64_t)(prcc), (uint64_t)(*(int64_t *)(self + 0x70) + index2 * 8));
      }
      index2 = index2 + 1;
    } while (index2 < value1);
  }
  value1 = *(uint64_t *)(self + 0x90);
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(self + 0x88) + index * 8) != 0) {
        (*op)((uint64_t)(prcc), (uint64_t)(*(int64_t *)(self + 0x88) + index * 8));
      }
      index = index + 1;
    } while (index < value1);
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachChild_GC

// @f4 0x142187fc0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:879
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_XMLList_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  uint64_t value1;
  uint64_t index;

  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(self + 0x40) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x40));
  }
  if (*(int64_t *)(self + 0x50) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x50));
  }
  value1 = *(uint64_t *)(self + 0x60);
  index = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(self + 0x58) + index * 8) != 0) {
        (*op)((uint64_t)(prcc), (uint64_t)(*(int64_t *)(self + 0x58) + index * 8));
      }
      index = index + 1;
    } while (index < value1);
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_ForEachChild_GC

// @f4 0x1421880a0  Scaleform/kernel/sf_hash.h:172
namespace ns_Scaleform_HashsetCachedEntry_Free_Value {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    struct HashFunctor {};

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* value;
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

}
}

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    void Free();

    __int64 NextInChain;        // 0x00
    unsigned __int64 HashValue; // 0x08
    C Value;                    // 0x10
};

// src: PC_PDB_2019 0x1421880a0
template <>
void HashsetCachedEntry<GFx::AS3::Value, GFx::AS3::Value::HashFunctor>::Free()
{
    Value.GFx::AS3::Value::~Value();
    NextInChain = -2;
}

}
}   // namespace ns_Scaleform_HashsetCachedEntry_Free_Value

// @f4 0x142188100  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_uint64 {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t* flags, uint32_t value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t* flags, uint32_t value);

struct TaskState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t flags;
};

void Scaleform_HashsetCachedNodeEntry_Free_uint64(TaskState* state)
{
    uint32_t flags = state->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint32_t value = flags >> 9;
        if ((value & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&state->flags, value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&state->flags, value);
    }
    state->unk00 = 0xfffffffffffffffeULL;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_uint64

// @f4 0x142188160  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Array_3 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Array_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Array_3)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_Array(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Array_3(Scaleform_GFx_AS3_ThunkFunc0_Method_Array_3_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Array_3

// @f4 0x142188230  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Array_7 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Array_7_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Array_7)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Array_7(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Array_7(Scaleform_GFx_AS3_ThunkFunc0_Method_Array_7_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Array_7

// @f4 0x142188560  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Date_9 {
// src: PC_PDB_2019 0x142188560
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_Date_9_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_9)(void*, double*);
double Scaleform_GFx_NumberUtil_NaN(void*, void*, void*, void*);

struct Obj
{
    char m_pad[0x10];
    char* m_table;
};

struct Result
{
    int m_flags;
    char m_pad[0xc];
    double m_value;
    double m_bits;
};

struct Frame
{
    void* m_vm;
    void* m_result;
    double m_value;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_Date(void* info, void* vm, void* obj, void* result, void* args)
{
    Frame f;
    f.m_vm = vm;
    f.m_result = result;
    char* table = ((Obj*)obj)->m_table;
    f.m_value = Scaleform_GFx_NumberUtil_NaN(info, vm, obj, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_9(table + Scaleform_GFx_AS3_ThunkFunc0_Method_Date_9_at_8, &f.m_value);
    if (*(bool*)((char*)f.m_vm + 0xa8))
        return;
    Result* r = (Result*)f.m_result;
    r->m_value = f.m_value;
    int flags = r->m_flags;
    flags = (flags & 0xffffffe4) | 4;
    r->m_flags = flags;
    r->m_bits = *(double*)&f.m_result;
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Date_9

// @f4 0x142189130  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Date_69 {
// src: PC_PDB_2019 0x142189130
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_Date_69_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Date_69)(void*, double*);
double Scaleform_GFx_NumberUtil_NaN(void*, void*, void*, void*);

struct Obj
{
    char m_pad[0x10];
    char* m_table;
};

struct Result
{
    int m_flags;
    char m_pad[0xc];
    double m_value;
    double m_bits;
};

struct Frame
{
    void* m_vm;
    void* m_result;
    double m_value;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_Date(void* info, void* vm, void* obj, void* result, void* args)
{
    Frame f;
    f.m_vm = vm;
    f.m_result = result;
    char* table = ((Obj*)obj)->m_table;
    f.m_value = Scaleform_GFx_NumberUtil_NaN(info, vm, obj, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_Date_69(table + Scaleform_GFx_AS3_ThunkFunc0_Method_Date_69_at_8, &f.m_value);
    if (*(bool*)((char*)f.m_vm + 0xa8))
        return;
    Result* r = (Result*)f.m_result;
    r->m_value = f.m_value;
    int flags = r->m_flags;
    flags = (flags & 0xffffffe4) | 4;
    r->m_flags = flags;
    r->m_bits = *(double*)&f.m_result;
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Date_69

// @f4 0x142189e90  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_XML_29 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_XML_29_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_XML_29)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_XML_29(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XML_29(Scaleform_GFx_AS3_ThunkFunc0_Method_XML_29_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_XML_29

// @f4 0x14218a750  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_XMLList_20 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_20_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_20)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_XMLList_20(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_20(Scaleform_GFx_AS3_ThunkFunc0_Method_XMLList_20_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_XMLList_20

// @f4 0x14218ad80  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_42 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_42;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218ad80
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_42(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_42.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_42.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_42

// @f4 0x14218ae10  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_44 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_44;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218ae10
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_44(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_44.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_44.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_44

// @f4 0x14218aea0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_46 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_46;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218aea0
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_46(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_46.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_46.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_46

// @f4 0x14218af30  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_48 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_48;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218af30
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_48(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_48.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_48.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_48

// @f4 0x14218afc0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_50 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_50;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218afc0
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_50(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_50.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_50.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_50

// @f4 0x14218b050  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_52 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_52;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b050
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_52(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_52.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_52.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_52

// @f4 0x14218b0e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_54 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_54;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b0e0
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_54(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_54.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_54.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_54

// @f4 0x14218b170  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_56 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_56;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b170
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_56(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_56.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_56.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_56

// @f4 0x14218b200  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_58 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_58;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b200
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_58(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_58.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_58.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_58

// @f4 0x14218b290  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_60 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_60;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b290
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_60(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_60.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_60.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_60

// @f4 0x14218b320  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_62 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_62;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b320
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_62(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_62.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_62.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_62

// @f4 0x14218b3b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_64 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_64;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b3b0
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_64(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_64.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_64.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_64

// @f4 0x14218b440  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_66 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_66;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b440
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_66(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_66.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_66.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_66

// @f4 0x14218b4d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_68 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_68;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b4d0
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_68(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_68.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_68.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_68

// @f4 0x14218b560  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Date_70;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b560
void Scaleform_GFx_AS3_ThunkFunc1_Func_Date_70(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Date_70.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Date_70.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Date_70

// @f4 0x14218c0a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlobalObjectCPP_83 {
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

namespace Instances { namespace fl {
class GlobalObjectCPP : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::GlobalObjectCPP::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_83)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14218c0a0
template <>
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 83, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl::GlobalObjectCPP* obj = static_cast<Instances::fl::GlobalObjectCPP*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_83)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlobalObjectCPP_83

// @f4 0x14218c110  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlobalObjectCPP_84 {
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

namespace Instances { namespace fl {
class GlobalObjectCPP : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::GlobalObjectCPP::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_84)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14218c110
template <>
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 84, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl::GlobalObjectCPP* obj = static_cast<Instances::fl::GlobalObjectCPP*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_GlobalObjectCPP_84)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlobalObjectCPP_84

// @f4 0x14218f3b0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_4 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Array_4_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Array_4)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Array_4(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Array_4(Scaleform_GFx_AS3_ThunkFunc2_Method_Array_4_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_4

// @f4 0x14218f3d0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_6 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Array_6_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Array_6)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Array_6(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Array_6(Scaleform_GFx_AS3_ThunkFunc2_Method_Array_6_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_6

// @f4 0x14218f540  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_9 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Array_9_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Array_9)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Array_9(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Array_9(Scaleform_GFx_AS3_ThunkFunc2_Method_Array_9_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_9

// @f4 0x14218f560  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_10 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Array_10_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Array_10)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Array_10(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Array_10(Scaleform_GFx_AS3_ThunkFunc2_Method_Array_10_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_10

// @f4 0x14218f830  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_17 {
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

extern "C" int Scaleform_GFx_AS3_ThunkFunc2_Method_Array_17_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Array_17)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14218f830
void Scaleform_GFx_AS3_ThunkFunc2_Func_Array_17(Scaleform::GFx::AS3::ThunkInfo const& ti,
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
        Scaleform_GFx_AS3_ThunkFunc2_Method_Array_17((unsigned char*)objValue + Scaleform_GFx_AS3_ThunkFunc2_Method_Array_17_at_8, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_17

// @f4 0x14218ff40  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_11 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Array_11_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Array_11)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Array_11(uint64_t first, uint64_t second, Object* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Array_11(Scaleform_GFx_AS3_ThunkFunc2_Method_Array_11_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_11

// @f4 0x142190800  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_27 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_27_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_27)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_27(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_27(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_27_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_27

// @f4 0x142190820  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_28 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_28_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_28)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_28(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_28(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_28_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_28

// @f4 0x142190840  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_29 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_29_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_29)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_29(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_29(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_29_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_29

// @f4 0x142190860  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_30 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_30_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_30)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_30(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_30(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_30_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_30

// @f4 0x142190880  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_31 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_31_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_31)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_31(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_31(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_31_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_31

// @f4 0x1421908a0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_32 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_32_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_32)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_32(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_32(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_32_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_32

// @f4 0x1421908c0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_33 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_33_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_33)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_33(uint64_t first, uint64_t second, Object* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_33(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_33_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_33

// @f4 0x1421908e0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_34 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_34_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_34)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_34(uint64_t first, uint64_t second, Object* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_34(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_34_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_34

// @f4 0x142190900  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_35 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_35_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_35)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_35(uint64_t first, uint64_t second, Object* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_35(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_35_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_35

// @f4 0x142190920  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_36 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_36_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_36)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_36(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_36(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_36_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_36

// @f4 0x142190940  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_37 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_37_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_37)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_37(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_37(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_37_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_37

// @f4 0x142190960  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_38 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_38_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_38)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_38(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_38(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_38_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_38

// @f4 0x142190980  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_39 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_39_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_39)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_39(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_39(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_39_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_39

// @f4 0x1421909a0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_40 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_40_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_40)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Date_40(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_40(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_40_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_40

// @f4 0x1421909c0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_52 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_52_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_52)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_52(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_52(Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_52_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_52

// @f4 0x1421909e0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_54 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_54_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_54)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_54(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_54(Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_54_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_54

// @f4 0x142190a00  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_55 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_55_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_55)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_55(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_55(Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_55_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_55

// @f4 0x142190a20  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_57 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_57_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_57)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_57(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_57(Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_57_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_57

// @f4 0x142190a40  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_58 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_58_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_58)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_58(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_58(Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_58_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_58

// @f4 0x142190a60  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_73_URLRequest {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};


struct StringManager {
    uint8_t pad00[0x208];
    Container* container;
};

struct VM {
    uint8_t pad00[0x10];
    StringManager* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct Value {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_73_URLRequest_at_8;
extern "C" DispatchFn Scaleform_GFx_AS3_ThunkFunc2_Method_73_URLRequest;

extern "C" __declspec(noalias) void Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_net_URLRequest(Args* args, VM* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(resultNode);
}

void Scaleform_GFx_AS3_ThunkFunc2_Func_73_URLRequest(void* formal, VM* vm, Value* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VM* vmCopy = vm;

    DefArgs def_ags;
    def_ags.pad00 = 0;
    def_ags.result = str;

    if (++str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_net_URLRequest(&args, vmCopy, arg, argc, (void*)argv, &def_ags);

      if (vmCopy->flag == 0) {
          int64_t offset = Scaleform_GFx_AS3_ThunkFunc2_Method_73_URLRequest_at_8;
          auto t1 = args.arg1;
          Scaleform_GFx_AS3_ThunkFunc2_Method_73_URLRequest(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_73_URLRequest

// @f4 0x142190c20  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_80 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_80_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_80)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_80(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_80(Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_80_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_80

// @f4 0x142190c40  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_91 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_91_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_91)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_91(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_91(Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_91_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_91

// @f4 0x142190c60  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_92 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_92_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_92)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_92(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_92(Scaleform_GFx_AS3_ThunkFunc2_Method_GlobalObjectCPP_92_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GlobalObjectCPP_92

// @f4 0x142190c80  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_String_1 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_String_1_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_String_1)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_String_1(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_String_1(Scaleform_GFx_AS3_ThunkFunc2_Method_String_1_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_String_1

// @f4 0x142190ca0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_4 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct ThunkInfo;
class Object;
class Value {
public:
    Object* GetObject() const { return pObj; }
    uint32_t Flags;
    void* Bonus;
    Object* pObj;
};
namespace Instances { namespace fl { class XML; } }
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;

// The bound method (Instances::fl::XML::*)(Value&, unsigned, const Value*) is stored as a
// 16-byte multiple-inheritance member pointer: code address + this adjustment.
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XML_4)(void* self, Value& result, unsigned argc, const Value* argv);
extern int Scaleform_GFx_AS3_ThunkFunc2_Method_XML_4_at_8;

// src: PC_PDB_2019 0x142190ca0
template <>
void ThunkFunc2<Instances::fl::XML, 16, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Scaleform_GFx_AS3_ThunkFunc2_Method_XML_4(reinterpret_cast<char*>(obj.GetObject()) + Scaleform_GFx_AS3_ThunkFunc2_Method_XML_4_at_8, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_4

// @f4 0x142190cc0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_16 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_XML_16_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XML_16)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_XML_16(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_XML_16(Scaleform_GFx_AS3_ThunkFunc2_Method_XML_16_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_16

// @f4 0x142190ce0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_20 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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
extern "C" const Value& Scaleform_GFx_AS3_Value_GetUndefined();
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

extern "C" int Scaleform_GFx_AS3_ThunkFunc2_Method_XML_20_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XML_20)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14218f830
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl::XML,20,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value const & __ptr64,Scaleform::GFx: in the 2019 PC symbols; placeholder name kept (template: Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl::XML,20,Scaleform::GFx::AS3::Value,Scalefor)
void Scaleform_GFx_AS3_ThunkFunc2_Func_XML_20(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value nullValue = Scaleform_GFx_AS3_Value_GetUndefined();
    Value undefinedValue = Scaleform_GFx_AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = nullValue;

    releaseValue(&undefinedValue);
    releaseValue(&nullValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_XML_20((unsigned char*)objValue + Scaleform_GFx_AS3_ThunkFunc2_Method_XML_20_at_8, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_20

// @f4 0x142191100  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_25 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_XML_25_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XML_25)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_XML_25(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_XML_25(Scaleform_GFx_AS3_ThunkFunc2_Method_XML_25_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_25

// @f4 0x142191120  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_30 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_XML_30_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XML_30)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_XML_30(uint64_t first, uint64_t second, Object* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_XML_30(Scaleform_GFx_AS3_ThunkFunc2_Method_XML_30_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_30

// @f4 0x1421913f0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_15 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_XML_15_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XML_15)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_XML_15(uint64_t first, uint64_t second, Object* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_XML_15(Scaleform_GFx_AS3_ThunkFunc2_Method_XML_15_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XML_15

// @f4 0x142191410  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_6 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_6_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_6)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_6(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_6(Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_6_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_6

// @f4 0x142191430  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_21 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_21_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_21)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_21(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_21(Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_21_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_21

// @f4 0x142191450  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_28 {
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

extern "C" int Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_28_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_28)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142191450
void Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_28(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value firstValue = Scaleform_GFx_AS3_Value_GetUndefined();
    Value undefinedValue = Scaleform_GFx_AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = firstValue;

    releaseValue(&undefinedValue);
    releaseValue(&firstValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_28((unsigned char*)objValue + Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_28_at_8, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_28

// @f4 0x142191660  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_29 {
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

extern "C" int Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_29_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_29)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142191660
void Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_29(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value firstValue = Scaleform_GFx_AS3_Value_GetUndefined();
    Value undefinedValue = Scaleform_GFx_AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = firstValue;

    releaseValue(&undefinedValue);
    releaseValue(&firstValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_29((unsigned char*)objValue + Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_29_at_8, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_29

// @f4 0x142191870  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_31 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_31_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_31)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_31(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_31(Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_31_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_31

// @f4 0x142191b40  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_14 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_14_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_14)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_14(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_14(Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_14_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_14

// @f4 0x142191b60  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_15 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_15_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_15)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_15(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_15(Scaleform_GFx_AS3_ThunkFunc2_Method_XMLList_15_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_XMLList_15

// @f4 0x142191b80  Scaleform/kernel/sf_hash.h:1321
namespace ns_Scaleform_Hash_Get_ConstStringKey {
struct Result
{
    uint64_t unk00;
    uint64_t value;
};

Result* Scaleform_HashSetBase_GetAlt_ConstStringKey(void* a, void* b);

bool Scaleform_Hash_Get_ConstStringKey(void* a, void* key, uint64_t* pvalue)
{
    Result* result = Scaleform_HashSetBase_GetAlt_ConstStringKey(a, key);
    if (result)
    {
        if (pvalue)
            *pvalue = result->value;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Hash_Get_ConstStringKey

// @f4 0x142191bb0  Scaleform/kernel/sf_hash.h:1354
namespace ns_Scaleform_Hash_Get_GFx_AS3_Obj_All {
namespace Scaleform {

template <class T, int SID>
struct AllocatorLH {};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    template <class K>
    const C* GetAlt(const K& key) const;

    void* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};

template <class C, class U, class HashF, class Allocator, class NodeType, class SetEntry, class Container>
class Hash {
public:
    const U* Get(const C& key) const;

    Container mHash;
};

// src: Scaleform GFx (Kernel/SF_Hash.h)
template <class C, class U, class HashF, class Allocator, class NodeType, class SetEntry, class Container>
const U* Hash<C, U, HashF, Allocator, NodeType, SetEntry, Container>::Get(const C& key) const {
    const NodeType* p = mHash.GetAlt(key);
    if (p)
        return &p->Second;
    return 0;
}

class ASString {
public:
    void* pNode;
};

namespace GFx {
namespace AS3 {

class Value {
public:
    uint32_t Flags;
    void* Bonus;
    void* value;
};

class Object {
public:
    struct DynAttrsKey {
        struct HashFunctor {};

        unsigned long Flags;
        ASString Name;
    };
};

}  // namespace AS3
}  // namespace GFx

typedef GFx::AS3::Object::DynAttrsKey DynKey;
typedef GFx::AS3::Value AS3Value;
typedef HashNode<DynKey, AS3Value, DynKey::HashFunctor> DynNode;
typedef AllocatorLH<DynKey, 2> DynAlloc;
typedef HashsetCachedNodeEntry<DynNode, DynNode::NodeHashF> DynEntry;
typedef HashSet<DynNode, DynNode::NodeHashF, DynNode::NodeAltHashF, DynAlloc, DynEntry> DynSet;

// src: PC_PDB_2019 0x142191bb0
template class Hash<DynKey, AS3Value, DynKey::HashFunctor, DynAlloc, DynNode, DynEntry, DynSet>;

}  // namespace Scaleform
}   // namespace ns_Scaleform_Hash_Get_GFx_AS3_Obj_All

// @f4 0x142191bd0  Scaleform/kernel/sf_hash.h:1354
extern uint64_t Scaleform_HashSetBase_findIndexAlt_uint64(void);

int64_t Scaleform_Hash_Get_uint64(int64_t *self)
{
  int64_t value1;

  value1 = Scaleform_HashSetBase_findIndexAlt_uint64();
  if ((value1 < 0) || (value1 = value1 * 0x38 + *self + 0x20, value1 == 0)) {
    return 0;
  }
  return value1 + 8;
}

// @f4 0x142191c10  Scaleform/kernel/sf_hash.h:1321
namespace ns_Scaleform_Hash_Get_uint64_GFx_AS3_AS3_Obj_All_2 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    Value& operator=(const Value& o) { Assign(o); return *this; }
    void Assign(const Value& o);
    uint32_t Flags;
    uint64_t Bonus;
    uint64_t V1, V2;
};
}}
template <class C> class FixedSizeHash {};
template <class C, int SID> struct AllocatorDH {};
template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;    // 00
    U Second;   // 08
};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    uintptr_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uintptr_t EntryCount;
        uintptr_t SizeMask;
    };
    Entry& E(intptr_t index) const { return reinterpret_cast<Entry*>(pTable + 1)[index]; }
    template <class K>
    const C* GetAlt(const K& key) const {
        intptr_t index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    TableType* pTable;
};
template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> {
};
template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash {
public:
    bool Get(const C& key, U* pvalue) const;
    Container mHash;
};
}

using namespace Scaleform;
using Scaleform::GFx::AS3::Value;
typedef HashNode<uint64_t, Value, FixedSizeHash<uint64_t> > ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> ValueEntry;
typedef HashSetDH<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, 2, ValueEntry> ValueSet;
typedef Hash<uint64_t, Value, FixedSizeHash<uint64_t>, AllocatorDH<uint64_t, 2>, ValueNode, ValueEntry, ValueSet> ValueHash;

// src: PC_PDB_2019 0x142191c10
template <>
bool ValueHash::Get(const uint64_t& key, Value* pvalue) const {
    const ValueNode* p = mHash.GetAlt(key);
    if (p) {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Hash_Get_uint64_GFx_AS3_AS3_Obj_All_2

// @f4 0x142191c90  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4342
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_GetAttributes() {
}

// @f4 0x142191e90  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4281
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetChildIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

struct CheckResult { bool Result; };

namespace Instances { namespace fl {

class XML {
public:
    CheckResult* GetChildIndex(unsigned char& out) const;
};

// src: PC_PDB_2019 0x142191e90
CheckResult* XML::GetChildIndex(unsigned char& out) const {
    out = 0;
    return (CheckResult*)&out;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetChildIndex

// @f4 0x142191ea0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1056
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildIndex {
struct Container
{
    uint8_t unk00[0x48];
    void* owner;
};

struct Owner
{
    uint8_t unk00[0x88];
    void** items;
    uint64_t count;
};

bool* Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildIndex(Container* container, bool* result, uint64_t* ind)
{
    Owner* owner = (Owner*)container->owner;
    if (owner != 0)
    {
        uint64_t count = owner->count;
        *ind = 0;
        if (count != 0)
        {
            do
            {
                uint64_t i = *ind;
                if (owner->items[i] == container)
                {
                    *result = true;
                    return result;
                }
                uint64_t next = i + 1;
                *ind = next;
            } while (*ind < count);
        }
    }
    *result = false;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildIndex

// @f4 0x142191ef0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4276
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_GetChildren_Multiname() {
}

// @f4 0x142191f00  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4347
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_GetChildren_Kind() {
}

// @f4 0x142191f10  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1762
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildren_Multiname {
// vtable of the GetChildren child collector (not in the symbol map)
extern const void* const Scaleform_GFx_AS3_Instances_fl_ChildGet_vftable[];

namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;

    // src: Scaleform SDK (ArrayLH<T>: data, size, capacity)
    template <class T>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt i) { return Data[i]; }

        T* Data;        // 00
        UPInt Size;     // 08
        UPInt Policy;   // 10
    };

namespace GFx
{
namespace AS3
{
    // src: Scaleform SDK (CheckResult: a returned success flag)
    class CheckResult
    {
    public:
        CheckResult(bool v) : Result(v) {}
        operator bool() const { return Result; }

        bool Result;
    };

    // src: Scaleform SDK (AS3::SPtr<T>)
    template <class T>
    class SPtr
    {
    public:
        T& operator*() const { return *pObject; }

        T* pObject;
    };

    class Multiname;

    CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);

namespace Instances
{
namespace fl
{
    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XML, reduced)
    class XML
    {
    public:
        virtual void GetChildren(class XMLList& list, const Multiname& prop_name);

        char XMLData[0x48];
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLList, reduced)
    class XMLList
    {
    public:
        void Apppend(XML& v);
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLElement, reduced)
    class XMLElement : public XML
    {
    public:
        // src: Scaleform SDK (XMLElement::CallBack: called for each matching child)
        class CallBack
        {
        public:
            CallBack(const void* const* vt) : vtable(vt) {}

            const void* const* vtable;
        };

        virtual void GetChildren(XMLList& list, const Multiname& prop_name);

        UInt32 ForEachChild(const Multiname& prop_name, CallBack& cb);

        char XMLElementData[0x38];
        ArrayLH<SPtr<XML> > Children;   // 88
    };

    // src: PC_PDB_2019 0x142191f10
    void XMLElement::GetChildren(XMLList& list, const Multiname& prop_name)
    {
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind <= Children.GetSize())
                list.Apppend(*Children[ind]);
        }
        else
        {
            // src: Scaleform SDK (appends every child that matches the name to the list)
            struct ChildCollector : public CallBack
            {
                ChildCollector(XMLElement& e, XMLList& l) : CallBack(Scaleform_GFx_AS3_Instances_fl_ChildGet_vftable), Elem(e), List(l) {}

                XMLElement& Elem;
                XMLList& List;
            };

            ChildCollector cb(*this, list);
            ForEachChild(prop_name, cb);
        }
    }
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildren_Multiname

// @f4 0x142191fb0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1026
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildren_XML {
// src: PC_PDB_2019 0x142191fb0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, operator=, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        const ArrayBase& operator=(const ArrayBase& other);

        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            const char* pData;
            uint8_t unknown008[0x18];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetBuffer, GetSize, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* GetBuffer() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
        };

        // src: PDB 1.10.155 (base, operator==, operator!=)
        class ASString : public ASConstString
        {
        public:
            bool operator==(const char* str) const { return SFstrcmp(GetBuffer(), str) == 0; }
            bool operator!=(const ASString& other) const { return pNode != other.pNode; }
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (slots, layout)
            class Object
            {
            public:
                virtual void unknown000();
                virtual ~Object();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknownVirtual040();
                virtual void unknown048();
                virtual void unknownVirtual050();
                virtual void unknown058();
                virtual void unknown060();
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();

                uint8_t unknown008[0x38];
            };

            class Instance : public Object
            {
            };

            template <class T> class SPtr;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;

                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (Kind, slots, layout)
                    class XML : public Object
                    {
                    public:
                        enum Kind
                        {
                            kNone = 0,
                            kElement = 1,
                            kText = 2,
                            kComment = 3,
                            kInstruction = 4,
                            kAttr = 5
                        };

                        virtual void unknown0a0();
                        virtual void unknown0a8();
                        virtual void unknown0b0();
                        virtual void unknown0b8();
                        virtual void unknown0c0();
                        virtual void unknown0c8();
                        virtual Kind GetKind() const;
                        virtual void unknown0d8();
                        virtual void unknown0e0();
                        virtual void unknown0e8();
                        virtual const ASString& GetName() const;
                        virtual void unknown0f8();
                        virtual void unknown100();
                        virtual void unknown108();
                        virtual void unknown110();
                        virtual void unknown118();
                        virtual void GetChildren(XMLList& list, Kind k, const ASString* name);

                        uint8_t unknown040[0x10];
                    };

                    class XMLProcInstr : public XML
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator T*)
            template <>
            class SPtr<Instances::fl::XML>
            {
            public:
                operator Instances::fl::XML*() const { return pObject; }

                Instances::fl::XML* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, member, Apppend)
                    class XMLList : public Object
                    {
                    public:
                        void Apppend(XML& node);

                        uint8_t unknown040[0x18];
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> List;
                    };

                    // src: PDB 1.10.155 (base, member, GetChildren)
                    class XMLElement : public XML
                    {
                    public:
                        virtual void GetChildren(XMLList& list, Kind k, const ASString* name);

                        uint8_t unknown050[0x38];
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
                    };

                    void XMLElement::GetChildren(XMLList& list, Kind k, const ASString* name)
                    {
                        if (k == kNone)
                        {
                            list.List = Children;
                        }
                        else
                        {
                            bool all = !name || name->IsEmpty() || (*name == "*");

                            const unsigned __int64 count = Children.GetSize();
                            for (unsigned __int64 i = 0; i < count; ++i)
                            {
                                XML* child = Children[i];
                                const Kind childKind = child->GetKind();

                                if (childKind == k)
                                {
                                    if (childKind == kInstruction && name)
                                    {
                                        XMLProcInstr* instruction = static_cast<XMLProcInstr*>(child);

                                        if (!all && instruction->GetName() != *name)
                                        {
                                            continue;
                                        }
                                    }

                                    list.Apppend(*child);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildren_XML

// @f4 0x142192310  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4265
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetCurrNamespace {
struct XML;
struct Object2;
struct Object3;

struct XML
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
};


void* Scaleform_GFx_AS3_Instances_fl_XML_GetCurrNamespace(XML* apArg1)
{
    return apArg1->m28->m80->m1a8;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetCurrNamespace

// @f4 0x142192330  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2960
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetCurrNamespace {
struct XMLAttr
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetCurrNamespace(const XMLAttr* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetCurrNamespace

// @f4 0x142192340  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:944
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetCurrNamespace {
struct XMLElement
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 Scaleform_GFx_AS3_Instances_fl_XMLElement_GetCurrNamespace(const XMLElement* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetCurrNamespace

// @f4 0x142192350  Scaleform/gfx/as3/obj/as3_obj_xml.h:919
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* Scaleform_GFx_AS3_XMLParser_GetCurrNode();
};

void* Unk::Scaleform_GFx_AS3_XMLParser_GetCurrNode() {
    return unk18;
}

// @f4 0x142192410  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4286
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_GetDescendants() {
}

// @f4 0x142192420  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2254
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetDescendants {
struct XML;
struct Helper;

struct Multiname
{
    uint32_t flags;
    uint8_t unk04[0x0c];
    uint32_t kind;
};

struct HelperTable
{
    void* unk00;
    bool (*matches)(Helper* self, uint64_t index);
};

extern "C" HelperTable Scaleform_GFx_AS3_Instances_fl_AttrGet_vftable;

struct Helper
{
    HelperTable* table;
    void* owner;
    void* target;
};

struct XML
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* target, Multiname* record);
};

struct XMLElement
{
    uint8_t unk00[0x70];
    XML** array1;
    uint64_t count1;
    uint8_t unk80[0x08];
    XML** array2;
    uint64_t count2;
};

bool Scaleform_GFx_AS3_Instances_fl_XML_Matches(XML* element, Multiname* record);
void Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_XML(void* target, XML* element);

void Scaleform_GFx_AS3_Instances_fl_XMLElement_GetDescendants(XMLElement* owner, void* list, Multiname* prop_name)
{
    void* capturedTarget = list;
    uint64_t i = 0;

    if (((uint8_t)(prop_name->flags >> 3) & 1) != 0) {
        Helper cb;
        cb.owner = owner;
        cb.target = list;
        cb.table = &Scaleform_GFx_AS3_Instances_fl_AttrGet_vftable;
        if ((prop_name->kind & 0x1f) == 0xa) {
            uint64_t count = owner->count1;
            uint64_t j = i;
            for (; j < count; ++j) {
                XML* element = owner->array1[j];
                if (Scaleform_GFx_AS3_Instances_fl_XML_Matches(element, prop_name)) {
                    if (!cb.table->matches(&cb, j))
                        break;
                }
            }
        }
    }

    uint64_t count2 = owner->count2;
    for (; i < count2; ++i) {
        XML* element = owner->array2[i];
        if (((uint8_t)(prop_name->flags >> 3) & 1) == 0) {
            if (Scaleform_GFx_AS3_Instances_fl_XML_Matches(element, prop_name))
                Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_XML(capturedTarget, element);
        }
        element->unk38(capturedTarget, prop_name);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetDescendants

// @f4 0x142192520  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:754
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_XMLList_GetDescendants(int64_t self,uint64_t list,uint64_t prop_name)
{
  uint64_t value1;
  int64_t *value2;
  uint64_t index;

  value1 = *(uint64_t *)(self + 0x60);
  index = 0;
  if (value1 != 0) {
    do {
      value2 = *(int64_t **)(*(int64_t *)(self + 0x58) + index * 8);
      ((Callback3V)(*(uint64_t *)(*value2 + 0x38)))((uint64_t)(value2), (uint64_t)(list), (uint64_t)(prop_name));
      index = index + 1;
    } while (index < value1);
  }
  return;
}

// @f4 0x142192590  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1985
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetDynamicProperty {
// src: PC_PDB_2019 0x142192590
// Scaleform::GFx::AS3::Instances::fl::Array::GetDynamicProperty(AbsoluteIndex ind, Value& value)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    void Assign(const Value& other);
};

namespace Impl {
class SparseArray {
public:
    const Value& At(unsigned __int64 index) const;
};
} // namespace Impl

class AbsoluteIndex {
public:
    unsigned int Index;
    unsigned int unk04;
};

namespace Instances {
namespace fl {

class Object {
public:
    void* vftable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};

class Array : public Object {
public:
    Impl::SparseArray SA;   // +0x40

    void GetDynamicProperty(AbsoluteIndex ind, Value& value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl;

void Array::GetDynamicProperty(AbsoluteIndex ind, Value& value) {
    value.Assign(SA.At(ind.Index));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetDynamicProperty

// @f4 0x1421925c0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1691
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetDynamicProperty {
// src: PC_PDB_2019 0x1421925c0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object
{
public:
    virtual ~Object();

private:
    unsigned char m_reserved[56];
};

class AbsoluteIndex
{
public:
    __int64 Index;
};

class Value
{
public:
    void Assign(Object* pObject);

private:
    unsigned long Flags;
    unsigned __int64 m_bonus;
    unsigned __int64 m_value0;
    unsigned __int64 m_value1;
};

struct ArrayDefaultPolicy
{
};

template <typename T, class Policy>
class ArrayBase
{
public:
    T* pData;
    unsigned __int64 Size;

    T& operator[](unsigned int index) const { return pData[index]; }
};

template <typename T, int N, class Policy>
class ArrayLH : public ArrayBase<T, Policy>
{
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};

class XMLList : public Object
{
public:
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);

private:
    void* TargetObject;
    void* TargetProperty;
    void* TargetNamespace;
    ArrayLH<AS3::Object*, 2, ArrayDefaultPolicy> List;
};

void XMLList::GetDynamicProperty(AbsoluteIndex ind, Value& value)
{
    value.Assign(List[(unsigned int)ind.Index]);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetDynamicProperty

// @f4 0x142192620  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:471
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetFile {
struct UserDefined;
struct GlobalObjectScript;
struct Object3;
struct Object4;

struct UserDefined
{
    uint8_t pad0[0xd8];
    GlobalObjectScript* Script; // +0xd8
    void* GetFile();
};

struct GlobalObjectScript
{
    virtual void ForEachChild_GC();
    virtual void vf1();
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
    virtual void Execute();
    uint8_t pad8[0x20];
    Object3* pTraits; // +0x28
    uint8_t pad30[0x10];
    unsigned char Initialized; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
    uint8_t pad88[0x68];
    void* mf0; // +0xf0
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void* UserDefined::GetFile()
{
    void* value2 = Script;
    if (Script->Initialized == 0)
    {
        GlobalObjectScript* value = Script;
        Script->Execute();
        if (value->pTraits->m80->ma8 == 0)
        {
            Scaleform_GFx_AS3_VM_ExecuteCode(value->pTraits->m80, 1);
        }
        value2 = value;
    }
    return Script->pTraits->mf0;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetFile

// @f4 0x142192690  Scaleform/gfx/as3/obj/as3_obj_global.cpp:1185
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_GetFilePtr {
struct GlobalObjectScript;

struct GlobalObjectScript
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
};


void* Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_GetFilePtr(GlobalObjectScript* apArg1)
{
    return apArg1->mf0;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_GetFilePtr

// @f4 0x1421926a0  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:274
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetFilePtr {
struct UserDefined;

struct UserDefined
{
    uint8_t pad0[0xd0];
    void* md0; // +0xd0
};


void* Scaleform_GFx_AS3_ClassTraits_UserDefined_GetFilePtr(UserDefined* apArg1)
{
    return apArg1->md0;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetFilePtr

// @f4 0x1421926b0  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:413
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetFilePtr {
struct UserDefined;
struct GlobalObjectScript;
struct Object3;
struct Object4;

struct UserDefined
{
    uint8_t pad0[0xd8];
    GlobalObjectScript* md8; // +0xd8
};

struct GlobalObjectScript
{
    virtual void ForEachChild_GC();
    virtual void vf1();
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
    virtual void Execute();
    uint8_t pad8[0x20];
    Object3* pTraits; // +0x28
    uint8_t pad30[0x10];
    unsigned char Initialized; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
    uint8_t pad88[0x68];
    void* mf0; // +0xf0
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetFilePtr(UserDefined* apArg1)
{
    void* value2 = apArg1->md8;
    if (apArg1->md8->Initialized == 0)
    {
        GlobalObjectScript* value = apArg1->md8;
        apArg1->md8->Execute();
        if (value->pTraits->m80->ma8 == 0)
        {
            Scaleform_GFx_AS3_VM_ExecuteCode(value->pTraits->m80, 1);
        }
        value2 = value;
    }
    return apArg1->md8->pTraits->mf0;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetFilePtr

// @f4 0x142192740  Scaleform/gfx/as3/obj/as3_obj_activation.cpp:70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Activation_GetFixedMemSize {
// src: PC_PDB_2019 0x142192740
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {

class GlobalObjectScript {
public:
    virtual unsigned int GetFixedMemSize() const;
};

unsigned int GlobalObjectScript::GetFixedMemSize() const
{
    return 0x40;
}

} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Activation_GetFixedMemSize

// @f4 0x142192750  Scaleform/gfx/as3/obj/as3_obj_function.cpp:774
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetFixedMemSize {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace InstanceTraits
{

class Function
{
public:
    // src: PC_PDB_2019 0x142192750
    virtual unsigned int GetFixedMemSize() const;
};

unsigned int Function::GetFixedMemSize() const
{
    return 104;
}

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetFixedMemSize

// @f4 0x142192760  Scaleform/gfx/as3/obj/as3_obj_global.cpp:1180
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_GetFixedMemSize {
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {
class UserDefined { public: virtual unsigned int GetFixedMemSize() const; };
// src: PC_PDB_2019 0x142192760
unsigned int UserDefined::GetFixedMemSize() const { return 72; }
} } } }
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_GetFixedMemSize

// @f4 0x142192770  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:145
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetFixedMemSize {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {

class UserDefined {
public:
    virtual unsigned int GetFixedMemSize() const;
};

} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142192770
unsigned int Scaleform::GFx::AS3::ClassTraits::UserDefined::GetFixedMemSize() const
{
    return 80u;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetFixedMemSize

// @f4 0x142192860  Scaleform/gfx/as3/obj/as3_obj_function.cpp:854
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetGOS {
struct Function;
struct GlobalObjectScript;
struct Traits;
struct VM;

struct Function
{
    uint8_t pad0[0x100];
    GlobalObjectScript* m100; // +0x100
    void* GetGOS();
};

struct GlobalObjectScript
{
    virtual void ForEachChild_GC();
    virtual void vf1();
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
    virtual void Execute();
    uint8_t pad8[0x20];
    Traits* pTraits; // +0x28
    uint8_t pad30[0x10];
    unsigned char Initialized; // +0x40
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* m80; // +0x80
};

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void* Function::GetGOS()
{
    if (m100->Initialized == 0)
    {
        GlobalObjectScript* value = m100;
        m100->Execute();
        if (value->pTraits->m80->ma8 == 0)
        {
            Scaleform_GFx_AS3_VM_ExecuteCode(value->pTraits->m80, 1);
        }
    }
    return m100;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetGOS

// @f4 0x1421928d0  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:236
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetGlobalObjectScript {
struct UserDefined;
struct Traits;

struct UserDefined
{
    uint8_t pad0[0xc8];
    Traits* ITraits; // +0xc8
};

struct Traits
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
};


void Scaleform_GFx_AS3_ClassTraits_UserDefined_GetGlobalObjectScript(UserDefined* apArg1)
{
    apArg1->ITraits->vf9();
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetGlobalObjectScript

// @f4 0x1421928e0  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:380
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetGlobalObjectScript {
struct UserDefined;
struct Object2;
struct Object3;
struct Object4;

struct UserDefined
{
    uint8_t pad0[0xd8];
    Object2* Script; // +0xd8
};

struct Object2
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetGlobalObjectScript(UserDefined* apArg1)
{
    if (apArg1->Script->m40 == 0)
    {
        Object2* value = apArg1->Script;
        apArg1->Script->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            Scaleform_GFx_AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
    }
    return apArg1->Script;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetGlobalObjectScript

// @f4 0x142192a00  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4321
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetInScopeNamespaces {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Instances_fl_XML_GetInScopeNamespaces();
};

int BGSActionData::Scaleform_GFx_AS3_Instances_fl_XML_GetInScopeNamespaces() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetInScopeNamespaces

// @f4 0x142192a10  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:949
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetInScopeNamespaces {
namespace Scaleform {
class ArrayDefaultPolicy;
template<class T,int Stat,class Policy> class ArrayLH { public: unsigned __int64 storage[3]; };
namespace GFx { namespace AS3 {
template<class T> class SPtr;
namespace Instances { namespace fl {
class Namespace;
typedef ArrayLH<SPtr<Namespace>,2,ArrayDefaultPolicy> NamespaceArray;
class XMLElement { public:
 unsigned __int64 baseXML[9]; void* Ns; NamespaceArray Namespaces;
 virtual const NamespaceArray* GetInScopeNamespaces() const;
};
// src: PC_PDB_2019 0x142192a10
const NamespaceArray* XMLElement::GetInScopeNamespaces() const { return &Namespaces; }
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetInScopeNamespaces

// @f4 0x142192a20  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:525
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_GetInternedInstance {
struct Namespace;

struct Namespace
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
    void GetInternedInstance();
};

void Scaleform_GFx_AS3_NamespaceInstanceFactory_GetNamespace(void*);

void Namespace::GetInternedInstance()
{
    Scaleform_GFx_AS3_NamespaceInstanceFactory_GetNamespace(mf0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_GetInternedInstance

// @f4 0x142192a30  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4162
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetKind {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Instances_fl_XML_GetKind();
};

int BGSActionData::Scaleform_GFx_AS3_Instances_fl_XML_GetKind() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetKind

// @f4 0x142192a40  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2955
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetKind {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class XML { public: enum Kind { Element = 5 }; };
class XMLElement : public XML { public: virtual Kind GetKind() const; };
// src: PC_PDB_2019 0x142192a40
XML::Kind XMLElement::GetKind() const { return Element; }
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetKind

// @f4 0x142192a50  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3105
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int Scaleform_GFx_AS3_Instances_fl_XMLComment_GetKind()
{
    return 3;
}

// @f4 0x142192a60  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:939
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_GFx_AS3_Instances_fl_XMLElement_GetKind()
{
    return 1;
}

// @f4 0x142192a70  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3047
// Fixed result: always reports four.
int Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_GetKind()
{
    return 4;
}

// @f4 0x142192a80  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2884
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_GetKind {
// src: PC_PDB_2019 0x142192a80
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

struct XML {
    enum Kind {
        Kind_Text = 2
    };
    virtual Kind GetKind() const;
};

struct XMLText : XML {
    virtual Kind GetKind() const;
};

XML::Kind XMLText::GetKind() const {
    return Kind_Text;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_GetKind

// @f4 0x142192a90  Scaleform/gfx/as3/obj/as3_obj_array.cpp:572
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetLeftEqualInd {
// src: PC_PDB_2019 0x142192a90
namespace Scaleform {
template <class K> class FixedSizeHash {
public:
    size_t operator()(K const& data) const {
        size_t i = sizeof(K); size_t hash = 0x1505;
        unsigned char const* bytes = (unsigned char const*)&data;
        do { --i; size_t product = hash * 0x1003f; hash = bytes[i] + product; } while (i);
        return hash;
    }
};
template <class C, class U, class H> struct HashNode {
    C First; U Second;
    template <class K> bool operator==(K const& src) const { return First == src; }
    template <class K> static unsigned __int64 CalcHash(K const& data) { return H()(data); }
    unsigned __int64 GetHash() const { return H()(First); }
    struct NodeHashF { template <class K> unsigned __int64 operator()(K const& data) const { return data.GetHash(); } };
    struct NodeAltHashF { template <class K> unsigned __int64 operator()(K const& data) const { return HashNode::CalcHash(data); } };
};
template <class C, class HashF> class HashsetCachedNodeEntry {
public:
    size_t NextInChain; size_t CachedHash; C Value;
    bool IsEmpty() const { return NextInChain == (size_t)-2; }
    size_t GetCachedHash(size_t) const { return CachedHash; }
};
typedef struct { size_t EntryCount; size_t SizeMask; } TableType;
namespace GFx { namespace AS3 {
class Value { public: unsigned int Flags; unsigned int Pad; unsigned __int64 D0, D1, D2; };
namespace Impl {
typedef HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> > Node_t;
typedef HashsetCachedNodeEntry<Node_t, Node_t::NodeHashF> Entry_t;
class HashSet {
public:
    TableType* pTable;
    const Entry_t& E(size_t index) const { return *(((const Entry_t*)(pTable + 1)) + index); }
};
class SparseArray {
    unsigned __int64 Length, ValueHLowInd, ValueHHighInd;
    char pad_default[32]; char pad_valueA[32]; HashSet ValueH;
private:
    unsigned __int64 GetLeftEqualInd(unsigned __int64 start_from) const;
};
unsigned __int64 SparseArray::GetLeftEqualInd(unsigned __int64 start_from) const
{
    if ((__int64)start_from < 0)
        return start_from;
    HashSet const& hs = ValueH;
    TableType* const tbl = hs.pTable;
    do
    {
        unsigned __int64 hval = start_from;
        if (!tbl)
            continue;
        size_t hashValue = Node_t::NodeAltHashF()(hval) & tbl->SizeMask;
        size_t index = hashValue;
        const Entry_t* e = &hs.E(index);
        if (e->IsEmpty())
            continue;
        if (e->GetCachedHash(tbl->SizeMask) != index)
            continue;
        for (;;)
        {
            if (e->GetCachedHash(tbl->SizeMask) == hashValue && e->Value.First == start_from)
            {
                if ((__int64)index < 0)
                    break;
                if (&hs.E(index).Value)
                    return start_from;
                break;
            }
            size_t next = e->NextInChain;
            if (next == (size_t)-1)
                break;
            index = next;
            e = &hs.E(index);
        }
    } while ((__int64)--start_from >= 0);
    return start_from;
}
}}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetLeftEqualInd

// @f4 0x142192b50  Scaleform/kernel/SF_File.h:306
namespace ns_Scaleform_DelegatedFile_GetLength {
struct DelegatedFile;
struct File;

struct DelegatedFile
{
    uint8_t pad0[0x10];
    File* pFile; // +0x10
};

struct File
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void Scaleform_DelegatedFile_GetLength(DelegatedFile* apArg1)
{
    apArg1->pFile->vf6();
}
}   // namespace ns_Scaleform_DelegatedFile_GetLength

// @f4 0x142192bd0  Scaleform/gfx/as3/as3_movieroot.h:1145
namespace ns_Scaleform_GFx_AS3_ASVM_GetLogState {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void Scaleform_RefCountImpl_Release() const; /* Release */ volatile int RefCount; };
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    C* GetPtr() const { return pObject; }
    C* pObject;
};
namespace GFx {
class LogState : public RefCountVImpl {};
class StateBag { public: Ptr<LogState> GetLogState() const; };
class MovieImpl { public: uint64_t unk00, unk08; StateBag States; };
class MovieRoot { public: uint64_t unk00, unk08; MovieImpl* pMovieImpl; };
namespace AS3 {
class ASVM {
public:
    LogState* GetLogState() const;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    MovieRoot* pMovieRoot;   // 2d0
};
}
}}

// src: PC_PDB_2019 0x142192bd0
Scaleform::GFx::LogState* Scaleform::GFx::AS3::ASVM::GetLogState() const {
    return pMovieRoot->pMovieImpl->States.GetLogState().GetPtr();
}
}   // namespace ns_Scaleform_GFx_AS3_ASVM_GetLogState

// @f4 0x142192c60  Scaleform/gfx/as3/obj/as3_obj_function.cpp:439
namespace ns_Scaleform_GFx_AS3_Instances_Function_GetMaxParamNum {
// src: PC_PDB_2019 0x142192c60

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct MethodInfo;

template <class T>
struct ArrayLH_POD {
    T* Data;
    int Size;
    int Capacity;
    T operator[](int i) const { return Data[i]; }
};

struct MethodInfo {
    unsigned char Flags;
    int RetTypeInd;
    int MethodBodyInfoInd;
    ArrayLH_POD<unsigned int> ParamTypes;
};

struct MethodBodyInfo {
    unsigned char Prefix[0x18];
    int method_info_ind;
};

struct MethodTable {
    ArrayLH_POD<MethodInfo*> Info;
    unsigned char Rest[8];
};

struct MethodBodyTable {
    ArrayLH_POD<MethodBodyInfo*> Info;
    unsigned char Rest[8];
};

namespace Abc {
struct File {
    unsigned char Prefix[0xe0];
    MethodTable Methods;
    unsigned char Between[0x158 - 0xe0 - sizeof(MethodTable)];
    MethodBodyTable MethodBodies;
};
}

struct VMAbcFile {
    unsigned char Prefix[0x98];
    Abc::File* File;
};

namespace InstanceTraits {
struct Function {
    unsigned char Prefix[0xf0];
    int MethodInfoInd;
    VMAbcFile* File;
};
}

namespace Instances {
class Function {
public:
    virtual unsigned long GetMaxParamNum() const;
private:
    unsigned char Prefix[0x20];
    InstanceTraits::Function* pTraits;
};
}
}
}
}

using namespace Scaleform::GFx::AS3;

unsigned long Instances::Function::GetMaxParamNum() const
{
    InstanceTraits::Function* t = pTraits;
    const MethodInfo* mi = t->File->File->Methods.Info[t->MethodInfoInd];
    const MethodBodyInfo* mb = t->File->File->MethodBodies.Info[mi->MethodBodyInfoInd];
    const MethodInfo* def = pTraits->File->File->Methods.Info[mb->method_info_ind];

    return def->ParamTypes.Size;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_GetMaxParamNum

// @f4 0x142192cc0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:287
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_GetMaxParamNum {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Instances_FunctionBase_GetMaxParamNum();
};

int BGSActionData::Scaleform_GFx_AS3_Instances_FunctionBase_GetMaxParamNum() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_GetMaxParamNum

// @f4 0x142192cd0  Scaleform/gfx/as3/abc/AS3_Abc.h:1618
struct IndexedTable {
    uint32_t unk00;
    uint32_t unk04;
    int32_t index;
};

void* Scaleform_GFx_AS3_Abc_MethodInfo_GetMethodBodyInfo(IndexedTable* table, void*** arrayHolder)
{
    int64_t index = table->index;
    void** array = *arrayHolder;
    return array[index];
}

// @f4 0x142192ce0  Scaleform/gfx/as3/as3_vm.h:504
uint64_t Scaleform_GFx_AS3_VMAbcFile_GetMethodBodyInfo(int64_t self,int ind)
{
  return *(uint64_t *)
          (*(int64_t *)(*(int64_t *)(self + 0x98) + 0x158) +
          (int64_t)
          *(int *)(*(int64_t *)
                    (*(int64_t *)(*(int64_t *)(self + 0x98) + 0xe0) + (int64_t)ind * 8) +
                  8) * 8);
}

// @f4 0x142192d10  Scaleform/gfx/as3/obj/as3_obj_function.cpp:834
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetMethodBodyInfoInd {
namespace Scaleform
{

// Stand-in for the Scaleform ref-counted string handle (8 bytes, like the
// String member of Abc::File in the 2019-10-20 symbols).
class String
{
public:
    void* pData;
};

// Stand-in for the Scaleform smart pointer used by these classes; only the
// stored object pointer matters here.
template <class T>
class Ptr
{
public:
    T* pData;
    T& operator*() const { return *pData; }
    T* operator->() const { return pData; }
};

template <class T>
class SPtr
{
public:
    T* pData;
    T& operator*() const { return *pData; }
    T* operator->() const { return pData; }
};

namespace GFx
{
namespace AS3
{

namespace Abc
{

typedef long SInd;

// MethodInfo index
class MiInd
{
public:
    explicit MiInd(SInd ind = -1) : Ind(ind) {}

    SInd Get() const { return Ind; }
    bool IsValid() const { return Ind >= 0; }

private:
    SInd Ind;
};

// MethodBodyInfo index
class MbiInd
{
public:
    explicit MbiInd(SInd ind = -1) : Ind(ind) {}

    SInd Get() const { return Ind; }
    bool IsValid() const { return Ind >= 0; }

private:
    // Make sure the member variables stay with no padding
    SInd Ind;
};

// Linear (POD) array of Scaleform: the data pointer comes first, which is what
// the indexed loads below rely on.
template <class T>
class ArrayLH_POD
{
public:
    T* Data;
    unsigned long long Count;
    unsigned long long Capacity;

    unsigned long long GetSize() const { return Count; }
    T& operator[](unsigned long long i) const { return Data[i]; }
};

// AVM2 "method_info".
class MethodInfo
{
public:
    MbiInd GetMethodBodyInfoInd() const
    {
        return MbiInd(MethodBodyInfoInd);
    }

public:
    unsigned char Flags;
    SInd RetTypeInd;
    SInd MethodBodyInfoInd;
};

// MethodTable is an array of indexable MethodInfos stored in an ABC file
// Methods table (File::Methods).
class MethodTable
{
public:
    const MethodInfo& Get(Abc::MiInd ind) const
    {
        return *Info[ind.Get()];
    }

private:
    ArrayLH_POD<MethodInfo*> Info;
};

// The constant pool: string, number, namespace, multiname and trait tables.
class ConstPool
{
private:
    void* aPoolTables[25];
};

// A parsed ABC file; the parsed constant pool precedes the method table, which
// the 2019-10-20 symbols place at offset 0xe0.
class File
{
public:
    const MethodTable& GetMethods() const { return Methods; }

private:
    unsigned long DataSize;   // temporarily for parsing ...
    String Source;            // file name of the source ABC file
    unsigned short MinorVersion;
    unsigned short MajorVersion;
    ConstPool Const_Pool;
    MethodTable Methods;
};

} // namespace Abc

namespace Instances
{
namespace fl
{
class GlobalObjectScript;
}
}

class VMAbcFile;

namespace InstanceTraits
{

class CTraits
{
protected:
    // trait bookkeeping (ref-counted base, slots, name and scope tables) that
    // the 2019-10-20 symbols leave unnamed: 240 bytes up to the Function fields
    void* atraitReserved[30];
};

// A script function's traits.
class Function : public CTraits
{
public:
    VMAbcFile& GetFile() const;
    Abc::MiInd GetMethodInfoInd() const;

    Abc::MbiInd GetMethodBodyInfoInd() const;

private:
    const Abc::MiInd MethodInfoInd;
    const SPtr<VMAbcFile> File;
    const SPtr<Instances::fl::GlobalObjectScript> GOS;
};

} // namespace InstanceTraits

// A loaded ABC file in the VM.
class VMFile
{
protected:
    // VM, app domain, interned string/namespace and loaded-class tables:
    // 152 bytes up to the Abc::File handle in the 2019-10-20 symbols
    void* apvmReserved[19];
};

class VMAbcFile : public VMFile
{
public:
    const Abc::MethodTable& GetMethods() const { return File->GetMethods(); }
    const Abc::MethodInfo& GetMethodInfo(Abc::MiInd ind) const { return File->GetMethods().Get(ind); }
    Abc::MbiInd GetMethodBodyInfoInd(Abc::MiInd ind) const { return GetMethodInfo(ind).GetMethodBodyInfoInd(); }

private:
    Ptr<Abc::File> File;
};

inline VMAbcFile& InstanceTraits::Function::GetFile() const
{
    return *File;
}

inline Abc::MiInd InstanceTraits::Function::GetMethodInfoInd() const
{
    return MethodInfoInd;
}

// src: PC_PDB_2019 0x142192d10
Abc::MbiInd InstanceTraits::Function::GetMethodBodyInfoInd() const
{
    return GetFile().GetMethodBodyInfoInd(GetMethodInfoInd());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetMethodBodyInfoInd

// @f4 0x142192e40  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4255
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetName {
struct ASString {
	const char* pStr;
};

class XML {
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	ASString Text;
	void* unk48;
public:
	const ASString& GetName() const;
};

const ASString& XML::GetName() const { return Text; }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetName

// @f4 0x142192e50  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:136
namespace ns_Scaleform_GFx_AS3_NamespaceInstanceFactory_GetNamespace {
__int64 Scaleform_HashSetBase_findIndexCore_Namespace(__int64, __int64, __int64);
void Scaleform_GFx_ASStringNode_ReleaseNode(__int64, int);

__int64 Scaleform_GFx_AS3_NamespaceInstanceFactory_GetNamespace(__int64 self, int kind, __int64 uri)
{
    __int64 v1023;
    struct { __int64 q[2]; } key;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1014;
    __int64 v1011;
    unsigned int v1012;
    __int64 v1013;

    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;

    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    __int64 v1053;
    {
        __int64& v1006_in1 = v1006;
        __int64& a2_in1 = uri;
        __int64& v1007_in1 = v1007;
        __int64& a0_in1 = self;
        v1006_in1 = (__int64)(*(__int64*)((char*)((__int64)(a2_in1))));
        v1007_in1 = (__int64)((__int64)(a0_in1));
    }
    v1008 = (__int64)((__int64)(self) + (__int64)16);
    *(int*)((char*)(v1006) + 24) += (int)1;
    v1009 = (__int64)(*(__int64*)((char*)(v1008)));
    v1010 = (unsigned int)(*(int*)((char*)(v1006) + 24));
    v1011 = (unsigned int)((unsigned int)0);
    *(int*)((char*)((__int64)&key)) = (int)((unsigned int)(kind));
    *(__int64*)((char*)((__int64)&key) + 8) = (__int64)(v1006);
    if (v1009 != (__int64)0) {
        v1012 = (unsigned int)(*(int*)((char*)(v1006) + 28));
        v1013 = (unsigned int)((unsigned int)(kind));
        v1014 = (__int64)((__int64)&key);
        v1015 = (unsigned int)(v1012 & (unsigned int)16777215);
        v1016 = (unsigned int)(v1015 << (unsigned char)2);
        v1017 = (__int64)(v1016 ^ v1013);
        v1018 = (__int64)(v1017 & (__int64)*(__int64*)((char*)(v1009) + 8));
        v1023 = (__int64)Scaleform_HashSetBase_findIndexCore_Namespace((__int64)(v1008), (__int64)(v1014), (__int64)(v1018));
        if (v1023 >= (__int64)0) {
            v1032 = (__int64)(v1023 + v1023);
            v1011 = (__int64)(*(__int64*)((char*)(v1009) + (v1032)*8 + 24));
            goto LocalL;
        }
    }
    v1033 = (__int64)(*(__int64*)((char*)(v1007) + 24));
    if (v1033 != (__int64)0) {
        v1034 = (__int64)(*(__int64*)((char*)(v1033) + 128));
        v1011 = (__int64)(*(__int64*)(424 + (char*)(v1034)));
        LocalL:;
    }

    v1035 = (unsigned int)(v1010 + (unsigned int)(-1));
    *(int*)((char*)(v1006) + 24) = (int)(v1035);
    if (v1035 == (unsigned int)0) {
        v1036 = (__int64)(v1006);
        Scaleform_GFx_ASStringNode_ReleaseNode((__int64)(v1036), (int)((int)(v1035)));
    }
    v1053 = (__int64)(v1011);
    return (__int64)(v1053);
}
}   // namespace ns_Scaleform_GFx_AS3_NamespaceInstanceFactory_GetNamespace

// @f4 0x142192f10  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4260
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNamespace {
struct XML;
struct Object2;
struct Object3;

struct XML
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
};


void* Scaleform_GFx_AS3_Instances_fl_XML_GetNamespace(XML* apArg1)
{
    return apArg1->m28->m80->m1a8;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNamespace

// @f4 0x142192f30  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3035
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetNamespace {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Namespace;

class XMLElement {
public:
    virtual void unkVirtual();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    Namespace* Ns;

    virtual const Namespace& GetNamespace() const;
};

// src: PC_PDB_2019 0x142192f30
const Namespace& XMLElement::GetNamespace() const {
    return *Ns;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetNamespace

// @f4 0x142192f40  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2227
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetNamespace {
struct XMLElement
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 Scaleform_GFx_AS3_Instances_fl_XMLElement_GetNamespace(const XMLElement* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetNamespace

// @f4 0x142192f50  Scaleform/gfx/as3/obj/as3_obj_array.h:497
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextArrayIndex {
struct Array;

struct Array
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    void* GetNextArrayIndex(void* apArg2);
};

void Scaleform_GFx_AS3_Impl_SparseArray_GetNextArrayIndex(void*, void*);

void* Array::GetNextArrayIndex(void* apArg2)
{
    Scaleform_GFx_AS3_Impl_SparseArray_GetNextArrayIndex(&m40, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextArrayIndex

// @f4 0x142192f70  Scaleform/gfx/as3/obj/as3_obj_array.cpp:839
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetNextArrayIndex {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142192f70
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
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
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
public:
    static inline UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const UByte* data = (const UByte*) data_in;
        UPInt        h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }
    UPInt operator()(const C& data) const
    {
        unsigned char*  p = (unsigned char*) &data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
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
public:
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
    UPInt GetSize() const
    {
        return pTable == 0 ? 0 : (UPInt)pTable->EntryCount;
    }
private:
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
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1)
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
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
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
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    template<class K>
    bool operator == (const K& src) const   { return (First == src); }
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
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
public:
    Container   mHash;
public:
    bool    Get(const C& key, U* pvalue) const
    {
        const HashNode* p = mHash.GetAlt(key);
        if (p)
        {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }
    inline UPInt   GetSize() const              { return mHash.GetSize(); }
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
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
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
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
}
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
typedef ArrayDH<Value>  ValueArrayDH;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
	typedef AbsoluteIndex SelfType;
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
public:
    bool operator <(UPInt other)
    {
        return Index < 0 ? true : (UPInt)Index < other;
    }
    SelfType operator +(UPInt v)
    {
        return SelfType(Index + v);
    }
public:
    UInt32 Get() const
    {
        return static_cast<UInt32>(Index);
    }
    bool IsValid() const
    {
        return Index >= 0;
    }
protected:
    SPInt Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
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
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
private:
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
};
}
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
namespace Impl
{
AbsoluteIndex SparseArray::GetNextArrayIndex(AbsoluteIndex ind) const
{
    if (!ind.IsValid())
    {
        if (ValueA.GetSize() > 0)
            return AbsoluteIndex(0);
        else if (ValueH.GetSize() > 0)
            return AbsoluteIndex(GetValueHLowInd());
    }
    else
    {
        if (ind < ValueA.GetSize())
        {
            if (ind.Get() == ValueA.GetSize() - 1)
            {
                if (ValueH.GetSize() > 0)
                    return AbsoluteIndex(GetValueHLowInd());
            }
            else
                return ind + 1;
        } if (ind.Get() >= GetValueHLowInd() && ind.Get() <= GetValueHHighInd())
        {
            for (UPInt i = ind.Get() + 1; i <= GetValueHHighInd(); ++i)
            {
                if (ValueH.Get(i, 0))
                    return AbsoluteIndex(i);
            }
        }
    }
    return AbsoluteIndex(-1);
}
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetNextArrayIndex

// @f4 0x142193100  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1925
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextDynPropIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

class AbsoluteIndex
{
public:
    AbsoluteIndex(__int64 i) throw() : Index(i) {}
    bool IsInvalid() const throw() { return Index < 0; }
    __int64 Index;
};

class GlobalSlotIndex
{
public:
    GlobalSlotIndex(unsigned long i) throw() : Index(i) {}
    unsigned long Get() const throw() { return Index; }
    unsigned long Index;
};

namespace Impl {
class SparseArray
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const throw();
    unsigned __int64 GetSize() const throw() { return Size; }
    unsigned __int64 Size;
};
}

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
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    char pad[0x40 - 0x8];
};

namespace Instances { namespace fl {

class Array : public Object
{
public:
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    Impl::SparseArray SA;    // 0x40
};

// src: PC_PDB_2019 0x142193100
GlobalSlotIndex Array::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    if (ind.Get() <= SA.GetSize())
    {
        AbsoluteIndex aind = SA.GetNextArrayIndex(AbsoluteIndex((__int64)ind.Get() - 1));
        if (!aind.IsInvalid())
        {
            result = GlobalSlotIndex((unsigned long)aind.Index + 1);
            return result;
        }
    }
    unsigned long dind = ind.Get();
    if (dind >= (unsigned long)SA.GetSize())
        dind -= (unsigned long)SA.GetSize();
    result = Object::GetNextDynPropIndex(GlobalSlotIndex(dind));
    if (result.Get() != 0)
        result = GlobalSlotIndex(result.Get() + (unsigned long)SA.GetSize());
    return result;
}

} }

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextDynPropIndex

// @f4 0x142193190  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:302
// Scaleform_GFx_AS3_Instances_fl_QName_GetNextDynPropIndex: advance a small counter, wrapping back to zero after 1,
// and return the location that received the new value.
unsigned int* Scaleform_GFx_AS3_Instances_fl_QName_GetNextDynPropIndex(int owner, unsigned int* out, unsigned int index)
{
    if (index <= 1)
        ++index;
    else
        index = 0;

    *out = index;
    return out;
}

// @f4 0x1421931b0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4533
uint32_t* Scaleform_GFx_AS3_Instances_fl_XML_GetNextDynPropIndex(void* unused, uint32_t* output, uint32_t flag)
{
    if (flag != 0) {
        *output = 0;
        return output;
    }
    *output = 1;
    return output;
}

// @f4 0x1421931d0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1777
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetNextDynPropIndex {
namespace Scaleform { namespace GFx { namespace AS3 {
class GlobalSlotIndex { public: explicit GlobalSlotIndex(unsigned ind) : Index(ind) {} unsigned Get() const { return Index; } unsigned Index; };
namespace Instances { namespace fl {
class XMLList {
public:
    virtual ~XMLList();
    GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;   // XMLList::GetNextDynPropIndex (unnamed)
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
    unsigned ListSize;   // 60
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// unnamed: XMLList next dynamic property index
GlobalSlotIndex Instances::fl::XMLList::GetNextDynPropIndex(GlobalSlotIndex ind) const {
    if (ind.Get() < ListSize)
        return GlobalSlotIndex(ind.Get() + 1);
    return GlobalSlotIndex(0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetNextDynPropIndex

// @f4 0x1421931f0  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:382
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_GetNextPropIndex {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

namespace Instances {
namespace fl {

class Namespace
{
public:
    GlobalSlotIndex GetNextPropIndex(GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1421931f0
GlobalSlotIndex Namespace::GetNextPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result;
    if (ind.Index <= 1)
        result.Index = ind.Index + 1;
    else
        result.Index = 0;
    return result;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_GetNextPropIndex

// @f4 0x142193210  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1914
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextPropertyName {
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
namespace fl
{
class Array
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

    unsigned char m_pad_0008[0x38];         // +0x08
    unsigned __int64 m_uiSize;              // +0x40
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Object_GetNextPropertyName(void* apThis, void* apName, unsigned int auiIndex);
extern "C" void Scaleform_GFx_AS3_Value_SetUInt32(void* apName, unsigned int auiValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142193210
void Scaleform::GFx::AS3::Instances::fl::Array::GetNextPropertyName(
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
    if (static_cast<unsigned __int64>(ind.Index) <= m_uiSize)
    {
        Scaleform_GFx_AS3_Value_SetUInt32(&name, ind.Index - 1);
        return;
    }
    Scaleform_GFx_AS3_Object_GetNextPropertyName(const_cast<Scaleform::GFx::AS3::Instances::fl::Array*>(this), &name,
                  ind.Index - static_cast<unsigned int>(m_uiSize));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextPropertyName

// @f4 0x142193320  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:284
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNextPropertyName {
struct StringNode;
struct StringManager;
struct Value;
struct RefTarget;

struct Node;
Node* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* data, void* context, int count, int flags);
void Scaleform_GFx_AS3_Value_Assign_ASString(void* context, Node** slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget* node);

struct StringNode
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Object
{
    StringNode* node;
};

struct StringManager
{
};

struct Level3
{
    uint8_t unk00[0x208];
    StringManager* stringManager;
};

struct Level2
{
    uint8_t unk00[0x10];
    Level3* unk10;
};

struct Level1
{
    uint8_t unk00[0x80];
    Level2* unk80;
};

struct QName
{
    uint8_t unk00[0x28];
    Level1* unk28;
};

struct Value
{
};

extern const char str_uri[];

// src: PC_PDB_2019 0x142193320
void Scaleform_GFx_AS3_Instances_fl_QName_GetNextPropertyName(QName* state, Value* name, uint32_t ind)
{
    Level3* level3 = state->unk28->unk80->unk10;
    Object str1;
    StringNode* node;
    uint32_t remaining;
    Object str2;

    switch (ind)
    {
    case 1:
        str2.node = reinterpret_cast<StringNode*>(Scaleform_GFx_ASStringManager_CreateConstStringNode(level3->stringManager, (void*)str_uri, 3, 0));
        ++str2.node->refCount;
        Scaleform_GFx_AS3_Value_Assign_ASString(name, reinterpret_cast<Node**>(&str2));
        node = str2.node;
        break;
    case 2:
        str1.node = reinterpret_cast<StringNode*>(Scaleform_GFx_ASStringManager_CreateConstStringNode(level3->stringManager, (void*)"localName", 9, 0));
        ++str1.node->refCount;
        Scaleform_GFx_AS3_Value_Assign_ASString(name, reinterpret_cast<Node**>(&str1));
        node = str1.node;
        break;
    default:
        return;
    }

    remaining = --node->refCount;
    if (remaining == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefTarget*>(node));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNextPropertyName

// @f4 0x1421933c0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4520
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNextPropertyName {
struct RefTarget;

struct Tag {};

struct VM
{
    uint8_t unk00[0x10];
    VM* unk10;
    int refCount;
    uint8_t unk1C[0x1ec];
    void* unk208;
};

struct Traits
{
    uint8_t unk00[0x80];
    VM* unk80;
};

struct XML
{
    uint8_t unk00[0x28];
    Traits* unk28;
};

extern uint8_t str_0;

VM* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* data, void* context, int count, int flags);
void Scaleform_GFx_AS3_Value_Assign_ASString(void* context, VM** slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

static inline void releaseIfZero(VM* result)
{
    if (--result->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)result);
}

void Scaleform_GFx_AS3_Instances_fl_XML_GetNextPropertyName(XML* outer, void* name, int ind, Tag)
{
    VM* node = outer->unk28->unk80->unk10;

    if (ind)
    {
        void* data = node->unk208;
        VM* result = Scaleform_GFx_ASStringManager_CreateConstStringNode(data, &str_0, 1, 0);
        ++result->refCount;
        Scaleform_GFx_AS3_Value_Assign_ASString(name, &result);
        releaseIfZero(result);
    }
    else
    {
        Scaleform_GFx_AS3_Value_Assign_ASString(name, &node->unk10);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNextPropertyName

// @f4 0x142193530  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1948
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextPropertyValue {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    void Assign(const Value& arValue);

    int Flags;                              // +0x00
    unsigned char m_pad_0004[0x1c];         // +0x04
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

class Object
{
public:
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

    unsigned char m_pad_0008[0x38];         // +0x08
};

namespace Impl
{
class SparseArray
{
public:
    const Value& At(unsigned __int64 auiIndex) const;

    unsigned __int64 Size;                  // +0x00
    unsigned char m_pad_0008[0x38];         // +0x08
};
}

namespace Instances
{
namespace fl
{
class Array : public Object
{
public:
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

    Impl::SparseArray SA;                   // +0x40
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142193530
void Scaleform::GFx::AS3::Instances::fl::Array::GetNextPropertyValue(Scaleform::GFx::AS3::Value& value,
                                                                    Scaleform::GFx::AS3::GlobalSlotIndex ind)
{
    if (ind.Index == 0)
    {
        if ((value.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(value.Flags) >> 9) & 1;
            if (bWeak)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
        value.Flags &= 0xffffffe0;
        return;
    }
    if (static_cast<unsigned __int64>(ind.Index) <= SA.Size)
    {
        value.Assign(SA.At(ind.Index - 1));
        return;
    }
    Scaleform::GFx::AS3::GlobalSlotIndex nextIndex;
    nextIndex.Index = ind.Index - static_cast<unsigned int>(SA.Size);
    Object::GetNextPropertyValue(value, nextIndex);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextPropertyValue

// @f4 0x1421935b0  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:368
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_GetNextPropertyValue {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    namespace GFx
    {
        class ASString
        {
        public:
            uint8_t unknown000[0x10];
        };

        namespace AS3
        {
            class GlobalSlotIndex
            {
            public:
                uint32_t unknown000;
            };

            class Value
            {
            public:
                void Assign(const Value&);
                void Assign(const ASString&);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        uint8_t unknown000[0x38];
                        ASString unknown038;
                        Value unknown048;
                    };
                }
            }
        }
    }
}

void Scaleform_GFx_AS3_Instances_fl_Namespace_GetNextPropertyValue(
    Scaleform::GFx::AS3::Instances::fl::Namespace* object,
    Scaleform::GFx::AS3::Value& value,
    Scaleform::GFx::AS3::GlobalSlotIndex ind)
{
    switch (ind.unknown000)
    {
    case 1:
        value.Assign(object->unknown038);
        break;
    case 2:
        value.Assign(object->unknown048);
        break;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_GetNextPropertyValue

// @f4 0x1421935f0  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:316
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNextPropertyValue {
namespace Scaleform {
namespace GFx {

class ASString {
public:
    unsigned long Flags;
    unsigned long Extra;
};

namespace AS3 {

class Value {
public:
    void Assign(const ASString& str);
    void SetNull();
};

class GlobalSlotIndex {
public:
    unsigned long Index;
};

namespace Instances {
namespace fl {

class Namespace {
public:
    unsigned long long m00, m08, m10, m18, m20, m28, m30;
    ASString Name;
};

class Object {
public:
    virtual ~Object();
    unsigned long long m08, m10, m18, m20, m28, m30, m38;
};

class QName : public Object {
public:
    ASString LocalName;
    Namespace* Ns;

    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
};

}
}
}
}
}

// src: PC_PDB_2019 0x1421935f0
void Scaleform::GFx::AS3::Instances::fl::QName::GetNextPropertyValue(Scaleform::GFx::AS3::Value& value, Scaleform::GFx::AS3::GlobalSlotIndex ind)
{
    switch (ind.Index) {
    case 1:
        if (Ns)
            value.Assign(Ns->Name);
        else
            value.SetNull();
        return;
    case 2:
        value.Assign(LocalName);
        return;
    default:
        return;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNextPropertyValue

// @f4 0x142193640  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4541
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNextPropertyValue {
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
namespace fl
{
class XML
{
public:
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

    unsigned char m_pad_0008[0x08];         // +0x08
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_Assign_Object(void* apValue, void* apObject);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142193640
void Scaleform::GFx::AS3::Instances::fl::XML::GetNextPropertyValue(Scaleform::GFx::AS3::Value& value,
                                                                  Scaleform::GFx::AS3::GlobalSlotIndex ind)
{
    if (ind.Index != 0)
    {
        Scaleform_GFx_AS3_Value_Assign_Object(&value, this);
        return;
    }
    if ((value.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(value.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }
    value.Flags &= 0xffffffe0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNextPropertyValue

// @f4 0x1421936a0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1785
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetNextPropertyValue {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class GlobalSlotIndex { public: unsigned Index; unsigned Get() const { return Index; } };
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    void Assign(Object* v);
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
    void SetUndefined() {
        Release();
        Flags &= ~0x1fu;
    }
private:
    void ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    void* value[2];
};
template <class T> class SPtr { public: T* GetPtr() const { return pObject; } T* pObject; };
namespace Instances { namespace fl {
class XML;
class XMLList {
public:
    virtual ~XMLList();
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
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
    SPtr<Object>* ListData;   // 58
    unsigned ListSize;        // 60
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1421936a0
void Instances::fl::XMLList::GetNextPropertyValue(Value& value, GlobalSlotIndex ind) {
    if (ind.Get() <= ListSize)
        value.Assign(ListData[ind.Get() - 1].GetPtr());
    else
        value.SetUndefined();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetNextPropertyValue

// @f4 0x142193740  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1972
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetProperty {
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    void Assign(const Value& v);
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

namespace Impl {

class SparseArray
{
public:
    const Value& At(unsigned long long ind) const;
};

}

class Object
{
public:
    virtual void vfn0();
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    char pad[0x38];
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
public:
};

class Array : public Object
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    Impl::SparseArray SA;   // 0x40
};

// src: PC_PDB_2019 0x142193740
CheckResult Array::GetProperty(const Multiname& prop_name, Value& value)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind).Result)
    {
        value.Assign(SA.At(ind));
        return true;
    }
    return AS3::Object::GetProperty(prop_name, value);
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetProperty

// @f4 0x1421937c0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4584
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_Value {
struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;
};

struct Result {
    uint8_t ok;
};

bool* Scaleform_GFx_AS3_GetVectorInd_Multiname(bool* out, void* key, uint32_t* index);
void Scaleform_GFx_AS3_Value_Assign_Object(void* target, void* source);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);

Result* Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_Value(void* source, Result* result, void* prop_name, Variant* value)
{
    uint32_t ind;
    bool found;
    if (*Scaleform_GFx_AS3_GetVectorInd_Multiname(&found, prop_name, &ind))
    {
        if (ind == 0)
        {
            Scaleform_GFx_AS3_Value_Assign_Object(value, source);
            result->ok = 1;
            return result;
        }

        int bitsCopy = value->bits;
        if ((bitsCopy & 0x1f) > 9)
        {
            if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(value);
        }
        value->bits &= 0xffffffe0;
    }

    result->ok = 0;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_Value

// @f4 0x142193860  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4565
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_XMLList {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    unsigned char m0;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_XML(void*, void*);
Object* Scaleform_GFx_AS3_GetVectorInd_Multiname(void*, void*, void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_XMLList(void* apArg1, Object2* apArg2, void* prop_name, void* list)
{
    unsigned char tmp;
    int ind;
    if ((Scaleform_GFx_AS3_GetVectorInd_Multiname(&tmp, prop_name, &ind, list))->m0 != 0 && ind == 0)
    {
        Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_XML(list, apArg1);
        apArg2->m0 = 1;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_XMLList

// @f4 0x1421938d0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2024
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetProperty_Value {
namespace Scaleform {
template <class T>
class Pickable {
public:
    T* GetPtr() const { return pV; }
    T* pV;
};
namespace GFx { namespace AS3 {
class Object;
class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
class Value {
public:
    enum KindType { kUndefined = 0, kThunkFunction = 9 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
    void SetUndefined() {
        Release();
        Flags &= ~0x1f;
    }
    void Assign(Object* v);
    void Pick(Object* v);
private:
    void ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // Value::ReleaseInternal
public:
    uint32_t Flags;     // 00
    void* pWeakProxy;   // 08
    void* VObj;         // 10
    void* VObj2;        // 18
};
class Multiname;
CheckResult GetVectorInd(const Multiname& m, unsigned long& ind);
class Object {
public:
    virtual ~Object();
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
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
};
namespace Instances { namespace fl {
class XMLList : public Object {};
class XML : public Object {
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);   // 1b0
    Pickable<XMLList> MakeXMLListInstance(const Multiname& mn);
};
class XMLElement : public XML {
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl;

// src: PC_PDB_2019 0x1421938d0
CheckResult XMLElement::GetProperty(const Multiname& prop_name, Value& value) {
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind == 0) {
            value.Assign(this);
            return true;
        }
        value.SetUndefined();
        return false;
    }
    XMLList* list = MakeXMLListInstance(prop_name).GetPtr();
    value.Pick(list);
    return GetProperty(prop_name, *list);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetProperty_Value

// @f4 0x1421939b0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1992
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetProperty_XMLList {
// Vtables of the attribute and child visitor callbacks used below.
extern const void* Scaleform_GFx_AS3_Instances_fl_AttrGet_vftable[];
extern const void* Scaleform_GFx_AS3_Instances_fl_ChildGet_vftable[];

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

class Multiname
{
public:
    bool IsAttr() const { return ((Kind >> 3) & 1) != 0; }

    unsigned int Kind;
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

namespace Instances
{
namespace fl
{
class XML
{
public:
    virtual ~XML();
};

class XMLList
{
public:
    void Apppend(XML& node);
};

class XMLElement : public XML
{
public:
    // Visitor handed to ForEachAttr / ForEachChild: vtable, the element, the result list.
    class CallBack
    {
    public:
        CallBack(const void* const* table, XMLElement* element, XMLList& list) : vtable(table), Element(element), List(list) {}

        const void* const* vtable;
        XMLElement* Element;
        XMLList& List;
    };

    unsigned long ForEachAttr(const Multiname& prop_name, CallBack& cb);
    unsigned long ForEachChild(const Multiname& prop_name, CallBack& cb);

protected:
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);

public:
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    XML* Ns;
    XML** NamespacesData;
    size_t NamespacesSize;
    size_t NamespacesCapacity;
    XML** AttrsData;
    size_t AttrsSize;
    size_t AttrsCapacity;
    XML** ChildrenData;
    size_t ChildrenSize;
    size_t ChildrenCapacity;
};

// src: PC_PDB_2019 0x1421939b0
CheckResult XMLElement::GetProperty(const Multiname& prop_name, XMLList& list)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind))
    {
        if (ind < ChildrenSize)
        {
            list.Apppend(*ChildrenData[ind]);
        }
        return true;
    }
    if (prop_name.IsAttr())
    {
        CallBack cb(Scaleform_GFx_AS3_Instances_fl_AttrGet_vftable, this, list);
        ForEachAttr(prop_name, cb);
        return true;
    }
    CallBack cb(Scaleform_GFx_AS3_Instances_fl_ChildGet_vftable, this, list);
    return ForEachChild(prop_name, cb) != 0;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetProperty_XMLList

// @f4 0x142193a90  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1676
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetProperty_AS3_Obj_All {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_ListGet_vftable[];

struct Multiname {
    uint32_t value;
};

struct Other {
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
};

struct XML {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0(bool* result, Multiname* flags, Other* other);
};

struct XMLList {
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
    XML** elements;
    uint64_t count;
};

struct SearchParams {
    void* unk00;
    XMLList* context;
    Other* other;
};

extern "C" int Scaleform_GFx_AS3_Instances_fl_XMLList_ForEachChild(XMLList* context, Multiname* flags, SearchParams* params);
__forceinline void Help_1(bool*& out, bool& result)
{
    *out = result;
}

bool* Scaleform_GFx_AS3_Instances_fl_XMLList_GetProperty(XMLList* context, bool* out, Multiname* flags, Other* list)
{
    uint32_t flagBits = flags->value;
    bool result;
    if (((uint8_t)(flagBits >> 3) & 1) != 0) {
        uint64_t count = context->count;
        __declspec(align(16)) bool local;
        for (uint64_t i = 0; count > i; ++i) {
            (*(i + (context->elements)))->unk1b0(&local, flags, list);
        }
        result = list->unk60 != 0;
    } else {
        SearchParams cb;
        cb.context = context;
        cb.other = list;
        cb.unk00 = Scaleform_GFx_AS3_Instances_fl_ListGet_vftable;
        result = Scaleform_GFx_AS3_Instances_fl_XMLList_ForEachChild(context, flags, &cb) != 0;
    }
    *out = result;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetProperty_AS3_Obj_All

// @f4 0x142193b50  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1656
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetProperty_Value {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142193b50
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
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
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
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
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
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
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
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
}
namespace Scaleform {
class RefCountImplCore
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
enum PickType { PickValue };
template <typename T>
class Pickable
{
public:
    Pickable() : pV(0) {}
public:
    T* GetPtr() const { return pV; }
    T& operator*() const
    {
        return *pV;
    }
private:
    T* pV;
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
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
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
class VMAppDomain;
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
namespace Abc
{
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
    typedef SInt32 SInd;
    class MbiInd
    {
    };
}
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
    void Assign(Object* v);
public:
    Value& operator =(Object* v) { Assign(v); return *this; }
public:
    template <typename OT>
    void Pick(Pickable<OT> v) { Pick(v.GetPtr()); }
    void Pick(Object* v);
public:
    template <typename OT>
    Value& operator =(Pickable<OT> v) { Pick(v); return *this; }
public:
    ASString AsString() const;
public:
    bool IsString() const ;
    bool IsUndefined() const ;
private:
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
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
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
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
enum MultinameKind
{
    MN_QName        = MN_NS_Qualified,
    MN_QNameA       = MN_NS_Qualified | MN_Attr,
    MN_RTQName      = MN_NS_Runtime,
    MN_RTQNameA     = MN_NS_Runtime | MN_Attr,
    MN_RTQNameL     = MN_NS_Runtime | MN_NameLate,
    MN_RTQNameLA    = MN_NS_Runtime | MN_NameLate | MN_Attr,
    MN_Multiname    = MN_NS_Multi,
    MN_MultinameA   = MN_NS_Multi | MN_Attr,
    MN_MultinameL   = MN_NS_Multi | MN_NameLate,
    MN_MultinameLA  = MN_NS_Multi | MN_NameLate | MN_Attr,
    MN_Typename     = 0x10,
    MN_Invalid      = 0x20
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodBodyTable;
class File;
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Multiname
{
public:
    bool IsQName() const;
public:
    bool IsAnyNamespace() const;
public:
    const Value& GetName() const;
    Instances::fl::Namespace& GetNamespace() const;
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceInstanceFactory;
namespace InstanceTraits { namespace fl
{
    class Namespace;
}}
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        const Value& GetPrefix() const      ;
        const ASString& GetUri() const      ;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class ValueStack : public VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VMFile : public GASRefCountBase
{
};
class VMAbcFile : public VMFile
{
};
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    Instances::fl::Namespace& GetPublicNamespace() const;
    Instances::fl::Namespace* GetDefXMLNamespace() const;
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
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList : public Instances::fl::Object
    {
    public:
        Pickable<Instances::fl::XMLList> MakeInstance();
        Pickable<Instances::fl::XMLList> MakeInstance(const Multiname& mn);
        Pickable<Instances::fl::XMLList> MakeInstance(Instances::fl::Object& tgt_obj, const ASString& tgt_prop, Namespace& tgt_ns);
        CheckResult GetProperty(const Multiname& prop_name, XMLList& list);
        Namespace* FindNamespaceByURI(const ASString& uri) const;
    public:
        virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    private:
        SPtr<Object>        TargetObject;
        ASStringNode*       TargetProperty;
        SPtr<Namespace>     TargetNamespace;
    public:
        ArrayLH<SPtr<XML> > List;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    Pickable<Instances::fl::XMLList> XMLList::MakeInstance(const Multiname& mn)
    {
        Pickable<XMLList> result;
        if (mn.GetName().IsString())
        {
            Namespace* ns = 0;
            if (mn.IsQName() && !mn.IsAnyNamespace())
            {
                ns = &mn.GetNamespace();
                if (ns->GetPrefix().IsUndefined())
                {
                    Namespace* local_ns = FindNamespaceByURI(ns->GetUri());
                    if (local_ns)
                        ns = local_ns;
                }
            }
            else
            {
                ns = GetVM().GetDefXMLNamespace();
                if (ns == 0)
                    ns = &GetVM().GetPublicNamespace();
                else if (ns->GetPrefix().IsUndefined())
                {
                    Namespace* local_ns = FindNamespaceByURI(ns->GetUri());
                    if (local_ns)
                        ns = local_ns;
                }
            }
            result = MakeInstance(
                *this,
                mn.GetName().AsString(),
                *ns
                );
        }
        else
            result = MakeInstance();
        return result;
    }
    CheckResult XMLList::GetProperty(const Multiname& prop_name, Value& value)
    {
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind < List.GetSize())
            {
                value = List[ind];
                return true;
            }
            return false;
        }
        Pickable<Instances::fl::XMLList> result = MakeInstance(prop_name);
        value = result;
        return GetProperty(prop_name, *result);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetProperty_Value

// @f4 0x142193d90  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4352
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetQName {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_GFx_AS3_Instances_fl_XML_GetQName(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetQName

// @f4 0x142193da0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2989
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetQName {
struct RefCounted {
    uint8_t unk00[0x18];
    int refCount;
};

struct Shared {
    uint8_t unk00[0x20];
    uint32_t flags;
};

struct Created {
    void* vtable;
    uint8_t unk08[0x38];
    RefCounted* owner;
    Shared* shared;
};

struct Source {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x10];
    RefCounted* owner;
    uint8_t unk48[8];
    Shared* shared;
};

extern void* Scaleform_GFx_AS3_Instances_fl_QName_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void* created, void* arg);

Created** Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetQName(Source* source, Created** out)
{
    void* unk28 = source->unk28;
    Shared* shared = source->shared;
    void* r8 = *(void**)((uint8_t*)unk28 + 0x80);
    void* rax = *(void**)((uint8_t*)r8 + 0x220);
    void* r14 = *(void**)((uint8_t*)rax + 0xc8);

    Created* created = (Created*)Scaleform_GFx_AS3_Traits_Alloc(r14);
    if (created)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(created, r14);
        created->vtable = &Scaleform_GFx_AS3_Instances_fl_QName_vftable;
        RefCounted* owner = source->owner;
        created->owner = owner;
        owner->refCount++;
        created->shared = shared;
        if (shared)
        {
            uint32_t flags = shared->flags;
            flags++;
            flags &= 0x8fbfffff;
            shared->flags = flags;
        }
        *out = created;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetQName

// @f4 0x142193e50  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1080
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetQName {
struct RefCounted {
    uint8_t unk00[0x18];
    int refCount;
};

struct Shared {
    uint8_t unk00[0x20];
    uint32_t flags;
};

struct Created {
    void* vtable;
    uint8_t unk08[0x38];
    RefCounted* owner;
    Shared* shared;
};

struct Source {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x10];
    RefCounted* owner;
    uint8_t unk48[8];
    Shared* shared;
};

extern void* Scaleform_GFx_AS3_Instances_fl_QName_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void* created, void* arg);

Created** Scaleform_GFx_AS3_Instances_fl_XMLElement_GetQName(Source* source, Created** out)
{
    void* unk28 = source->unk28;
    Shared* shared = source->shared;
    void* r8 = *(void**)((uint8_t*)unk28 + 0x80);
    void* rax = *(void**)((uint8_t*)r8 + 0x220);
    void* r14 = *(void**)((uint8_t*)rax + 0xc8);

    Created* created = (Created*)Scaleform_GFx_AS3_Traits_Alloc(r14);
    if (created)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(created, r14);
        created->vtable = &Scaleform_GFx_AS3_Instances_fl_QName_vftable;
        RefCounted* owner = source->owner;
        created->owner = owner;
        owner->refCount++;
        created->shared = shared;
        if (shared)
        {
            uint32_t flags = shared->flags;
            flags++;
            flags &= 0x8fbfffff;
            shared->flags = flags;
        }
        *out = created;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetQName

// @f4 0x142193f00  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3058
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_GetQName {
extern char Scaleform_GFx_AS3_Instances_fl_QName_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* traits) throw();
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void* object, void* traits) throw();

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class QName
{
public:
    void* vtable;
    uint8_t pad08[0x38];
    void* owner;
    void* flags;
};

template <class T>
class SPtr_193f00
{
public:
    T* pObject;
};

class XMLProcInstr
{
public:
    uint8_t pad00[0x28];
    void* traitsContext;
    uint8_t pad30[0x10];
    void* owner;
    uint8_t pad48[0x38];
    virtual SPtr_193f00<QName> GetQName();
};

}
}
}
}
}

using Scaleform::GFx::AS3::Instances::fl::QName;
using Scaleform::GFx::AS3::Instances::fl::SPtr_193f00;
using Scaleform::GFx::AS3::Instances::fl::XMLProcInstr;

struct TraitsContext
{
    uint8_t pad00[0x80];
    void* traits;
};

struct Traits
{
    uint8_t pad00[0x1a8];
    void* flags;
    uint8_t pad1b0[0x70];
    void* inner;
};

struct Inner
{
    uint8_t pad00[0xc8];
    void* traitsArg;
};

struct Owner
{
    uint8_t pad00[0x18];
    uint32_t refCount;
};

struct Flags
{
    uint8_t pad00[0x20];
    uint32_t flags;
};

// src: PC_PDB_2019 0x142193f00
SPtr_193f00<QName> XMLProcInstr::GetQName()
{
    SPtr_193f00<QName> result;
    TraitsContext* context = *(TraitsContext**)((uint8_t*)this + 0x28);
    Traits* traits = (Traits*)context->traits;
    Inner* inner = (Inner*)traits->inner;
    void* traitsArg = inner->traitsArg;
    Flags* flags = (Flags*)traits->flags;

    QName* object = (QName*)Scaleform_GFx_AS3_Traits_Alloc(traitsArg);
    if (object != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(object, traitsArg);
        object->vtable = &Scaleform_GFx_AS3_Instances_fl_QName_vftable;
        Owner* owner = *(Owner**)((uint8_t*)this + 0x40);
        object->owner = owner;
        owner->refCount++;
        object->flags = flags;
        if (flags != 0)
        {
            uint32_t value = flags->flags;
            value++;
            value &= 0x8fbfffff;
            flags->flags = value;
        }
        result.pObject = object;
    }
    else
    {
        result.pObject = 0;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_GetQName

// @f4 0x142194020  Scaleform/gfx/as3/obj/as3_obj_function.cpp:844
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetReturnType {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class GlobalObjectScript; } }

template <class T>
class SPtr {
public:
    T* ptr;

    T* operator->() const { return ptr; }
};

namespace Abc {

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    uint32_t Kind;
};

class MethodInfo {
public:
    long unk00;
    long RetTypeInd;
    long MethodBodyInfoInd;
};

class MethodBodyInfo {
public:
    long unk00;
    long unk04;
    long unk08;
    long unk0c;
    long unk10;
    long unk14;
    long MethodInfoInd;
};

class File {
public:
    uint8_t unk00[0xb0];
    Multiname* Multinames;
    uint8_t unkB8[0x28];
    MethodInfo** MethodInfos;
    uint8_t unkE8[0x70];
    MethodBodyInfo** MethodBodyInfos;
};

typedef long MiInd;

}

class VMAbcFile {
public:
    uint8_t unk00[0x98];
    Abc::File* pFile;
};

namespace InstanceTraits {

class Function {
public:
    const Abc::Multiname& GetReturnType() const;

    uint8_t unkF0[0xf0];
    const Abc::MiInd MethodInfoInd;
    const SPtr<VMAbcFile> File;
    const SPtr<Instances::fl::GlobalObjectScript> GOS;
};

inline Abc::File* GetAbcFile(const SPtr<VMAbcFile>& f) { return f.ptr->pFile; }

}
}
}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142194020
const Abc::Multiname& InstanceTraits::Function::GetReturnType() const
{
    const Abc::MiInd methodInfoInd = MethodInfoInd;
    Abc::MethodInfo* const methodInfo = GetAbcFile(File)->MethodInfos[methodInfoInd];
    Abc::File* const abcFile = GetAbcFile(File);
    Abc::MethodBodyInfo* const bodyInfo = abcFile->MethodBodyInfos[methodInfo->MethodBodyInfoInd];
    Abc::MethodInfo* const returnMethodInfo = abcFile->MethodInfos[bodyInfo->MethodInfoInd];
    return abcFile->Multinames[returnMethodInfo->RetTypeInd];
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetReturnType

// @f4 0x142194070  Scaleform/gfx/as3/obj/as3_obj_array.cpp:585
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetRightEqualInd {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;

    template <class T>
    class FixedSizeHash
    {
    public:
        static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
        {
            const UByte* data = static_cast<const UByte*>(data_in);
            UPInt h = seed;
            while (size > 0)
            {
                size--;
                h = (h * 65599) + static_cast<UPInt>(data[size]);
            }
            return h;
        }

        UPInt operator()(const T& data) const { return SDBM_Hash(&data, sizeof(T)); }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                uint32_t Flags;
                uint32_t Bonus;
                void* value1;
                void* value2;
                void* value3;
            };

            struct ValueHashEntry
            {
                SPInt NextInChain;
                UPInt HashValue;
                struct Node
                {
                    UPInt First;
                    Value Second;
                } Pair;

                bool IsEmpty() const { return NextInChain == -2; }
            };

            struct ValueHashTable
            {
                UPInt EntryCount;
                UPInt SizeMask;
                ValueHashEntry Entries[1];

                const ValueHashEntry& E(UPInt index) const { return Entries[index]; }
            };

            struct ValueHash
            {
                ValueHashTable* pTable;

                SPInt findIndex(const UPInt& key) const
                {
                    if (!pTable)
                        return -1;
                    UPInt hashValue = FixedSizeHash<UPInt>()(key) & pTable->SizeMask;
                    SPInt index = hashValue;
                    const ValueHashEntry* e = &pTable->E(index);
                    if (e->IsEmpty() || e->HashValue != hashValue)
                        return -1;
                    for (;;)
                    {
                        if (e->HashValue == hashValue && e->Pair.First == key)
                            return index;
                        index = e->NextInChain;
                        if (index == -1)
                            break;
                        e = &pTable->E(index);
                    }
                    return -1;
                }

                const ValueHashEntry::Node* Get(const UPInt& key) const
                {
                    SPInt index = findIndex(key);
                    if (index >= 0)
                        return &pTable->E(index).Pair;
                    return 0;
                }
            };

            namespace Impl
            {
                class SparseArray
                {
                public:
                    UPInt Length;
                    UPInt ValueHLowInd;
                    UPInt ValueHHighInd;
                    Value DefaultValue;
                    void* ValueA[4];
                    ValueHash ValueH;

                private:
                    UPInt GetRightEqualInd(UPInt start_from, UPInt end_ind) const;
                };

                // src: PC_PDB_2019 0x142194070
                UPInt SparseArray::GetRightEqualInd(UPInt start_from, UPInt end_ind) const
                {
                    UPInt i = start_from;
                    for (; i <= end_ind; ++i)
                    {
                        if (ValueH.Get(i))
                            break;
                    }
                    return i;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetRightEqualInd

// @f4 0x142194130  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:354
namespace ns_Scaleform_GFx_AS3_XMLParser_GetRootNodes {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorLH {};

namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class XML; } }

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& o) throw() : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* pObject;
};

namespace Instances { namespace fl {

class XML
{
public:
    char pad00[0x20];
    uint32_t refCountFlags;         // 0x20

    void AddRef()
    {
        refCountFlags = (refCountFlags + 1) & 0x8fbfffff;
    }
};

} }

}}

template<class T, class A, class P>
class ArrayDataBase : public A
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();
    T* Data;
    unsigned __int64 Size;
    P Policy;

    void PushBack(const T& val) throw()
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (Data + Size - 1) T(val);
    }
};

template <class T, int N, class P>
class ArrayLH
{
public:
    ArrayDataBase<T, AllocatorLH<T, N>, P> Data;
};

namespace GFx { namespace AS3 {

class XMLParser
{
public:
    void GetRootNodes(ArrayLH<SPtr<Instances::fl::XML>, 2, ArrayDefaultPolicy>& nodes) const;

    char pad00[0x20];
    SPtr<Instances::fl::XML>* RootData;     // 0x20
    unsigned __int64 RootSize;              // 0x28
};

// src: PC_PDB_2019 0x142194130
void XMLParser::GetRootNodes(ArrayLH<SPtr<Instances::fl::XML>, 2, ArrayDefaultPolicy>& nodes) const
{
    for (unsigned __int64 i = 0; i < RootSize; i++)
        nodes.Data.PushBack(RootData[i]);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_GetRootNodes

// @f4 0x1421941f0  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:482
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetScript {
struct UserDefined;
struct GlobalObjectScript;
struct Object3;
struct Object4;

struct UserDefined
{
    uint8_t pad0[0xd8];
    GlobalObjectScript* Script; // +0xd8
    void* GetScript();
};

struct GlobalObjectScript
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void* UserDefined::GetScript()
{
    if (Script->m40 == 0)
    {
        GlobalObjectScript* value = Script;
        Script->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            Scaleform_GFx_AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
    }
    return Script;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetScript

// @f4 0x1421947d0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:997
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_HasOneItem {
struct RefTarget;

struct RefCounted {
    uint8_t unk00[0x18];
    long refCount;
};

struct Inner {
    uint8_t unk00[0x80];
    void* ptr80;
};

struct Owner {
    uint8_t unk00[0x28];
    Inner* inner;
    uint8_t unk30[0x30];
    uint64_t state60;
};

struct Temp {
    uint8_t unk00[8];
    RefCounted* ref;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(Temp* out, int id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

uint8_t* Scaleform_GFx_AS3_Instances_fl_XMLList_HasOneItem(Owner* owner, uint8_t* out)
{
    if (owner->state60 != 1) {
        void* arg = owner->inner->ptr80;
        Temp temp;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(&temp, 0x43e, arg);
        Scaleform_GFx_AS3_VM_ThrowTypeError(arg, result);

        RefCounted* ref = temp.ref;
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)ref);

        *out = 0;
        return out;
    }

    *out = 1;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_HasOneItem

// @f4 0x142194840  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4250
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_Instances_fl_XML_HasOwnProperty()
{
    return false;
}

// @f4 0x1421949e0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:2007
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_HasProperty {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    namespace GFx
    {
        struct ASStringNode;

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

            __declspec(noalias) CheckResult GetArrayInd(ASStringNode* sn, UInt32& ind);

            // stand-in: only the kind and the int/string payload are reached here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kString = 10
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsInt() const { return GetKind() == kInt; }
                bool IsUInt() const { return GetKind() == kUInt; }
                bool IsString() const { return GetKind() == kString; }
                bool IsIntOrUInt() const { return GetKind() == kInt || GetKind() == kUInt; }
                SInt32 AsInt() const { return value.VInt; }
                ASStringNode* GetStringNode() const { return value.VStr; }

                unsigned Flags;
                void* Bonus;
                union
                {
                    SInt32 VInt;
                    ASStringNode* VStr;
                    void* VPtr[2];
                } value;
            };

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }

                int Kind;
                void* Obj;
                Value Name;
            };

            // stand-in: only the virtual reached here
            class Object
            {
            public:
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                char unk08[0x38];
            };

            namespace Impl
            {
                class SparseArray
                {
                public:
                    UPInt GetSize() const { return Length; }

                    UPInt Length;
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
                        virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                        Impl::SparseArray SA;
                    };

                    // src: PC_PDB_2019 0x1421949e0
                    bool Array::HasProperty(const Multiname& prop_name, bool check_prototype)
                    {
                        const Value& name = prop_name.GetName();
                        if (name.IsIntOrUInt())
                        {
                            const SInt32 ind = name.AsInt();
                            return ind >= 0 && (UPInt)ind < SA.GetSize();
                        }
                        if (name.IsString())
                        {
                            UInt32 ind = 0;
                            if (GetArrayInd(name.GetStringNode(), ind))
                                return ind < SA.GetSize();
                        }
                        return Object::HasProperty(prop_name, check_prototype);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_HasProperty

// @f4 0x142194a90  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2297
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_HasProperty {
struct Tag {};

struct Object;
struct Multiname;

struct Object
{
    unsigned char m0; // +0x0
};

struct Multiname
{
    volatile unsigned int m0; // +0x0
};

struct StackObj28
{
    void* m0; // +0x0
    void* volatile m8; // +0x8
    ~StackObj28() {}
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_EmptyCallBack_vftable[];
Object* Scaleform_GFx_AS3_GetVectorInd_Multiname(void*, void*, void*);
int Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachAttr(void*, void*, void*);
int Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachChild(void*, void*, void*);

bool Scaleform_GFx_AS3_Instances_fl_XMLElement_HasProperty(void* apArg1, Multiname* prop_name, Tag)
{
    char tmp2;
    {
      int ind;
      {

        if ((Scaleform_GFx_AS3_GetVectorInd_Multiname(&tmp2, prop_name, &ind))->m0 != 0)
        {
            return (ind == 0);
        }
        StackObj28 cb;
        cb.m8 = apArg1;
        cb.m0 = Scaleform_GFx_AS3_Instances_fl_EmptyCallBack_vftable;
        if ((((uint8_t)(prop_name->m0 >> 3) & 1)) != 0)
        {
            return ((Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachAttr(apArg1, prop_name, &cb)) != 0);
        }
        if ((Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachChild(apArg1, prop_name, &cb)) != 0)
        {
            return true;
        }
      }
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_HasProperty

// @f4 0x142194b30  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1206
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_HasProperty {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142194b30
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
struct AtomicOpsRawBase
{
};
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
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
public:
    void  MemReport(class StringBuffer& buffer, MemReportType detailed, bool xmlFormat = false);
};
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
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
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
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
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
class VMAppDomain;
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
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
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
private:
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
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(class GlobalSlotIndex ind);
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
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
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
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class MethodBodyInfo : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
public:
    enum
    {
        aReadOnlyOffset     = 0,
        aDontEnumOffset     = 1,
        aDontDeleteOffset   = 2,
        aInternalOffset     = 3,
        aCppBindingOffset   = 4,
        aBindingTypeOffset  = 5,
        aValueIndOffset     = 9
    };
    enum Attribute
    {
        aNone       = 0,
        aReadOnly   = 1 << aReadOnlyOffset,
        aDontEnum   = 1 << aDontEnumOffset,
        aDontDelete = 1 << aDontDeleteOffset,
        aInternal   = 1 << aInternalOffset,
        aCppBinding = 1 << aCppBindingOffset
    };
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
class PropRef
{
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
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false) = 0;
    virtual void InitInstance(bool  = false) ;
public:
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
        SlotInfo::Attribute a = SlotInfo::aNone);
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
public:
    virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
    virtual const SlotInfo* InitializeOnDemand(
        const SlotInfo* si,
        const ASString& name,
        const Instances::fl::Namespace& ns,
        UPInt& index);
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
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);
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
class NamespaceArray
{
};
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        typedef ArrayLH<SPtr<Namespace> > NamespaceH;
        enum Kind {kNone, kElement, kText, kComment, kInstruction, kAttr};
    public:
        virtual const NamespaceH* GetInScopeNamespaces() const;
        virtual void AddInScopeNamespace(const Namespace& ns);
        virtual void AppendChild(const SPtr<XML>& child);
        virtual CheckResult AppendChild(const Value& child);
        virtual void ToString(StringBuffer& buf, SInt32 ident);
        virtual void ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
        virtual Kind GetKind() const;
    };
}}
namespace Instances { namespace fl
{
    class XMLElement : public XML
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList : public Instances::fl::Object
    {
    public:
        virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    private:
        SPtr<Object>        TargetObject;
        ASStringNode*       TargetProperty;
        SPtr<Namespace>     TargetNamespace;
    public:
        ArrayLH<SPtr<XML> > List;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    bool XMLList::HasProperty(const Multiname& prop_name, bool check_prototype)
    {
        bool result = false;
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind < List.GetSize())
                result = true;
        }
        else
        {
            const UPInt size = List.GetSize();
            for (UPInt i = 0; i < size; ++i)
            {
                XML* xml = List[i];
                if (xml->GetKind() == XML::kElement)
                {
                    XMLElement* el = static_cast<XMLElement*>(xml);;
                    if (el->HasProperty(prop_name, check_prototype))
                    {
                        result = true;
                        break;
                    }
                }
            }
        }
        return result;
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_HasProperty

// @f4 0x142194c10  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4245
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_Instances_fl_XML_HasSimpleContent()
{
    return false;
}

// @f4 0x142194c20  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3024
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_Instances_fl_XMLAttr_HasSimpleContent()
{
    return true;
}

// @f4 0x142194c30  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1693
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_HasSimpleContent {
struct XML {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual int unkd0();
};

struct XMLElement {
    uint8_t unk00[0x88];
    XML** items;
    uint64_t count;
};

bool Scaleform_GFx_AS3_Instances_fl_XMLElement_HasSimpleContent(XMLElement* container)
{
    uint64_t count = container->count;
    uint64_t index = 0;
    if (count != 0) {
        do {
            XML* element = container->items[index];
            if (element->unkd0() == 1)
                return false;
            ++index;
        } while (index < count);
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_HasSimpleContent

// @f4 0x142194ca0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2889
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_Instances_fl_XMLText_HasSimpleContent()
{
    return true;
}

// @f4 0x142194cb0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:844
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_HourFromTime {
extern double real_4038000000000000;
extern double real_414b774000000000;

double floor_2(double value);
double fmod_2(double value, double divisor);

double Scaleform_GFx_AS3_Instances_fl_Date_HourFromTime(double time)
{
    double result = fmod_2(floor_2(time / real_414b774000000000), real_4038000000000000);

    if (0.0 > result)
        result += real_4038000000000000;

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_HourFromTime

// @f4 0x142194cf0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:252
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitOnDemand {
typedef void (*Callback0V)(void);
extern void Scaleform_GFx_AS3_VM_ExecuteCode(uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitOnDemand(int64_t *self)
{
  if ((char)self[8] == '\0') {
    ((Callback0V)(*(uint64_t *)(*self + 0xa0)))();
    if (*(char *)(*(int64_t *)(self[5] + 0x80) + 0xa8) == '\0') {
      Scaleform_GFx_AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(self[5] + 0x80)), (uint64_t)(1));
      return;
    }
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitOnDemand

// @f4 0x142194d40  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:466
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_InitOnDemand {
typedef void (*Callback1V)(uint64_t);
extern void Scaleform_GFx_AS3_VM_ExecuteCode(uint64_t, uint64_t);

void Scaleform_GFx_AS3_InstanceTraits_UserDefined_InitOnDemand(int64_t self)
{
  int64_t *value1;

  value1 = *(int64_t **)(self + 0xd8);
  if ((char)value1[8] == '\0') {
    ((Callback1V)(*(uint64_t *)(*value1 + 0xa0)))((uint64_t)(value1));
    if (*(char *)(*(int64_t *)(value1[5] + 0x80) + 0xa8) == '\0') {
      Scaleform_GFx_AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(value1[5] + 0x80)), (uint64_t)(1));
    }
  }
  value1 = *(int64_t **)(self + 0xd8);
  if ((char)value1[8] == '\0') {
    ((Callback1V)(*(uint64_t *)(*value1 + 0xa0)))((uint64_t)(value1));
    if (*(char *)(*(int64_t *)(value1[5] + 0x80) + 0xa8) == '\0') {
      Scaleform_GFx_AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(value1[5] + 0x80)), (uint64_t)(1));
    }
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_InitOnDemand

// @f4 0x142194f80  Scaleform/gfx/as3/obj/as3_obj_boolean.cpp:131
namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_InitPrototype {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo
{
    char data[0x30];
};

class ClassTraits
{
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
    virtual void Slot22();
    virtual void Slot23();      // 0xb8
};

namespace Classes { namespace fl { class Boolean; } }

class Object
{
protected:
    void AddDynamicFunc(const ThunkInfo& f);
    friend class Classes::fl::Boolean;
public:
    virtual void Dummy();
    char pad[0x40 - 8];
};

class Class
{
public:
    virtual void InitPrototype(Object& obj) const;
protected:
    void AddConstructor(Object& obj) const;
    char pad08[0x40 - 8];
    ClassTraits* pTraits;       // 0x40
    char pad48[0x50 - 0x48];
};

extern const ThunkInfo Scaleform_GFx_AS3_Classes_fl_Boolean_ti[2];

namespace Classes { namespace fl {

class Boolean : public Class
{
public:
    virtual void InitPrototype(Object& obj) const;
};

} }

} } }

// src: PC_PDB_2019 0x142194f80
void Scaleform::GFx::AS3::Classes::fl::Boolean::InitPrototype(Scaleform::GFx::AS3::Object& obj) const
{
    using namespace Scaleform::GFx::AS3;
    if (pTraits)
        pTraits->Slot23();
    for (int i = 0; i < 2; ++i)
        obj.AddDynamicFunc(Scaleform_GFx_AS3_Classes_fl_Boolean_ti[i]);
    AddConstructor(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_InitPrototype

// @f4 0x142195000  Scaleform/gfx/as3/obj/as3_obj_error.cpp:198
namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_InitPrototype {
struct Error;
struct Class;

struct Error
{
    uint8_t pad0[0x40];
    Class* m40; // +0x40
};

struct Class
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_Error_ti[];
void Scaleform_GFx_AS3_Class_AddConstructor(void*, void*);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void*, void*);

void Scaleform_GFx_AS3_Classes_fl_Error_InitPrototype(Error* apArg1, void* obj)
{
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf23(obj);
    }
    Scaleform_GFx_AS3_Object_AddDynamicFunc(obj, Scaleform_GFx_AS3_Classes_fl_Error_ti);
    Scaleform_GFx_AS3_Class_AddConstructor(apArg1, obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_InitPrototype

// @f4 0x142195050  Scaleform/gfx/as3/obj/as3_obj_function.cpp:85
namespace ns_Scaleform_GFx_AS3_Classes_Function_InitPrototype {
struct LocalObject;

class Class;

class Class
{
public:
    virtual void ForEachChild_GC();
    virtual void unk08();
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
    virtual void PreInit();
    virtual void PostInit();
    virtual void ApplyTypeArgs();
    virtual void InitPrototype();
};

struct Function
{
    uint8_t ForEachChild_GC[0x40];
    Class* object;
};

extern uint8_t Scaleform_GFx_AS3_Classes_Function_f;

void Scaleform_GFx_AS3_Object_AddDynamicFunc(void* arg, void* entry);
void Scaleform_GFx_AS3_Class_AddConstructor(LocalObject*, void*);

void Scaleform_GFx_AS3_Classes_Function_InitPrototype(Function* self, void* obj)
{
    Class* object = self->object;
    if (object != 0)
        object->InitPrototype();

    uint8_t* entry = &Scaleform_GFx_AS3_Classes_Function_f;
    for (int i = 0; i < 4; ++i)
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(obj, entry);
        entry += 0x30;
    }

    Scaleform_GFx_AS3_Class_AddConstructor(reinterpret_cast<LocalObject*>(self), obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_InitPrototype

// @f4 0x1421950d0  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:555
namespace ns_Scaleform_GFx_AS3_Classes_fl_Namespace_InitPrototype {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo
{
    char data[0x30];
};

class ClassTraits
{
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
    virtual void Slot22();
    virtual void Slot23();      // 0xb8
};

namespace Classes { namespace fl { class Namespace; } }

class Object
{
protected:
    void AddDynamicFunc(const ThunkInfo& f);
    friend class Classes::fl::Namespace;
public:
    virtual void Dummy();
    char pad[0x40 - 8];
};

class Class
{
public:
    virtual void InitPrototype(Object& obj) const;
protected:
    void AddConstructor(Object& obj) const;
    char pad08[0x40 - 8];
    ClassTraits* pTraits;       // 0x40
    char pad48[0x50 - 0x48];
};

extern const ThunkInfo Scaleform_GFx_AS3_Classes_fl_Namespace_ti[2];

namespace Classes { namespace fl {

class Namespace : public Class
{
public:
    virtual void InitPrototype(Object& obj) const;
};

} }

} } }

// src: PC_PDB_2019 0x1421950d0
void Scaleform::GFx::AS3::Classes::fl::Namespace::InitPrototype(Scaleform::GFx::AS3::Object& obj) const
{
    using namespace Scaleform::GFx::AS3;
    if (pTraits)
        pTraits->Slot23();
    for (int i = 0; i < 2; ++i)
        obj.AddDynamicFunc(Scaleform_GFx_AS3_Classes_fl_Namespace_ti[i]);
    AddConstructor(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Namespace_InitPrototype

// @f4 0x142195150  Scaleform/gfx/as3/obj/as3_obj_number.cpp:314
namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_InitPrototype {
struct Number;

struct Class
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Number
{
    uint8_t unk00[0x40];
    Class* ParentClass;
};

extern uint8_t Scaleform_GFx_AS3_Classes_fl_Number_ti;

void Scaleform_GFx_AS3_Object_AddDynamicFunc(void* arg, void* entry);
void Scaleform_GFx_AS3_Class_AddConstructor(Number* self, void* arg);

void Scaleform_GFx_AS3_Classes_fl_Number_InitPrototype(Number* self, void* obj)
{
    Class* vtbl = self->ParentClass;
    if (vtbl != 0)
        vtbl->unkb8();

    uint8_t* entry = &Scaleform_GFx_AS3_Classes_fl_Number_ti;
    for (int i = 0; i < 6; ++i)
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(obj, entry);
        entry += 0x30;
    }

    Scaleform_GFx_AS3_Class_AddConstructor(self, obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_InitPrototype

// @f4 0x1421951d0  Scaleform/gfx/as3/obj/as3_obj_object.cpp:430
namespace ns_Scaleform_GFx_AS3_Classes_fl_Object_InitPrototype {
struct LocalObject;

class Class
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
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Object
{
    uint8_t unk00[0x40];
    Class* object;
};

extern uint8_t Scaleform_GFx_AS3_Classes_fl_Object_ti;

void Scaleform_GFx_AS3_Object_AddDynamicFunc(void* arg, void* entry);
void Scaleform_GFx_AS3_Class_AddConstructor(LocalObject*,void*);

void Scaleform_GFx_AS3_Classes_fl_Object_InitPrototype(Object* self, void* obj)
{
    Class* object = self->object;
    if (object != 0)
        object->unkb8();

    uint8_t* entry = &Scaleform_GFx_AS3_Classes_fl_Object_ti;
    for (int i = 0; i < 7; ++i)
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(obj, entry);
        entry += 0x30;
    }

    Scaleform_GFx_AS3_Class_AddConstructor((LocalObject*)self, obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Object_InitPrototype

// @f4 0x142195250  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:397
namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_InitPrototype {
struct QName;
struct Class;

struct QName
{
    uint8_t pad0[0x40];
    Class* ParentClass; // +0x40
};

struct Class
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_QName_ti[];
void Scaleform_GFx_AS3_Class_AddConstructor(void*, void*);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void*, void*);

void Scaleform_GFx_AS3_Classes_fl_QName_InitPrototype(QName* apArg1, void* obj)
{
    if (apArg1->ParentClass != 0)
    {
        apArg1->ParentClass->vf23(obj);
    }
    Scaleform_GFx_AS3_Object_AddDynamicFunc(obj, Scaleform_GFx_AS3_Classes_fl_QName_ti);
    Scaleform_GFx_AS3_Class_AddConstructor(apArg1, obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_InitPrototype

// @f4 0x1421952a0  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:452
namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_InitPrototype {
struct RegExp;
struct Class;

struct RegExp
{
    uint8_t pad0[0x40];
    Class* m40; // +0x40
};

struct Class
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char f_AS3_Obj_All[];
void Scaleform_GFx_AS3_Class_InitPrototypeFromVTableCheckType(void*, void*);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void*, void*);

void Scaleform_GFx_AS3_Classes_fl_RegExp_InitPrototype(RegExp* apArg1, void* obj)
{
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf23(obj);
    }
    Scaleform_GFx_AS3_Class_InitPrototypeFromVTableCheckType(apArg1, obj);
    Scaleform_GFx_AS3_Object_AddDynamicFunc(obj, f_AS3_Obj_All);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_InitPrototype

// @f4 0x1421952f0  Scaleform/gfx/as3/obj/as3_obj_string.cpp:1192
namespace ns_Scaleform_GFx_AS3_Classes_fl_String_InitPrototype {
struct LocalObject;

class Class {
public:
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct String {
    uint8_t unk00[0x40];
    Class* handler;
};

struct Descriptor {
    void* name;
    uint32_t index;
};

struct Object2 {
    uint8_t unk00[0x30];
};

extern uint8_t Scaleform_GFx_AS3_Class_ConvertCopy;
extern Object2 Scaleform_GFx_AS3_Classes_fl_String_f[2];

void Scaleform_GFx_AS3_Class_InitPrototypeFromVTable(String* source, void* event, Descriptor descriptor);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void*,void*);
void Scaleform_GFx_AS3_Class_AddConstructor(LocalObject*,void*);

void Scaleform_GFx_AS3_Classes_fl_String_InitPrototype(String* source, void* obj)
{
    Class* handler = source->handler;
    if (handler != 0)
        handler->unkb8();

    Descriptor descriptor = { &Scaleform_GFx_AS3_Class_ConvertCopy, 0 };
    Scaleform_GFx_AS3_Class_InitPrototypeFromVTable(source, obj, descriptor);

    for (uint32_t i = 0; i < 2; ++i)
        Scaleform_GFx_AS3_Object_AddDynamicFunc(obj, (void*)(&Scaleform_GFx_AS3_Classes_fl_String_f[i]));

    return Scaleform_GFx_AS3_Class_AddConstructor((LocalObject*)source, obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_String_InitPrototype

// @f4 0x1421953a0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:5059
namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_InitPrototype {
struct LocalObject;

class Class;

class Class
{
public:
    virtual void ForEachChild_GC();
    virtual void unk08();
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
    virtual void PreInit();
    virtual void PostInit();
    virtual void ApplyTypeArgs();
    virtual void InitPrototype();
};

struct XML
{
    uint8_t ForEachChild_GC[0x40];
    Class* object;
};

extern uint8_t Scaleform_GFx_AS3_Classes_fl_XML_f;

void Scaleform_GFx_AS3_Class_InitPrototypeFromVTableCheckType(XML* owner, void* arg);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void* arg, void* entry);
void Scaleform_GFx_AS3_Class_AddConstructor(LocalObject*,void*);

void Scaleform_GFx_AS3_Classes_fl_XML_InitPrototype(XML* owner, void* obj)
{
    Class* object = owner->object;
    if (object != 0)
        object->InitPrototype();

    Scaleform_GFx_AS3_Class_InitPrototypeFromVTableCheckType(owner, obj);

    uint8_t* entry = &Scaleform_GFx_AS3_Classes_fl_XML_f;
    for (int i = 0; i < 3; ++i)
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(obj, entry);
        entry += 0x30;
    }

    Scaleform_GFx_AS3_Class_AddConstructor((LocalObject*)owner, obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_InitPrototype

// @f4 0x142195420  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1989
namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_InitPrototype {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Classes
			{
				namespace fl
				{
					class XMLList;
				}
			}

			struct ThunkInfo
			{
				void* Method;
				const void* Name;
				const char* NamespaceName;
				uint64_t NamespaceKind;
				uint64_t MinArgNum;
				uint64_t MaxArgNum;
			};

			class Object
			{
				friend class Classes::fl::XMLList;

			protected:
				void AddDynamicFunc(const ThunkInfo& func);
			};

			class Class
			{
			public:
				virtual ~Class();
			virtual void V01();
			virtual void V02();
			virtual void V03();
			virtual void V04();
			virtual void V05();
			virtual void V06();
			virtual void V07();
			virtual void V08();
			virtual void V09();
			virtual void V10();
			virtual void V11();
			virtual void V12();
			virtual void V13();
			virtual void V14();
			virtual void V15();
			virtual void V16();
			virtual void V17();
			virtual void V18();
			virtual void V19();
			virtual void V20();
			virtual void V21();
			virtual void V22();
				virtual void InitPrototype(Object& obj) const;

				Class* GetParentClass() const { return pParentClass; }
				void InitPrototypeFromVTableCheckType(Object& obj) const;

			protected:
				void AddConstructor(Object& obj) const;

			public:
				uint64_t unk08;
				uint64_t unk10;
				uint64_t unk18;
				uint64_t unk20;
				uint64_t unk28;
				uint64_t unk30;
				uint64_t unk38;
				Class* pParentClass;
			};

			namespace Classes
			{
				namespace fl
				{
					extern const ThunkInfo Scaleform_GFx_AS3_Classes_fl_XMLList_f[2];

					class XMLList : public Class
					{
					private:
						virtual void InitPrototype(Object& obj) const;
					};

					// src: PC_PDB_2019 0x142195420
					void XMLList::InitPrototype(Object& obj) const
					{
						if (GetParentClass())
							GetParentClass()->InitPrototype(obj);
						InitPrototypeFromVTableCheckType(obj);
						for (size_t i = 0; i < sizeof(Scaleform_GFx_AS3_Classes_fl_XMLList_f) / sizeof(Scaleform_GFx_AS3_Classes_fl_XMLList_f[0]); ++i)
							obj.AddDynamicFunc(Scaleform_GFx_AS3_Classes_fl_XMLList_f[i]);
						AddConstructor(obj);
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_InitPrototype

// @f4 0x1421954a0  Scaleform/gfx/as3/obj/as3_obj_int.cpp:283
namespace ns_Scaleform_GFx_AS3_Classes_fl_int_InitPrototype {
struct int_;
struct Object2;

struct int_
{
    uint8_t pad0[0x40];
    Object2* ParentClass; // +0x40
};

struct Object2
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_int_ti[];
void Scaleform_GFx_AS3_Class_AddConstructor(void*, void*);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void*, void*);

void Scaleform_GFx_AS3_Classes_fl_int_InitPrototype(int_* apArg1, void* obj)
{
    if (apArg1->ParentClass != 0)
    {
        apArg1->ParentClass->vf23(obj);
    }
    void* cur = Scaleform_GFx_AS3_Classes_fl_int_ti;
    __int64 cur2 = 6;
    do
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(obj, cur);
        cur = (uint8_t*)cur + 0x30;
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    Scaleform_GFx_AS3_Class_AddConstructor(apArg1, obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_int_InitPrototype

// @f4 0x142195520  Scaleform/gfx/as3/obj/as3_obj_uint.cpp:283
namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_InitPrototype {
struct LocalObject;

struct uint;

struct Class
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct uint
{
    uint8_t unk00[0x40];
    Class* ParentClass;
};

extern uint8_t Scaleform_GFx_AS3_Classes_fl_uint_ti;

void Scaleform_GFx_AS3_Object_AddDynamicFunc(void* arg, void* entry);
void Scaleform_GFx_AS3_Class_AddConstructor(LocalObject*,void*);

void Scaleform_GFx_AS3_Classes_fl_uint_InitPrototype(uint* self, void* obj)
{
    Class* vtbl = self->ParentClass;
    if (vtbl != 0)
        vtbl->unkb8();

    uint8_t* entry = &Scaleform_GFx_AS3_Classes_fl_uint_ti;
    for (int i = 0; i < 6; ++i)
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(obj, entry);
        entry += 0x30;
    }

    Scaleform_GFx_AS3_Class_AddConstructor((LocalObject*)self, obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_InitPrototype

// @f4 0x1421956f0  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:171
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_Initialize {
struct MemoryHeap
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
    virtual void* unk50(uint32_t id, void* unused) = 0;
};

struct SubObject
{
    uint8_t unk00[0x30];
    MemoryHeap* unk30;
    uint8_t unk38[0x70];
    uint8_t flagA8;
};

struct Target
{
    uint8_t unk00[0xc8];
    Target* unkC8;
};

struct Traits
{
    uint8_t unk00[0x80];
    SubObject* unk80;
    void* unk88;
    void* unk90;
    uint8_t unk98[0x30];
    void* unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
};

Target* Scaleform_GFx_AS3_ClassTraits_UserDefined_GetSuperClassTraits(uint64_t first, uint64_t second);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(void** slot, Target* target);
Target* Scaleform_GFx_AS3_InstanceTraits_UserDefined_ctor(void* source, uint64_t first, Target* current, uint64_t second);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* self, Target* value);
void Scaleform_GFx_AS3_ClassTraits_UserDefined_RegisterSlots(Traits* self, bool* result);

bool* Scaleform_GFx_AS3_ClassTraits_UserDefined_Initialize(Traits* self, bool* result)
{
    Target* target = Scaleform_GFx_AS3_ClassTraits_UserDefined_GetSuperClassTraits(self->unkD0, self->unkD8);
    if (self->unk80->flagA8 != 0) {
        *result = false;
        return result;
    }
    void** slot = &self->unk90;
    if (*slot == 0)
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(slot, target);
    if (self->unkC8 != 0) {
        *result = true;
        return result;
    }
    Target* best = 0;
    Target* current = target;
    if (current != 0) {
        if (current->unkC8 == best) {
            void* context;
            Scaleform_GFx_AS3_ClassTraits_UserDefined_Initialize((Traits*)current, (bool*)&context);
            if (self->unk80->flagA8 != 0) {
                *result = false;
                return result;
            }
        }
        current = current->unkC8;
    } else {
        current = best;
    }
    void* found = self->unk80->unk30->unk50(0xe8, 0);
    if (found != 0)
        best = Scaleform_GFx_AS3_InstanceTraits_UserDefined_ctor(found, self->unkD0, current, self->unkD8);
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(self, best);
    if (self->unk80->flagA8 != 0) {
        *result = false;
    } else {
        Scaleform_GFx_AS3_ClassTraits_UserDefined_RegisterSlots(self, result);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_Initialize

// @f4 0x142195840  Scaleform/gfx/as3/obj/as3_obj_global.cpp:553
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_InitializeOnDemand {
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
        class ASString;

        namespace AS3
        {
            class SlotInfo;
            class Class;
            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VMAppDomain;

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    uint64_t unk00[0x19];
                    void* pITraits;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VM
            {
            public:
                uint64_t unk00[0x10];
                VM* pVM;

                VMAppDomain& GetFrameAppDomain() const;
                const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        uint64_t unk00[4];
                        mutable uint32_t RefCount;
                        uint32_t unk24;
                        int64_t Kind : 4;
                        uint64_t IsInterface : 1;

                        enum NamespaceKind
                        {
                            NS_Public = 0
                        };

                        NamespaceKind GetKind() const
                        {
                            return static_cast<NamespaceKind>(Kind);
                        }

                        void AddRef() const
                        {
                            RefCount = (RefCount + 1) & 0x8fbfffffu;
                        }
                    };

                    class GlobalObject
                    {
                    public:
                        virtual ~GlobalObject();
                        uint64_t unk08[4];
                        VM* pTraits;
                    };

                    class GlobalObjectCPP : public GlobalObject
                    {
                    public:
                        const SlotInfo& AddFixedSlot(Class& cl, Pickable<const Namespace> ns, uint64_t& index);
                        virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Namespace& ns, uint64_t& index);
                    };
                }
            }
        }
    }
}

extern Scaleform::GFx::AS3::Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* apTraits);

// src: PC_PDB_2019 0x142195840
const Scaleform::GFx::AS3::SlotInfo* Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::InitializeOnDemand(
    const Scaleform::GFx::AS3::SlotInfo* si,
    const Scaleform::GFx::ASString& name,
    const Scaleform::GFx::AS3::Instances::fl::Namespace& ns,
    uint64_t& index)
{
    if (si != nullptr || ns.GetKind() != Namespace::NS_Public)
        return si;
    VM* vm = pTraits->pVM;
    const ClassTraits::Traits* ct = vm->Resolve2ClassTraits(name, ns, vm->GetFrameAppDomain());
    if (ct != nullptr)
    {
        Class& cl = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(ct->pITraits);
        ns.AddRef();
        si = &AddFixedSlot(cl, Pickable<const Namespace>(&ns), index);
    }
    return si;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_InitializeOnDemand

// @f4 0x142195900  Scaleform/gfx/as3/obj/as3_obj_global.cpp:244
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitializeOnDemand {
typedef void (*Callback0V)(void);
extern void Scaleform_GFx_AS3_VM_ExecuteCode(uint64_t, uint64_t);

int64_t Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitializeOnDemand(int64_t *self,int64_t si)
{
  if ((si != 0) && ((char)self[8] == '\0')) {
    ((Callback0V)(*(uint64_t *)(*self + 0xa0)))();
    if (*(char *)(*(int64_t *)(self[5] + 0x80) + 0xa8) == '\0') {
      Scaleform_GFx_AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(self[5] + 0x80)), (uint64_t)(1));
    }
  }
  return si;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitializeOnDemand

// @f4 0x142195960  Scaleform/gfx/as3/obj/as3_obj_array.cpp:436
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Insert {
// src: PC_PDB_2019 0x142195960 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& val);

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, PushBack, InsertAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void PushBack(const T& val) { Data.PushBack(val); }
        void InsertAt(unsigned __int64 index, const T& val);

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <class T>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data_in, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            // the bytes from last to first, each step hash * 65599 + byte
            const unsigned char* bytes = static_cast<const unsigned char*>(data_in);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                size--;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const T& data) const { return SDBM_Hash(&data, sizeof(T)); }
    };

    // src: PDB 1.10.155 (members, NodeRef with its members, constructors, GetHash and conversion, NodeHashF, NodeAltHashF,
    // constructors, the assignment from a NodeRef)
    template <class Key, class Item, class Hashing>
    struct HashNode
    {
        struct NodeRef
        {
            NodeRef(const Key& f, const Item& s) : pFirst(&f), pSecond(&s) {}
            NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

            unsigned __int64 GetHash() const { return Hashing()(*pFirst); }
            operator const Key&() const { return *pFirst; }

            const Key* pFirst;
            const Item* pSecond;
        };

        struct NodeHashF
        {
            template <class Arg>
            unsigned __int64 operator()(const Arg& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
        };

        HashNode(const NodeRef& other) : First(*other.pFirst), Second(*other.pSecond) {}
        HashNode(const HashNode& other) : First(other.First), Second(other.Second) {}

        void operator=(const NodeRef& other)
        {
            First = *other.pFirst;
            Second = *other.pSecond;
        }

        template <class Arg>
        bool operator==(const Arg& other) const { return First == other; }

        Key First;
        Item Second;
    };

    // src: PDB 1.10.155 (members, constructors, IsEmpty, GetCachedHash, SetCachedHash)
    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        HashsetCachedNodeEntry(const typename Node::NodeRef& key, __int64 next) : NextInChain(next), Value(key) {}
        HashsetCachedNodeEntry(const HashsetCachedNodeEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Node Value;
    };

    // src: PDB 1.10.155 (member, TableType, IsEmpty, Set and its parameters, E, findIndexCore, add, CheckExpand)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }

        template <class Ref>
        void Set(void* pmemAddr, const Ref& key)
        {
            const unsigned __int64 hashValue = Hasher()(key);
            __int64 index = -1;

            if (pTable != 0)
            {
                index = findIndexCore(key, hashValue & pTable->SizeMask);
            }

            if (index >= 0)
            {
                // the key is there already: it takes the new value
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Arg>
        __int64 findIndexCore(const Arg& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const EntryType* entry = &E(index);

            // an empty slot, or one taken by another chain, means the key is not there
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }

                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(index);
            }
            return -1;
        }

        void CheckExpand(void* pmemAddr);

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            const __int64 index = hashValue;
            EntryType* home = &E(index);

            if (home->IsEmpty())
            {
                ::new (home) EntryType(key, -1);
            }
            else
            {
                // the next free slot after the natural one
                __int64 freeIndex = index;
                do
                {
                    freeIndex = (freeIndex + 1) & pTable->SizeMask;
                } while (!E(freeIndex).IsEmpty());

                EntryType* freeEntry = &E(freeIndex);

                if (home->GetCachedHash(pTable->SizeMask) == (unsigned __int64)index)
                {
                    // the slot heads this key's own chain: its entry moves to the free slot and the new one goes first
                    ::new (freeEntry) EntryType(*home);
                    home->Value = key;
                    home->NextInChain = freeIndex;
                }
                else
                {
                    // the slot holds an entry of another chain: that entry moves to the free slot, its chain relinked
                    __int64 chainIndex = home->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryType* link = &E(chainIndex);
                        if (link->NextInChain == index)
                        {
                            ::new (freeEntry) EntryType(*home);
                            link->NextInChain = freeIndex;
                            break;
                        }
                        chainIndex = link->NextInChain;
                    }

                    home->Value = key;
                    home->NextInChain = -1;
                }
            }

            home->SetCachedHash(hashValue);
        }
    };

    // src: PDB 1.10.155 (base, member, Set)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetDH : public HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>
    {
    public:
        template <class Ref>
        void Set(const Ref& key)
        {
            HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>::Set(pHeap, key);
        }

        void* pHeap;
    };

    // src: PDB 1.10.155 (member, Set, IsEmpty)
    template <class Key, class Item, class Hashing, class Allocation, class Node, class EntryType, class Container>
    class Hash
    {
    public:
        void Set(const Key& key, const Item& value)
        {
            typename Node::NodeRef entry(key, value);
            mHash.Set(entry);
        }
        bool IsEmpty() const { return mHash.IsEmpty(); }

        Container mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class Key, class Item, class Hashing, int Id>
    class HashDH
        : public Hash<Key, Item, Hashing, AllocatorDH<Key, Id>, HashNode<Key, Item, Hashing>,
                      HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF>,
                      HashSetDH<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF,
                                typename HashNode<Key, Item, Hashing>::NodeAltHashF, Id,
                                HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF> > >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (layout, copy constructor, Assign, assignment)
            class Value
            {
            public:
                Value(const Value& other);

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (members, Insert, GetValueHLowInd, GetValueHHighInd, MoveHashRight)
                class SparseArray
                {
                public:
                    unsigned __int64 GetValueHLowInd() const { return ValueHLowInd; }
                    unsigned __int64 GetValueHHighInd() const { return ValueHHighInd; }

                    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

                    unsigned __int64 Length;
                    unsigned __int64 ValueHLowInd;
                    unsigned __int64 ValueHHighInd;
                    uint8_t unknown018[0x20];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> ValueA;
                    HashDH<unsigned __int64, Value, FixedSizeHash<unsigned __int64>, 2> ValueH;

                private:
                    void MoveHashRight(unsigned __int64 first_ind, unsigned __int64 offset);
                };

                void SparseArray::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
                {
                    if (pos < ValueA.GetSize())
                    {
                        // inside the dense part: insert there and shift the hash's indices
                        for (unsigned int i = 0; i < argc; ++i)
                        {
                            ValueA.InsertAt(pos + i, argv[i]);
                        }

                        if (GetValueHLowInd() > 0)
                        {
                            MoveHashRight(GetValueHLowInd(), argc);

                            ValueHLowInd += argc;
                            ValueHHighInd += argc;
                        }
                    }
                    else if (pos == ValueA.GetSize())
                    {
                        // right after the dense part: append
                        for (unsigned int i = 0; i < argc; ++i)
                        {
                            ValueA.PushBack(argv[i]);
                        }

                        if (!ValueH.IsEmpty())
                        {
                            MoveHashRight(GetValueHLowInd(), argc);

                            ValueHLowInd += argc;
                            ValueHHighInd += argc;
                        }
                    }
                    else
                    {
                        // beyond the dense part: the values go into the hash
                        if (pos < GetValueHLowInd())
                        {
                            MoveHashRight(GetValueHLowInd(), argc);

                            ValueHLowInd = pos;
                            ValueHHighInd += argc;
                        }
                        else if (pos <= GetValueHHighInd())
                        {
                            MoveHashRight(pos, argc);

                            ValueHHighInd += argc;
                        }
                        else
                        {
                            ValueHHighInd = pos + argc - 1;
                        }

                        for (unsigned int i = 0; i < argc; ++i)
                        {
                            ValueH.Set(pos + i, argv[i]);
                        }
                    }

                    Length += argc;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Insert

// @f4 0x142195ac0  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_SPtr {
struct Tag {};

struct Element
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
    uint32_t unk24;
};

struct Object
{
    Element** data;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(Object* array, Object* other, uint64_t newCount);
void* memmove_2(void* dest, const void* src, size_t bytes);

void Scaleform_ArrayBase_InsertAt_AS3(Object* array, uint64_t index, Element** val, Tag)
{
    uint64_t count = array->count;
    uint64_t newCount = count + 1;

    Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(array, array, newCount);

    if (newCount > count)
    {
        uint64_t remaining = newCount - count;
        Element** slot = &array->data[count];
        while (remaining)
        {
            if (slot)
                *slot = 0;
            ++slot;
            --remaining;
        }
    }

    uint64_t newSize = array->count;
    if (index < newSize - 1)
    {
        memmove_2(&array->data[index + 1], &array->data[index],
                (newSize - index - 1) * sizeof(Element*));
    }

    Element** target = &array->data[index];
    if (target)
    {
        Element* element = *val;
        *target = element;
        if (element)
            element->refCount = (element->refCount + 1) & 0x8fbfffffu;
    }
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_SPtr

// @f4 0x142195c80  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4299
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildAfter {
// src: PC_PDB_2019 0x142195c80
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value { uint64_t Flags; uint64_t Bonus; uint64_t value[2]; };

struct CheckResult {
    bool Result;
    CheckResult() : Result(false) {}
};

namespace Instances { namespace fl {

struct XML {
    int unk00[20];
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
};

CheckResult XML::InsertChildAfter(const Value& child1, const Value& child2) {
    CheckResult r;
    return r;
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildAfter

// @f4 0x142195c90  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2457
#pragma push_macro("S")
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_InsertChildAfter {
// src: PC_PDB_2019 0x142195c90
// Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Object;

class Value {
public:
    enum KindType { kUndefined = 0, kString = 10, kObject = 12, kClass = 13, kFunction = 14, kNamespace = 15 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsObjectStrict() const { const KindType k = GetKind(); return k >= kObject && k <= kNamespace; }
    bool IsNull() const { return (IsObjectStrict() || GetKind() == kString) && value.pObj == 0; }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    unsigned long Flags;
    void* Bonus;
    union VU { Object* pObj; void* p; } value;
    void* pExtra;
};

template <class T> class SPtr { public: T* pObject; T* GetPtr() const { return pObject; } };

namespace Instances { namespace fl {
class Namespace; class XMLAttr; class XML;

template <class T> struct ArrayLHStub { T* Data; unsigned __int64 Size; unsigned __int64 Policy; };

class XML {
public:
#define S(n) virtual void VirtualSlot##n();
    S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9) S(10) S(11) S(12) S(13) S(14) S(15) S(16) S(17) S(18) S(19)
    S(20) S(21) S(22) S(23) S(24) S(25) S(26) S(27) S(28) S(29) S(30) S(31) S(32) S(33) S(34) S(35) S(36) S(37) S(38)
#undef S
    virtual CheckResult InsertChildAt(unsigned __int64 pos, const Value& child);
    void* pUnknown08; void* pUnknown10; void* pUnknown18; void* pUnknown20;
    void* pUnknown28; void* pUnknown30; void* pUnknown38; void* pUnknown40; void* pUnknown48;
};

class XMLElement : public XML {
public:
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
    XML* ToXML(const Value& v) const;
    bool FindChild(XML* ch, unsigned int& ind) const {
        const unsigned __int64 n = Children.Size;
        for (unsigned __int64 i = 0; i < n; ++i) {
            if (Children.Data[i].GetPtr() == ch) { ind = static_cast<unsigned int>(i); return true; }
        }
        return false;
    }
    SPtr<Namespace> Ns;
    ArrayLHStub<SPtr<Namespace> > Namespaces;
    ArrayLHStub<SPtr<XMLAttr> > Attrs;
    ArrayLHStub<SPtr<XML> > Children;
};

CheckResult XMLElement::InsertChildAfter(const Value& child1, const Value& child2)
{
    bool result = false;
    if (child1.IsNullOrUndefined()) {
        result = InsertChildAt(0, child2);
    } else if (XML* ch1 = ToXML(child1)) {
        unsigned int ind;
        if (FindChild(ch1, ind))
            result = InsertChildAt(ind + 1, child2);
    }
    return result;
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_InsertChildAfter
#pragma pop_macro("S")

// @f4 0x142195d60  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4293
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildAt {
// src: PC_PDB_2019 0x142195d60
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
    unsigned long Flags;
};

class CheckResult {
public:
    bool Result;
};

namespace Instances {
namespace fl {

class XML {
public:
    virtual CheckResult InsertChildAt(unsigned __int64 pos, Value const& child);
};

CheckResult XML::InsertChildAt(unsigned __int64 pos, Value const& child) {
    CheckResult r;
    r.Result = false;
    return r;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildAt

// @f4 0x142196310  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4305
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildBefore {
struct Value
{
    unsigned long m_flags;  // 0x00
    void* m_bonus;          // 0x08
    void* m_value;          // 0x10
};

struct ScaleformCheckResult
{
    ScaleformCheckResult() : m_bResult(false) {}
    ScaleformCheckResult(bool bResult) : m_bResult(bResult) {}
    ScaleformCheckResult(const ScaleformCheckResult& other) : m_bResult(other.m_bResult) {}

    bool m_bResult; // 0x00
};

class XML
{
public:
    // src: PC_PDB_2019 0x142196310
    ScaleformCheckResult InsertChildBefore(const Value& arChild1, const Value& arChild2);
};

ScaleformCheckResult XML::InsertChildBefore(const Value& child1, const Value& child2)
{
    return ScaleformCheckResult(false);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildBefore

// @f4 0x142196320  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2485
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_InsertChildBefore {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r = true) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    unsigned int Flags; // +0x00
    unsigned int pad04;
    void* VWeak; // +0x08
    void* VObj1; // +0x10
    void* VObj2; // +0x18

    bool IsNullOrUndefined() const {
        unsigned int k = Flags & 0x1F;
        return k == 0 || (((k >= 12 && k <= 15) || k == 10) && VObj1 == 0);
    }
};

namespace Instances {
namespace fl {

class XML;

class XMLElement {
public:
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual CheckResult InsertChildAt(unsigned __int64 pos, const Value& value) { return CheckResult(false); } // +0x138

    char pad08[0x80];
    XML** ChildrenData; // +0x88
    unsigned __int64 ChildrenSize; // +0x90

    XML* ToXML(const Value& v) const;

    CheckResult InsertChildBefore(const Value& child1, const Value& child2);
};

CheckResult XMLElement::InsertChildBefore(const Value& child1, const Value& child2) {
    bool result = false;
    if (child1.IsNullOrUndefined()) {
        result = InsertChildAt(static_cast<unsigned int>(ChildrenSize), child2);
    } else {
        XML* x = ToXML(child1);
        if (x) {
            unsigned __int64 n = ChildrenSize;
            for (unsigned __int64 i = 0; i < n; ++i) {
                if (ChildrenData[i] == x) {
                    result = InsertChildAt(static_cast<unsigned int>(i), child2);
                    break;
                }
            }
        }
    }
    return CheckResult(result);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_InsertChildBefore

// @f4 0x1421964f0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:1133
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_IsGlobal()
{
    return true;
}

// @f4 0x142196500  Scaleform/gfx/as3/obj/as3_obj_global.h:96
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_IsInitialized {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class GlobalObject {
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};

class GlobalObjectScript : public GlobalObject {
public:
    bool Initialized;

    bool IsInitialized() const; // src: PC_PDB_2019 0x142196500
};

bool GlobalObjectScript::IsInitialized() const // src: PC_PDB_2019 0x142196500
{
    return Initialized;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_IsInitialized

// @f4 0x142196510  Scaleform/gfx/as3/abc/AS3_Abc.h:988
namespace ns_Scaleform_GFx_AS3_Abc_Instance_IsInterface {
struct Instance {
    uint8_t unk00[0x20];
    uint8_t flags;
    uint32_t IsInterface() const;
};

uint32_t Instance::IsInterface() const
{
    return (flags >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Instance_IsInterface

// @f4 0x142196520  Scaleform/gfx/as3/obj/as3_obj_date.cpp:724
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_IsLeapYear {
// src: PC_PDB_2019 0x142196520

bool IsLeapYear(int y)
{
    return y % 4 == 0 && (y % 100 != 0 || y % 400 == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_IsLeapYear

// @f4 0x142196580  Scaleform/gfx/as3/as3_value.h:1395
namespace ns_Scaleform_GFx_AS3_Value_IsMethodInd_AS3_Obj_All {
struct Value;

struct Value
{
    int m0; // +0x0
    bool IsMethodInd();
};


bool Value::IsMethodInd()
{
    return ((m0 & 0x1f) == 6);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsMethodInd_AS3_Obj_All

// @f4 0x142196590  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_Pair_Value()
{
    return true;
}

// @f4 0x1421965a0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_double()
{
    return true;
}

// @f4 0x1421965b0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_ASString()
{
    return true;
}

// @f4 0x1421965c0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_XMLAttr()
{
    return true;
}

// @f4 0x1421965d0  Scaleform/kernel/sf_allocator.h:308
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorPOD_Scaleform_GFx_AS3_XMLParser_Kind_IsMovable()
{
    return true;
}

// @f4 0x1421965e0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3302
namespace ns_Scaleform_GFx_AS3_IsNCNameChar {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

    bool Result;
};

CheckResult IsNameStartChar(int c);

// src: PC_PDB_2019 0x1421965e0
CheckResult IsNCNameChar(int c)
{
    bool part = IsNameStartChar(c) || static_cast<unsigned>(c - '-') <= 1 || static_cast<unsigned>(c - '0') <= 9;
    if (!part)
    {
        if (c == 0xB7)
            part = true;
        else if (static_cast<unsigned>(c - 0x300) <= 0x6F || static_cast<unsigned>(c - 0x203F) <= 1)
            part = true;
    }
    return CheckResult(part && c != ':');
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_IsNCNameChar

// @f4 0x142196660  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3307
namespace ns_Scaleform_GFx_AS3_IsNCNameStartChar {
bool* Scaleform_GFx_AS3_IsNameStartChar(int* state);

bool* Scaleform_GFx_AS3_IsNCNameStartChar(bool* result, int c)
{
    int state = 0;
    bool* flag = Scaleform_GFx_AS3_IsNameStartChar(&state);
    if (*flag && c != 0x3a)
        *result = true;
    else
        *result = false;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_IsNCNameStartChar

// @f4 0x1421966d0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3273
namespace ns_Scaleform_GFx_AS3_IsNameChar {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};

Object* Scaleform_GFx_AS3_IsNameStartChar(void*, int);

void* Scaleform_GFx_AS3_IsNameChar(Object2* apArg1, int c)
{
    int tmp;
    if (((((Scaleform_GFx_AS3_IsNameStartChar(&tmp, c))->m0 == 0 && ((unsigned int)(c - 0x2d)) > 1) && ((unsigned int)(c - 0x30)) > 9) && c != 0xb7) && ((unsigned int)(c - 0x300)) > 0x6f)
    {
        if (((unsigned int)(c - 0x203f)) <= 1)
        {
            apArg1->m0 = 1;
            return apArg1;
        }
        apArg1->m0 = 0;
        return apArg1;
    }
    apArg1->m0 = 1;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_IsNameChar

// @f4 0x142196740  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3208
namespace ns_Scaleform_GFx_AS3_IsNameStartChar {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result; // +0x0
};

// src: PC_PDB_2019 0x142196740
CheckResult IsNameStartChar(int c)
{
    if ((((((((((((((c != 0x3a && c != 0x5f) && ((unsigned int)(c - 0x41)) > 0x19) && ((unsigned int)(c - 0x61)) > 0x19) && ((unsigned int)(c - 0xc0)) > 0x16) && ((unsigned int)(c - 0xd8)) > 0x1e) && ((unsigned int)(c - 0xf8)) > 0x207) && ((unsigned int)(c - 0x370)) > 0xd) && ((unsigned int)(c - 0x37f)) > 0x1c80) && ((unsigned int)(c - 0x200c)) > 1) && ((unsigned int)(c - 0x2070)) > 0x11f) && ((unsigned int)(c - 0x2c00)) > 0x3ef) && ((unsigned int)(c - 0x3001)) > 0xa7fe) && ((unsigned int)(c - 0xf900)) > 0x4cf) && ((unsigned int)(c - 0xfdf0)) > 0x20d)
    {
        if (((unsigned int)(c - 0x10000)) <= 0xdffff)
        {
            return CheckResult(true);
        }
        return CheckResult(false);
    }
    return CheckResult(true);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_IsNameStartChar

// @f4 0x142196820  Scaleform/gfx/as3/as3_value.h:1993
namespace ns_Scaleform_GFx_AS3_IsNamespaceObject {
struct Value;

struct Value
{
    int m0; // +0x0
};


bool Scaleform_GFx_AS3_IsNamespaceObject(Value* v)
{
    return ((v->m0 & 0x1f) == 0xb);
}
}   // namespace ns_Scaleform_GFx_AS3_IsNamespaceObject

// @f4 0x142196830  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:363
bool Scaleform_GFx_AS3_IsNsDeclPref(uint64_t length, const char* data)
{
    if (length > 4)
    {
        if (data[0] == 'x' && data[1] == 'm' && data[2] == 'l' && data[3] == 'n' && data[4] == 's')
            return true;
    }
    return false;
}

// @f4 0x142196860  Scaleform/gfx/as3/as3_value.h:1940
namespace ns_Scaleform_GFx_AS3_Value_IsPOSITIVE_INFINITY {
struct Value {
    uint64_t unk00;
    uint64_t unk08;
    double unk10;
    bool IsPOSITIVE_INFINITY();
};

bool Value::IsPOSITIVE_INFINITY()
{
    double value = unk10;
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits == 0x7ff0000000000000ULL;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsPOSITIVE_INFINITY

// @f4 0x142196880  Scaleform/gfx/as3/abc/AS3_Abc.h:980
namespace ns_Scaleform_GFx_AS3_Abc_Instance_IsSealed {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

class Instance
{
public:
    enum
    {
        CONSTANT_ClassSealed = 0x01
    };

    bool IsSealed() const;

    char          HasCodeBase[0x20];  // HasCode base
    unsigned char flags;
    long          name_ind;
    long          super_name_ind;
    long          protected_namespace_ind;
};

// src: PC_PDB_2019 0x142196880
// True when the class was declared sealed (no dynamic properties).
bool Instance::IsSealed() const
{
    return (flags & CONSTANT_ClassSealed) != 0;
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Abc_Instance_IsSealed

// @f4 0x142196890  Scaleform/gfx/as3/obj/as3_obj_array.h:495
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_IsSparse {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

struct Array
{
    uint8_t unknown000[0x40];
    uint64_t SA;
    uint8_t unknown048[0x38];
    uint64_t unknown080;
};

}
}
}
}
}

bool Scaleform_GFx_AS3_Instances_fl_Array_IsSparse(const Scaleform::GFx::AS3::Instances::fl::Array* object)
{
    return object->SA > object->unknown080;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_IsSparse

// @f4 0x1421968a0  Scaleform/gfx/as3/obj/as3_obj_array.h:295
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_IsSparse {
struct SparseArray;

struct SparseArray
{
    void* Length; // +0x0
    uint8_t pad8[0x38];
    void* ValueA_Data_Size; // +0x40
    bool IsSparse();
};


bool SparseArray::IsSparse()
{
    return (Length > ValueA_Data_Size);
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_IsSparse

// @f4 0x1421968b0  Scaleform/gfx/as3/as3_value.h:1380
namespace ns_Scaleform_GFx_AS3_Value_IsThunk_AS3_Obj_All {
struct Value;

struct Value
{
    int m0; // +0x0
};


bool Scaleform_GFx_AS3_Value_IsThunk_AS3_Obj_All(Value* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 5);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsThunk_AS3_Obj_All

// @f4 0x1421968c0  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:339
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_IsVMPublic {
struct Namespace;
struct Object2;

struct Namespace
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
    bool IsVMPublic();
};

struct Object2
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
};


bool Namespace::IsVMPublic()
{
    return (this == m30->m1a8);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_IsVMPublic

// @f4 0x1421968d0  Scaleform/gfx/as3/as3_value.h:1398
namespace ns_Scaleform_GFx_AS3_Value_IsVTableInd_AS3_Obj_All {
struct Value;

struct Value
{
    int m0; // +0x0
    bool IsVTableInd();
};


bool Value::IsVTableInd()
{
    return ((m0 & 0x1f) == 7);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsVTableInd_AS3_Obj_All

// @f4 0x1421968e0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3312
namespace ns_Scaleform_GFx_AS3_IsValidName {
namespace Scaleform
{
namespace GFx
{

class ASStringNode
{
public:
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;
    unsigned GetLength() const;
    char operator[](unsigned index) const
    {
        return pNode->pData[index];
    }
};

class ASString : public ASConstString
{
};

namespace AS3
{

class CheckResult
{
public:
    CheckResult(bool r) : Result(r)
    {
    }
    ~CheckResult()
    {
    }
    bool Result;
};

__declspec(noalias) CheckResult IsNameStartChar(int c);

// src: PC_PDB_2019 0x1421968e0
CheckResult IsValidName(const ASString& name)
{
    if (name.GetLength() == 0)
        return CheckResult(false);

    if (!IsNameStartChar(name[0]).Result)
        return CheckResult(false);

    const unsigned nameSize = name.GetLength();
    for (unsigned i = 1; i < nameSize; ++i)
    {
        char ch = name[i];
        if (IsNameStartChar(ch).Result)
            continue;
        if ((unsigned)(ch - '-') <= 1)
            continue;
        if ((unsigned)(ch - '0') <= 9)
            continue;
        if (ch == 0xB7)
            continue;
        if ((unsigned)(ch - 0x300) <= 0x6F)
            continue;
        if ((unsigned)(ch - 0x203F) <= 1)
            continue;
        return CheckResult(false);
    }
    return CheckResult(true);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_IsValidName

// @f4 0x1421969c0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2564
bool Scaleform_GFx_ASUtils_IsWhiteSpace(int character);

struct StringResult {
    char* data;
    uint8_t unk08[0x18];
    uint32_t length;
};

struct StringHolder {
    StringResult* string;
};

bool Scaleform_GFx_AS3_Instances_fl_IsWhiteSpaceString(StringHolder* holder)
{
    uint32_t index = 0;
    uint32_t length = holder->string->length;
    if (index < length) {
        do {
            char character = holder->string->data[index];
            if (!Scaleform_GFx_ASUtils_IsWhiteSpace((int)(signed char)character))
                return false;
            index++;
        } while (index < holder->string->length);
    }
    return true;
}

// @f4 0x142196a20  Scaleform/gfx/as3/obj/as3_obj_date.h:98
extern uint64_t Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(void);

double Scaleform_GFx_AS3_Instances_fl_Date_LocalTime(int64_t self)
{
  int localTZA;

  localTZA = (int)Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA();
  return (double)localTZA + *(double *)(self + 0x48);
}

// @f4 0x142196a50  Scaleform/gfx/GFx_ASString.h:508
namespace ns_Scaleform_GFx_ASString_LocaleCompare_CaseCheck {
struct ASString
{
    void* unk00;
};

int Scaleform_GFx_ASConstString_GetLength(ASString* source);
void Scaleform_GFx_ASConstString_LocaleCompare_CaseCheck(void* self, void* arg, int value, uint8_t flag);

void Scaleform_GFx_ASString_LocaleCompare_CaseCheck(void* self, ASString* str, bool caseSensitive)
{
    void** innerPtr = *(void***)str;
    void* inner = *innerPtr;
    int value = Scaleform_GFx_ASConstString_GetLength(str);
    Scaleform_GFx_ASConstString_LocaleCompare_CaseCheck(self, inner, value, caseSensitive);
}
}   // namespace ns_Scaleform_GFx_ASString_LocaleCompare_CaseCheck

// @f4 0x142196aa0  Scaleform/gfx/GFx_Log.h:245
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogWarning {
namespace Scaleform {
class LogMessageId {
    unsigned int value;
public:
    LogMessageId(unsigned int id) : value(id) {}
    LogMessageId(const LogMessageId& other) : value(other.value) {}
};
class Log {
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId id, const char* format, va_list args);
};
namespace GFx {
class State {
    uintptr_t stateData[2];
public:
    virtual ~State();
};
template<class T> class LogBase {
public:
    virtual ~LogBase();
    void LogWarning(const char* format, ...) const;
};
class LogState : public State, public LogBase<LogState> {
    Log* log;
public:
    Log* GetLog() const { return log; }
};
}}

Scaleform::Log* Scaleform_Log_GetGlobalLog();

// src: PC_PDB_2019 0x142196aa0
template<> void Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::LogWarning(const char* pfmt, ...) const
{
    va_list args;
    va_start(args, pfmt);
    const LogState* state = static_cast<const LogState*>(this);
    Log* log = state->GetLog() ? state->GetLog() : Scaleform_Log_GetGlobalLog();
    log->LogMessageVarg(LogMessageId(0x21000), pfmt, args);
    va_end(args);
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogWarning

// @f4 0x142196b00  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3330
namespace ns_Scaleform_GFx_AS3_LookupNamespace {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    unsigned char m38;
    uint8_t pad39[0xf];
    unsigned char m48;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x8];
    unsigned char m48;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x8];
    unsigned char m48;
};

void Scaleform_GFx_AS3_Value_Assign_AS3_All(void*, void*);
void* Scaleform_GFx_AS3_VM_MakeNamespace(void*, void*, int, void*, void*);

void* Scaleform_GFx_AS3_LookupNamespace(Object3* apArg1, Object* qName, Object2* inScopeNamespaces)
{
    void* result;
    uint64_t i;
    Object5* current;
    void* namespaceValue;

    result = Scaleform_GFx_AS3_VM_MakeNamespace(qName->m30, apArg1, 0, &qName->m38, &qName->m48);
    if (inScopeNamespaces != nullptr)
    {
        uint64_t count = (uint64_t)inScopeNamespaces->m8;
        i = 0;
        if (count != 0)
        {
            namespaceValue = apArg1->m0->m38;
            current = (Object5*)inScopeNamespaces->m0;
            do
            {
                Object6* item = current->m0;
                if (item->m38 == namespaceValue)
                {
                    Scaleform_GFx_AS3_Value_Assign_AS3_All(&apArg1->m0->m48, (uint8_t*)item + 0x48);
                    break;
                }
                ++i;
                current = (Object5*)((uint8_t*)current + 8);
            } while (i < count);
        }
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_LookupNamespace

// @f4 0x142196b90  Scaleform/gfx/as3/obj/as3_obj_function.cpp:63
namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeCheckTypeInstance {
struct Object;
struct Object2;
struct Object3;
struct MemoryHeap;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
    uint8_t pad88[0x50];
    void* md8; // +0xd8
};

struct Object3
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
    virtual Object5* vf10(int, int, void*);
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    void* m50; // +0x50
};

struct Object6
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_CheckTypeTF_vftable[];
void Scaleform_GFx_AS3_Instances_FunctionBase_ctor(Object5*, void*);

void* Scaleform_GFx_AS3_Classes_Function_MakeCheckTypeInstance(Object* apArg1, Object6* apArg2, void* data_type, void* thunk)
{
    void* value = apArg1->m28->md8;
    Object5* result = (Object5*)(apArg1->m28->m80->m30->vf10(0 + 0x58, 0, thunk));
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_FunctionBase_ctor(result, value);
        result->m48 = thunk;
        result->m0 = Scaleform_GFx_AS3_Instances_CheckTypeTF_vftable;
        result->m50 = data_type;
        apArg2->m0 = result;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeCheckTypeInstance

// @f4 0x142196d30  Scaleform/gfx/as3/obj/as3_obj_function.cpp:998
extern void* Scaleform_GFx_AS3_fl_FunctionCI;

void* Scaleform_GFx_AS3_ClassTraits_Function_ctor(void* object, void* key, void* typeInfo);

struct AllocatorHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* allocator;
};

struct AllocatorVtable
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
    void* (*unk50)(void* self, uint32_t size, uint32_t flags);
};

struct AllocatorObject
{
    AllocatorVtable* vtable;
};

void** Scaleform_GFx_AS3_ClassTraits_Function_MakeClassTraits(void** slot, AllocatorHolder* holder)
{
    AllocatorObject* allocator = (AllocatorObject*)holder->allocator;
    void* object = allocator->vtable->unk50(allocator, 0xf0, 0);

    if (object)
        *slot = Scaleform_GFx_AS3_ClassTraits_Function_ctor(object, holder, &Scaleform_GFx_AS3_fl_FunctionCI);
    else
        *slot = 0;

    return slot;
}

// @f4 0x142196da0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:944
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DateHolder_MakeDate {
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    double POSITIVE_INFINITY();
    inline bool IsNonFinite(double value) {
        const uint64_t exponent = 0x7ff0000000000000ULL;
        return (*reinterpret_cast<const uint64_t*>(&value) & exponent) == exponent;
    }
}
namespace AS3 { namespace Instances { namespace fl {
class Date {
public:
    static double MakeDay(double, double, double);
    struct DateHolder {
        double Entries[3];
        double TimeInDay, TZA;
        double MakeDate() const;
    };
};
// src: PC_PDB_2019 0x142196da0
 double Date::DateHolder::MakeDate() const
{
    double value = MakeDay(Entries[0], Entries[1], Entries[2]) * 86400000.0 + TimeInDay - TZA;
    if (NumberUtil::IsNonFinite(value) || fabs(value) > 8.64e15)
        return NumberUtil::POSITIVE_INFINITY();
    return value > 0.0 ? floor(value) : ceil(value);
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DateHolder_MakeDate

// @f4 0x142196e30  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1368
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_Parser_MakeDate {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
double POSITIVE_INFINITY();
}

namespace AS3 {
namespace Instances {
namespace fl {

class Date {
public:
    static double MakeTime(double hour, double minute, double second, double milli);
    static double MakeDay(double year, double month, double day);

    class Parser {
    public:
        bool Valid;
        bool HasYear;
        bool HasMonth;
        bool HasDay;
        bool HasTime;
        bool HasTZA;
        int Month;
        int Day;
        int Year;
        int DayOfWeek;
        int TZA;
        int Hour;
        int Minute;
        int Sec;

        double MakeDate(int localTZA) const;
    };
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142196e30
double Scaleform::GFx::AS3::Instances::fl::Date::Parser::MakeDate(int localTZA) const
{
    if (!Valid)
        return Scaleform::GFx::NumberUtil::POSITIVE_INFINITY();

    int tza = localTZA;
    if (HasTZA)
        tza = TZA;

    double time = MakeTime((double)Hour, (double)Minute, (double)Sec, 0.0);
    double day = MakeDay((double)Year, (double)Month, (double)Day);
    double t = day * 86400000.0 + time - (double)tza;

    uint64_t bits;
    memcpy(&bits, &t, sizeof(bits));
    if ((bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL || fabs(t) > 8.64e15)
        return Scaleform::GFx::NumberUtil::POSITIVE_INFINITY();

    if (t > 0)
        return floor(t);
    return ceil(t);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_Parser_MakeDate

// @f4 0x142196f50  Scaleform/gfx/as3/obj/as3_obj_date.cpp:926
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_TimeHolder_MakeDate {
struct TimeHolder
{
    double unk00;
    double unk08;
    double unk10;
    double unk18;
    double Day;
    double TZA;
    double MakeDate();
};

extern "C" double real_4194997000000000;
extern "C" double real_433eb208c2dc0000;

extern "C" double Scaleform_GFx_AS3_Instances_fl_Date_MakeTime(double a, double b, double c, double d);
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" double fabs(double value);
extern "C" double floor(double value);
extern "C" double ceil(double value);

double TimeHolder::MakeDate()
{
    double base = Scaleform_GFx_AS3_Instances_fl_Date_MakeTime(unk00, unk08, unk10, unk18);

    __m128d field = _mm_load_sd(&Day);
    __m128d product = _mm_mul_sd(field, _mm_load_sd(&real_4194997000000000));
    double scaled = _mm_cvtsd_f64(product) + base - TZA;

    union { double d; uint64_t u; } bits;
    bits.d = scaled;
    if ((bits.u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL || fabs(scaled) > real_433eb208c2dc0000)
        return Scaleform_GFx_NumberUtil_NaN();

    return scaled > 0.0 ? floor(scaled) : ceil(scaled);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_TimeHolder_MakeDate

// @f4 0x142196ff0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:815
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MakeDay {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142196ff0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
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
};
}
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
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
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template <typename T>
class Pickable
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
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
    class MbiInd
    {
    };
}
}}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    GFx::Double __cdecl Scaleform_GFx_NumberUtil_NaN();
    inline bool __stdcall IsNaNOrInfinity(Double v)
    {
        typedef char assertion_failed___FILE___113[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return ((u.I & 0x7FF0000000000000) == 0x7FF0000000000000);
    }
}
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
class Value
{
private:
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
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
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
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Date : public Instances::fl::Object
    {
    public:
        static const int   Scaleform_GFx_AS3_Instances_fl_Date_Months[2][12];
        static bool     IsLeapYear(int year);
        static Double   DayFromYear(Double year);
        static Double   MakeDay(Double year, Double month, Double date);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
// @f4-second-body 0x142196520
    bool Date::IsLeapYear(int y)
    {
        return (0 == (y % 4)) && ((y % 100) || (0 == (y % 400)));
    }
// @f4-second-body 0x142184620
    Double Date::DayFromYear(Double year)
    {
        return 365 * (year - 1970) +
               floor((year - 1969)/4) -
               floor((year - 1901)/100) +
               floor((year - 1601)/400);
    }
    Double Date::MakeDay(Double year, Double month, Double date)
    {
        if (NumberUtil::IsNaNOrInfinity(year + month + date))
            return NumberUtil::Scaleform_GFx_NumberUtil_NaN();
        year  = (Double)(int)year;
        month = (Double)(int)month;
        date  = (Double)(int)date;
        year += floor(month / 12);
        month = fmod(month, 12);
        if (month < 0)
            month += 12;
        Double daysInYear  = floor(DayFromYear(year));
        int    leapYear    = IsLeapYear((int)year) ? 1 : 0;
        int    monthIndex = (int)month;
        int    daysinMonth = (monthIndex == 0) ? 0 : Scaleform_GFx_AS3_Instances_fl_Date_Months[leapYear][monthIndex-1];
        return daysInYear + daysinMonth + date - 1;
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MakeDay

// @f4 0x1421971e0  Scaleform/gfx/as3/obj/as3_obj_date.h:786
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    int m40; // +0x40
    unsigned char m44; // +0x44
    uint8_t pad45[3];
    void* m48; // +0x48
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_Date_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(Object2*, void*) throw();
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*) throw();
void* Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeInstance(Object* apArg1, void* t)
{
    Object2* __restrict result;
    result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (0 != result)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(result, t);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_Date_vftable;
        result->m40 = 0;
        result->m44 = 0;
        result->m48 = 0;
        return apArg1;
    }
    apArg1->m0 = result;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeInstance

// @f4 0x142197260  Scaleform/gfx/as3/obj/as3_obj_domain.h:168
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeInstance {
// src: PC_PDB_2019 0x142197260 (declaration types; members are read and written at byte offsets)

struct LocalVM;
struct Domain { uint8_t pad00[0x20]; uint32_t RefCount; void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; } };
struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
    LocalVM& GetVM() const { return *pVM; }
};
extern const void* const Scaleform_GFx_AS3_Instances_fl_Domain_vftable[];
Domain* Scaleform_GFx_AS3_VM_GetFrameAppDomain(LocalVM&) throw();
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*, uint8_t*) throw();
void Scaleform_String_ctor_SF_String_2(void*) throw();

struct Base {
    const void* vt;
    uint8_t pad08[0x20];
    Traits* pTraits;
    uint8_t pad30[0x10];
    Base(uint8_t* t) { Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(this, t); }
    Traits& GetTraits() const { return *pTraits; }
    LocalVM& GetVM() const { return GetTraits().GetVM(); }
};
struct Obj : Base {
    Domain* VMDomain;
    uint8_t m48[8];
    uint64_t m50;
    uint64_t m58;
    uint64_t m60;
    Obj(uint8_t* t) : Base(t) {
        vt = Scaleform_GFx_AS3_Instances_fl_Domain_vftable;
        VMDomain = Scaleform_GFx_AS3_VM_GetFrameAppDomain(GetVM());
        if (VMDomain) VMDomain->AddRef();
        Scaleform_String_ctor_SF_String_2(m48);
        m50 = 0;
        m58 = 0;
        m60 = 0;
    }
};

struct Pickable {
    Obj* pV;
    explicit Pickable(Obj* p) : pV(p) {}
};

Pickable Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeInstance(uint8_t* t)
{
    return Pickable(new (Scaleform_GFx_AS3_Traits_Alloc(t)) Obj(t));
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeInstance

// @f4 0x142197310  Scaleform/gfx/as3/obj/as3_obj_error.h:190
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Error_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_Error_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_Error_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_Error_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Error_MakeInstance

// @f4 0x142197360  Scaleform/gfx/as3/obj/as3_obj_function.cpp:36
namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeInstance {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Traits_Alloc(void*);
void* Scaleform_GFx_AS3_VMAbcFile_GetFunctionInstanceTraits(void*, void*, int, int);
void* Scaleform_GFx_AS3_Instances_Function_ctor(void*, void*, void*);

void* Scaleform_GFx_AS3_Classes_Function_MakeInstance(void* apArg1, Object* apArg2, void* file, int method_ind, void* ss, void* gos)
{
    void* result = Scaleform_GFx_AS3_VMAbcFile_GetFunctionInstanceTraits(file, gos, method_ind, method_ind);
    void* result2 = Scaleform_GFx_AS3_Traits_Alloc(result);
    if (result2 != 0)
    {
        void* result3 = Scaleform_GFx_AS3_Instances_Function_ctor(result2, result, ss);
        apArg2->m0 = result3;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeInstance

// @f4 0x1421973d0  Scaleform/gfx/as3/obj/as3_obj_function.h:395
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_MakeInstance {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void* Scaleform_GFx_AS3_Instances_FunctionBase_ctor(void*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_Function_MakeInstance(void* apArg1, Object* apArg2, void* t)
{
    void* result = Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_FunctionBase_ctor(result, apArg1);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_MakeInstance

// @f4 0x142197420  Scaleform/gfx/as3/obj/as3_obj_global.cpp:1174
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(Object*, void*);
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_MakeInstance(void* apArg1, Object2* apArg2)
{
    Object* result = Scaleform_GFx_AS3_Traits_Alloc(apArg1, apArg2);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(result, apArg1);
        result->m40 = 0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_vftable;
        apArg2->m0 = result;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_MakeInstance

// @f4 0x142197490  Scaleform/gfx/as3/obj/as3_obj_object.cpp:40
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Interface_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_Object_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(Object2*, void*);
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_Interface_MakeInstance(void* apArg1, Object* apArg2, void* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(result, t);
        apArg2->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_Object_vftable;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Interface_MakeInstance

// @f4 0x142197500  Scaleform/gfx/as3/obj/as3_obj_qname.h:214
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_Traits {
// src: PC_PDB_2019 0x142197500 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_QName_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(uint8_t*, uint8_t*);

uint8_t* Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_Traits(uint8_t* self, uint8_t* a1, uint8_t* t, uint8_t* n, uint8_t* ns)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* alloc;
    uint64_t t1;
    uint32_t t2;
    alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (((uint64_t)alloc != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(alloc, t);
        *(uint64_t*)(alloc) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_QName_vftable;
        t1 = *(uint64_t*)(n);
        *(uint64_t*)(alloc + 0x40) = t1;
        *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x18) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x18) + 1);
        *(uint64_t*)(alloc + 0x48) = (uint64_t)ns;
        if (((uint64_t)ns != (uint64_t)0)) {
            t2 = *(uint32_t*)((uint8_t*)(uint8_t*)ns + 0x20);
            *(uint32_t*)((uint8_t*)(uint8_t*)ns + 0x20) = ((t2 + 1) & 0x8fbfffffu);
            v0 = (uint8_t*)((t2 + 1) & 0x8fbfffffu);
        } else {
            v0 = Scaleform_GFx_AS3_Instances_fl_QName_vftable;
        }
        *(uint64_t*)(a1) = (uint64_t)alloc;
        v1 = alloc;
        v2 = v0;
    } else {
        *(uint64_t*)(a1) = (uint64_t)0;
        v1 = 0;
        v2 = 0;
    }
    return a1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_Traits

// @f4 0x142197590  Scaleform/gfx/as3/obj/as3_obj_qname.h:197
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_AS3_Obj_All {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_QName_ctor_AS3_Obj_All(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_AS3_Obj_All(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_QName_ctor_AS3_Obj_All(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_AS3_Obj_All

// @f4 0x1421975e0  Scaleform/gfx/as3/obj/as3_obj_regexp.h:237
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_RegExp_vftable[];
extern "C" void Scaleform_String_ctor_SF_String_2(void* self);

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

class String
{
public:
    __declspec(nothrow) String();

private:
    void* pNode;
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

namespace InstanceTraits { class Traits; }

class Instance
{
public:
    __declspec(nothrow) Instance(InstanceTraits::Traits& traits);
    const void* const* vtable;

private:
    char instanceState[0x38];
};

namespace Instances { namespace fl { class RegExp; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
class RegExp : public Object
{
public:
    static Pickable<Instances::fl::RegExp> MakeInstance(RegExp& t);
};
}
}

namespace Instances
{
namespace fl
{
class RegExp : public Instance
{
public:
    __forceinline explicit RegExp(InstanceTraits::Traits& traits) : Instance(traits)
    {
        field40 = 0;
        field48 = -1;
        const void* const** vt = (const void* const**)this;
        *vt = Scaleform_GFx_AS3_Instances_fl_RegExp_vftable;
        field4c = 0;
        Scaleform_String_ctor_SF_String_2(strBuf);
        field58 = 0;
        field5c = 0;
        field60 = 0x800;
        field64 = 0;
    }

private:
    __int64 field40;
    int field48;
    int field4c;
    char strBuf[8];
    char field58;
    char pad59[3];
    int field5c;
    int field60;
    char field64;
};
}
}

namespace InstanceTraits
{
namespace fl
{
// src: PC_PDB_2019 0x1421975e0
Pickable<Instances::fl::RegExp> RegExp::MakeInstance(RegExp& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl::RegExp>(
        storage ? new (storage) Instances::fl::RegExp(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_MakeInstance

// @f4 0x142197680  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3162
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_Traits {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_XML_vftable[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(const ASString& other)
    {
        pNode = other.pNode;
        ++pNode->RefCount;
        return *this;
    }
};

class MemoryHeap
{
public:
    virtual void slot08() {}
    virtual void slot10() {}
    virtual void slot18() {}
    virtual void slot20() {}
    virtual void slot28() {}
    virtual void slot30() {}
    virtual void slot38() {}
    virtual void slot40() {}
    virtual void slot48() {}
    virtual void slot50() {}
    virtual void* Alloc(unsigned int size, unsigned int flags) { return 0; }
};

struct VM
{
    char vmState[0x30];
    MemoryHeap* pHeap;
};

namespace AS3
{
class Traits
{
public:
    char traitsState[0x80];
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

class Instance
{
public:
    __declspec(nothrow) explicit Instance(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char instanceState[0x20];
    AS3::Traits* pTraits;
    char instanceTail[0x10];
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Instance
{
public:
    __forceinline explicit Object(InstanceTraits::Traits& traits) : AS3::Instance(traits) {}
};

template <class T>
class SPtr
{
public:
    SPtr& operator=(T* value)
    {
        p = value;
        if (p)
        {
            unsigned int* counter = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p) + 0x20);
            unsigned int next = *counter + 1;
            *counter = next & 0x8fbfffff;
        }
        return *this;
    }

private:
    T* p;
};

class XML : public Object
{
public:
    __forceinline explicit XML(InstanceTraits::Traits& traits) : Object(traits)
    {
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_XML_vftable;
    }

    ASString Text;
    SPtr<XML> Parent;
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Object
{
public:
    Pickable<Instances::fl::XML> MakeInstance(InstanceTraits::Traits& t, const ASString& n, Instances::fl::XML* p);
};

// src: PC_PDB_2019 0x142197680
Pickable<Instances::fl::XML> XML::MakeInstance(InstanceTraits::Traits& t, const ASString& n, Instances::fl::XML* p)
{
    void* storage = this->pVM->pHeap->Alloc(0x50, 0);
    if (storage)
    {
        Instances::fl::XML* obj = new (storage) Instances::fl::XML(t);
        obj->Text = n;
        obj->Parent = p;
        return Pickable<Instances::fl::XML>(obj);
    }
    return Pickable<Instances::fl::XML>(0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_Traits

// @f4 0x142197720  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4167
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeInstance {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

void Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_AS3_All(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_XML_MakeInstance(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_AS3_All(apArg2, apArg1->m28);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeInstance

// @f4 0x142197740  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1907
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Traits {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x48];
    Object5* m48;
    unsigned char m50;
};

struct Object4
{
    Object6* m0;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLList_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(Object*, void*);
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(void*, void*);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Traits(void* apThis, Object2* t, void* target_obj, void* target_prop, Object4* target_ns, void* apArg6)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(target_obj, t, target_obj));
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(result, target_obj);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
        result->m40 = 0;
        result->m48 = 0;
        result->m50 = 0;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
    }
    else
    {
        result = 0;
    }
    t->m0 = (Object3*)result;
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(&result->m40, target_prop);
    Object3* value10 = t->m0;
    Object6* value9 = target_ns->m0;
    if (value10->m48 != 0)
    {
        void* value7 = value10->m48;
        if (--value10->m48->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(value7);
        }
    }
    value10->m48 = (Object5*)value9;
    if (value9 != 0)
    {
        ++value9->m18;
    }
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(&t->m0->m50, apArg6);
    return t;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Traits

// @f4 0x142197810  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:947
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_Object {
extern void Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Traits(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_Object(int64_t argument1,uint64_t argument2,uint64_t tgt_obj,uint64_t tgt_prop, uint64_t tgt_ns)
{
  Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Traits((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(tgt_obj), (uint64_t)(tgt_prop), (uint64_t)(tgt_ns));
  return argument2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_Object

// @f4 0x142197aa0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:891
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_AS3_Obj_All {
extern void Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_All(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Traits(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_ASStringNode_ReleaseNode(uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_AS3_Obj_All(int64_t argument1,uint64_t argument2)
{
  int *value1;
  uint64_t value2;
  int64_t value3;
  int64_t value4;
  int64_t home8;

  value2 = *(uint64_t *)(argument1 + 0x28);
  value3 = *(int64_t *)(argument1 + 0x50);
  if (((value3 == 0) || (*(int64_t *)(argument1 + 0x40) == 0)) ||
     (value4 = *(int64_t *)(argument1 + 0x48), value4 == 0)) {
    Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_All((uint64_t)(argument2), (uint64_t)(value2));
  }
  else {
    *(int *)(value4 + 0x18) = *(int *)(value4 + 0x18) + 1;
    home8 = value4;
    Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Traits((uint64_t)(value2), (uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x40)), (uint64_t)(&home8), (uint64_t)(value3));
    value1 = (int *)(value4 + 0x18);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_GFx_ASStringNode_ReleaseNode((uint64_t)(value4));
      return argument2;
    }
  }
  return argument2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_AS3_Obj_All

// @f4 0x142197b30  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3189
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceAttr {
struct Object;
struct Object2;
struct MemoryHeap;
struct Object4;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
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
    virtual void* vf10(int, int, void*);
};

struct Object4
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Instances_fl_XMLAttr_ctor(void*, void*, void*, void*, void*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceAttr(Object* apArg1, Object4* apArg2, void* t, void* ns, void* n, void* v, void* p)
{
    void* result = apArg1->m80->m30->vf10(0 + 0x60, 0, ns);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_XMLAttr_ctor(result, t, ns, n, v, p);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceAttr

// @f4 0x142197bc0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3201
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceComment {
// src: reasoned names for the XML and XMLComment dispatch tables
extern const uintptr_t Scaleform_GFx_AS3_Instances_fl_XML_vftable;
extern const uintptr_t Scaleform_GFx_AS3_Instances_fl_XMLComment_vftable;

namespace Scaleform
{
// src: PC_PDB_2019, Scaleform heap allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapSlot1();
    virtual void HeapSlot2();
    virtual void HeapSlot3();
    virtual void HeapSlot4();
    virtual void HeapSlot5();
    virtual void HeapSlot6();
    virtual void HeapSlot7();
    virtual void HeapSlot8();
    virtual void HeapSlot9();
    virtual void* Alloc(size_t size, const AllocInfo* info = nullptr);
};

// src: PC_PDB_2019, ownership transfer result
template <class T>
class Pickable
{
public:
    Pickable() {}
    explicit Pickable(T* object) : pV(object) {}

private:
    T* pV;
};

// src: reasoned name for constructing an ownership transfer result
template <class T>
Pickable<T> MakePickable(T* object)
{
    return Pickable<T>(object);
}

namespace GFx
{
// src: PC_PDB_2019, string node and handle; node layout inferred from its reference count
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    void Initialize(const ASString& text)
    {
        pNode = text.pNode;
        pNode->AddRef();
    }
};

namespace AS3
{
// src: reasoned partial VM layout for retrieving the allocation heap
class VM
{
    uintptr_t vmHeader0;
    uintptr_t vmHeader1;
    uintptr_t vmHeader2;
    uintptr_t vmHeader3;
    uintptr_t vmHeader4;
    uintptr_t vmHeader5;
    MemoryHeap* pHeap;

public:
    MemoryHeap* GetMemoryHeap() const { return pHeap; }
};

// src: reasoned partial layout for the VM link in the traits base
class Traits
{
    uintptr_t traitsHeader0;
    uintptr_t traitsHeader1;
    uintptr_t traitsHeader2;
    uintptr_t traitsHeader3;
    uintptr_t traitsHeader4;
    uintptr_t traitsHeader5;
    uintptr_t traitsHeader6;
    uintptr_t traitsHeader7;
    uintptr_t traitsHeader8;
    uintptr_t traitsHeader9;
    uintptr_t traitsHeader10;
    uintptr_t traitsHeader11;
    uintptr_t traitsHeader12;
    uintptr_t traitsHeader13;
    uintptr_t traitsHeader14;
    uintptr_t traitsHeader15;
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};

namespace InstanceTraits
{
// src: PC_PDB_2019, instance traits inherit the AS3 traits base
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 for the constructor; reference count and dispatch inferred from initialization
class Instance
{
public:
    explicit Instance(InstanceTraits::Traits& traits) throw();

    void AddRef()
    {
        const uint32_t referenceMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & referenceMask;
    }

protected:
    const uintptr_t* pVtable;

private:
    uintptr_t instanceHeader1;
    uintptr_t instanceHeader2;
    uintptr_t instanceHeader3;
    uint32_t RefCount;
    uint32_t instanceHeaderFlags;
    uintptr_t instanceHeader5;
    uintptr_t instanceHeader6;
    uintptr_t instanceHeader7;
};

// src: PC_PDB_2019 for the smart pointer; retention inferred from XML parent initialization
template <class T>
class SPtr
{
public:
    void Initialize(T* object)
    {
        pObject = object;
        if (object)
            object->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019, XML object inheritance and member layout
class Object : public Instance
{};

class XML : public Object
{
public:
    void InitializeText(const ASString& text)
    {
        pVtable = &Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        Text.Initialize(text);
    }

    void InitializeParent(XML* parent)
    {
        Parent.Initialize(parent);
    }

private:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLComment : public XML
{
public:
    void SetCommentDispatch() { pVtable = &Scaleform_GFx_AS3_Instances_fl_XMLComment_vftable; }
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Traits
{
public:
    Pickable<Instances::fl::XMLComment> MakeInstanceComment(Traits& t, const ASString& n,
                                                            Instances::fl::XML* p);
};
}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142197bc0
Pickable<Instances::fl::XMLComment> InstanceTraits::fl::XML::MakeInstanceComment(
    Traits& t, const ASString& n, Instances::fl::XML* p)
{
    typedef Instances::fl::XMLComment Comment;
    Pickable<Comment> result;
    Comment* comment = static_cast<Comment*>(GetVM().GetMemoryHeap()->Alloc(sizeof(Comment)));
    if (comment)
    {
        new (comment) Instance(t);
        comment->InitializeText(n);
        comment->InitializeParent(p);
        result = MakePickable(comment);
        comment->SetCommentDispatch();
    }
    else
    {
        result = Pickable<Comment>(nullptr);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceComment

// @f4 0x142197c70  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3168
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceElement {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
template <class T>
class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

struct AllocInfo;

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
    virtual void* vf10(unsigned __int64 size, const AllocInfo* info);
};

namespace GFx {
class ASString;

namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
class XMLElement;
class XML;
}
}

struct Object2
{
    uint8_t pad0[0x30];
    MemoryHeap* m30;
};

namespace InstanceTraits {
class Traits;

namespace fl {
class XML
{
public:
    Pickable<Instances::fl::XMLElement> MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, ASString& n, Instances::fl::XML* p);
    uint8_t pad0[0x80];
    Object2* m80;
};
}
}
}
}
}

Scaleform::GFx::AS3::Instances::fl::XMLElement* Scaleform_GFx_AS3_Instances_fl_XMLElement_ctor(void*, Scaleform::GFx::AS3::InstanceTraits::Traits*, Scaleform::GFx::AS3::Instances::fl::Namespace*, Scaleform::GFx::ASString*, Scaleform::GFx::AS3::Instances::fl::XML*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {
// src: PC_PDB_2019 0x142197c70
Pickable<Instances::fl::XMLElement> XML::MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, ASString& n, Instances::fl::XML* p)
{
    void* mem = m80->m30->vf10(0xa0, 0);
    if (mem != 0)
    {
        return Pickable<Instances::fl::XMLElement>(Scaleform_GFx_AS3_Instances_fl_XMLElement_ctor(mem, &t, &ns, &n, p));
    }
    return Pickable<Instances::fl::XMLElement>(0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceElement

// @f4 0x142197d00  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3195
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceProcInstr {
struct Object;
struct Object2;
struct MemoryHeap;
struct Object4;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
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
    virtual void* vf10(int, int, void*);
};

struct Object4
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_ctor(void*, void*, void*, void*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceProcInstr(Object* apArg1, Object4* apArg2, void* t, void* n, void* v, void* p)
{
    void* result = apArg1->m80->m30->vf10(0 + 0x58, 0, n);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_ctor(result, t, n, v, p);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceProcInstr

// @f4 0x142197d90  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3174
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceText_ASString {

// src: reasoned names for the XML and XMLText dispatch tables
extern const uintptr_t Scaleform_GFx_AS3_Instances_fl_XML_vftable;
extern const uintptr_t Scaleform_GFx_AS3_Instances_fl_XMLText_vftable;

namespace Scaleform
{
// src: PC_PDB_2019, Scaleform heap allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapSlot1();
    virtual void HeapSlot2();
    virtual void HeapSlot3();
    virtual void HeapSlot4();
    virtual void HeapSlot5();
    virtual void HeapSlot6();
    virtual void HeapSlot7();
    virtual void HeapSlot8();
    virtual void HeapSlot9();
    virtual void* Alloc(size_t size, const AllocInfo* info = nullptr);
};

// src: PC_PDB_2019, ownership transfer result
template <class T>
class Pickable
{
public:
    Pickable() {}
    explicit Pickable(T* object) : pV(object) {}

private:
    T* pV;
};

// src: reasoned name for constructing an ownership transfer result
template <class T>
Pickable<T> MakePickable(T* object)
{
    return Pickable<T>(object);
}

namespace GFx
{
// src: PC_PDB_2019, string node and handle; node layout inferred from its reference count
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    void Initialize(const ASString& text)
    {
        pNode = text.pNode;
        pNode->AddRef();
    }
};

namespace AS3
{
// src: reasoned partial VM layout for retrieving the allocation heap
class VM
{
    uintptr_t vmHeader0;
    uintptr_t vmHeader1;
    uintptr_t vmHeader2;
    uintptr_t vmHeader3;
    uintptr_t vmHeader4;
    uintptr_t vmHeader5;
    MemoryHeap* pHeap;

public:
    MemoryHeap* GetMemoryHeap() const { return pHeap; }
};

// src: reasoned partial layout for the VM link in the traits base
class Traits
{
    uintptr_t traitsHeader0;
    uintptr_t traitsHeader1;
    uintptr_t traitsHeader2;
    uintptr_t traitsHeader3;
    uintptr_t traitsHeader4;
    uintptr_t traitsHeader5;
    uintptr_t traitsHeader6;
    uintptr_t traitsHeader7;
    uintptr_t traitsHeader8;
    uintptr_t traitsHeader9;
    uintptr_t traitsHeader10;
    uintptr_t traitsHeader11;
    uintptr_t traitsHeader12;
    uintptr_t traitsHeader13;
    uintptr_t traitsHeader14;
    uintptr_t traitsHeader15;
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};

namespace InstanceTraits
{
// src: PC_PDB_2019, instance traits inherit the AS3 traits base
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 for the constructor; reference count and dispatch inferred from initialization
class Instance
{
public:
    explicit Instance(InstanceTraits::Traits& traits) throw();

    void AddRef()
    {
        const uint32_t referenceMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & referenceMask;
    }

protected:
    const uintptr_t* pVtable;

private:
    uintptr_t instanceHeader1;
    uintptr_t instanceHeader2;
    uintptr_t instanceHeader3;
    uint32_t RefCount;
    uint32_t instanceHeaderFlags;
    uintptr_t instanceHeader5;
    uintptr_t instanceHeader6;
    uintptr_t instanceHeader7;
};

// src: PC_PDB_2019 for the smart pointer; retention inferred from XML parent initialization
template <class T>
class SPtr
{
public:
    void Initialize(T* object)
    {
        pObject = object;
        if (object)
            object->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019, XML object inheritance and member layout
class Object : public Instance
{};

class XML : public Object
{
public:
    void InitializeText(const ASString& text)
    {
        pVtable = &Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        Text.Initialize(text);
    }

    void InitializeParent(XML* parent)
    {
        Parent.Initialize(parent);
    }

private:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLText : public XML
{
public:
    void SetCommentDispatch() { pVtable = &Scaleform_GFx_AS3_Instances_fl_XMLText_vftable; }
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Traits
{
public:
    Pickable<Instances::fl::XMLText> MakeInstanceText(Traits& t, const ASString& n,
                                                            Instances::fl::XML* p);
};
}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142197d90
Pickable<Instances::fl::XMLText> InstanceTraits::fl::XML::MakeInstanceText(
    Traits& t, const ASString& txt, Instances::fl::XML* p)
{
    typedef Instances::fl::XMLText Comment;
    Pickable<Comment> result;
    Comment* comment = static_cast<Comment*>(GetVM().GetMemoryHeap()->Alloc(sizeof(Comment)));
    if (comment)
    {
        new (comment) Instance(t);
        comment->InitializeText(txt);
        comment->InitializeParent(p);
        result = MakePickable(comment);
        comment->SetCommentDispatch();
    }
    else
    {
        result = Pickable<Comment>(nullptr);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceText_ASString

// @f4 0x142197e40  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3180
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceText_StringDataPtr {
// MakeInstanceText of the XML instance traits: builds the string node for the
// text, allocates the instance from the VM heap and wires text and parent into it.
// src: PC_PDB_2019 0x142197e40

extern "C"
{
void  Scaleform_GFx_ASStringNode_ReleaseNode(void* node);                                                    // ReleaseNode
void  Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void* object, void* traits);                                    // Instance::Instance
extern const unsigned char Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
extern const unsigned char Scaleform_GFx_AS3_Instances_fl_XMLText_vftable[];
}

struct StringDataPtr
{
    const char*        pStr;    // +0x00
    unsigned __int64   Size;    // +0x08
};

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    char pad00[0x18];
    int  RefCount;              // +0x18
};

struct ASStringManager
{
    char pad00[0x208];
    ASStringManager* pStringManager;    // +0x208

    ASStringNode* CreateStringNode(const char* pStr, unsigned __int64 size);
};
}
}

struct MemoryHeap;

struct MemoryHeapVtbl
{
    char pad00[0x50];
    void* (__fastcall* Alloc)(MemoryHeap* heap, unsigned __int64 size, unsigned __int64 align);  // +0x50
};

struct MemoryHeap
{
    MemoryHeapVtbl* vtable;     // +0x00
};

struct VM
{
    char pad00[0x10];
    Scaleform::GFx::ASStringManager* StringManagerRef;  // +0x10
    char pad18[0x18];
    MemoryHeap*      MHeap;             // +0x30
};

struct Traits
{
    char pad00[0x80];
    VM*  pVM;                   // +0x80
};

struct ASString
{
    Scaleform::GFx::ASStringNode* pNode;    // +0x00
};

struct XMLInstance
{
    char pad00[0x20];
    unsigned int RefCount;      // +0x20
    char pad24[0x1C];
    Scaleform::GFx::ASStringNode* TextNode; // +0x40
    XMLInstance*  Parent;       // +0x48
};

struct XMLText
{
    void*        pVtbl;         // +0x00
    char pad08[0x18];
    unsigned int RefCount;      // +0x20
    char pad24[0x1C];
    Scaleform::GFx::ASStringNode* TextNode; // +0x40
    XMLInstance*  Parent;       // +0x48
};

template <class T>
class Pickable
{
public:
    T* pV;                      // +0x00

    Pickable(T* pv = 0) : pV(pv) {}
    Pickable(const Pickable& other) : pV(other.pV) {}
};

struct XML
{
    Pickable<XMLText> MakeInstanceText(Traits* t, const StringDataPtr* txt, XMLInstance* p);
};

Pickable<XMLText> XML::MakeInstanceText(Traits* t, const StringDataPtr* txt, XMLInstance* p)
{
    VM* pVM = t->pVM;
    Scaleform::GFx::ASStringManager* stringManager = pVM->StringManagerRef;
    Scaleform::GFx::ASStringManager* pool = stringManager->pStringManager;
    Scaleform::GFx::ASStringNode* node = pool->CreateStringNode(txt->pStr, txt->Size);
    ASString text;
    text.pNode = node;
    text.pNode->RefCount++;

    MemoryHeap* heap = pVM->MHeap;
    XMLText* obj = (XMLText*)heap->vtable->Alloc(heap, sizeof(XMLText), 0);
    if (obj)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(obj, t);
        obj->pVtbl = (void*)Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        obj->TextNode = text.pNode;
        text.pNode->RefCount++;
        obj->Parent = p;
        if (p)
            p->RefCount = (p->RefCount + 1) & 0x8FBFFFFF;
        obj->pVtbl = (void*)Scaleform_GFx_AS3_Instances_fl_XMLText_vftable;
    }
    else
        obj = nullptr;

    Pickable<XMLText> result(obj);
    if (--text.pNode->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(text.pNode);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceText_StringDataPtr

// @f4 0x142197f10  Scaleform/gfx/as3/obj/as3_obj_catch.cpp:118
namespace ns_Scaleform_GFx_AS3_Classes_fl_Catch_MakeInstanceTraits {
struct MemoryHeap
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
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void* unk70(void* source, uint32_t size, uint32_t* capacity) = 0;
};

struct Nested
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
    void* unk80;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Nested* nested;
};

struct Result
{
    void* value;
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_GFx_AS3_InstanceTraits_fl_Catch_ctor_VMAbcFile(void* object, void* context, void* data, void* tag);

Result* Scaleform_GFx_AS3_Classes_fl_Catch_MakeInstanceTraits(Source* source, Result* result,
                                void* file, void* e)
{
    uint32_t capacity = 0x148;
    void* created = Scaleform_Memory_pGlobalHeap->unk70(source, 0xf0, &capacity);

    if (created)
    {
        Nested* nested = source->nested;
        void* data = nested->unk80;
        result->value = Scaleform_GFx_AS3_InstanceTraits_fl_Catch_ctor_VMAbcFile(created, file, data, e);
    }
    else
        result->value = 0;

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Catch_MakeInstanceTraits

// @f4 0x142197fa0  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:519
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeInternedInstance {
namespace Scaleform {

template <class T> class Pickable {
public:
    T *pV;
    Pickable() : pV(0) {}
    explicit Pickable(T *p) : pV(p) {}
};

template <class T> class Ptr {
public:
    T *pPtr;
    T *operator->() const { return pPtr; }
    operator T *() const { return pPtr; }
};

namespace GFx {

class ASConstString {
    char m_data[8];
};

class ASString : public ASConstString {
};

namespace AS3 {

namespace Abc {
enum NamespaceKind {
    NAMESPACE_KIND_PUBLIC = 0,
    NAMESPACE_KIND_INTERNAL,
    NAMESPACE_KIND_PROTECTED,
    NAMESPACE_KIND_PRIVATE,
    NAMESPACE_KIND_EXPLICIT
};
}

class Value {
    unsigned long Flags;
    char m_bonus[8];
    char m_value[16];
};

namespace Instances {
namespace fl {
class Namespace;
}
}

class NamespaceInstanceFactory {
public:
    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind,
                                                      ASString const &uri,
                                                      Value const &prefix);
};

namespace InstanceTraits {
namespace fl {

class Namespace {
    char m_pad[0xf0];
    Ptr<NamespaceInstanceFactory> pNamespaceFactory;

public:
    Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind,
                                                            ASString const &uri,
                                                            Value const &prefix);
};

// src: PC_PDB_2019 0x142197fa0
Pickable<Instances::fl::Namespace> Namespace::MakeInternedInstance(Abc::NamespaceKind kind,
                                                                   ASString const &uri,
                                                                   Value const &prefix)
{
    return pNamespaceFactory->MakeNamespace(kind, uri, prefix);
}

}
}

}
}

}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeInternedInstance

// @f4 0x1421981a0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1105
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_MakeNsPrefix {
struct Value {
    uint32_t type;
    uint32_t unk04;
    uint64_t unk08;
};

struct StringData {
    const char* text;
    uint8_t unk08[0x18];
    uint32_t length;
};

struct StringCheck {
    uint8_t unk00[0x20];
    uint32_t count;
};

struct Namespace {
    uint8_t unk00[0x38];
    void* unk38;
    uint64_t unk40;
    Value value;
    StringData* name;
};

struct VM;

struct Traits {
    uint8_t unk00[0x80];
    VM* unk80;
};

struct VM {
    uint8_t unk00[0x280];
    Namespace* defaultNs;
};

struct XMLElement {
    uint8_t unk00[0x28];
    Traits* pTraits;
    void MakeNsPrefix(StringBuffer* buf, Namespace* ns, bool checkDefaultNs);
};


bool Scaleform_GFx_AS3_StrictEqual(const Value& lhs, const Value& rhs);
void Scaleform_StringBuffer_AppendString_char(StringBuffer* buf, const char* text, uint32_t length);
void Scaleform_StringBuffer_AppendChar(StringBuffer* buf, unsigned long ch);

// src: PC_PDB_2019 0x1421981a0
void XMLElement::MakeNsPrefix(StringBuffer* buf, Namespace* ns, bool checkDefaultNs)
{
    if (checkDefaultNs)
    {
        Namespace* defaultNs = pTraits->unk80->defaultNs;
        if (defaultNs != 0 && defaultNs->unk38 == ns->unk38 && Scaleform_GFx_AS3_StrictEqual(defaultNs->value, ns->value))
            return;
    }

    if ((ns->value.type & 0x1f) == 0xa)
    {
        StringData* data = ns->name;
        StringCheck* check = reinterpret_cast<StringCheck*>(ns->name);
        if (check->count != 0)
        {
            Scaleform_StringBuffer_AppendString_char(buf, data->text, data->length);
            Scaleform_StringBuffer_AppendChar(buf, 0x3a);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_MakeNsPrefix

// @f4 0x142198230  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:1126
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_MakeNsSuffix {
struct ASStringNode {
    void* data;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t count;
};

struct Candidate {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t unk48;
};

struct Table {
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
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    Candidate* unk280;
};

struct Link {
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
    Table* unk80;
};

struct XMLElement {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Link* unk28;
};

struct Namespace {
    void* unk00;
    void* _pRCC;
    void* pNext;
    void* pPrev;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t unk48;
    uint32_t unk4c;
    void* unk50;
    ASStringNode* unk58;
};

bool Scaleform_GFx_AS3_StrictEqual(uint32_t* first, uint32_t* second);
void Scaleform_StringBuffer_AppendChar(void* target, int code);
void Scaleform_StringBuffer_AppendString_char(void* target, void* data, uint32_t count);

void Scaleform_GFx_AS3_Instances_fl_XMLElement_MakeNsSuffix(XMLElement* object, void* buf, Namespace* ns, bool checkDefaultNs)
{
    if (checkDefaultNs)
    {
        Candidate* candidate = object->unk28->unk80->unk280;
        if (candidate != 0 && candidate->unk38 == ns->unk38)
        {
            if (Scaleform_GFx_AS3_StrictEqual(&candidate->unk48, &ns->unk48))
                return;
        }
    }

    if ((ns->unk48 & 0x1f) == 0xa)
    {
        ASStringNode* payload = ns->unk58;
        if (payload->count != 0)
        {
            Scaleform_StringBuffer_AppendChar(buf, 0x3a);
            Scaleform_StringBuffer_AppendString_char(buf, payload->data, payload->count);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_MakeNsSuffix

// @f4 0x1421982c0  Scaleform/gfx/as3/obj/as3_obj_activation.cpp:64
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_Activation_MakeObject() {
}

// @f4 0x1421982d0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:2101
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Array_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_Array_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Array_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_Array_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Array_MakeObject

// @f4 0x142198310  Scaleform/gfx/as3/obj/as3_obj_boolean.cpp:56
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_MakeObject() {
}

// @f4 0x142198320  Scaleform/gfx/as3/obj/as3_obj_catch.cpp:61
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Catch_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_Catch_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Catch_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_Catch_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Catch_MakeObject

// @f4 0x142198380  Scaleform/gfx/as3/obj/as3_obj_classclass.cpp:68
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_ClassTraits_ClassClass_MakeObject() {
}

// @f4 0x142198390  Scaleform/gfx/as3/obj/as3_obj_classclass.cpp:78
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_ClassClass_MakeObject() {
}

// @f4 0x1421983a0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1664
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeObject {
struct Object {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t unk44;
    uint64_t unk48;
};

extern void* Scaleform_GFx_AS3_Instances_fl_Date_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void* object, void* arg);
void Scaleform_GFx_AS3_Value_Pick_Object(void* target, void* object);

void Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeObject(void* target, void* result, void* t)
{
    Object* object = (Object*)Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(object, t);
        object->vtable = &Scaleform_GFx_AS3_Instances_fl_Date_vftable;
        object->unk40 = 0;
        object->unk44 = 0;
        object->unk48 = 0;
    }
    else
    {
        object = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeObject

// @f4 0x142198410  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:221
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeObject {
// src: PC_PDB_2019 0x142198410 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_Domain_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
uint8_t* Scaleform_GFx_AS3_VM_GetFrameAppDomain(uint8_t*);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_Value_Pick_Object(uint8_t*, uint8_t*);
void Scaleform_String_ctor_SF_String_2(uint8_t*);

void Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeObject(uint8_t* self, uint8_t* result, uint8_t* t)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* alloc;
    uint64_t t1;
    uint64_t t2;
    uint8_t* frameAppDomain;
    alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (((uint64_t)alloc != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(alloc, t);
        *(uint64_t*)(alloc) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_Domain_vftable;
        t1 = *(uint64_t*)(alloc + 0x28);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        frameAppDomain = Scaleform_GFx_AS3_VM_GetFrameAppDomain((uint8_t*)t2);
        *(uint64_t*)(alloc + 0x40) = (uint64_t)frameAppDomain;
        if (((uint64_t)frameAppDomain != (uint64_t)0)) {
            *(uint32_t*)(frameAppDomain + 0x20) = ((*(uint32_t*)(frameAppDomain + 0x20) + 1) & 0x8fbfffffu);
            v0 = frameAppDomain;
        } else {
            v0 = 0;
        }
        Scaleform_String_ctor_SF_String_2((alloc + 0x48));
        *(uint64_t*)(alloc + 0x50) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x58) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x60) = (uint64_t)0;
        v1 = alloc;
        v2 = 0;
    } else {
        v1 = 0;
        v2 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, v1);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeObject

// @f4 0x1421984f0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:816
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_MakeObject {
// src: PC_PDB_2019 0x1421984f0

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

class Traits {
public:
    virtual ~Traits();
    void* Alloc() const;
};

namespace InstanceTraits {
    class Traits;
    class Function;
}

namespace Instances {
    class FunctionBase {
        friend class InstanceTraits::Function;
    protected:
        FunctionBase(InstanceTraits::Traits& t) throw();
    };
}

namespace InstanceTraits {
    class Traits : public Scaleform::GFx::AS3::Traits {
    };

    class CTraits : public Traits {
    };

    class Function : public CTraits {
    public:
        virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
    };
}

class Value {
public:
    struct VU {
        void* VObj;
        void* VRef;
        VU() {}
        VU(void* p) : VObj(p) {}
    };

    unsigned int Flags;
    void* Bonus;
    VU value;

private:
    void ReleaseWeakRef();

    bool IsWeakRef() const throw() {
        return (Flags >> 9) & 1;
    }

    void Release() throw() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void SetFunctionUnsafe(void* f) throw() {
        Flags = (Flags & ~0x1F) | 0x0E;
        value = VU(f);
    }

public:
    void Pick(void* f) throw() {
        Release();
        SetFunctionUnsafe(f);
    }
};

void InstanceTraits::Function::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    Instances::FunctionBase* obj = (Instances::FunctionBase*)t.Alloc();
    if (obj)
        obj = new (obj) Instances::FunctionBase(*this);
    else
        obj = 0;
    result.Pick(obj);
}

} // AS3
} // GFx
} // Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_MakeObject

// @f4 0x142198560  Scaleform/gfx/as3/obj/as3_obj_global.cpp:1128
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_MakeObject() {
}

// @f4 0x142198570  Scaleform/gfx/as3/obj/as3_obj_object.cpp:45
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Interface_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_Object_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_Interface_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_Object_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Interface_MakeObject

// @f4 0x1421985d0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:633
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_MethodInd_MakeObject() {
}

// @f4 0x1421985e0  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:427
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeObject() {
}

// @f4 0x1421985f0  Scaleform/gfx/as3/obj/as3_obj_number.cpp:69
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_Number_MakeObject() {
}

// @f4 0x142198600  Scaleform/gfx/as3/obj/as3_obj_object.cpp:386
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Object_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_Object_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_Object_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Object_MakeObject

// @f4 0x142198660  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:368
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_QName_ctor_AS3_Obj_All(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_QName_ctor_AS3_Obj_All(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeObject

// @f4 0x1421986a0  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:414
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_MakeObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned int m48; // +0x48
    int m4c; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3];
    int m5c; // +0x5c
    int m60; // +0x60
    unsigned char m64; // +0x64
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_RegExp_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(Object*, void*);
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void Scaleform_String_ctor_SF_String_2(void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value5;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(result, t);
        result->m40 = 0;
        result->m48 = 0xffffffff;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_RegExp_vftable;
        result->m4c = 0;
        Scaleform_String_ctor_SF_String_2(&result->m50);
        result->m58 = 0;
        result->m5c = 0;
        result->m60 = 0x800;
        result->m64 = 0;
        value5 = result;
    }
    else
    {
        value5 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value5);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_MakeObject

// @f4 0x142198730  Scaleform/gfx/as3/obj/as3_obj_string.cpp:98
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_String_MakeObject() {
}

// @f4 0x142198740  Scaleform/gfx/as3/obj/as3_obj_function.cpp:576
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_Thunk_MakeObject() {
}

// @f4 0x142198750  Scaleform/gfx/as3/obj/as3_obj_function.cpp:723
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_MakeObject() {
}

// @f4 0x142198760  Scaleform/gfx/as3/obj/as3_obj_function.cpp:680
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_VTableInd_MakeObject() {
}

// @f4 0x142198770  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4721
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeObject {
extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(void*);
extern "C" void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*, void*);
extern "C" void Scaleform_GFx_AS3_Value_Pick_Object(void*, void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class Object;

namespace InstanceTraits {
class Traits;
}

class Traits
{
public:
    void* Alloc() const;
};

class Instance_198770
{
public:
    Instance_198770(InstanceTraits::Traits& t);
};

class Global
{
public:
    uint8_t pad00[0x10];
    void* Support;
};

namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits
{
public:
    uint8_t pad00[0x80];
    Global* GlobalObject;
};
}

namespace Instances {
namespace fl {
class XML_198770
{
public:
    void* VTable;
    uint8_t pad08[0x38];
    void* TextNode;
    void* Parent;
};
}
}

extern const char Scaleform_GFx_AS3_Instances_fl_XML_vftable[];

class Value
{
public:
    void Pick(Object* obj);
};

namespace InstanceTraits {
namespace fl {
class XML_198770
{
public:
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
}
}

// src: PC_PDB_2019 0x142198770
void InstanceTraits::fl::XML_198770::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    Instances::fl::XML_198770* obj = (Instances::fl::XML_198770*)Scaleform_GFx_AS3_Traits_Alloc(&t);
    Instances::fl::XML_198770* made;
    if (obj)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(obj, &t);
        obj->VTable = (void*)Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        void* support = t.GlobalObject->Support;
        obj->TextNode = (uint8_t*)*(void**)((uint8_t*)support + 0x208) + 0x40;
        ++*(uint32_t*)((uint8_t*)obj->TextNode + 0x18);
        obj->Parent = 0;
        made = obj;
    }
    else
    {
        made = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(&result, made);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeObject

// @f4 0x1421987f0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1901
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLList_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* context);
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(CreatedObject* object, void* context);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* source, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeObject(void* output, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
        created->unknown060 = 0;
        created->unknown068 = 0;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeObject

// @f4 0x142198870  Scaleform/gfx/as3/obj/as3_obj_int.cpp:65
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_int_MakeObject() {
}

// @f4 0x142198880  Scaleform/gfx/as3/obj/as3_obj_uint.cpp:65
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_uint_MakeObject() {
}

// @f4 0x142198890  Scaleform/gfx/as3/obj/as3_obj_array.cpp:2131
namespace ns_Scaleform_GFx_AS3_Classes_fl_Array_MakePrototype {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void* Scaleform_GFx_AS3_Instances_fl_Array_ctor(void*, void*);

void* Scaleform_GFx_AS3_Classes_fl_Array_MakePrototype(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m28->mc8;
    void* result = Scaleform_GFx_AS3_Traits_Alloc(apArg1->m28->mc8, apArg2);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_Array_ctor(result, value);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Array_MakePrototype

// @f4 0x1421988f0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1713
namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_MakePrototype {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;
}
}
}
uint8_t * Scaleform_GFx_AS3_Classes_fl_Date_MakePrototype(uint8_t *self,uint8_t *a1);
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits {
public:
    void * Alloc() const;
};
}
}
}

extern uint8_t* Scaleform_GFx_AS3_fl_DateCI;
extern uint8_t* Scaleform_GFx_AS3_Instances_fl_Date_vftable;
uint8_t Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(uint8_t *, uint8_t *);
uint64_t Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_Class(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint8_t *);

inline uint8_t * acc_0x80_0(uint8_t *r) { return *(uint8_t * *)(r + 0x80); }

inline uint8_t * acc_200_1(uint8_t *r) { return *(uint8_t * *)(r + 200); }

uint8_t * Scaleform_GFx_AS3_Classes_fl_Date_MakePrototype(uint8_t *self,uint8_t *a1)
{
    int64_t *v1;
    uint8_t *this_00;
    uint8_t *this_01;
    uint8_t *this_02;

    v1 = *(int64_t **)(*(int64_t *)(*(int64_t *)(self + 0x28) + 0x80) + 0x30);
    this_00 = (uint8_t *)(*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*v1 + 0x50))(v1,0xf0,0);
    if (this_00 != (uint8_t *)0x0) {
        this_01 = (uint8_t *) Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_Class(this_00,acc_0x80_0((uint8_t *)(*(int64_t *)(self + 0x28))), (uint8_t *)&Scaleform_GFx_AS3_fl_DateCI,self);
    }
    else {
        this_01 = (uint8_t *)0x0;
    }
    this_02 = ((uint8_t *)(((Scaleform::GFx::AS3::Traits *)(acc_200_1((uint8_t *)(*(int64_t *)(self + 0x28)))))->Alloc()));
    if (this_02 != (uint8_t *)0x0) {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(this_02,this_01);
        *(uint32_t *)(this_02 + 0x40) = 0;
        *(uint8_t ***)this_02 = &Scaleform_GFx_AS3_Instances_fl_Date_vftable;
        this_02[0x44] = (uint8_t)0x0;
        *(uint64_t *)(this_02 + 0x48) = 0;
    }
    else {
        this_02 = (uint8_t *)0x0;
    }
    *(uint8_t **)a1 = this_02;
    if (((this_01 != (uint8_t *)0x0) && (((uint64_t)this_01 & 1) == 0)) && ((*(uint32_t *)(this_01 + 0x20) & 0x3fffff) != 0)) {
        *(uint32_t *)(this_01 + 0x20) = *(uint32_t *)(this_01 + 0x20) - 1;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this_01);
    }
    return a1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_MakePrototype

// @f4 0x1421989d0  Scaleform/gfx/as3/obj/as3_obj_error.cpp:214
namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_MakePrototype {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void* Scaleform_GFx_AS3_Instances_fl_Error_ctor(void*, void*);

void* Scaleform_GFx_AS3_Classes_fl_Error_MakePrototype(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m28->mc8;
    void* result = Scaleform_GFx_AS3_Traits_Alloc(apArg1->m28->mc8, apArg2);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_Error_ctor(result, value);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_MakePrototype

// @f4 0x142198a30  Scaleform/gfx/as3/obj/as3_obj_function.cpp:79
namespace ns_Scaleform_GFx_AS3_Classes_Function_MakePrototype {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void* Scaleform_GFx_AS3_Instances_FunctionBase_ctor(void*, void*);

void* Scaleform_GFx_AS3_Classes_Function_MakePrototype(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m28->mc8;
    void* result = Scaleform_GFx_AS3_Traits_Alloc(apArg1->m28->mc8, apArg2);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_FunctionBase_ctor(result, value);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_MakePrototype

// @f4 0x142198a90  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:446
namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_MakePrototype {
struct RegExp;
struct Traits;
struct Object3;
struct Object4;

struct RegExp
{
    uint8_t pad0[0x28];
    Traits* pTraits; // +0x28
    void* Scaleform_GFx_AS3_Classes_fl_RegExp_MakePrototype(Object4* apArg2);
};

struct Traits
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned int m48; // +0x48
    int m4c; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3];
    int m5c; // +0x5c
    int m60; // +0x60
    unsigned char m64; // +0x64
};

struct Object4
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_RegExp_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(Object3*, void*);
Object3* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_String_ctor_SF_String_2(void*);

void* RegExp::Scaleform_GFx_AS3_Classes_fl_RegExp_MakePrototype(Object4* apArg2)
{
    Object3* __restrict result;
    void* value = this->pTraits->mc8;
    result = Scaleform_GFx_AS3_Traits_Alloc(this->pTraits->mc8, apArg2);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(result, value);
        result->m40 = 0;
        result->m48 = 0xffffffff;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_RegExp_vftable;
        result->m4c = 0;
        Scaleform_String_ctor_SF_String_2(&result->m50);
        result->m58 = 0;
        result->m5c = 0;
        result->m60 = 0x800;
        result->m64 = 0;
        apArg2->m0 = result;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_MakePrototype

// @f4 0x142198b30  Scaleform/gfx/as3/obj/as3_obj_function.cpp:52
namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeThunkFunction {
struct Owner {
    char unk00[0x28];
    void* unk28;
};

struct Source {
    char unk00[0xd8];
    void* unkD8;
};

struct Result {
    void* vtable;
    char unk08[0x40];
    void* unk48;
};

extern char Scaleform_GFx_AS3_Instances_ThunkFunction_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_FunctionBase_ctor(Result* result, void* source);

Result** Scaleform_GFx_AS3_Classes_Function_MakeThunkFunction(Owner* owner, Result** out, void* thunk)
{
    Source* source = *(Source**)((char*)owner->unk28 + 0xd8);
    Result* result = (Result*)Scaleform_GFx_AS3_Traits_Alloc(source);
    if (result)
    {
        Scaleform_GFx_AS3_Instances_FunctionBase_ctor(result, source);
        result->unk48 = thunk;
        result->vtable = &Scaleform_GFx_AS3_Instances_ThunkFunction_vftable;
        *out = result;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeThunkFunction

// @f4 0x142198bb0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:806
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MakeTime {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142198bb0
extern "C" double floor(double x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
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
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template <typename T>
class Pickable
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
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
struct ClassInfo
{
};
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    GFx::Double __cdecl NaN();
    inline bool __stdcall IsNaNOrInfinity(Double v)
    {
        typedef char assertion_failed___FILE___113[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return ((u.I & 0x7FF0000000000000) == 0x7FF0000000000000);
    }
}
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
class Value
{
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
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
namespace Instances { namespace fl
{
    class Date : public Instances::fl::Object
    {
    public:
        enum {
            MsPerDay        = 86400000,
            HoursPerDay     = 24,
            MinutesPerHour  = 60,
            SecondsPerMinute= 60,
            MsPerSecond     = 1000,
            MsPerMinute     = MsPerSecond * SecondsPerMinute,
            MsPerHour       = MsPerMinute * MinutesPerHour
        };
        static Double   MakeTime(Double hour, Double minute, Double sec, Double ms);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    static inline double toInt(double x)
    {
        return x > 0 ? floor(x) : -floor(-x);
    }
    Double Date::MakeTime(Double hour, Double minute, Double sec, Double ms)
    {
        if (NumberUtil::IsNaNOrInfinity(hour + minute + sec + ms))
            return NumberUtil::NaN();
        Double time = toInt(hour) * MsPerHour + toInt(minute) * MsPerMinute +
                      toInt(sec) * MsPerSecond + toInt(ms);
        return time;
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MakeTime

// @f4 0x142198d20  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4225
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeXMLListInstance_Object {
struct XMLSupport {
    virtual void ForEachChild_GC();
    virtual void unk08();
    virtual void Finalize_GC();
    virtual void unk18();
    virtual void unk20();
    virtual void EqualsXMLList();
    virtual void EqualsQName();
    virtual void Add();
    virtual void ToXMLString();
    virtual void DescribeType();
    virtual void GetClassTraitsXML();
    virtual void GetITraitsXML();
    virtual void* GetClassTraitsXMLList();
};

struct Middle {
    uint8_t ForEachChild_GC[0x38];
    XMLSupport* inner;
};

struct Outer {
    uint8_t ForEachChild_GC[0x80];
    Middle* middle;
};

struct Root {
    uint8_t ForEachChild_GC[0x28];
    Outer* outer;
};

void Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Traits(void* target, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6);

void* Scaleform_GFx_AS3_Instances_fl_XML_MakeXMLListInstance(Root* root, void* arg2, void* target_obj, void* target_prop, void* target_ns, void* arg6)
{
    XMLSupport* inner = root->outer->middle->inner;
    void* result = inner->GetClassTraitsXMLList();
    void* target = *(void**)((uint8_t*)result + 0xc8);
    Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Traits(target, arg2, target, target_obj, target_prop, target_ns);
    return arg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeXMLListInstance_Object

// @f4 0x142198f80  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4173
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeXMLListInstance_AS3_Obj_All {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
template <class T>
class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {
class XMLList;
}
}

namespace Instances {
namespace fl {
class XMLList;
}
}

struct Object4
{
    uint8_t pad0[0xc8];
    InstanceTraits::fl::XMLList* mc8;
};

struct Object3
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
    virtual Object4* vf12();
};

struct Object2
{
    uint8_t pad0[0x38];
    Object3* m38;
};

struct Object1
{
    uint8_t pad0[0x80];
    Object2* m80;
};

namespace Instances {
namespace fl {
class XML
{
public:
    Pickable<XMLList> MakeXMLListInstance();
    uint8_t pad0[0x28];
    Object1* m28;
};
}
}
}
}
}

Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_All(Scaleform::GFx::AS3::InstanceTraits::fl::XMLList*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// src: PC_PDB_2019 0x142198f80
Pickable<XMLList> XML::MakeXMLListInstance()
{
    return Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_All(m28->m80->m38->vf12()->mc8);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeXMLListInstance_AS3_Obj_All

// @f4 0x1421991c0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:851
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MinFromTime {
extern double real_404e000000000000;
extern double real_40ed4c0000000000;

double floor_2(double value);
double fmod_2(double value, double divisor);

double Scaleform_GFx_AS3_Instances_fl_Date_MinFromTime(double time)
{
    double result = fmod_2(floor_2(time / real_40ed4c0000000000), real_404e000000000000);

    if (0.0 > result)
        result += real_404e000000000000;

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MinFromTime

// @f4 0x1421992d0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:775
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MonthFromYearDay {
// month-end day-of-year table, [leap][month]
extern const int Scaleform_GFx_AS3_Instances_fl_Date_Months[2][12];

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
                        static bool IsLeapYear(int year)
                        {
                            return (year % 4 == 0) && ((year % 100 != 0) || (year % 400 == 0));
                        }
                        static int MonthFromYearDay(int year, int dayWithinYear);
                    };

                    // src: PC_PDB_2019 0x1421992d0
                    int Date::MonthFromYearDay(int year, int dayWithinYear)
                    {
                        int leap = IsLeapYear(year) ? 1 : 0;
                        int month;
                        for (month = 0; month < 12; month++)
                        {
                            if (Scaleform_GFx_AS3_Instances_fl_Date_Months[leap][month] > dayWithinYear)
                                break;
                        }
                        return month;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MonthFromYearDay

// @f4 0x142199510  Scaleform/gfx/as3/obj/as3_obj_date.cpp:865
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MsFromTime {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern double real_408f400000000000;
extern "C" double fmod(double, double);

double Scaleform_GFx_AS3_Instances_fl_Date_MsFromTime(double time)
{
    double remainder = fmod(time, real_408f400000000000);
    if (remainder < 0.0)
        remainder += real_408f400000000000;
    return remainder;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MsFromTime

// @f4 0x142199590  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4357
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_Normalize() {
}

// @f4 0x1421995a0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2573
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_Normalize {
namespace Scaleform
{
struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorLH;
template<class T, class A, class P> struct ArrayData
{
    T* Data;
    size_t Size;
    size_t Capacity;
};
template<class D> class ArrayBase
{
public:
    D Data;
    void RemoveAt(size_t index);
};
template<class T, int Stat, class P> class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, P> > {};

namespace GFx
{
namespace ASUtils { bool IsWhiteSpace(unsigned long code); }

struct ASStringNode
{
    const char* pData;
    unsigned char nodeState[24];
    unsigned int Size;
};
class ASString
{
public:
    ASStringNode* pNode;
    void Append(const ASString& other);

};

namespace AS3
{
template<class T> class SPtr
{
public:
    T* pObject;
};

namespace Instances { namespace fl {
class XML
{
public:
    // Earlier virtual slots precede the node-kind query.
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    enum Kind { TextNode = 2 };
    virtual Kind GetKind() const;
    unsigned char objectState[56];
    ASString Text;
    unsigned char xmlState[8];
};
class Namespace;
class XMLAttr;
class XMLElement : public XML
{
public:
    virtual void Normalize();
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

// src: PC_PDB_2019 0x1421995a0
void XMLElement::Normalize()
{
    XML* previous = 0;
    size_t count = Children.Data.Size;
    for (size_t i = 0; i < count; ++i)
    {
        XML* child = Children.Data.Data[i].pObject;
        if (child->GetKind() == XML::TextNode)
        {
            if (previous)
            {
                if (child->Text.pNode->Size != 0)
                    previous->Text.Append(child->Text);
                Children.RemoveAt(i);
                --i;
                --count;
            }
            else
            {
                bool whitespaceOnly = true;
                if (child->Text.pNode->Size != 0)
                {
                    for (unsigned int j = 0; j < child->Text.pNode->Size; ++j)
                    {
                        if (!ASUtils::IsWhiteSpace(child->Text.pNode->pData[j]))
                        {
                            whitespaceOnly = false;
                            break;
                        }
                    }
                }
                if (whitespaceOnly)
                {
                    Children.RemoveAt(i);
                    --i;
                    --count;
                }
                else
                    previous = child;
            }
        }
        else
            previous = 0;
    }
}
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_Normalize

// @f4 0x1421998b0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:192
namespace ns_Scaleform_GFx_AS3_XMLParser_Parse {
struct XML_ParserStruct;
typedef XML_ParserStruct* XML_Parser;

enum XML_Status
{
    XML_STATUS_ERROR = 0,
    XML_STATUS_OK = 1
};

enum XML_Error
{
    XML_ERROR_NONE = 0,
    XML_ERROR_NO_MEMORY = 1,
    XML_ERROR_SYNTAX = 2,
    XML_ERROR_NO_ELEMENTS = 3,
    XML_ERROR_INVALID_TOKEN = 4,
    XML_ERROR_UNCLOSED_TOKEN = 5,
    XML_ERROR_PARTIAL_CHAR = 6,
    XML_ERROR_TAG_MISMATCH = 7,
    XML_ERROR_DUPLICATE_ATTRIBUTE = 8,
    XML_ERROR_JUNK_AFTER_DOC_ELEMENT = 9,
    XML_ERROR_UNCLOSED_CDATA_SECTION = 20,
    XML_ERROR_ABORTED = 35
};

extern "C" XML_Status XML_Parse(XML_Parser parser, const char* s, int len, int isFinal) throw();
extern "C" long XML_GetCurrentByteIndex(XML_Parser parser) throw();
// XML_GetErrorCode; the linker folded it with expat's errorProcessor
extern "C" XML_Error XML_GetErrorCode(XML_Parser parser) throw();

namespace Scaleform
{
    typedef size_t UPInt;

    struct StringDataPtr
    {
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode() throw();

            void Release() throw()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
        };

        class ASString
        {
        public:
            ~ASString() throw() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) throw() : Result(result) {}

                bool Result;
            };

            class VM
            {
            public:
                enum ErrorID
                {
                    eOutOfMemoryError = 1000,
                    eXMLPrefixNotBound = 1085,
                    eXMLMarkupMustBeWellFormed = 1088,
                    eXMLMalformedElement = 1090,
                    eXMLUnterminatedCData = 1091,
                    eXMLUnterminatedElement = 1097,
                    eXMLDuplicateAttribute = 1104
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm) throw();

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& e) throw();
            };

            namespace Instances
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kNone,
                            kElement,
                            kText,
                            kComment,
                            kInstruction,
                            kAttr
                        };

                        virtual ~XML();
                        virtual void Slot08();
                        virtual void Slot10();
                        virtual void Slot18();
                        virtual void Slot20();
                        virtual void Slot28();
                        virtual void Slot30();
                        virtual void Slot38();
                        virtual void Slot40();
                        virtual void Slot48();
                        virtual void Slot50();
                        virtual void Slot58();
                        virtual void Slot60();
                        virtual void Slot68();
                        virtual void Slot70();
                        virtual void Slot78();
                        virtual void Slot80();
                        virtual void Slot88();
                        virtual void Slot90();
                        virtual void Slot98();
                        virtual void SlotA0();
                        virtual void SlotA8();
                        virtual void SlotB0();
                        virtual void SlotB8();
                        virtual void SlotC0();
                        virtual void SlotC8();
                        virtual Kind GetKind() const throw();
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        VM& GetVM() const { return *pVM; }

                        char Unknown00[0x80];
                        VM* pVM;
                    };
                }
            }

            template<class T>
            class ArrayDH_POD
            {
            public:
                UPInt GetSize() const { return Size; }
                const T& Back() const { return Data[Size - 1]; }

                T* Data;
                UPInt Size;
                UPInt Policy;
                void* pHeap;
            };

            class XMLParser
            {
            public:
                enum Kind
                {
                    kNone,
                    kElement
                };

                CheckResult Parse(const StringDataPtr& str, UPInt& pos, bool isList) throw();

            private:
                void SetNodeKind(Kind k) throw();

                Kind GetCurrKind() const
                {
                    Kind kind = kNone;
                    if (KindStack.GetSize() != 0)
                        kind = KindStack.Back();
                    return kind;
                }

                char NsSep;
                Kind NodeKind;
                InstanceTraits::fl::XML& ITr;
                XML_Parser Parser;
                Instances::fl::XML* pCurrElem;
                void* RootElementsData;
                UPInt RootElementsSize;
                UPInt RootElementsPolicy;
                void* RootElementsHeap;
                ASString Text;
                ArrayDH_POD<Kind> KindStack;
            };

            // src: PC_PDB_2019 0x1421998b0
            CheckResult XMLParser::Parse(const StringDataPtr& str, UPInt& pos, bool isList) throw()
            {
                const UPInt start = pos;
                bool result = XML_Parse(Parser, str.ToCStr() + start, static_cast<int>(str.GetSize() - start), true) == XML_STATUS_OK;
                bool updatePos = true;

                if (!result)
                {
                    const XML_Error code = XML_GetErrorCode(Parser);
                    VM& vm = ITr.GetVM();
                    VM::ErrorID errorID = VM::eXMLMalformedElement;
                    const Kind kind = GetCurrKind();
                    bool throwError = true;

                    switch (code)
                    {
                    case XML_ERROR_NONE:
                        if (pos == start && pCurrElem && pCurrElem->GetKind() == Instances::fl::XML::kInstruction)
                        {
                            const UPInt size = str.GetSize() - start;
                            for (UPInt i = 0; i < size; ++i)
                            {
                                if (str.ToCStr()[i] == '?' && i + 1 < size && str.ToCStr()[i + 1] == '>')
                                {
                                    pos += i + 2;
                                    return true;
                                }
                            }
                        }
                        break;
                    case XML_ERROR_JUNK_AFTER_DOC_ELEMENT:
                        if (isList)
                        {
                            result = true;
                            throwError = false;
                        }
                        else if (pCurrElem && kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        else
                            errorID = VM::eXMLMarkupMustBeWellFormed;
                        break;
                    case XML_ERROR_NO_MEMORY:
                        errorID = VM::eOutOfMemoryError;
                        break;
                    case XML_ERROR_TAG_MISMATCH:
                        if (kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        break;
                    case XML_ERROR_NO_ELEMENTS:
                        if (isList)
                        {
                            updatePos = false;
                            throwError = false;
                        }
                        if (pCurrElem && kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        else
                            throwError = false;
                        break;
                    case XML_ERROR_DUPLICATE_ATTRIBUTE:
                        errorID = VM::eXMLDuplicateAttribute;
                        break;
                    case XML_ERROR_UNCLOSED_TOKEN:
                        errorID = VM::eXMLUnterminatedElement;
                        break;
                    case XML_ERROR_UNCLOSED_CDATA_SECTION:
                        errorID = VM::eXMLUnterminatedCData;
                        break;
                    case XML_ERROR_INVALID_TOKEN:
                        if (!pCurrElem)
                            throwError = false;
                        break;
                    case XML_ERROR_ABORTED:
                        updatePos = false;
                        throwError = false;
                        break;
                    default:
                        break;
                    }

                    if (throwError)
                        vm.ThrowUninitializedError(VM::Error(errorID, vm));
                }

                if (updatePos)
                    pos += XML_GetCurrentByteIndex(Parser);
                SetNodeKind(kNone);
                return result;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_Parse

// @f4 0x142199b20  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Pick_AS3_Obj_All {
// src: PC_PDB_2019 0x142199b20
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
				namespace fl
				{
					class Namespace : public RefCountBaseGC<328>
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

			template class SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Pick_AS3_Obj_All

// @f4 0x142199b80  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Domain_Pick {
// src: PC_PDB_2019 0x142199b80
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
				namespace fl
				{
					class Domain : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::Domain>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Domain_Pick

// @f4 0x142199be0  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_MethodInd_Pick {
// src: PC_PDB_2019 0x142199be0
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

			namespace InstanceTraits
			{
				class MethodInd : public RefCountBaseGC<328>
				{
				};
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

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::MethodInd>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_MethodInd_Pick

// @f4 0x142199c40  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Pick_AS3_Obj_All_2 {
// src: PC_PDB_2019 0x142199c40

namespace Scaleform
{

namespace GFx { namespace AS3 {

template <class T> class SPtr;

// Reference-counted base of every ActionScript object.
template <unsigned Size>
class RefCountBaseGC
{
public:
    const void* vfptr;                     // 0x00
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    void* unk18;                           // 0x18
    unsigned RefCount;                     // 0x20
    unsigned unk24;                        // 0x24

private:
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

namespace Instances { namespace fl {

class Namespace : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

}}

}}

// Holds an object whose reference the SPtr picks up.
template <class T>
class Pickable
{
    friend class GFx::AS3::SPtr<T>;

    T* pV;

public:
    explicit Pickable(T* p = 0) : pV(p) { }
};

namespace GFx { namespace AS3 {

// Smart pointer that owns one reference to an ActionScript object.
template <class T>
class SPtr
{
public:
    T* pObject;

    // Takes over the reference held by the pickable object.
    SPtr& Pick(Pickable<T> v);
};

template <class T>
SPtr<T>& SPtr<T>::Pick(Pickable<T> v)
{
    if (v.pV != pObject)
    {
        T* pold = pObject;
        if (pold)
        {
            if ((uintptr_t)pold & 1)
                pObject = (T*)((uintptr_t)pold - 1);
            else if (pold->RefCount & 0x3fffff)
            {
                pold->RefCount = pold->RefCount - 1;
                pold->ReleaseInternal();
            }
        }
        pObject = v.pV;
    }
    return *this;
}

}}

}

template class Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>;
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Pick_AS3_Obj_All_2

// @f4 0x142199ca0  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_Pick {
// src: PC_PDB_2019 0x142199ca0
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
				namespace fl
				{
					class Object : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::Object>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_Pick

// @f4 0x142199d00  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Thunk_Pick {
// src: PC_PDB_2019 0x142199d00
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

			namespace InstanceTraits
			{
				class Thunk : public RefCountBaseGC<328>
				{
				};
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

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::Thunk>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Thunk_Pick

// @f4 0x142199d60  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_ThunkFunction {
// src: PC_PDB_2019 0x142199d60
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

			namespace InstanceTraits
			{
				class ThunkFunction : public RefCountBaseGC<328>
				{
				};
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

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::ThunkFunction>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_ThunkFunction

// @f4 0x142199dc0  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_VTableInd_Pick {
// src: PC_PDB_2019 0x142199dc0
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

			namespace InstanceTraits
			{
				class VTableInd : public RefCountBaseGC<328>
				{
				};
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

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::VTableInd>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_VTableInd_Pick

// @f4 0x142199e20  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLAttr_Pick {
// src: PC_PDB_2019 0x142199e20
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
				namespace fl
				{
					class XMLAttr : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLAttr_Pick

// @f4 0x142199e80  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLList_Pick {
// src: PC_PDB_2019 0x142199e80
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
				namespace fl
				{
					class XMLList : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLList_Pick

// @f4 0x142199ff0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:919
namespace ns_Scaleform_GFx_AS3_Value_Pick_Function {
namespace Scaleform
{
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

class Function : public FunctionBase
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

    void Pick(Instances::Function* v);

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

// src: PC_PDB_2019 0x142199ff0
void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::Function* v)
{
    Instances::Function* pValue = v;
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
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Function

// @f4 0x14219a040  Scaleform/gfx/as3/obj/as3_obj_function.cpp:927
namespace ns_Scaleform_GFx_AS3_Value_Pick_FunctionBase {
namespace Scaleform
{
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

    void Pick(Instances::FunctionBase* v);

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

// src: PC_PDB_2019 0x14219a040
void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::FunctionBase* v)
{
    Instances::FunctionBase* pValue = v;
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
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_FunctionBase

// @f4 0x14219a090  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:59
namespace ns_Scaleform_GFx_AS3_Value_Pick_Namespace {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl { class Namespace; } }

class Value
{
public:
    enum KindType { kNamespace = 9, kNamespaceObj = 11 };
    enum { kKindMask = 0x1f };

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    KindType GetKind() const { return KindType(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();
    void Pick(Instances::fl::Namespace* v);

    unsigned long Flags;
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

// src: PC_PDB_2019 0x14219a090
void Value::Pick(Instances::fl::Namespace* v)
{
    if (IsRefCounted())
        Release();
    Flags = (Flags & ~kKindMask) | kNamespaceObj;
    VU t;
    t.VObj[0] = v;
    value = t;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Namespace

// @f4 0x14219a0e0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:949
namespace ns_Scaleform_GFx_AS3_Value_Pick_ThunkFunction {
namespace Scaleform
{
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

class Function : public FunctionBase
{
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

    void Pick(Instances::ThunkFunction* v);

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

// src: PC_PDB_2019 0x14219a0e0
void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::ThunkFunction* v)
{
    Instances::ThunkFunction* pValue = v;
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
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_ThunkFunction

// @f4 0x14219a1d0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:935
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Function {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class fl_Object {
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
};

class FunctionBase : public fl_Object {
public:
    void* Prototype;
};

} // namespace Instances

class Value {
public:
    struct VU {
        unsigned long long low;
        unsigned long long high;
    };

    unsigned long Flags;
    unsigned long unk04;
    unsigned long long Bonus;
    VU value;

    void PickUnsafe(Instances::FunctionBase* v);
};

// src: PC_PDB_2019 0x14219a1d0
void Value::PickUnsafe(Instances::FunctionBase* v)
{
    Flags = (Flags & ~0x11u) | 0xEu;
    VU tmp;
    tmp.low = (unsigned long long)v;
    value = tmp;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Function

// @f4 0x14219a1f0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:942
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_FunctionBase {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class fl_Object {
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
};

class FunctionBase : public fl_Object {
public:
    void* Prototype;
};

} // namespace Instances

class Value {
public:
    struct VU {
        unsigned long long low;
        unsigned long long high;
    };

    unsigned long Flags;
    unsigned long unk04;
    unsigned long long Bonus;
    VU value;

    void PickUnsafe(Instances::FunctionBase* v);
};

// src: PC_PDB_2019 0x14219a1f0
void Value::PickUnsafe(Instances::FunctionBase* v)
{
    Flags = (Flags & ~0x11u) | 0xEu;
    VU tmp;
    tmp.low = (unsigned long long)v;
    value = tmp;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_FunctionBase

// @f4 0x14219a210  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:68
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Namespace {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
class ThunkFunction;
}

class Value {
public:
    enum KindType {
        kThunkFunction = 11,
        kKindMask = 0x1f
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        struct VStr {
            void* _1;
            void* _2;
        };

        VU() {}
        VU(Instances::ThunkFunction* v) { VS._1 = v; }

        VStr VS;
        Instances::ThunkFunction* VThunkFunction;
    };

    void PickUnsafe(Instances::ThunkFunction* v);

    void SetKind(KindType kind) {
        Flags &= ~kKindMask;
        Flags |= kind;
    }

    unsigned long Flags;  // 00
    Extra Bonus;          // 08
    VU value;             // 10
};

// src: PC_PDB_2019 0x14219a210
void Value::PickUnsafe(Instances::ThunkFunction* v)
{
    SetKind(kThunkFunction);
    value = VU(v);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Namespace

// @f4 0x14219a230  Scaleform/gfx/as3/obj/as3_obj_function.cpp:957
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_ThunkFunction {
struct VU {
    unsigned __int64 lo;
    unsigned __int64 hi;
};

struct Value {
    unsigned long Flags;
    unsigned __int64 unk08;
    VU value;
};

struct ThunkFunction;

struct Holder {
    unsigned __int64 unk00;
    unsigned __int64 field08;
    Holder() {}
};

// src: PC_PDB_2019 0x14219a230
void Scaleform_GFx_AS3_Value_PickUnsafe_ThunkFunction(Value* self, ThunkFunction* v)
{
    Holder h;
    VU src;
    src.lo = (unsigned __int64)v;
    src.hi = h.field08;
    self->Flags = (self->Flags & ~0x10u) | 0xFu;
    self->value = src;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_ThunkFunction

// @f4 0x14219a250  Scaleform/kernel/sf_array.h:531
namespace ns_Scaleform_ArrayBase_Pop_XMLParser {
namespace Scaleform {
namespace GFx { namespace AS3 { class XMLParser { public: enum Kind { kNone }; }; } }
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH_POD {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    void Resize(size_t newSize);
    T* Data;
    size_t Size;
    SizePolicy Policy;
    void* pHeap;
};
template <class ArrayDataT>
class ArrayBase {
public:
    typedef GFx::AS3::XMLParser::Kind ValueType;
    ValueType Pop();
    ArrayDataT Data;
};
}

using namespace Scaleform;
typedef GFx::AS3::XMLParser::Kind XKind;
typedef ArrayDataDH<XKind, AllocatorDH_POD<XKind, 2>, ArrayDefaultPolicy> KindArrayData;

// src: PC_PDB_2019 0x14219a250
template <>
XKind ArrayBase<KindArrayData>::Pop() {
    XKind t = Data.Data[Data.Size - 1];
    Data.Resize(Data.Size - 1);
    return t;
}
}   // namespace ns_Scaleform_ArrayBase_Pop_XMLParser

// @f4 0x14219a580  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:429
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_PreInit {
struct UserDefined;
struct Object2;

struct UserDefined
{
    virtual void ForEachChild_GC();
    virtual void vf1();
    virtual void Finalize_GC();
    virtual void IsGlobal();
    virtual void GetName();
    virtual void GetQualifiedName();
    virtual void GetFixedMemSize();
    virtual void GetFilePtr();
    virtual void SetupSlotValues(void*, void*);
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* Scaleform_GFx_AS3_InstanceTraits_UserDefined_PreInit(UserDefined* apArg1, void* apArg2, Object2* _this)
{
    apArg1->SetupSlotValues(apArg2, _this->m10);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_PreInit

// @f4 0x14219a7a0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_SPtr_ClassTraits_Traits {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_ClassTraits_Traits(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_SPtr_ClassTraits_Traits(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_ClassTraits_Traits((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_SPtr_ClassTraits_Traits

// @f4 0x14219a800  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_XMLAttr {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_XMLAttr(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_XMLAttr(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_XMLAttr((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_XMLAttr

// @f4 0x14219a880  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Triple {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Triple(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Triple(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;
  int64_t value3;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Triple((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + (self[1] * 3 + -3) * 8);
  if (value2 != (int64_t *)0x0) {
    value3 = *val;
    *value2 = value3;
    value1 = (int *)(value3 + 0x18);
    *value1 = *value1 + 1;
    value2[1] = val[1];
    *(int *)(value2 + 2) = (int)val[2];
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Triple

// @f4 0x14219a8e0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_fl_Namespace_AllocatorDH {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Instances_fl_Namespace_AllocatorDH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Instances_fl_Namespace_AllocatorDH(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Instances_fl_Namespace_AllocatorDH((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_fl_Namespace_AllocatorDH

// @f4 0x14219a940  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_fl_XML_AllocatorDH {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Instances_fl_XML_AllocatorDH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Instances_fl_XML_AllocatorDH(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Instances_fl_XML_AllocatorDH((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_fl_XML_AllocatorDH

// @f4 0x14219a9a0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_XMLParser {
struct Object {
    uint32_t* data;
    uint64_t count;
    uint64_t capacity;
    void* allocator;
};

void Scaleform_ArrayDataBase_Reserve_XMLParser(Object* array, void* allocator, uint64_t newCapacity);

void Scaleform_ArrayBase_PushBack_XMLParser(Object* array, const uint32_t* val)
{
    uint64_t count = array->count;
    const uint32_t* valuePtr = val;
    void* allocator = array->allocator;
    uint64_t newCount = count + 1;

    if (newCount < count) {
        if (newCount < array->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_XMLParser(array, allocator, newCount);
    } else {
        if (newCount > array->capacity)
            Scaleform_ArrayDataBase_Reserve_XMLParser(array, allocator, newCount + newCount / 4);
    }

    array->count = newCount;
    array->data[newCount - 1] = *valuePtr;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_XMLParser

// @f4 0x14219aa10  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_SPtr_ClassTraits_Traits {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_ClassTraits_Traits(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_SPtr_ClassTraits_Traits(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_ClassTraits_Traits((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_SPtr_ClassTraits_Traits

// @f4 0x14219aa70  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_XMLAttr {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_XMLAttr(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_XMLAttr(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_XMLAttr((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_XMLAttr

// @f4 0x14219aad0  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_Pair_Value {
typedef uint64_t code_t(...);

struct ArrayData
{
    void *data;         // +0x0
    uint64_t size;      // +0x8
    uint64_t capacity;  // +0x10
    void *allocator;    // +0x18
};

void Scaleform_ArrayDataBase_Reserve_Pair_Value(int64_t *a1, int64_t *a2, int64_t);

void Scaleform_ArrayDataDH_PushBack_Pair_Value(ArrayData *arr, uint64_t *val)
{
    uint64_t newSize = arr->size;
    uint64_t *item = val;
    void *allocator = arr->allocator;
    newSize++;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (newSize < arr->size)
    {
        if (newSize >= (arr->capacity >> 1)) goto done;
        Scaleform_ArrayDataBase_Reserve_Pair_Value((int64_t *)arr, (int64_t *)allocator, (int64_t)newSize);
    }
    else
    {
        if (newSize <= arr->capacity) goto done;
        uint64_t growSize = (newSize >> 2) + newSize;
        Scaleform_ArrayDataBase_Reserve_Pair_Value((int64_t *)arr, (int64_t *)allocator, (int64_t)growSize);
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
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_Pair_Value

// @f4 0x14219ab50  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_Triple_double {
// Scaleform array storage (SF_Array.h): appending one element.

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
    void Release() const;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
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
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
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

namespace GFx { namespace AS3 {
class Value;
namespace Impl {
template <class T1, class T2, class T3>
struct Triple
{
    T1 First;
    T2 Second;
    T3 Third;
};
} } }

// src: PC_PDB_2019 0x14219ab50
template void ArrayDataDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, AllocatorDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::PushBack(const GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>& val);

}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_Triple_double

// @f4 0x14219abe0  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_Triple_ASString {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Triple(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_Triple(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;
  int64_t value3;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Triple((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + (self[1] * 3 + -3) * 8);
  if (value2 != (int64_t *)0x0) {
    value3 = *val;
    *value2 = value3;
    value1 = (int *)(value3 + 0x18);
    *value1 = *value1 + 1;
    value2[1] = val[1];
    *(int *)(value2 + 2) = (int)val[2];
  }
  return;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_Triple_ASString

// @f4 0x14219ac40  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_Namespace {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Instances_fl_Namespace_AllocatorDH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_Namespace(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Instances_fl_Namespace_AllocatorDH((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_Namespace

// @f4 0x14219aca0  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_XML {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Instances_fl_XML_AllocatorDH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_XML(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Instances_fl_XML_AllocatorDH((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_XML

// @f4 0x14219ad00  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_XMLParser {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace XMLParser { enum Kind {}; } } }

    template<class T, int SID>
    struct AllocatorDH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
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

        // src: PC_PDB_2019 0x14219ad00
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<GFx::AS3::XMLParser::Kind, AllocatorDH_POD<GFx::AS3::XMLParser::Kind, 2>, ArrayDefaultPolicy>::PushBack(GFx::AS3::XMLParser::Kind const& val);
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_XMLParser

// @f4 0x14219ad70  Scaleform/gfx/as3/obj/as3_obj_array.cpp:301
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_PushBack {
struct SparseArray {
    uint64_t Length;
    uint64_t ValueHLowInd;
    uint64_t ValueHHighInd;
    uint64_t unk18;
    uint64_t DefaultValue_Bonus;
    uint64_t DefaultValue_value_VNumber;
    uint64_t DefaultValue_value_VS__2;
    uint64_t ValueA_Data_Data;
    uint64_t ValueA_Data_Size;
    uint64_t ValueA_Data_Policy;
    uint64_t ValueA_Data_pHeap;
    uint64_t ValueH_mHash_pTable;
    uint64_t ValueH_mHash_pHeap;
    void PushBack(void* arg);
};

void Scaleform_ArrayDataDH_PushBack_AS3_Value(void* state);
void Scaleform_HashSetBase_Set_uint64(void* context, void* source, void** item);

void SparseArray::PushBack(void* v)
{
    void* current = (void*)Length;

    if (current == (void*)ValueA_Data_Size)
    {
        Scaleform_ArrayDataDH_PushBack_AS3_Value((char*)this + 0x38);
    }
    else
    {
        void* local[2];
        local[1] = v;
        void** item = &local[0];
        void* spare = (char*)this + 0x10;
        *(void**)spare = current;
        local[0] = spare;
        Scaleform_HashSetBase_Set_uint64((char*)this + 0x58, (void*)ValueH_mHash_pHeap, item);
    }

    Length++;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_PushBack

// @f4 0x14219adc0  Scaleform/gfx/as3/obj/as3_obj_xml.h:969
namespace ns_Scaleform_GFx_AS3_XMLParser_PushNodeKind {
struct Object;

struct LocalObject {
    uint32_t* data;
    uint64_t count;
    uint64_t capacity;
    void* allocator;
};

struct XMLParser {
    uint64_t unk00;
    uint64_t ITr;
    uint64_t Parser;
    uint64_t pCurrElem;
    uint64_t RootElements_Data_Data;
    uint64_t RootElements_Data_Size;
    uint64_t RootElements_Data_Policy;
    uint64_t RootElements_Data_pHeap;
    uint64_t Text;
    LocalObject KindStack;
    void PushNodeKind(uint32_t value);
};
void Scaleform_ArrayDataBase_Reserve_XMLParser(Object*,void*,uint64_t);

void XMLParser::PushNodeKind(uint32_t k)
{
    LocalObject* array = &KindStack;
    uint64_t count = array->count;
    void* allocator = array->allocator;
    uint64_t newCount = count + 1;
    if (newCount < count) {
        if (newCount < array->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_XMLParser((Object*)array, allocator, newCount);
    } else {
        if (newCount > array->capacity)
            Scaleform_ArrayDataBase_Reserve_XMLParser((Object*)array, allocator, newCount + newCount / 4);
    }
    array->count = newCount;
    array->data[newCount - 1] = k;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_PushNodeKind
