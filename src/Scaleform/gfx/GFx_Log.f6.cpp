// Functions of Scaleform/gfx/GFx_Log in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142129750  Scaleform/kernel/SF_MsgFormat.h:1354
namespace ns_Scaleform_Format_int_int_int_int {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (Scaleform::MsgFormat; layout from its constructor 0x1421b5ae0, only StrSize is read here)
class MsgFormat
{
public:
    // src: PC_PDB_2019 (Scaleform::MsgFormat::Sink, 24 bytes)
    class Sink
    {
    public:
        enum DataType
        {
            tStr,
            tStrDataPtr,
            tDataPtr
        };
        union SinkDataType
        {
            void* pStr;
            struct
            {
                char* pStr;
                UPInt Size;
            } DataPtr;
        };

        DataType Type;          // 00
        SinkDataType SinkData;  // 08
    };

    MsgFormat(const Sink& result);
    virtual ~MsgFormat();

    void Parse(const char* fmt);
    template <typename T> void FormatD1(const T& v);
    void FinishFormatD();

    UPInt GetStrSize() const { return StrSize; }

    unsigned short EscapeChar;      // 08 '%'
    unsigned short Flags;           // 0a
    unsigned int ArgRange;          // 0c
    UPInt StrSize;                  // 10
    UPInt FirstArgNum;              // 18
    UPInt NonPosParamNum;           // 20
    Sink Result;                    // 28
    UPInt Records[0x34];            // 40 parsed format records
    char Buffer[0x208];             // 1e0 inline string storage
    char* pBuffer;                  // 3e8
    UPInt BufferSize;               // 3f0
};

template <typename T1, typename T2, typename T3, typename T4>
UPInt Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1, const T2& v2, const T3& v3, const T4& v4);

// src: PC_PDB_2019 0x142129750
template <>
UPInt Format<int, int, int, int>(const MsgFormat::Sink& result, const char* fmt, int const& v1, int const& v2, int const& v3, int const& v4)
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FormatD1(v4);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}
}
}   // namespace ns_Scaleform_Format_int_int_int_int

// @f4 0x142129820  Scaleform/kernel/SF_MsgFormat.h:1452
namespace ns_Scaleform_Format_float_float_float_float_float_float {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (Scaleform::MsgFormat; layout from its constructor 0x1421b5ae0, only StrSize is read here)
class MsgFormat
{
public:
    // src: PC_PDB_2019 (Scaleform::MsgFormat::Sink, 24 bytes)
    class Sink
    {
    public:
        enum DataType
        {
            tStr,
            tStrDataPtr,
            tDataPtr
        };
        union SinkDataType
        {
            void* pStr;
            struct
            {
                char* pStr;
                UPInt Size;
            } DataPtr;
        };

        DataType Type;          // 00
        SinkDataType SinkData;  // 08
    };

    MsgFormat(const Sink& result);
    virtual ~MsgFormat();

    void Parse(const char* fmt);
    template <typename T> void FormatD1(const T& v);
    void FinishFormatD();

    UPInt GetStrSize() const { return StrSize; }

    unsigned short EscapeChar;      // 08 '%'
    unsigned short Flags;           // 0a
    unsigned int ArgRange;          // 0c
    UPInt StrSize;                  // 10
    UPInt FirstArgNum;              // 18
    UPInt NonPosParamNum;           // 20
    Sink Result;                    // 28
    UPInt Records[0x34];            // 40 parsed format records
    char Buffer[0x208];             // 1e0 inline string storage
    char* pBuffer;                  // 3e8
    UPInt BufferSize;               // 3f0
};

template <typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
UPInt Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1, const T2& v2, const T3& v3, const T4& v4,
             const T5& v5, const T6& v6);

// src: PC_PDB_2019 0x142129820
template <>
UPInt Format(const MsgFormat::Sink& result, const char* fmt, const float& v1, const float& v2, const float& v3,
             const float& v4, const float& v5, const float& v6)
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FormatD1(v4);
    parsed_format.FormatD1(v5);
    parsed_format.FormatD1(v6);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}
}
}   // namespace ns_Scaleform_Format_float_float_float_float_float_float

// @f4 0x142129920  Scaleform/kernel/SF_MsgFormat.h:1566
namespace ns_Scaleform_Format_float_float_float_float_float_float_float_float {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (Scaleform::MsgFormat; layout from its constructor 0x1421b5ae0, only StrSize is read here)
class MsgFormat
{
public:
    // src: PC_PDB_2019 (Scaleform::MsgFormat::Sink, 24 bytes)
    class Sink
    {
    public:
        enum DataType
        {
            tStr,
            tStrDataPtr,
            tDataPtr
        };
        union SinkDataType
        {
            void* pStr;
            struct
            {
                char* pStr;
                UPInt Size;
            } DataPtr;
        };

        DataType Type;          // 00
        SinkDataType SinkData;  // 08
    };

    MsgFormat(const Sink& result);
    virtual ~MsgFormat();

    void Parse(const char* fmt);
    template <typename T> void FormatD1(const T& v);
    void FinishFormatD();

    UPInt GetStrSize() const { return StrSize; }

    unsigned short EscapeChar;      // 08 '%'
    unsigned short Flags;           // 0a
    unsigned int ArgRange;          // 0c
    UPInt StrSize;                  // 10
    UPInt FirstArgNum;              // 18
    UPInt NonPosParamNum;           // 20
    Sink Result;                    // 28
    UPInt Records[0x34];            // 40 parsed format records
    char Buffer[0x208];             // 1e0 inline string storage
    char* pBuffer;                  // 3e8
    UPInt BufferSize;               // 3f0
};

template <typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7, typename T8>
UPInt Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1, const T2& v2, const T3& v3, const T4& v4,
             const T5& v5, const T6& v6, const T7& v7, const T8& v8);

// src: PC_PDB_2019 0x142129920
template <>
UPInt Format(const MsgFormat::Sink& result, const char* fmt, const float& v1, const float& v2, const float& v3,
             const float& v4, const float& v5, const float& v6, const float& v7, const float& v8)
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FormatD1(v4);
    parsed_format.FormatD1(v5);
    parsed_format.FormatD1(v6);
    parsed_format.FormatD1(v7);
    parsed_format.FormatD1(v8);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}
}
}   // namespace ns_Scaleform_Format_float_float_float_float_float_float_float_float

// @f4 0x142129d40  Scaleform/gfx/GFx_Log.cpp:69
namespace ns_Scaleform_GFx_Format_Matrix2x4 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Log.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142129d40
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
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
class Memory
{
public:
    static void* __stdcall Alloc(UPInt size, UPInt align)                          ;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size, UPInt align)                          ;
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
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}
public:
    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    const T &Sx()   const   { return M[0][0]; }
    const T &Shx()  const   { return M[0][1]; }
    const T &Tx()   const   { return M[0][3]; }
    const T &Shy()  const   { return M[1][0]; }
    const T &Sy()   const   { return M[1][1]; }
    const T &Ty()   const   { return M[1][3]; }
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
template <typename T> T TwipsToPixels(T x) ;
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
private:
    MemoryHeap*    pHeap;
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
private:
    enum { buff_max_size = N, align = A };
    char  Buff[buff_max_size];
    char* BuffPtr;
    UPInt BuffSize;
};
}
namespace Scaleform {
template <typename T> struct FmtInfo;
class MsgFormat;
class FmtResource
{
};
class Formatter : public FmtResource
{
};
class NumericBase
{
};
class DoubleFormatter : public Formatter, public NumericBase, public String::InitStruct
{
};
class FormatterFactory
{
};
class LocaleProvider : public FormatterFactory
{
};
class MsgFormat : String::InitStruct
{
public:
    class Sink
    {
    public:
        Sink(const StringDataPtr& strData)
            : Type(tDataPtr), SinkData(strData) {}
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
    MsgFormat(const Sink& r);
    ~MsgFormat();
public:
    typedef StackMemPool<> MemoryPoolType;
    void Parse(const char* fmt);
    UPInt GetStrSize() const
    {
        return StrSize;
    }
public:
    template <typename T>
    void FormatD1(const T& v);
    void FinishFormatD();
private:
    enum ERecType {eStrType, eParamStrType, eFmtType};
    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
    };
    struct fmt_ptr
    {
    };
    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };
    class fmt_record
    {
    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };
private:
    template <typename T, UPInt SS = 8, class DA = Array<T> >
    class StackArray
    {
    private:
        UPInt   Size;
        DA      DynamicArray;
        char    StaticArray[SS * sizeof(T)];
    };
private:
    typedef StackArray<fmt_record, 16, ArrayPOD<fmt_record> > DataType;
    UInt8                   FirstArgNum;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
    const Sink              Result;
    DataType                Data;
    MemoryPoolType          MemPool;
};
template <typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
inline
UPInt Format(
    const MsgFormat::Sink& result,
    const char* fmt,
    const T1& matrix,
    const T2& v2,
    const T3& v3,
    const T4& v4,
    const T5& v5,
    const T6& v6
    )
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(matrix);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FormatD1(v4);
    parsed_format.FormatD1(v5);
    parsed_format.FormatD1(v6);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}
}
namespace Scaleform { namespace GFx {
char* Format(char* buf, size_t bufSize, const Render::Matrix2F& matrix)
{
    Format(StringDataPtr(buf, bufSize),
        "| {0:4.4} {1:4.4} {2:4.4} |\n"
        "| {3:4.4} {4:4.4} {5:4.4} |\n",
        matrix.Sx(), matrix.Shx(), Render::TwipsToPixels(matrix.Tx()),
        matrix.Shy(), matrix.Sy(), Render::TwipsToPixels(matrix.Ty())
        );
    return buf;
}
}}
}   // namespace ns_Scaleform_GFx_Format_Matrix2x4
