// Functions of Scaleform/gfx/GFx_ASUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1421aeba0  Scaleform/gfx/GFx_ASUtils.cpp:920
namespace ns_Scaleform_GFx_NumberUtil_StringToDouble {
// src: PC_PDB_2019 0x1421aeba0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names and layout of the stand-in types)
// Written after the Scaleform GFx 4.3 source.
namespace Scaleform
{
    typedef unsigned long UInt32;
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are named by their vtable offset)
    class MemoryHeap
    {
    public:
        virtual void unknown000() = 0;
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void unknown058() = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String(const char* src);
        ~String() { GetData()->Release(); }

        UPInt GetLength() const;
        UInt32 GetCharAt(UPInt index) const;

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    namespace UTF8Util
    {
        // src: PC_PDB_2019 0x1421aeba0's callee
        SPInt GetByteIndex(SPInt index, const char* putf8str, SPInt length);
    }

    // src: PC_PDB_2019 (the string to number conversion's callee)
    double SFstrtod(const char* str, char** tail);

    namespace GFx
    {
        namespace ASUtils
        {
            static bool IsWhiteSpace(UInt32 c)
            {
                return (c == ' ' || c == '\n' || c == '\r' || c == '\t' || c == '\f' || c == '\v' ||
                    (c >= 0x2000 && c <= 0x200b) || c == 0x2028 || c == 0x2029 || c == 0x205f || c == 0x3000);
            }

            static UInt32 SkipWhiteSpace(const String& str)
            {
                UInt32 start = 0;
                UInt32 len = (UInt32)str.GetLength();
                while (start < len)
                {
                    UInt32 c = str.GetCharAt(start);
                    if (IsWhiteSpace(c))
                        ++start;
                    else
                        break;
                }
                return start;
            }
        }

        // The three constant byte patterns have no names in the shared map; they are read-only data of this unit.
        extern const unsigned char GFxNaN_Bytes[8];
        extern const unsigned char GFxPOSITIVE_INFINITY_Bytes[8];
        extern const unsigned char GFxNEGATIVE_INFINITY_Bytes[8];

        namespace NumberUtil
        {
            static double NaN() { double v; memcpy(&v, GFxNaN_Bytes, sizeof(v)); return v; }
            static double POSITIVE_INFINITY() { double v; memcpy(&v, GFxPOSITIVE_INFINITY_Bytes, sizeof(v)); return v; }
            static double NEGATIVE_INFINITY() { double v; memcpy(&v, GFxNEGATIVE_INFINITY_Bytes, sizeof(v)); return v; }

            double StringToDouble(const char* str, unsigned long strLen, UInt32* endIndex)
            {
                UInt32& offset = *endIndex;
                offset = 0;
                offset = (UInt32)UTF8Util::GetByteIndex(ASUtils::SkipWhiteSpace(str), str, strLen);

                strLen -= offset;

                if (strLen == 0)
                {
                    return NaN();
                }

                char* tail = 0;
                str += offset;

                if (strLen > 1)
                {
                    switch (*str)
                    {
                    case 'I':
                        if (!strncmp(str, "Infinity", 8))
                        {
                            offset += 8;
                            return POSITIVE_INFINITY();
                        }
                        break;
                    case '+':
                        if (!strncmp(str, "+Infinity", 9))
                        {
                            offset += 9;
                            return POSITIVE_INFINITY();
                        }
                        break;
                    case '-':
                        if (!strncmp(str, "-Infinity", 9))
                        {
                            offset += 9;
                            return NEGATIVE_INFINITY();
                        }
                        break;
                    default:
                        break;
                    }
                }

                double res = SFstrtod(str, &tail);
                offset += (UInt32)(tail - str);
                return (tail != str ? double(res) : NaN());
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_NumberUtil_StringToDouble

// @f4 0x1421af260  Scaleform/gfx/GFx_ASUtils.cpp:522
namespace ns_Scaleform_GFx_NumberUtil_ToString {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned __int64 UInt64;
    typedef long SInt32;
    typedef double Double;

    inline char* SFstrcpy(char* pdest, UPInt destsize, const char* psrc)
    {
        strcpy_s(pdest, destsize, psrc);
        return pdest;
    }

    UPInt SFsprintf(char* dest, UPInt destsize, const char* format, ...);

    namespace GFx
    {
        namespace NumberUtil
        {
            union DoubleBits
            {
                Double d;
                UInt64 i;
            };
            inline bool IsNaNOrInfinity(Double v)
            {
                DoubleBits b;
                b.d = v;
                return (b.i & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL;
            }
            inline bool IsNaN(Double v)
            {
                DoubleBits b;
                b.d = v;
                return (b.i & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (b.i & 0x000FFFFFFFFFFFFFULL) != 0;
            }
            inline bool IsPOSITIVE_INFINITY(Double v)
            {
                DoubleBits b;
                b.d = v;
                return b.i == 0x7FF0000000000000ULL;
            }
            inline bool IsNEGATIVE_INFINITY(Double v)
            {
                DoubleBits b;
                b.d = v;
                return b.i == 0xFFF0000000000000ULL;
            }

            const char* IntToString(SInt32 value, char destStr[], UPInt destStrSize);
            const char* IntToString(SInt32 value, char destStr[], UPInt destStrSize, int radix);
            const char* ToString(Double value, char destStr[], UPInt destStrSize, int radix);
        }
    }
}

// NumberUtil::ToString precision formats ("%.1g" .. "%.14g")
extern const char* const fmt_GFx_ASUtils[14];

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 0x1421af260
        const char* NumberUtil::ToString(Double value, char destStr[], UPInt destStrSize, int radix)
        {
            const char* fmt = fmt_GFx_ASUtils[13];
            if (radix <= 0)
            {
                int precision = (radix >= -14) ? -radix : 14;
                fmt = fmt_GFx_ASUtils[precision - 1];
                radix = 10;
            }
            if (IsNaNOrInfinity(value))
            {
                if (IsNaN(value))
                    SFstrcpy(destStr, destStrSize, "NaN");
                else if (IsPOSITIVE_INFINITY(value))
                    SFstrcpy(destStr, destStrSize, "Infinity");
                else if (IsNEGATIVE_INFINITY(value))
                    SFstrcpy(destStr, destStrSize, "-Infinity");
            }
            else
            {
                if (radix == 10)
                {
                    SInt32 ival = (SInt32)value;
                    if ((Double)ival == value)
                        return IntToString(ival, destStr, destStrSize);
                    SFsprintf(destStr, destStrSize, fmt, value);
                    for (char* p = destStr; *p; ++p)
                    {
                        if (*p == ',' || *p == '.')
                        {
                            *p = '.';
                            break;
                        }
                    }
                }
                else
                    return IntToString((SInt32)value, destStr, destStrSize, radix);
            }
            return destStr;
        }
    }
}
}   // namespace ns_Scaleform_GFx_NumberUtil_ToString
