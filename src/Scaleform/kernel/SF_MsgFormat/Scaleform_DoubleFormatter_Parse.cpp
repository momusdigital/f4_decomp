// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421b8db0
#include <windows.h>
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform { namespace Alg {
template <typename T> inline int     IRound(const T a)
    { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
template <typename T>   inline const T PMin(const T a, const T b)
{
    typedef char assertion_failed___FILE___74[2*!!(sizeof(T) == sizeof(UPInt))-1] ;;
    return (a < b) ? a : b;
}
}}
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
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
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
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    void  MemReport(class StringBuffer& buffer, MemReportType detailed, bool xmlFormat = false);
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall Alloc(UPInt size, UPInt align)                          { return Scaleform_Memory_pGlobalHeap->Alloc(size, align); }
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size, UPInt align)                          { return heap->Alloc(size, align); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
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
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
inline int __cdecl SFstrncmp(const char* ws1, const char* ws2, UPInt size)
{
    return strncmp(ws1, ws2, size);
}
}
namespace Scaleform {
class String
{
public:
    struct InitStruct
    {
        virtual ~InitStruct() ;
    };
};
class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const StringDataPtr& p)
        : pStr(p.pStr), Size(p.Size) {}
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}
public:
    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
    bool        IsEmpty() const { return GetSize() == 0; }
    StringDataPtr  GetTrimLeft(UPInt size) const
    {
        size = Alg::PMin(GetSize(), size);
        return StringDataPtr(ToCStr() + size, GetSize() - size);
    }
    StringDataPtr GetNextToken(char separator = ':') const;
    StringDataPtr& TrimLeft(UPInt size)
    {
        size = Alg::PMin(GetSize(), size);
        pStr += size;
        Size -= size;
        return *this;
    }
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    HashSetBase() : pTable(0)                       {   }
private:
    struct TableType
    {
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
public:
    Container   mHash;
};
}
namespace Scaleform {
struct MemPoolImmediateFree
{
    void* Alloc(UPInt nbytes, UPInt align)
    {
        return pHeap ? Memory::AllocInHeap(pHeap, nbytes, align) : Memory::Alloc(nbytes, align);
    }
private:
    MemoryHeap*    pHeap;
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
public:
    void* Alloc(UPInt nbytes)
    {
        void* tmpBuffPtr = 0;
        if (nbytes <= BuffSize)
        {
            tmpBuffPtr = BuffPtr;
            BuffPtr = AlignMem(BuffPtr + nbytes);
            const UPInt curSize = BuffPtr - Buff;
            BuffSize = buff_max_size > curSize ? buff_max_size - curSize : 0;
        } else
        {
            tmpBuffPtr = AFP::Alloc(nbytes, align);
        }
        return tmpBuffPtr;
    }
private:
    static
    char* AlignMem(char* offset)
    {
        return reinterpret_cast<char*>(A + ((reinterpret_cast<UPInt>(offset) - 1) & ~(A - 1)));
    }
private:
    enum { buff_max_size = N, align = A };
    char  Buff[buff_max_size];
    char* BuffPtr;
    UPInt BuffSize;
};
}
template <Scaleform::UPInt N, Scaleform::UPInt A>
inline
void* operator new (Scaleform::UPInt nbytes, Scaleform::StackMemPool<N, A>& pool)
{
    return pool.Alloc(nbytes);
}
template <Scaleform::UPInt N, Scaleform::UPInt A>
inline
void operator delete (void* p, Scaleform::StackMemPool<N, A>& pool);
namespace Scaleform {
class MsgFormat;
class FmtResource
{
public:
    struct TAttrs
    {
    };
public:
    virtual unsigned Reflect(const TAttrs*& attrs) const;
};
class Formatter : public FmtResource
{
public:
    Formatter(MsgFormat& f)
    : pParentFmt(&f)
    , IsConverted(false)
    {
    }
    virtual ~Formatter();
public:
    virtual void Parse(const StringDataPtr& str);
protected:
    MsgFormat& GetParent()
    {
        return *pParentFmt;
    }
private:
    MsgFormat*  pParentFmt;
    bool        IsConverted;
};
class NumericBase
{
public:
    void    SetSeparatorChar(char sep = ',')
    {
        SeparatorChar = sep;
    }
    void    SetBigLetters(bool flag = true)
    {
        BigLetters = flag;
    }
protected:
    void    ReadPrintFormat(StringDataPtr token);
protected:
    unsigned Precision:5;
    char     PrefixChar:7;
    char     SeparatorChar:7;
    bool     ShowSign:1;
    bool     BigLetters:1;
    char*    ValueStr;
};
class DoubleFormatter : public Formatter, public NumericBase, public String::InitStruct
{
public:
    enum PresentationType { FmtDecimal, FmtScientific, FmtSignificant };
public:
    virtual void        Parse(const StringDataPtr& str);
public:
    DoubleFormatter& SetSeparatorChar(char sep = ',')
    {
        NumericBase::SetSeparatorChar(sep);
        return *this;
    }
    DoubleFormatter& SetBigLetters(bool flag = true)
    {
        NumericBase::SetBigLetters(flag);
        return *this;
    }
private:
    PresentationType    Type;
    const double        Value;
};
class ResouceProvider;
class ResourceFormatter : public Formatter
{
public:
    class ValueType
    {
    public:
        explicit ValueType(int rc);
    private:
        union ResourceType
        {
            const char*         RStr;
            UPInt               RLong;
        };
        ResourceType            Resource;
        const bool              IsString;
        const ResouceProvider*  RC_Provider;
    };
};
class FormatterFactory
{
public:
    virtual ~FormatterFactory() ;
public:
    struct Args
    {
        Args(MsgFormat&f, const StringDataPtr& n, const ResourceFormatter::ValueType& v)
            : Fmt(f), Name(n), Value(v)
        {
        }
        MsgFormat&                             Fmt;
        const StringDataPtr&                   Name;
        const ResourceFormatter::ValueType&    Value;
    };
public:
    virtual Formatter* MakeFormatter(const Args& args) const = 0;
};
class LocaleProvider : public FormatterFactory
{
};
class MsgFormat : String::InitStruct
{
public:
    class Sink
    {
    private:
        enum DataType {tStr, tStrBuffer, tDataPtr};
        struct StrDataType
        {
            const char*     pStr;
            UPInt           Size;
        };
        union SinkDataType
        {
        public:
            SinkDataType(String& str)
                : pStr(&str)
            {
            }
            SinkDataType(StringBuffer& buffer)
                : pStrBuffer(&buffer)
            {
            }
            SinkDataType(const StringDataPtr& strData)
            {
                DataPtr.pStr = strData.ToCStr();
                DataPtr.Size = strData.GetSize();
            }
        public:
            String*         pStr;
            StringBuffer*   pStrBuffer;
            StrDataType     DataPtr;
        };
        DataType            Type;
        SinkDataType        SinkData;
    };
public:
    ~MsgFormat();
public:
    typedef StackMemPool<> MemoryPoolType;
    bool ReplaceFormatter(Formatter* oldf, Formatter* newf, bool allocated);
    const LocaleProvider* GetLocaleProvider() const
    {
        return pLocaleProvider;
    }
    MemoryPoolType& GetMemoryPool()
    {
        return MemPool;
    }
private:
    enum ERecType {eStrType, eParamStrType, eFmtType};
    struct str_ptr
    {
    };
    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool            Allocated;
    };
    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };
    class fmt_record
    {
    public:
        ERecType GetType() const;
        const fmt_value& GetValue() const;
    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };
private:
    template <typename T, UPInt SS = 8, class DA = Array<T> >
    class StackArray
    {
    public:
        typedef T       ValueType;
    public:
        UPInt GetSize() const ;
        ValueType& operator [] (UPInt index);
    private:
        UPInt   Size;
        DA      DynamicArray;
        char    StaticArray[SS * sizeof(T)];
    };
private:
    typedef StackArray<fmt_record, 16, ArrayPOD<fmt_record> > DataType;
    UInt8                   EscapeChar;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
    const Sink              Result;
    DataType                Data;
    MemoryPoolType          MemPool;
};
}
namespace Scaleform {
class SwitchFormatter : public Formatter
{
public:
    class ValueType
    {
    public:
        ValueType(int value) : Value(value) {}
        int  GetValue() const { return Value; }
        operator int () const { return GetValue(); }
    private:
        int     Value;
    };
public:
    SwitchFormatter(MsgFormat& f, const ValueType& v);
private:
    int                      Value;
    Hash<int, StringDataPtr> StringSet;
    StringDataPtr            StrValue;
    StringDataPtr            DefaultStrValue;
};
SwitchFormatter::SwitchFormatter(MsgFormat& f, const ValueType& v)
: Formatter(f), Value(v)
{
}
void DoubleFormatter::Parse(const StringDataPtr& str)
{
    StringDataPtr tmp_str = str;
    StringDataPtr token;
    Formatter* impl_ptr = 0;
    while (!tmp_str.IsEmpty())
    {
        token = tmp_str.GetNextToken();
        const char* s = token.ToCStr();
        if (!s || token.IsEmpty())
            return;
        tmp_str.TrimLeft(token.GetSize() + 1);
        if (isdigit(s[0]))
        {
            ReadPrintFormat(token);
            continue;
        }
        switch (s[0])
        {
        case '-':
        case '+':
        case ' ':
        case '#':
        case '.':
            ReadPrintFormat(token);
            break;
        case 'f':
            Type = FmtDecimal;
            ReadPrintFormat(tmp_str.GetNextToken());
            break;
        case 'e':
            SetBigLetters(false);
        case 'E':
            Type = FmtScientific;
            ReadPrintFormat(tmp_str.GetNextToken());
            break;
        case 'g':
            SetBigLetters(false);
        case 'G':
            Type = FmtSignificant;
            ReadPrintFormat(tmp_str.GetNextToken());
            break;
        case 's':
            if (s[1] == 'w')
            {
                impl_ptr = new (GetParent().GetMemoryPool()) SwitchFormatter(GetParent(), Alg::IRound(Value));
                tmp_str.TrimLeft(tmp_str.GetSize());
            } else if (SFstrncmp(s, "sep", 3) == 0)
            {
                StringDataPtr sep_token = tmp_str.GetNextToken();
                if (!sep_token.IsEmpty())
                    SetSeparatorChar(*sep_token.ToCStr());
            }
            break;
        default:
            if (GetParent().GetLocaleProvider())
            {
                FormatterFactory::Args args(GetParent(), tmp_str, ResourceFormatter::ValueType(Alg::IRound(Value)));
                impl_ptr = GetParent().GetLocaleProvider()->MakeFormatter(args);
            }
        }
    }
    if (impl_ptr)
    {
        StringDataPtr impl_param_str = str.GetTrimLeft(token.GetSize() + 1);
        if (!impl_param_str.IsEmpty())
            impl_ptr->Parse(impl_param_str);
        if (!GetParent().ReplaceFormatter(this, impl_ptr, true))
            ((void)0);
    }
}
ResourceFormatter::ValueType::ValueType(int rc)
: IsString(true)
, RC_Provider(0)
{
    Resource.RStr = reinterpret_cast<const char*>(rc);
}
}
