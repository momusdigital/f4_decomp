// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp:1707, MsgFormat::FormatF
#include <stdarg.h>
#include <stddef.h>
#include <string.h>

namespace Scaleform {

typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UInt64;
typedef unsigned __int64    UPInt;
typedef __int64             SPInt;
typedef __int64             SInt64;

class AllocInfo;

// src: Kernel/SF_MemoryHeap.h:84 (MemoryHeap; Alloc(size, align) is the 10th virtual)
class MemoryHeap
{
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* Alloc(UPInt size, UPInt align, AllocInfo* info = 0);
    virtual void  Free(void* p);
};

} // Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // src: Scaleform::Memory::pGlobalHeap, Kernel/SF_Memory.h:107

namespace Scaleform {

// src: Kernel/SF_Memory.h:124 (Memory::Alloc(size, align))
// src: Kernel/SF_Memory.h:137 (Memory::AllocInHeap(heap, size, align))
class Memory
{
public:
    static void* Alloc(UPInt size, UPInt align) { return Scaleform_Memory_pGlobalHeap->Alloc(size, align, 0); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, UPInt align) { return heap->Alloc(size, align, 0); }
    static void  Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

// src: Kernel/SF_Std.h:137
inline UPInt SFstrlen(const char* str) { return strlen(str); }

// src: Kernel/SF_Alg.h (Alg::PMin)
namespace Alg {
template <typename T>
inline T PMin(T a, T b) { return a < b ? a : b; }
}

// src: Kernel/SF_String.h:162
class String
{
public:
    struct InitStruct
    {
        virtual ~InitStruct() { }
        virtual void InitString(char* pbuffer, UPInt size) const = 0;
    };
};

class StringBuffer;
class LocaleProvider;
class MsgFormat;

// src: Kernel/SF_String.h:617
class StringDataPtr
{
public:
    StringDataPtr() : pStr(NULL), Size(0) { }
    StringDataPtr(const StringDataPtr& p) : pStr(p.pStr), Size(p.Size) { }
    StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) { }
    StringDataPtr(const char* pstr) : pStr(pstr), Size((pstr != NULL) ? SFstrlen(pstr) : 0) { }

public:
    char        operator [] (UPInt index) const { return pStr[index]; }

    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
    bool        IsEmpty() const { return GetSize() == 0; }

    SPInt       FindChar(char c, UPInt init_ind = 0) const
    {
        for (UPInt i = init_ind; i < GetSize(); ++i)
            if (pStr[i] == c)
                return static_cast<SPInt>(i);

        return -1;
    }

    StringDataPtr GetTrimRight(UPInt size) const
    {
        size = Alg::PMin(GetSize(), size);
        return StringDataPtr(ToCStr(), GetSize() - size);
    }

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

// src: Kernel/SF_MsgFormat.h:49
class FmtResource
{
public:
    virtual ~FmtResource() { };

public:
    struct TAttrs
    {
        TAttrs() : Num(0), Attrs(NULL) { }

        unsigned Num;
        UPInt*   Attrs;
    };

public:
    virtual unsigned Reflect(const TAttrs*& attrs) const;
};

// src: Kernel/SF_MsgFormat.h:75
class Formatter : public FmtResource
{
public:
    enum requirement_t
    {
        rtNone = 0,
        rtPrevStr = 1,
        rtPrevStrSS = 2,
        rtNextStr = 4,
        rtParent = 8
    };
    typedef UInt8 requirements_t;

    enum ParentRef
    {
        prNone,
        prPrev,
        prNext,
        prPos
    };

public:
    Formatter()
        : pParentFmt(NULL)
        , IsConverted(false)
    {
    }
    Formatter(MsgFormat& f)
        : pParentFmt(&f)
        , IsConverted(false)
    {
    }
    virtual ~Formatter();

public:
    virtual void Parse(const StringDataPtr& str);
    virtual void Convert() = 0;
    virtual StringDataPtr GetResult() const = 0;
    virtual UPInt GetSize() const = 0;
    virtual requirements_t GetRequirements() const;

public:
    virtual void SetPrevStr(const StringDataPtr& ptr);
    virtual StringDataPtr GetPrevStr() const;

    virtual void SetNextStr(const StringDataPtr& ptr);
    virtual StringDataPtr GetNextStr() const;

    virtual ParentRef GetParentRef() const;
    virtual unsigned char GetParentPos() const;
    virtual void SetParent(const FmtResource&);

protected:
    virtual void SetParentRef(ParentRef);
    virtual void SetParentPos(unsigned char);

private:
    MsgFormat*  pParentFmt;
    bool        IsConverted;
};

// src: Kernel/SF_MsgFormat.h:186
class StrFormatter : public Formatter
{
public:
    StrFormatter(const char* v);

public:
    virtual void        Parse(const StringDataPtr& str);
    virtual void        Convert();
    virtual StringDataPtr GetResult() const;
    virtual UPInt       GetSize() const;

private:
    const StringDataPtr    Value;
};

// src: Kernel/SF_MsgFormat.h:378
class NumericBase
{
public:
    NumericBase();

public:
    char*   ToCStr() const { return ValueStr; }

public:
    void    SetPrecision(unsigned prec = 1)
    {
        Precision = prec;
    }
    void    SetShowSign(bool flag = true)
    {
        ShowSign = flag;
    }
    void    SetBigLetters(bool flag = true)
    {
        BigLetters = flag;
    }

protected:
    unsigned Precision:5;
    unsigned Width:5;
    char     PrefixChar:7;
    char     SeparatorChar:7;
    bool     ShowSign:1;
    bool     BigLetters:1;
    bool     BlankPrefix:1;
    bool     AlignLeft:1;
    bool     SharpSign:1;

    char*    ValueStr;
};

// src: Kernel/SF_MsgFormat.h:464
class LongFormatter : public Formatter, public NumericBase, public String::InitStruct
{
public:
    LongFormatter(int v);
    LongFormatter(unsigned int v);
    LongFormatter(SInt64 v);
    LongFormatter(UInt64 v);

public:
    virtual void        Parse(const StringDataPtr& str);
    virtual void        Convert();
    virtual StringDataPtr GetResult() const;
    virtual UPInt       GetSize() const;
    virtual void        InitString(char* pbuffer, UPInt size) const;

public:
    LongFormatter& SetBase(unsigned base)
    {
        Base = base;
        return *this;
    }
    LongFormatter& SetBigLetters(bool flag = true)
    {
        NumericBase::SetBigLetters(flag);
        return *this;
    }

private:
    unsigned        Base:5;
    const bool      SignedValue:1;
    bool            IsLongLong:1;

    const SInt64    Value;
    char            Buff[29];
};

// src: Kernel/SF_MsgFormat.h:635
class DoubleFormatter : public Formatter, public NumericBase, public String::InitStruct
{
public:
    enum PresentationType { FmtDecimal, FmtScientific, FmtSignificant };

public:
    DoubleFormatter(double v)
    : Type(FmtDecimal)
    , Value(v)
    , Len(0)
    {
        ValueStr = (Buff + sizeof(Buff) - 1);
        Buff[sizeof(Buff) - 1] = '\0';

        SetPrecision(6);
    }

public:
    virtual void        Parse(const StringDataPtr& str);
    virtual void        Convert();
    virtual StringDataPtr GetResult() const;
    virtual UPInt       GetSize() const;
    virtual void        InitString(char* pbuffer, UPInt size) const;

public:
    DoubleFormatter& SetType(PresentationType ptype)
    {
        Type = ptype;
        return *this;
    }
    DoubleFormatter& SetPrecision(unsigned prec = 1)
    {
        NumericBase::SetPrecision(prec);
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
    UPInt               Len;

    char                Buff[347 + 1];
};

} // Scaleform

namespace Scaleform {

// src: Kernel/SF_Allocator.h:261
template<class T>
class ConstructorPOD
{
public:
    static void Construct(void* p, const T& source)
    {
        *(T*)p = source;
    }
    static void DestructArray(T*, UPInt) { }
    static bool IsMovable() { return true; }
};

// src: Kernel/SF_Allocator.h (AllocatorBaseGH)
template<int SID>
struct AllocatorBaseGH
{
    enum { StatId = SID };
};

// src: Kernel/SF_Allocator.h:461
template<class T, int SID = 2>
struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> { };

template<class T, int SID = 2> struct AllocatorGH;

// src: Kernel/SF_Array.h:32
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) { }
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) { }

    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }

    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// src: Kernel/SF_Array.h:84
template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     SelfType;

    ArrayDataBase()
        : Data(0), Size(0), Policy() { }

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

// src: Kernel/SF_Array.h:208
template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    typedef ArrayData    <T, Allocator, SizePolicy>     SelfType;

    ArrayData()
        : BaseType() { }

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

// src: Kernel/SF_Array.h:420
template<class ArrayDataType>
class ArrayBase
{
public:
    typedef typename ArrayDataType::ValueType       ValueType;
    typedef typename ArrayDataType::AllocatorType   AllocatorType;
    typedef typename ArrayDataType::SizePolicyType  SizePolicyType;
    typedef ArrayBase<ArrayDataType>                SelfType;

    ArrayBase()
        : Data() { }

    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }

    ArrayDataType Data;
};

// src: Kernel/SF_Array.h:816
template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >
{
public:
    typedef T                                                               ValueType;
    typedef AllocatorGH<T, SID>                                             AllocatorType;
    typedef SizePolicy                                                      SizePolicyType;
    typedef ArrayPOD<T, SID, SizePolicy>                                    SelfType;
    typedef ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >   BaseType;

    ArrayPOD() : BaseType() { }
};

} // Scaleform

namespace Scaleform {

// src: Kernel/SF_StackMemPool.h:35
struct MemPoolImmediateFree
{
    MemPoolImmediateFree(MemoryHeap* pheap) : pHeap(pheap) { }

    void* Alloc(UPInt nbytes, UPInt align)
    {
        return pHeap ? Memory::AllocInHeap(pHeap, nbytes, align) : Memory::Alloc(nbytes, align);
    }
    void Free(void* p)
    {
        Memory::Free(p);
    }

private:
    MemoryHeap*    pHeap;
};

// src: Kernel/SF_StackMemPool.h:82
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
public:
    StackMemPool(MemoryHeap* pheap = NULL)
        : AFP(pheap), BuffPtr(AlignMem(Buff)), BuffSize(buff_max_size - (BuffPtr - Buff))
    {
    }

public:
    void* Alloc(UPInt nbytes)
    {
        void* tmpBuffPtr = NULL;

        if (nbytes <= BuffSize)
        {
            tmpBuffPtr = BuffPtr;

            BuffPtr = AlignMem(BuffPtr + nbytes);
            const UPInt curSize = BuffPtr - Buff;
            BuffSize = buff_max_size > curSize ? buff_max_size - curSize : 0;
        }
        else
        {
            tmpBuffPtr = AFP::Alloc(nbytes, align);
        }

        return tmpBuffPtr;
    }
    void Free(void* p)
    {
        if (!(p >= Buff && p < Buff + buff_max_size))
        {
            AFP::Free(p);
        }
    }

private:
    static char* AlignMem(char* offset)
    {
        return reinterpret_cast<char*>(A + ((reinterpret_cast<UPInt>(offset) - 1) & ~(A - 1)));
    }

private:
    enum { buff_max_size = N, align = A };

    char  Buff[buff_max_size];
    char* BuffPtr;
    UPInt BuffSize;
};

} // Scaleform

// src: Kernel/SF_StackMemPool.h (placement new for StackMemPool, at global scope)
template <Scaleform::UPInt N, Scaleform::UPInt A>
inline void* operator new (Scaleform::UPInt nbytes, Scaleform::StackMemPool<N, A>& pool)
{
    return pool.Alloc(nbytes);
}

template <Scaleform::UPInt N, Scaleform::UPInt A>
inline void operator delete (void* p, Scaleform::StackMemPool<N, A>& pool)
{
    pool.Free(p);
}

namespace Scaleform {

// src: Kernel/SF_MsgFormat.cpp:229
StrFormatter::StrFormatter(const char* v)
    : Value(v)
{
}

// src: Kernel/SF_MsgFormat.cpp:418
NumericBase::NumericBase()
    : Precision(1)
    , Width(1)
    , PrefixChar(' ')
    , SeparatorChar('\0')
    , ShowSign(false)
    , BigLetters(true)
    , BlankPrefix(false)
    , AlignLeft(false)
    , SharpSign(false)
    , ValueStr(NULL)
{
}

// src: Kernel/SF_MsgFormat.cpp:605
LongFormatter::LongFormatter(int v)
    : Base(10)
    , SignedValue(true)
    , IsLongLong(false)
    , Value(v)
{
    ValueStr = (Buff + sizeof(Buff) - 1);
    Buff[sizeof(Buff) - 1] = '\0';
}

// src: Kernel/SF_MsgFormat.cpp:615
LongFormatter::LongFormatter(unsigned int v)
    : Base(10)
    , SignedValue(false)
    , IsLongLong(false)
    , Value(v)
{
    ValueStr = (Buff + sizeof(Buff) - 1);
    Buff[sizeof(Buff) - 1] = '\0';
}

// src: Kernel/SF_MsgFormat.cpp:646
LongFormatter::LongFormatter(SInt64 v)
    : Base(10)
    , SignedValue(true)
    , IsLongLong(true)
    , Value(v)
{
    ValueStr = (Buff + sizeof(Buff) - 1);
    Buff[sizeof(Buff) - 1] = '\0';
}

// src: Kernel/SF_MsgFormat.cpp:656
LongFormatter::LongFormatter(UInt64 v)
    : Base(10)
    , SignedValue(false)
    , IsLongLong(true)
    , Value(v)
{
    ValueStr = (Buff + sizeof(Buff) - 1);
    Buff[sizeof(Buff) - 1] = '\0';
}

} // Scaleform

namespace Scaleform {

// src: Kernel/SF_MsgFormat.h:909
class MsgFormat : String::InitStruct
{
public:
    class Sink
    {
    private:
        enum DataType { tStr, tStrBuffer, tDataPtr };

        struct StrDataType
        {
            const char*     pStr;
            UPInt           Size;
        };

        union SinkDataType
        {
            String*         pStr;
            StringBuffer*   pStrBuffer;
            StrDataType     DataPtr;
        };

        DataType            Type;
        SinkDataType        SinkData;
    };

public:
    void FormatF(const StringDataPtr& fmt, va_list argList);

private:
    enum ERecType { eStrType, eParamStrType, eFmtType };

    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
        unsigned char   ArgNum;
    };

    struct fmt_ptr
    {
        Formatter*      Formatter;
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
        fmt_record(ERecType type, const fmt_value& value)
            : RecType(type)
            , RecValue(value)
        {
        }

        ERecType GetType() const
        {
            return RecType;
        }
        const fmt_value& GetValue() const
        {
            return RecValue;
        }

    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };

private:
    template <typename T, UPInt SS, class DA>
    class StackArray
    {
    public:
        typedef T       ValueType;

    public:
        StackArray()
            : Size(0)
        {
        }

        UPInt GetSize() const { return Size; }

        void PushBack(const ValueType& val)
        {
            if (Size < SS)
                *reinterpret_cast<ValueType*>(StaticArray + Size * sizeof(T)) = val;
            else
                DynamicArray.PushBack(val);

            ++Size;
        }

    private:
        UPInt   Size;
        DA      DynamicArray;
        char    StaticArray[SS * sizeof(T)];
    };

private:
    typedef StackArray<fmt_record, 16, ArrayPOD<fmt_record> > DataType;

public:
    typedef UInt8 ArgNumType;
    typedef StackMemPool<> MemoryPoolType;

    MemoryPoolType& GetMemoryPool()
    {
        return MemPool;
    }

private:
    void AddStringRecord(const StringDataPtr& str);
    void AddFormatterRecord(Formatter* f, bool allocated);
    void MakeString();
    virtual void InitString(char* pbuffer, UPInt size) const;

private:
    UInt8                   EscapeChar;
    UInt8                   FirstArgNum;
    UInt16                  NonPosParamNum;
    UInt16                  UnboundFmtrInd;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
    const Sink              Result;

    DataType                Data;
    MemoryPoolType          MemPool;
};

// src: Kernel/SF_MsgFormat.cpp:1563
void MsgFormat::AddStringRecord(const StringDataPtr& str)
{
    fmt_value value;
    value.String.Str = str.ToCStr();
    value.String.Len = static_cast<unsigned char>(str.GetSize());

    Data.PushBack(fmt_record(eStrType, value));
}

// src: Kernel/SF_MsgFormat.cpp:1572
void MsgFormat::AddFormatterRecord(Formatter* f, bool allocated)
{
    fmt_value value;

    value.Formatter.Formatter = f;
    value.Formatter.Allocated = allocated;

    Data.PushBack(fmt_record(eFmtType, value));
}

// src: Kernel/SF_MsgFormat.cpp:1707
void MsgFormat::FormatF(const StringDataPtr& fmt, va_list argList)
{
    enum FieldType { ftNone, ftInt, ftLong, ftDouble, ftString, ftPointer };

    if (fmt.IsEmpty())
        return;

    StringDataPtr cur_fmt = fmt;
    FieldType fieldType = ftNone;

    while (!cur_fmt.IsEmpty())
    {
        SPInt pos = cur_fmt.FindChar('%');

        if (pos < 0)
        {
            AddStringRecord(cur_fmt);

            break;
        }
        else
        {
            UPInt upos = UPInt(pos);

            if (cur_fmt.GetSize() > upos + 1)
            {
                ++upos;

                const char* str = cur_fmt.ToCStr();
                if (str[upos] != '%')
                {
                    union DataType
                    {
                        int      v_sint;
                        SInt64   v_sint64;
                        unsigned v_uint;
                        UInt64   v_uint64;
                        double   v_double;
                        char*    v_str;
                    };

                    DataType data;
                    unsigned base = 10;
                    bool bigLetters = false;
                    bool unsigned_type = false;
                    DoubleFormatter::PresentationType dpType = DoubleFormatter::FmtDecimal;

                    if (upos > 0)
                    {
                        AddStringRecord(cur_fmt.GetTrimRight(cur_fmt.GetSize() - pos));
                    }

                    UPInt startPos = upos;
                    data.v_uint = 0;
                    enum prefix_t { prefix_none, prefix_h, prefix_l, prefix_I };
                    prefix_t prefix = prefix_none;
                    unsigned prefix_size = 0;

                    for (; upos < cur_fmt.GetSize(); ++upos)
                    {
                        switch (str[upos])
                        {
                        case 'c':
                            break;
                        case 'C':
                            break;
                        case 'h':
                            prefix = prefix_h;
                            ++prefix_size;
                            break;
                        case 'l':
                            prefix = prefix_l;
                            ++prefix_size;
                            break;
                        case 'I':
                            prefix = prefix_I;
                            ++prefix_size;
                            break;
                        case 's':
                            fieldType = ftString;
                            data.v_str = va_arg(argList, char*);
                            break;
                        case 'S':
                            break;

                        case 'd':
                        case 'i':
                            if (prefix == prefix_l)
                            {
                                fieldType = ftLong;
                                data.v_sint64 = va_arg(argList, int);
                            }
                            else
                            {
                                fieldType = ftInt;
                                data.v_sint = va_arg(argList, int);
                            }
                            break;
                        case 'n':
                            fieldType = ftInt;
                            data.v_sint = *va_arg(argList, int*);
                            break;
                        case 'u':
                            if (prefix == prefix_l)
                            {
                                fieldType = ftLong;
                                unsigned_type = true;
                                data.v_uint = va_arg(argList, unsigned);
                            }
                            else
                            {
                                fieldType = ftInt;
                                unsigned_type = true;
                                data.v_uint = va_arg(argList, unsigned);
                            }
                            break;
                        case 'o':
                            fieldType = ftInt;
                            base = 8;
                            unsigned_type = true;
                            data.v_uint = va_arg(argList, unsigned);
                            break;
                        case 'X':
                            bigLetters = true;
                        case 'x':
                            fieldType = ftInt;
                            unsigned_type = true;
                            data.v_uint = va_arg(argList, unsigned);
                            base = 16;
                            break;
                        case 'p':
                            fieldType = ftInt;
                            unsigned_type = true;
                            data.v_uint = *va_arg(argList, unsigned*);
                            base = 16;
                            break;

                        case 'E':
                            bigLetters = true;
                        case 'e':
                            dpType = DoubleFormatter::FmtScientific;
                            fieldType = ftDouble;
                            data.v_double = va_arg(argList, double);
                            break;
                        case 'G':
                            bigLetters = true;
                        case 'g':
                            dpType = DoubleFormatter::FmtSignificant;
                            fieldType = ftDouble;
                            data.v_double = va_arg(argList, double);
                            break;
                        case 'f':
                            dpType = DoubleFormatter::FmtDecimal;
                            fieldType = ftDouble;
                            data.v_double = va_arg(argList, double);
                            break;

                        default:
                            break;
                        }

                        if (fieldType != ftNone)
                        {
                            break;
                        }
                    }

                    switch (fieldType)
                    {
                    case ftInt:
                        {
                            LongFormatter* pf = NULL;
                            StringDataPtr attr(cur_fmt.ToCStr() + startPos, upos - startPos - prefix_size);

                            if (unsigned_type)
                                pf = new (GetMemoryPool()) LongFormatter(data.v_uint);
                            else
                                pf = new (GetMemoryPool()) LongFormatter(data.v_sint);

                            pf->SetBase(base);
                            pf->SetBigLetters(bigLetters);
                            pf->Parse(attr);

                            AddFormatterRecord(pf, true);
                        }
                        break;
                    case ftLong:
                        {
                            LongFormatter* pf = NULL;
                            StringDataPtr attr(cur_fmt.ToCStr() + startPos, upos - startPos - prefix_size);

                            if (unsigned_type)
                                pf = new (GetMemoryPool()) LongFormatter(data.v_uint64);
                            else
                                pf = new (GetMemoryPool()) LongFormatter(data.v_sint64);

                            pf->SetBase(base);
                            pf->SetBigLetters(bigLetters);
                            pf->Parse(attr);

                            AddFormatterRecord(pf, true);
                        }
                        break;
                    case ftDouble:
                        {
                            DoubleFormatter* pf = new (GetMemoryPool()) DoubleFormatter(data.v_double);
                            StringDataPtr attr(cur_fmt.ToCStr() + startPos, upos - startPos);

                            pf->SetBigLetters(bigLetters);
                            pf->SetType(dpType);
                            pf->Parse(attr);

                            AddFormatterRecord(pf, true);
                        }
                        break;
                    case ftString:
                        {
                            StrFormatter* pf = new (GetMemoryPool()) StrFormatter(data.v_str);

                            AddFormatterRecord(pf, true);
                        }
                    case ftPointer:
                        break;
                    case ftNone:
                        break;
                    };

                }
                else
                {
                    AddStringRecord(cur_fmt.GetTrimRight(cur_fmt.GetSize() - pos - 1));
                }
            }
            else
            {
                AddStringRecord(cur_fmt);
            }

            pos = upos;

            cur_fmt.TrimLeft(pos + 1);
        }

    }

    MakeString();
}

} // Scaleform
