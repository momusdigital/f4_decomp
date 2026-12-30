// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp, LongFormatter::Parse
// src: PC_PDB_2019 0x1421b91b0
#include "f4_common.h"

extern "C" int isdigit(int);
extern "C" int strncmp_2(const char*, const char*, size_t);

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform {

typedef size_t UPInt;
typedef __int64 SInt64;

class AllocInfo;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
};

struct Memory
{
    static void* Alloc(UPInt size, UPInt align) { return Scaleform_Memory_pGlobalHeap->Alloc(size, align); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, UPInt align) { return heap->Alloc(size, align); }
};

struct MemPoolImmediateFree
{
    MemPoolImmediateFree(MemoryHeap* pheap) : pHeap(pheap) {}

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
    StackMemPool(MemoryHeap* pheap = 0)
    : AFP(pheap), BuffPtr(AlignMem(Buff)), BuffSize(buff_max_size - (BuffPtr - Buff))
    {
    }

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

} // Scaleform

template <Scaleform::UPInt N, Scaleform::UPInt A>
inline
void* operator new (Scaleform::UPInt nbytes, Scaleform::StackMemPool<N, A>& pool)
{
    return pool.Alloc(nbytes);
}

template <Scaleform::UPInt N, Scaleform::UPInt A>
inline
void operator delete (void*, Scaleform::StackMemPool<N, A>&)
{
}

namespace Scaleform {

namespace Alg { template <class T> inline const T PMin(const T a, const T b) { return (a < b) ? a : b; } }

class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const StringDataPtr& p)
        : pStr(p.pStr), Size(p.Size) {}
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}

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

private:
    const char* pStr;
    UPInt       Size;
};

struct InitStruct
{
    virtual ~InitStruct() { }
    virtual void InitString(char* pbuffer, UPInt size) const = 0;
};

class FmtResource
{
public:
    virtual ~FmtResource() {};

public:
    struct TAttrs
    {
        unsigned Num;
        UPInt*   Attrs;
    };

public:
    virtual unsigned Reflect(const TAttrs*& attrs) const;
};

class MsgFormat;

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
    virtual void Convert() = 0;
    virtual StringDataPtr GetResult() const = 0;
    virtual UPInt GetSize() const = 0;
    virtual char GetRequirements() const;
    virtual void SetPrevStr(const StringDataPtr& );
    virtual StringDataPtr GetPrevStr() const;
    virtual void SetNextStr(const StringDataPtr& );
    virtual StringDataPtr GetNextStr() const;
    virtual int GetParentRef() const;
    virtual unsigned char GetParentPos() const;
    virtual void SetParent(const FmtResource&);

protected:
    MsgFormat& GetParent()
    {
        return *pParentFmt;
    }

    virtual void SetParentRef(int);
    virtual void SetParentPos(unsigned char);

private:
    MsgFormat*  pParentFmt;
    bool        IsConverted;
};

class ResouceProvider;

class ResourceFormatter
{
public:
    class ValueType
    {
    public:
        ValueType(UPInt rc) : IsString(false), RC_Provider(0)
        {
            Resource.RLong = rc;
        }

    private:
        ValueType& operator = (const ValueType&);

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
    virtual ~FormatterFactory() {}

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

    private:
        Args& operator = (const Args&);
    };

public:
    virtual Formatter* MakeFormatter(const Args& args) const = 0;
};

class LocaleProvider : public FormatterFactory
{
};

class MsgFormat
{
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

    char                    pad0[0x20];
    const LocaleProvider*   pLocaleProvider;
    char                    pad1[0x1e0 - 0x28];
    MemoryPoolType          MemPool;
};

template <class K, class V> class Hash
{
public:
    Hash() : pTable(0) {}
    void* pTable;
};

class SwitchFormatter : public Formatter
{
public:
    class ValueType
    {
    public:
        typedef int Type;

    public:
        ValueType() : Value(0) {}
        ValueType(int value) : Value(value) {}

        int  GetValue() const { return Value; }

        operator int () const { return GetValue(); }

    private:
        int     Value;
    };

public:
    SwitchFormatter(MsgFormat& f, const ValueType& v) : Formatter(f), Value(v) {}

public:
    virtual void            Parse(const StringDataPtr& str);
    virtual void            Convert();
    virtual StringDataPtr   GetResult() const;
    virtual UPInt           GetSize() const;

private:
    SwitchFormatter& operator = (const SwitchFormatter&);

private:
    int                      Value;
    Hash<int, StringDataPtr> StringSet;

    StringDataPtr            StrValue;
    StringDataPtr            DefaultStrValue;
};

int   ReadInteger(StringDataPtr& str, int defaultValue, char separator = ':');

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

class LongFormatter : public Formatter, public NumericBase, public InitStruct
{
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
    LongFormatter& SetSeparatorChar(char sep = ',')
    {
        NumericBase::SetSeparatorChar(sep);
        return *this;
    }
    LongFormatter& SetBigLetters(bool flag = true)
    {
        NumericBase::SetBigLetters(flag);
        return *this;
    }

private:
    unsigned    Base:5;
    const bool  SignedValue:1;
    bool        IsLongLong:1;

    const SInt64 Value;

    char        Buff[29];
};

void LongFormatter::Parse(const StringDataPtr& str)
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
        case '#':
        case '+':
        case '-':
        case '.':
        case ' ':
            ReadPrintFormat(token);
            break;
        case 'b':
            if (strncmp_2(s, "base", 4) == 0)
                SetBase(ReadInteger(tmp_str, 10));
            break;
        case 'o':
            SetBase(8);
            ReadPrintFormat(tmp_str.GetNextToken());
            break;
        case 'x':
            SetBigLetters(false);
        case 'X':
            SetBase(16);
            ReadPrintFormat(tmp_str.GetNextToken());
            break;
        case 's':
            if (s[1] == 'w')
            {
                impl_ptr = new (GetParent().GetMemoryPool()) SwitchFormatter(GetParent(), static_cast<SwitchFormatter::ValueType::Type>(Value));
                tmp_str.TrimLeft(tmp_str.GetSize());
            } else if (strncmp_2(s, "sep", 3) == 0)
            {
                StringDataPtr sep_token = tmp_str.GetNextToken();

                if (!sep_token.IsEmpty())
                    SetSeparatorChar(*sep_token.ToCStr());

                tmp_str.TrimLeft(sep_token.GetSize());
            }
            break;
        default:
            if (GetParent().GetLocaleProvider())
            {
                FormatterFactory::Args args(GetParent(), tmp_str, ResourceFormatter::ValueType(static_cast<UPInt>(Value)));

                impl_ptr = GetParent().GetLocaleProvider()->MakeFormatter(args);
            }
        }
    }

    if (impl_ptr)
    {
        StringDataPtr impl_param_str = str.GetTrimLeft(token.GetSize() + 1);

        if (!impl_param_str.IsEmpty())
            impl_ptr->Parse(impl_param_str);

        GetParent().ReplaceFormatter(this, impl_ptr, true);
    }
}

}
