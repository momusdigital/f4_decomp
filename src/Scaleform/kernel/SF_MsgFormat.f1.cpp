// Functions of Scaleform/kernel/SF_MsgFormat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>

// @f4 0x1421b6cd0  Scaleform/kernel/SF_MsgFormat.cpp:1231
namespace ns_Scaleform_DoubleFormatter_Convert {
// src: PC_PDB_2019 0x1421b6cd0 (function name, class names)
// src: PDB 1.10.155 (members, bit fields, local names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    unsigned __int64 SFsprintf(char* dest, unsigned __int64 destsize, const char* format, ...);

    class MsgFormat;

    // src: PDB 1.10.155 (slots)
    class FmtResource
    {
    public:
        virtual ~FmtResource();
    };

    // src: PDB 1.10.155 (base, members, Converted, SetConverted, slot Convert)
    class Formatter : public FmtResource
    {
    public:
        virtual void unknownVirtual008();
        virtual void unknownVirtual010();
        virtual void Convert() = 0;

        bool Converted() const { return IsConverted; }
        void SetConverted() { IsConverted = true; }

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // src: PDB 1.10.155 (bit fields, member)
    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    // src: PDB 1.10.155 (InitStruct; its one other slot is not used here)
    class String
    {
    public:
        struct InitStruct
        {
            virtual ~InitStruct();
        };
    };

    // src: PDB 1.10.155 (bases, members, PresentationType)
    class DoubleFormatter : public Formatter, public NumericBase, public String::InitStruct
    {
    public:
        enum PresentationType
        {
            FmtDecimal = 0,
            FmtScientific = 1,
            FmtSignificant = 2
        };

        virtual void Convert();

        PresentationType Type;
        const double Value;
        unsigned __int64 Len;
        char Buff[348];
    };

    void DoubleFormatter::Convert()
    {
        if (Converted())
        {
            return;
        }

        // the conversion letter for printf
        char conv = ' ';
        switch (Type)
        {
        case FmtDecimal:
            conv = 'f';
            break;
        case FmtScientific:
            conv = BigLetters ? 'E' : 'e';
            break;
        case FmtSignificant:
            conv = BigLetters ? 'G' : 'g';
            break;
        }

        // first build a format that builds the real format: "%%" keeps one '%' for the second pass
        char fmt[32];
        char format[32];
        char* out = fmt;
        *out++ = '%';
        *out++ = '%';
        if (ShowSign)
        {
            *out++ = '+';
        }
        if (SharpSign)
        {
            *out++ = '#';
        }
        if (BlankPrefix)
        {
            *out++ = ' ';
        }
        if (AlignLeft)
        {
            *out++ = '-';
        }
        if (PrefixChar == '0')
        {
            *out++ = PrefixChar;
        }

        if (Width != 1)
        {
            *out++ = '%';
            *out++ = 'd';
            *out++ = '.';
            *out++ = '%';
            *out++ = 'd';
            *out++ = conv;
            *out++ = '\0';
            SFsprintf(format, sizeof(format), fmt, Width, Precision);
        }
        else
        {
            *out++ = '.';
            *out++ = '%';
            *out++ = 'd';
            *out++ = conv;
            *out++ = '\0';
            SFsprintf(format, sizeof(format), fmt, Precision);
        }

        Len = SFsprintf(Buff, sizeof(Buff), format, Value);

        // a locale may print a decimal comma: make the first one a point
        for (ValueStr = Buff; *ValueStr != 0; ++ValueStr)
        {
            if (*ValueStr == ',')
            {
                *ValueStr = '.';
                break;
            }
        }
        ValueStr = Buff;
        SetConverted();
    }
}
}   // namespace ns_Scaleform_DoubleFormatter_Convert

// @f4 0x1421ba250  Scaleform/kernel/SF_MsgFormat.cpp:2564
namespace ns_Scaleform_SPrintF {
extern const unsigned char Scaleform_MsgFormat_vftable[];

extern "C" {
void Scaleform_MsgFormat_FormatF(void* self, void* str, void* args);   // Scaleform::MsgFormat::FormatF  // src: PDB 1.10.155
void Scaleform_MsgFormat_dtor(void* self);                          // Scaleform::MsgFormat::~MsgFormat  // src: PDB 1.10.155
}

namespace Scaleform {
namespace MsgFormat {
struct Sink
{
    unsigned int Type;
    unsigned char pad0[4];
    union
    {
        void* pStr;
        struct
        {
            const char* pStr;
            unsigned __int64 Size;
        } DataPtr;
    } SinkData;
};
}
}

struct MsgFormatState
{
    const unsigned char* __vftable;
    unsigned char EscapeChar;
    unsigned char FirstArgNum;
    unsigned short NonPosParamNum;
    unsigned short UnboundFmtrInd;
    unsigned char pad0E[2];
    unsigned __int64 StrSize;
    __int64 DataInd;
    const void* pLocaleProvider;
    Scaleform::MsgFormat::Sink Result;
    struct
    {
        unsigned __int64 Size;
        struct
        {
            void* Data;
            unsigned __int64 Size;
            unsigned __int64 Policy;
        } DynamicArray;
        char StaticArray[384];
    } Data;
    struct
    {
        void* pHeap;
        char Buff[512];
        char* BuffPtr;
        unsigned __int64 BuffSize;
    } MemPool;
};

namespace Scaleform {
unsigned __int64 SPrintF(const MsgFormat::Sink& result, const char* fmt, ...)  // src: PC_PDB_2019 0x1421ba250
{
    MsgFormatState parsed_format;
    parsed_format.EscapeChar = 0x25;
    parsed_format.FirstArgNum = 0;
    parsed_format.NonPosParamNum = 0;
    parsed_format.__vftable = Scaleform_MsgFormat_vftable;
    parsed_format.StrSize = 0;
    parsed_format.UnboundFmtrInd = 0xFFFF;
    parsed_format.pLocaleProvider = nullptr;
    parsed_format.Result = result;
    parsed_format.Data.Size = 0;
    parsed_format.Data.DynamicArray.Data = nullptr;
    parsed_format.Data.DynamicArray.Size = 0;
    parsed_format.Data.DynamicArray.Policy = 0;
    parsed_format.MemPool.BuffPtr = (char*)((((unsigned __int64)parsed_format.MemPool.Buff - 1) & ~7ull) + 8);
    parsed_format.MemPool.pHeap = nullptr;
    parsed_format.MemPool.BuffSize = (char*)&parsed_format.MemPool.BuffPtr - parsed_format.MemPool.BuffPtr;

    struct StringDataPtr
    {
        const char* pStr;
        unsigned __int64 Size;
    } v7;
    va_list argList;
    va_start(argList, fmt);
    v7.pStr = fmt;
    v7.Size = (fmt != nullptr) ? strlen(fmt) : 0;

    Scaleform_MsgFormat_FormatF(&parsed_format, &v7, argList);
    unsigned __int64 StrSize = parsed_format.StrSize;
    Scaleform_MsgFormat_dtor(&parsed_format);
    return StrSize;
}
}
}   // namespace ns_Scaleform_SPrintF
