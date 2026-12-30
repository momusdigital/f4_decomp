// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_Read.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421b1d40
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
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
template<class T>
class ConstructorPOD
{
public:
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
    static void DestructArray(T*, UPInt) {}
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt GetCapacity()    const      { return Capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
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
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Reserve(UPInt newCapacity)
    {
        BaseType::Reserve(this, newCapacity);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    Reserve(UPInt newCapacity)
    {
        if (newCapacity > Data.GetCapacity())
            Data.Reserve(newCapacity);
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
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
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Abc
{
    typedef SInt32 SInd;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
enum AbcKind {
    AbcKind_unused              = 0x00,
    AbcKind_Utf8                = 0x01,
    AbcKind_Int                 = 0x03,
    AbcKind_UInt                = 0x04,
    AbcKind_PrivateNs           = 0x05,
    AbcKind_Double              = 0x06,
    AbcKind_Qname               = 0x07,
    AbcKind_Namespace           = 0x08,
    AbcKind_Multiname           = 0x09,
    AbcKind_False               = 0x0A,
    AbcKind_True                = 0x0B,
    AbcKind_Null                = 0x0C,
    AbcKind_QnameA              = 0x0D,
    AbcKind_MultinameA          = 0x0E,
    AbcKind_RTQname             = 0x0F,
    AbcKind_RTQnameA            = 0x10,
    AbcKind_RTQnameL            = 0x11,
    AbcKind_RTQnameLA           = 0x12,
    AbcKind_NamespaceSet        = 0x15,
    AbcKind_PackageNamespace    = 0x16,
    AbcKind_PackageInternalNs   = 0x17,
    AbcKind_ProtectedNamespace  = 0x18,
    AbcKind_ExplicitNamespace   = 0x19,
    AbcKind_StaticProtectedNs   = 0x1A,
    AbcKind_MultinameL          = 0x1B,
    AbcKind_MultinameLA         = 0x1C,
    AbcKind_TypeName            = 0x1D
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
template <typename T>
inline
int Read8(const T*& cp)
{
    return static_cast<int>(*cp++);
}
template <typename T>
inline
int ReadU30(const T*& cp);
enum ValueKind
{
    CONSTANT_Undefined = AbcKind_unused,
    CONSTANT_Utf8 = AbcKind_Utf8,
    CONSTANT_Int = AbcKind_Int,
    CONSTANT_UInt = AbcKind_UInt,
    CONSTANT_Double = AbcKind_Double,
    CONSTANT_Namespace = AbcKind_Namespace,
    CONSTANT_True = AbcKind_True,
    CONSTANT_False = AbcKind_False,
    CONSTANT_Null = AbcKind_Null,
    CONSTANT_PackageNamespace = AbcKind_PackageNamespace,
    CONSTANT_PackageInternalNs = AbcKind_PackageInternalNs,
    CONSTANT_ProtectedNamespace = AbcKind_ProtectedNamespace,
    CONSTANT_ExplicitNamespace = AbcKind_ExplicitNamespace,
    CONSTANT_StaticProtectedNs = AbcKind_StaticProtectedNs,
    CONSTANT_PrivateNs = AbcKind_PrivateNs
};
class MethodInfo;
class ValueDetail
{
    friend bool Read(const UInt8*& ptr, MethodInfo& obj);
private:
    UInt8   Kind;
    SInd    ValueIndex;
};
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    enum Flag
    {
        fNEED_ARGUMENTS = 0x01,
        fNEED_ACTIVATION = 0x02,
        fNEED_REST = 0x04,
        fHAS_OPTIONAL = 0x08,
        fSET_DXNS = 0x40,
        fHAS_PARAM_NAMES = 0x80
    };
    static bool HasOptionalParams(UInt8 flags)
    {
        return (flags & fHAS_OPTIONAL) != 0;
    }
    static bool HasParamNames(UInt8 flags)
    {
        return (flags & fHAS_PARAM_NAMES) != 0;
    }
public:
    bool HasOptionalParams() const
    {
        return HasOptionalParams(Flags);
    }
    bool HasParamNames() const
    {
        return HasParamNames(Flags);
    }
public:
    UInt8                   Flags;
    SInd                    RetTypeInd;
    SInd                    MethodBodyInfoInd;
    ArrayLH_POD<unsigned, StatMV_VM_AbcFile_Mem>   ParamTypes;
    ArrayLH<ValueDetail, StatMV_VM_AbcFile_Mem>    OptionalParams;
    ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem>       ParamNames;
};
inline
bool Read8(const UInt8*& ptr, UInt8& v)
{
    v = static_cast<UInt8>(Abc::Read8(ptr));
    return true;
}
inline
bool Read(const UInt8*& ptr, SInt32& v)
{
    v = ReadU30(ptr);
    return true;
}
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
bool Read(const UInt8*& ptr, MethodInfo& obj)
{
    bool result = true;
    SInt32 param_count = 0;
    result = result &&
        Read(ptr, param_count) &&
        Read(ptr, obj.RetTypeInd);
    result = result && (obj.RetTypeInd >= 0);
    if (!result)
        return result;
    obj.ParamTypes.Reserve(param_count);
    for (int i = 0; i < param_count; ++i)
        obj.ParamTypes.PushBack(ReadU30(ptr));
    SInt32 name_ind;
    result = result &&
        Read(ptr, name_ind) &&
        Read8(ptr, obj.Flags);
    if (!result)
        return result;
    if (obj.HasOptionalParams())
    {
        SInt32 count = 0;
        result = result && Read(ptr, count);
        obj.OptionalParams.Reserve(count);
        for (int i = 0; result && (i < count); ++i)
        {
            ValueDetail detail;
            // Q14: inlined body of Scaleform::GFx::AS3::Abc::Read(const UInt8*&, ValueDetail&) (AS3_Abc_Read.cpp:337)
            bool ok = true;
            UInt8 kind = 0;
            ok = ok &&
                Read(ptr, detail.ValueIndex) &&
                Read8(ptr, kind);
            ok = ok && (detail.ValueIndex >= 0);
            detail.Kind = static_cast<ValueKind>(kind);
            result = result && ok;
            if (!result)
                return result;
            obj.OptionalParams.PushBack(detail);
        }
    }
    if (obj.HasParamNames())
    {
        obj.ParamNames.Reserve(param_count);
        for (int i = 0; i < param_count; ++i)
        {
            SInd ind = 0;
            result = result && Read(ptr, ind);
            if (result)
                obj.ParamNames.PushBack(ind);
            else
                break;
        }
    }
    return result;
}
}}}}
