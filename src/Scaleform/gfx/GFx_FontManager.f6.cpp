// Functions of Scaleform/gfx/GFx_FontManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422dd5e0  Scaleform/kernel/SF_MsgFormat.h:1272
namespace ns_Scaleform_Format_char_char {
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

template <typename T1, typename T2>
UPInt Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1, const T2& v2);

// src: PC_PDB_2019 0x1422dd5e0
template <>
UPInt Format<const char*, const char*>(const MsgFormat::Sink& result, const char* fmt, const char* const& v1, const char* const& v2)
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}
}
}   // namespace ns_Scaleform_Format_char_char

// @f4 0x1422dd680  Scaleform/kernel/SF_MsgFormat.h:1311
namespace ns_Scaleform_Format_char_char_Scaleform_String {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (Scaleform::String)
class String;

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

template <typename T1, typename T2, typename T3>
UPInt Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1, const T2& v2, const T3& v3);

// src: PC_PDB_2019 0x1422dd680
template <>
UPInt Format<const char*, const char*, String>(const MsgFormat::Sink& result, const char* fmt, const char* const& v1, const char* const& v2, String const& v3)
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}
}
}   // namespace ns_Scaleform_Format_char_char_Scaleform_String
