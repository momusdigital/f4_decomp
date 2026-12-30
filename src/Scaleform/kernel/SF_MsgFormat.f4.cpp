// Functions of Scaleform/kernel/SF_MsgFormat in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1421b6130  Scaleform/kernel/SF_MsgFormat.cpp:1541
namespace ns_Scaleform_MsgFormat_dtor {
// Scaleform::MsgFormat vftable
extern const void* const Scaleform_MsgFormat_vftable[];
// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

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
    class LocaleProvider;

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

    class MemPoolImmediateFree
    {
    public:
        void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

        MemoryHeap* pHeap;
    };

    template <UPInt N, UPInt Align, class Base>
    class StackMemPool : public Base
    {
    public:
        void Free(void* p)
        {
            if (p < Buff || p >= Buff + N)
                Base::Free(p);
        }

        char Buff[N];
        char* BuffPtr;
        UPInt BuffSize;
    };

    template <class T>
    class ArrayPOD
    {
    public:
        ~ArrayPOD()
        {
            if (Data)
                Scaleform_Memory_pGlobalHeap->Free(Data);
        }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
    };

    class MsgFormat : public String::InitStruct
    {
    public:
        class Sink
        {
        public:
            int Type;
            struct SinkDataType
            {
                void* p0;
                void* p1;
            } SinkData;
        };

        enum RecType
        {
            eStrType,
            eParamStrType,
            eFmtType
        };

        struct fmt_record
        {
            RecType RecType;
            union
            {
                struct
                {
                    Formatter* Formatter;
                    bool Allocated;
                } FormatterValue;
                void* unk[2];
            } RecValue;
        };

        template <class T, int N, class D>
        class StackArray
        {
        public:
            UPInt GetSize() const { return Size; }
            T& operator[](UPInt i) { return i < N ? Static[i] : Values.Data[i - N]; }

            UPInt Size;
            D Values;
            T Static[N];
        };

        ~MsgFormat();

        unsigned char EscapeChar;
        unsigned char FirstArgNum;
        unsigned short NonPosParamNum;
        unsigned short UnboundFmtrInd;
        UPInt StrSize;
        __int64 DataInd;
        const LocaleProvider* pLocaleProvider;
        const Sink Result;
        StackArray<fmt_record, 16, ArrayPOD<fmt_record> > Data;
        StackMemPool<512, 8, MemPoolImmediateFree> MemPool;
    };

    // src: PC_PDB_2019 0x1421b6130
    MsgFormat::~MsgFormat()
    {
        vfptr = Scaleform_MsgFormat_vftable;
        const UPInt size = Data.GetSize();
        for (UPInt i = 0; i < size; ++i)
        {
            fmt_record& r = Data[i];
            if (r.RecType == eFmtType && r.RecValue.FormatterValue.Allocated && r.RecValue.FormatterValue.Formatter)
            {
                Formatter* f = r.RecValue.FormatterValue.Formatter;
                f->~Formatter();
                MemPool.Free(f);
            }
        }
    }
}
}   // namespace ns_Scaleform_MsgFormat_dtor

// @f4 0x1421b6a50  Scaleform/kernel/SF_MsgFormat.cpp:2064
namespace ns_Scaleform_MsgFormat_BindNonPos {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp, MsgFormat::BindNonPos (Bind inlined);
//      Src/Kernel/SF_MsgFormat.h (MsgFormat, StackArray, ResourceFormatter)
// src: PC_PDB_2019 0x1421b6a50
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned char UInt8;
typedef unsigned short UInt16;

namespace Scaleform {

struct StringDataPtr
{
    const char* pStr;
    UPInt       Size;
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const StringDataPtr& p) : pStr(p.pStr), Size(p.Size) {}
    StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}
};

struct ResouceProvider;
class MsgFormat;

class LocaleProvider
{
public:
    virtual ~LocaleProvider();
    virtual void l1();
    virtual void l2();
    virtual const ResouceProvider* GetDefaultRCProvider() const;
};

class FmtResource
{
public:
    virtual ~FmtResource() {}
    virtual unsigned Reflect(const void*& attrs) const;
};

class Formatter : public FmtResource
{
public:
    Formatter(MsgFormat& f) : pParentFmt(&f), IsConverted(false) {}
    virtual ~Formatter() {}
    virtual void Parse(const StringDataPtr& str);
    virtual void Convert() = 0;
    virtual StringDataPtr GetResult() const = 0;
    virtual UPInt GetSize() const = 0;
    virtual UInt8 GetRequirements() const;
    virtual void SetPrevStr(const StringDataPtr&);
    virtual StringDataPtr GetPrevStr() const;
    virtual void SetNextStr(const StringDataPtr&);
    virtual StringDataPtr GetNextStr() const;
    virtual int GetParentRef() const;
    virtual unsigned char GetParentPos() const;
    virtual void SetParent(const FmtResource&);
protected:
    inline const MsgFormat& GetParent() const;
    virtual void SetParentRef(int);
    virtual void SetParentPos(unsigned char);
private:
    Formatter& operator = (const Formatter&);
private:
    MsgFormat*  pParentFmt;
    bool        IsConverted;
};

class ResourceFormatter : public Formatter
{
public:
    class ValueType
    {
    public:
        explicit ValueType(int rc)
        : IsString(true)
        , RC_Provider(0)
        {
            Resource.RStr = reinterpret_cast<const char*>(rc);
        }
    private:
        ValueType& operator = (const ValueType&);
        union ResourceType
        {
            const char*         RStr;
            UPInt               RLong;
        };
        ResourceType            Resource;
        const bool              IsString;
        const ResouceProvider*  RC_Provider;
    public:
        const ResouceProvider* GetResouceProvider() const { return RC_Provider; }
    };

    ResourceFormatter(MsgFormat& f, const ValueType& v);
    virtual ~ResourceFormatter() {}
    virtual void            Parse(const StringDataPtr& str);
    virtual void            Convert();
    virtual StringDataPtr   GetResult() const;
    virtual UPInt           GetSize() const;
private:
    ResourceFormatter& operator = (const ResourceFormatter&);
    const ValueType         Value;
    const ResouceProvider*  pRP;
    StringDataPtr           Result;
};

template <typename T> struct FmtInfo;
template <>
struct FmtInfo<ResourceFormatter::ValueType>
{
    typedef ResourceFormatter formatter;
};

template<class T>
struct ArrayPOD
{
    T*    Data;
    UPInt Size;
    UPInt Policy;
    T& operator[](UPInt index) { return Data[index]; }
};

class StringInitStruct
{
public:
    virtual ~StringInitStruct() { }
    virtual void InitString(char* pbuffer, UPInt size) const = 0;
};

class MsgFormat : StringInitStruct
{
public:
    struct Sink
    {
        int  Type;
        char SinkData[16];
    };

    typedef UInt8 ArgNumType;

    const LocaleProvider* GetLocaleProvider() const { return pLocaleProvider; }

private:
    enum ERecType {eStrType, eParamStrType, eFmtType};

    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
        unsigned char   ArgNum;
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
        fmt_record(ERecType type, const fmt_value& value)
        : RecType(type)
        , RecValue(value)
        {
        }
        ERecType GetType() const { return RecType; }
        const fmt_value& GetValue() const { return RecValue; }
    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };

    bool NextFormatter();
    void Bind(Formatter* formatter, const bool allocated);
    void BindNonPos();
    void MakeString();
    virtual void InitString(char* pbuffer, UPInt size) const;

    template <typename T, UPInt SS = 8, class DA = ArrayPOD<T> >
    class StackArray
    {
    public:
        typedef T       ValueType;
        StackArray() : Size(0) {}
        ValueType& operator [] (UPInt index)
        {
            if (index < SS)
                return * reinterpret_cast<ValueType*>(StaticArray + index * sizeof(T));
            return DynamicArray[index - SS];
        }
        const ValueType& operator [] (UPInt index) const
        {
            if (index < SS)
                return * (StaticArray + index * sizeof(T));
            return DynamicArray[index - SS];
        }
    private:
        UPInt   Size;
        DA      DynamicArray;
        char    StaticArray[SS * sizeof(T)];
    };

    typedef StackArray<fmt_record, 16, ArrayPOD<fmt_record> > DataType;

    UInt8                   EscapeChar;
    UInt8                   FirstArgNum;
    UInt16                  NonPosParamNum;
    UInt16                  UnboundFmtrInd;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
    const Sink              Result;
    DataType                Data;
    char                    MemPool[536];
};

inline const MsgFormat& Formatter::GetParent() const { return *pParentFmt; }

inline ResourceFormatter::ResourceFormatter(MsgFormat& f, const ResourceFormatter::ValueType& v)
: Formatter(f)
, Value(v)
, pRP(0)
{
    pRP = v.GetResouceProvider();

    if (!pRP && GetParent().GetLocaleProvider())
    {
        pRP = GetParent().GetLocaleProvider()->GetDefaultRCProvider();
    }
}

inline void MsgFormat::Bind(Formatter* formatter, const bool allocated)
{
    const fmt_record& rec = Data[DataInd];
    str_ptr sp = rec.GetValue().String;

    fmt_value value;
    value.Formatter.Formatter = formatter;
    value.Formatter.Allocated = allocated;

    Data[DataInd] = fmt_record(eFmtType, value);

    if (sp.Len > 0)
    {
        formatter->Parse(StringDataPtr(sp.Str, sp.Len));
    }
}

void MsgFormat::BindNonPos()
{
    FmtInfo<ResourceFormatter::ValueType>::formatter fr(*this, ResourceFormatter::ValueType(0));

    if (NextFormatter())
    {
        Bind(&fr, false);
    }

    if (--NonPosParamNum)
        BindNonPos();
    else
        MakeString();
}

}
}   // namespace ns_Scaleform_MsgFormat_BindNonPos
