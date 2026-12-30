// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:4694 (VM::OutputError),
//      Src/GFx/AS3/AS3_All.cpp (unity build TU),
//      Src/GFx/AS3/AS3_Object.cpp:116 (Value::AddRefInternal), :154 (Value::AddRefWeakRef),
//      :160 (Value::ReleaseWeakRef), :174 (Value::ReleaseInternal), :471 (Multiname ctor),
//      :612 (SetFromQName), :635 (SetRTNameUnsafe), :653 (PostProcessName),
//      Src/GFx/AS3/AS3_Value.cpp:61 (Value(const ASString&)), :234 (Value::AssignUnsafe),
//      :1572 (IsQNameObject), Src/GFx/AS3/AS3_Value.h:102 (CheckResult), :250 (Value),
//      :1039 (AsString), :1511 (AddRefString), :1539 (AddRef), :1550 (Release),
//      Src/GFx/AS3/AS3_Object.h:97 (Multiname), :406 (BuiltinTraitsType), :827 (Object),
//      :981 (AddRefObject/AddRefClosure), :1113 (ExecutePropertyUnsafe),
//      Src/GFx/AS3/AS3_Traits.h:333 (Traits), Src/GFx/AS3/Obj/AS3_Obj_QName.h:58 (QName),
//      Src/GFx/AS3/AS3_FlashUI.h:27 (FlashUI), Src/GFx/AS3/Abc/AS3_Abc_Type.h:133 (SPtr),
//      Src/GFx/AS3/Abc/AS3_Abc_ConstPool.h:163 (MultinameKindBits/MultinameKind),
//      Src/GFx/AS3/AS3_GC.h:65 (RefCountBaseGC), :578 (Release), :1375 (WeakProxy), :1432 (GASRefCountBase),
//      Src/GFx/GFx_ASString.h:51 (ASStringNode), :130 (ASConstString), :279 (ASString), :668 (ASStringManager),
//      Src/Kernel/SF_MemoryHeap.h:301 (MemoryHeap), Src/Kernel/SF_Memory.h:104 (Memory, NewOverrideBase),
//      Src/Kernel/SF_SIMD_SSE.h:279 (PrefetchObj)
// src: PC_PDB_2019 0x1420bce60
#include "f4_common.h"
#include <emmintrin.h>

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned long    UInt32;
typedef unsigned short   UInt16;
typedef long             SInt32;
typedef unsigned char    UInt8;
typedef unsigned char    UByte;
typedef double           Double;

inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MemoryHeap.h:301 (MemoryHeap; Free at slot 12)
class MemoryHeap
{
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const void* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const void* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h:104 (Memory)
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void Free(void* p)
    {
        pGlobalHeap->Free(p);
    }
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h (NewOverrideBase<Stat>)
template<int Stat>
class NewOverrideBase
{
public:
    void operator delete(void* p)
    {
        Memory::Free(p);
    }
};

enum { Mem_Stat = 328 };

} // namespace Scaleform

namespace Scaleform { namespace GFx {

class ASStringManager;

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:51 (ASStringNode)
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    ASStringManager* GetManager() const { return pManager; }
    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASString;

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:130 (ASConstString)
class ASConstString : protected ASStringNodeHolder
{
public:
    enum FlagConstants
    {
        Flag_HashMask = 0x00FFFFFF
    };
    explicit ASConstString(ASStringNode* pnode)
        : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
    ASConstString(const ASConstString& other)
        : ASStringNodeHolder(other)
    {
    }
    const char* ToCStr() const { return pNode->pData; }
    unsigned GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return pNode->Size == 0; }
    bool IsNull() const;
    unsigned GetHashFlags() const { return pNode->HashFlags; }
    unsigned GetHash() const { return GetHashFlags() & Flag_HashMask; }
    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->GetManager(); }
    char operator [](unsigned index) const { return pNode->pData[index]; }
    ASStringNode* SubstringNode(int start, int end) const;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:279 (ASString)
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
    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
    bool operator == (const ASString& str) const
    {
        return pNode == str.pNode;
    }
};

inline
ASConstString::ASConstString(const ASString& other)
    : ASStringNodeHolder(other.GetNode())
{
}

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:668 (ASStringManager)
class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;

    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    ASString CreateString(const char* pstr)
    {
        return ASString(CreateStringNode(pstr));
    }
    ASString CreateConstString(const char* pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
    ASStringNode* CreateStringNode(const char* pstr);
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:841 (ASConstString::IsNull)
inline
bool ASConstString::IsNull() const { return pNode == GetManager()->GetNullStringNode(); }

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:884 (ASStringBuiltinManager)
class ASStringBuiltinManager
{
    ASStringNodeHolder Builtins[65];
    ASStringManager* pStringManager;
public:
    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
    ASString CreateString(const char* pstr) const { return pStringManager->CreateString(pstr); }
    ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
};

namespace AS3 {

typedef GFx::ASStringBuiltinManager StringManager;

class Object;
class Class;
class WeakProxy;
class Value;
class Multiname;
class VM;
namespace Instances
{
    class Function;
    class ThunkFunction;
    namespace fl
    {
        class Namespace;
        class QName;
    }
}
namespace InstanceTraits { class Traits; }
namespace ClassTraits { class Traits; }

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_ConstPool.h:163 (MultinameKindBits/MultinameKind)
namespace Abc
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
        MN_QName = MN_NS_Qualified
    };
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:406 (BuiltinTraitsType; QName == 12)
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
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName
};

struct TypeInfo
{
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

struct ThunkInfo
{
    void* Method;
    const TypeInfo** ArgType;
    const char* Name;
    const char* NamespaceName;
};

template <int Stat> class RefCountCollector;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:65 (RefCountBaseGC)
template <int Stat = 2>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    enum
    {
        Mask_State         = 0x7,
        Shift_State        = 28,
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount      = 0x03FFFFF
    };
    enum States
    {
        State_InUse = 0
    };
    void Increment() const
    {
        ++RefCount;
    }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
public:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    inline void Release() const;
private:
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    void ReleaseInternal() const;
    typedef RefCountCollector<Stat>* Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
    union
    {
        mutable RefCountCollector<Stat>* _pRCC;
        mutable UPInt pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    mutable const RefCountBaseGC* pPrev;
    mutable UInt32 RefCount;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:578 (RefCountBaseGC::Release)
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:1432 (GASRefCountBase)
class GASRefCountBase : public RefCountBaseGC<Mem_Stat>
{
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:1375 (WeakProxy)
class WeakProxy : public NewOverrideBase<Mem_Stat>
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }
private:
    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_Type.h:133 (SPtr)
template <typename T>
class SPtr
{
public:
    typedef T ObjType;
    typedef SPtr<T> SelfType;
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    SPtr(const SPtr<ObjType>& other)
        : pObject(other.pObject)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& SetPtr(ObjType* p);
    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType& operator*() const
    {
        return *pObject;
    }
    ObjType* GetPtr() const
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
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:102 (CheckResult)
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    bool operator ==(bool v) const { return Result == v; }
    bool operator !() const { return !Result; }
    CheckResult& operator =(bool v) { Result = v; return *this; }
private:
    bool Result;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.h:333 (Traits; Flags at 0x70, TraitsType at 0x78)
class Traits : public GASRefCountBase
{
public:
    enum
    {
        IsClassMask = 1 << 5
    };
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
private:
    char pad0[0x70 - 0x28];
    mutable SPInt Flags;
    BuiltinTraitsType TraitsType;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:827 (Object)
class Object : public GASRefCountBase
{
public:
    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }
    BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }
private:
    SPtr<Traits> pTraits;
    char DynAttrs[8];
    void* pUserDataHolder;
};

namespace Instances { namespace fl {

class Namespace : public GASRefCountBase
{
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_QName.h:58 (QName; LocalName at 0x40, Ns at 0x48)
class QName : public Object
{
public:
    const ASString& GetLocalName() const { return LocalName; }
    ASString LocalName;
    SPtr<Namespace> Ns;
};

} } // namespace Instances::fl

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:250 (Value)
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
        kVTableIndClosure
    };
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool                        VBool;
        SInt32                      VInt;
        UInt32                      VUInt;
        ASStringNode*               VStr;
        Object*                     VObj;
        Class*                      VClass;
        Instances::Function*        VFunct;
        const ThunkInfo*            VThunk;
        Instances::ThunkFunction*   VThunkFunct;
        Instances::fl::Namespace*   VNs;
        InstanceTraits::Traits*     ITr;
        ClassTraits::Traits*        CTr;
    };
    union V2U
    {
        Object*         VObj;
        const Traits*   pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
        VU() {}
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        double  VNumber;
        VStruct VS;
    };

    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:299 (Value copy ctor; SF_INLINE = __forceinline, SF_Types.h:388)
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }
    Value() : Flags(kUndefined)
    {
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:61 (Value(const ASString&))
    Value(const ASString& v)
        : Flags(kString)
        , value(v.GetNode())
    {
        if (v.IsNull())
        {
            value = (ASStringNode*)NULL;
            SetKind(kObject);
        }
        else
            AddRefString();
    }
    ~Value()
    {
        Release();
    }
    Value& operator =(const Value& other) { Assign(other); return *this; }
    Value& operator =(const ASString& v) { Assign(v); return *this; }
    void Assign(const Value& other);
    void Assign(const ASString& v);
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:234 (AssignUnsafe), Src/Kernel/SF_SIMD_SSE.h:279 (PrefetchObj)
    void AssignUnsafe(const Value& other)
    {
        if (&other != this)
        {
            _mm_prefetch((const char*)&other, _MM_HINT_T1);
            memcpy(this, &other, sizeof(Value));
            AddRef();
        }
    }
    Object* GetObject() const { return value.VS._1.VObj; }
    ASString AsString() const { return ASString(value.VS._1.VStr); }
    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == NULL;
    }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    CheckResult Convert2String(ASString& result) const;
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
    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }
    void AddRefClosure() const
    {
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
    }
    void AddRefInternal() const;
    void AddRefWeakRef() const
    {
        Bonus.pWeakProxy->AddRef();
    }
    void ReleaseInternal();
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();
        Bonus.pWeakProxy = NULL;
        value.VS._1.VObj = NULL;
        value.VS._2.VObj = NULL;
        SetWeakRef(false);
        SetKind(kUndefined);
    }
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
    void SetWeakRef(bool v = true)
    {
        Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
    }
    UInt32 Flags;
    Extra Bonus;
    VU value;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:1572 (IsQNameObject)
inline
bool IsQNameObject(const Value& v)
{
    bool result = false;

    if (v.IsObject() && v.GetObject())
    {
        Traits& tr = v.GetObject()->GetTraits();

        if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits())
            result = true;
    }

    return result;
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:97 (Multiname)
class Multiname
{
public:
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:471 (Multiname ctor)
    Multiname(Instances::fl::Namespace& ns, const Value& name)
        : Kind(Abc::MN_QName)
        , Obj(&ns)
    {
        SetRTNameUnsafe(name);
    }
    void SetAttr(bool flag = true)
    {
        Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:635 (SetRTNameUnsafe)
    void SetRTNameUnsafe(const Value& nameVal)
    {
        if (IsQNameObject(nameVal))
            SetFromQName(nameVal);
        else
        {
            Name.AssignUnsafe(nameVal);
            PostProcessName(false);
        }
    }
private:
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:612 (SetFromQName)
    void SetFromQName(const Value& nameVal)
    {
        Instances::fl::QName* qn = static_cast<Instances::fl::QName*>(nameVal.GetObject());

        Name = qn->GetLocalName();
        PostProcessName(true);
        Obj = qn->Ns.GetPtr();
        Kind = static_cast<Abc::MultinameKind>(Kind & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi);
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:653 (PostProcessName)
    void PostProcessName(const bool fromQName)
    {
        if (Name.IsString() && !fromQName)
        {
            const ASString name = Name.AsString();

            if (!name.IsEmpty() && name[0] == '@')
            {
                SetAttr();
                Name = name.Substring(1, name.GetSize());
            }
        }
    }
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_FlashUI.h:27 (FlashUI; Output at slot 1)
class FlashUI
{
public:
    enum OutputMessageType
    {
        Output_Message,
        Output_Error,
        Output_Warning,
        Output_Action
    };
    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* msg) = 0;
    virtual bool OnOpCode(int offset) = 0;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h (VM; StringManagerRef at 0x10, UI at 0x20, PublicNamespace at 0x1a8)
class VM
{
public:
    virtual ~VM();
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
    void OutputError(const Value& e);
private:
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* pASRefCountCollector;
    FlashUI& UI;
    char pad[0x1a8 - 0x28];
    SPtr<Instances::fl::Namespace> PublicNamespace;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:1113 (ExecutePropertyUnsafe)
CheckResult ExecutePropertyUnsafe(VM& vm, const Multiname& prop_name, const Value& _this, Value& result, unsigned argc, const Value* argv);

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:4694
void VM::OutputError(const Value& e)
{
    Value r;
    StringManager& sm = GetStringManager();
    ASString errorString = sm.CreateEmptyString();

    const Multiname prop_name(GetPublicNamespace(), GetStringManager().CreateConstString("getStackTrace"));
    if (!e.IsNullOrUndefined() && AS3::ExecutePropertyUnsafe(*this, prop_name, e, r, 0, NULL))
    {
        if (!r.Convert2String(errorString))
            return;
    }

    if (e.IsNullOrUndefined() || errorString.IsEmpty())
    {
        if (!e.Convert2String(errorString))
            return;
    }

    UI.Output(FlashUI::Output_Error, errorString.ToCStr());
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:116
// @f4-second-body 0x14207dae0
void Value::AddRefInternal() const
{
    KindType k = GetKind();
    switch (k)
    {
    case kString:
        AddRefString();
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
    case kNamespace:
        AddRefObject();
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        AddRefClosure();
        break;
    default:
        break;
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:174
// @f4-second-body 0x1420c6890
void Value::ReleaseInternal()
{
    const Value::KindType kind = GetKind();
    switch (kind)
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* ns = value.VS._1.VNs;

            if ((UPInt)ns & 1)
                value.VS._1.VNs = (Instances::fl::Namespace*)((UPInt)ns - 1);
            else if (ns)
                ns->Release();
        }
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
        {
            Object* obj = value.VS._1.VObj;

            if ((UPInt)obj & 1)
                value.VS._1.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* obj = value.VS._2.VObj;

            if ((UPInt)obj & 1)
                value.VS._2.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }
        break;
    default:
        break;
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:246
// @f4-second-body 0x1420810c0
void Value::Assign(const ASString& v)
{
    Release();
    if (v.IsNull())
    {
        value = (ASStringNode*)NULL;
        SetKind(kObject);
    }
    else
    {
        SetKind(kString);
        value = v.GetNode();
        AddRefString();
    }
}

} } } // namespace Scaleform::GFx::AS3
