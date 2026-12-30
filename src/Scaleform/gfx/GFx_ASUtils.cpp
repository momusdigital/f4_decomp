// Functions of Scaleform/gfx/GFx_ASUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <new>

// @f4 0x1421ae1e0  Scaleform/gfx/GFx_ASUtils.cpp:135
extern unsigned char mask_GFx_ASUtils[];
void Scaleform_GFx_ASUtils_EscapeWithMask(void*, void*, void*, void*);

void Scaleform_GFx_ASUtils_Escape(void* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_GFx_ASUtils_EscapeWithMask(apArg1, apArg2, apArg3, mask_GFx_ASUtils);
}

// @f4 0x1421ae1f0  Scaleform/gfx/GFx_ASUtils.cpp:143
extern unsigned char mask_GFx_ASUtils_2[];
void Scaleform_GFx_ASUtils_EscapeWithMask(void*, void*, void*, void*);

void Scaleform_GFx_ASUtils_EscapePath(void* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_GFx_ASUtils_EscapeWithMask(apArg1, apArg2, apArg3, mask_GFx_ASUtils_2);
}

// @f4 0x1421ae3c0  Scaleform/gfx/GFx_ASUtils.cpp:270
namespace ns_Scaleform_GFx_ASUtils_AS3_Formatter_EscapeWithMask {
namespace Scaleform
{

class String
{
public:
    void AppendString(const char* str, __int64 length);
};

namespace UTF8Util
{
unsigned long DecodeNextChar_Advance0(const char** pstr);
}

namespace GFx { namespace ASUtils { namespace AS3 {

class Formatter
{
    char Buf[512];
    char* Endp;
    char* pBuf;

    void WriteHexWord(unsigned short value);

    inline void WriteHexDigit(unsigned char digit)
    {
        if (digit < 10)
            *pBuf++ = (char)(digit + '0');
        else
            *pBuf++ = (char)(digit + 'A' - 10);
    }

    inline void WriteHexByte(unsigned char byte)
    {
        WriteHexDigit(byte >> 4);
        WriteHexDigit(byte & 0xF);
    }

public:
    // src: PC_PDB_2019 0x1421ae3c0
    void EscapeWithMask(const char* psrc, unsigned __int64 length, Scaleform::String& escapedStr,
                        const unsigned int* escapeMask, bool useUtf8);
};

} } } } // namespace Scaleform::GFx::ASUtils::AS3

void Scaleform::GFx::ASUtils::AS3::Formatter::EscapeWithMask(const char* psrc, unsigned __int64 length,
                                                             Scaleform::String& escapedStr,
                                                             const unsigned int* escapeMask, bool useUtf8)
{
    const char* pend = psrc + length;
    pBuf = Buf;

    while (psrc < pend)
    {
        const char* pstart = psrc;
        int c = (int)Scaleform::UTF8Util::DecodeNextChar_Advance0(&psrc);

        if (pBuf + 7 >= Endp)
        {
            *pBuf = 0;
            escapedStr.AppendString(Buf, -1);
            pBuf = Buf;
        }

        if (c < 0x80 && (escapeMask[c / 32] & (1 << (c % 32))))
        {
            *pBuf++ = (char)c;
        }
        else if (c & 0xFF00)
        {
            if (!useUtf8)
            {
                *pBuf++ = '%';
                *pBuf++ = 'u';
                WriteHexWord((unsigned short)c);
            }
            else
            {
                while (pstart < psrc)
                {
                    *pBuf++ = '%';
                    WriteHexByte((unsigned char)*pstart);
                    ++pstart;
                }
            }
        }
        else
        {
            *pBuf++ = '%';
            WriteHexByte((unsigned char)c);
        }
    }

    *pBuf = 0;
    escapedStr.AppendString(Buf, -1);
}
}   // namespace ns_Scaleform_GFx_ASUtils_AS3_Formatter_EscapeWithMask

// @f4 0x1421ae600  Scaleform/gfx/GFx_ASUtils.cpp:715
// src: PC_PDB_2019 0x1421ae600
char const* Scaleform_GFx_NumberUtil_IntToString(long value, char* destStr, unsigned __int64 destStrSize)
{
    unsigned __int64 last = destStrSize - 1;
    char* result = destStr + last;
    *result = '\0';
    unsigned int count = 0;
    unsigned int magnitude = (unsigned int)abs((int)value);

    for (; count < last; ++count)
    {
        unsigned int quotient = magnitude / 10;
        *--result = (char)('0' + (magnitude - quotient * 10));
        magnitude = quotient;
        if (magnitude == 0) break;
    }

    if (count < last && value < 0)
    {
        *--result = '-';
        return result;
    }
    return result;
}

// @f4 0x1421ae690  Scaleform/gfx/GFx_ASUtils.cpp:649
// src: PC_PDB_2019 0x1421ae690

extern char* Scaleform_GFx_NumberUtil_IntToString(unsigned int val, char* buf, unsigned long long size, int radix);

char* LocalFn(unsigned int val, char* buf, unsigned long long size, int radix) {
    unsigned long long max_digits = size - 1;
    char* p = buf + max_digits;
    *p = 0;
    switch (radix) {
    case 2: {
        char* first_one = 0;
        unsigned int mask = 1;
        unsigned int bit = 0;
        do {
            if ((unsigned long long)bit >= max_digits) {
                break;
            }
            --p;
            if (val & mask) {
                *p = '1';
                first_one = p;
            } else {
                *p = '0';
            }
            mask += mask;
            if (mask == 0) {
                mask = 1;
            }
            ++bit;
        } while (bit < 32);
        if (first_one == 0) {
            return buf + size - 2;
        }
        return first_one;
    }
    case 8: {
        unsigned int i = 0;
        if (max_digits != 0) {
            do {
                unsigned char c = (unsigned char)val & 7;
                --p;
                val >>= 3;
                *p = (char)(c + '0');
                if (val == 0) {
                    return p;
                }
                ++i;
            } while ((unsigned long long)i < max_digits);
        }
        return p;
    }
    case 16: {
        unsigned int i = 0;
        if (max_digits != 0) {
            do {
                unsigned char c = (unsigned char)val & 0xf;
                --p;
                *p = (char)(c <= 9 ? c + '0' : c + 0x57);
                val >>= 4;
                if (val == 0) {
                    return p;
                }
                ++i;
            } while ((unsigned long long)i < max_digits);
        }
        return p;
    }
    default:
        return Scaleform_GFx_NumberUtil_IntToString(val, buf, size, radix);
    }
}

// @f4 0x1421ae800  Scaleform/gfx/GFx_ASUtils.cpp:475
namespace ns_Scaleform_GFx_NumberUtil_IsNEGATIVE_ZERO {
// src: reasoned: same bit-exact zero test as IsPOSITIVE_ZERO, against GFxNEGATIVE_ZERO_Bytes

namespace Scaleform { namespace GFx { namespace NumberUtil {
bool IsNEGATIVE_ZERO(double v);
}}}

extern const unsigned __int64 GFxNEGATIVE_ZERO_Bytes;

bool Scaleform::GFx::NumberUtil::IsNEGATIVE_ZERO(double v)
{
    return memcmp(&v, &GFxNEGATIVE_ZERO_Bytes, 8) == 0;
}
}   // namespace ns_Scaleform_GFx_NumberUtil_IsNEGATIVE_ZERO

// @f4 0x1421ae820  Scaleform/gfx/GFx_ASUtils.cpp:470
namespace ns_Scaleform_GFx_NumberUtil_IsPOSITIVE_ZERO {
// src: PC_PDB_2019 0x1421ae820

namespace Scaleform { namespace GFx { namespace NumberUtil {
bool IsPOSITIVE_ZERO(double v);
}}}

extern const unsigned __int64 GFxPOSITIVE_ZERO_Bytes;

bool Scaleform::GFx::NumberUtil::IsPOSITIVE_ZERO(double v)
{
    return memcmp(&v, &GFxPOSITIVE_ZERO_Bytes, 8) == 0;
}
}   // namespace ns_Scaleform_GFx_NumberUtil_IsPOSITIVE_ZERO

// @f4 0x1421ae840  Scaleform/gfx/GFx_ASUtils.cpp:22
namespace ns_Scaleform_GFx_ASUtils_IsWhiteSpace {
namespace Scaleform { namespace GFx { namespace ASUtils
{
    typedef unsigned long UInt32;

    // ECMAScript white space and line terminators, plus the Unicode space separators.
    // src: PC_PDB_2019 0x1421ae840
    bool IsWhiteSpace(unsigned long c)
    {
        return c == 0x0020
            || (c >= 0x0009 && c <= 0x000D)
            || (c >= 0x2000 && c <= 0x200B)
            || c == 0x2028
            || c == 0x2029
            || c == 0x205F
            || c == 0x3000;
    }
} } }
}   // namespace ns_Scaleform_GFx_ASUtils_IsWhiteSpace

// @f4 0x1421ae880  Scaleform/gfx/GFx_ASUtils.cpp:467
extern uint64_t GFxMAX_VALUE_Bytes;

double Scaleform_GFx_NumberUtil_MAX_VALUE()
{
    double result;
    memcpy(&result, &GFxMAX_VALUE_Bytes, sizeof(result));
    return result;
}

// @f4 0x1421ae8a0  Scaleform/gfx/GFx_ASUtils.cpp:466
namespace ns_Scaleform_GFx_NumberUtil_MIN_VALUE {
// The 8-byte word that holds the smallest finite number.
extern unsigned __int64 GFxMIN_VALUE_Bytes;

namespace Scaleform {
namespace GFx {
namespace NumberUtil {

double MIN_VALUE();

} // namespace NumberUtil
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421ae8a0
double Scaleform::GFx::NumberUtil::MIN_VALUE()
{
    unsigned __int64 v = GFxMIN_VALUE_Bytes;
    return *(double*)&v;
}
}   // namespace ns_Scaleform_GFx_NumberUtil_MIN_VALUE

// @f4 0x1421ae8c0  Scaleform/gfx/GFx_ASUtils.cpp:463
namespace ns_Scaleform_GFx_NumberUtil_NEGATIVE_INFINITY {
namespace Scaleform
{
namespace GFx
{
// Number constants the script engine hands out.
class NumberUtil
{
public:
    static double NEGATIVE_INFINITY();
};
}
}

// Bit pattern of the constant.
extern const unsigned __int64 GFxNEGATIVE_INFINITY_Bytes;

// src: PC_PDB_2019 0x1421ae8c0
double Scaleform::GFx::NumberUtil::NEGATIVE_INFINITY()
{
    union
    {
        unsigned __int64 bits;
        double value;
    } v;
    v.bits = GFxNEGATIVE_INFINITY_Bytes;
    return v.value;
}
}   // namespace ns_Scaleform_GFx_NumberUtil_NEGATIVE_INFINITY

// @f4 0x1421ae8e0  Scaleform/gfx/GFx_ASUtils.cpp:465
namespace ns_Scaleform_GFx_NumberUtil_NEGATIVE_ZERO {
// src: PC_PDB_2019 0x1421ae8e0

// The stored bit pattern of negative zero; going through the global keeps the sign bit from being
// folded away by the compiler.
extern unsigned __int64 GFxNEGATIVE_ZERO_Bytes;

namespace Scaleform
{
namespace GFx
{

class NumberUtil
{
public:
    static double NEGATIVE_ZERO();
};

}  // namespace GFx
}  // namespace Scaleform

double Scaleform::GFx::NumberUtil::NEGATIVE_ZERO()
{
    double v;
    memcpy(&v, &GFxNEGATIVE_ZERO_Bytes, sizeof(v));
    return v;
}
}   // namespace ns_Scaleform_GFx_NumberUtil_NEGATIVE_ZERO

// @f4 0x1421ae900  Scaleform/gfx/GFx_ASUtils.cpp:461
namespace ns_Scaleform_GFx_NumberUtil_NaN {
// The 8-byte word that holds positive infinity.
extern unsigned __int64 GFxNaN_Bytes;

namespace Scaleform {
namespace GFx {
namespace NumberUtil {

double POSITIVE_INFINITY();

} // namespace NumberUtil
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421ae900
double Scaleform::GFx::NumberUtil::POSITIVE_INFINITY()
{
    unsigned __int64 v = GFxNaN_Bytes;
    return *(double*)&v;
}
}   // namespace ns_Scaleform_GFx_NumberUtil_NaN

// @f4 0x1421ae920  Scaleform/gfx/GFx_ASUtils.cpp:462
namespace ns_Scaleform_GFx_NumberUtil_POSITIVE_INFINITY {
namespace Scaleform
{
namespace GFx
{
// Number constants the script engine hands out.
class NumberUtil
{
public:
    static double POSITIVE_INFINITY();
};
}
}

// Bit pattern of the constant.
extern const unsigned __int64 GFxPOSITIVE_INFINITY_Bytes;

// src: PC_PDB_2019 0x1421ae920
double Scaleform::GFx::NumberUtil::POSITIVE_INFINITY()
{
    union
    {
        unsigned __int64 bits;
        double value;
    } v;
    v.bits = GFxPOSITIVE_INFINITY_Bytes;
    return v.value;
}
}   // namespace ns_Scaleform_GFx_NumberUtil_POSITIVE_INFINITY

// @f4 0x1421ae940  Scaleform/gfx/GFx_ASUtils.cpp:464
namespace ns_Scaleform_GFx_NumberUtil_POSITIVE_ZERO {
// src: PC_PDB_2019 0x1421ae940

// The stored bit pattern of positive zero; going through the global keeps the compiler from folding
// the constant away.
extern unsigned __int64 GFxPOSITIVE_ZERO_Bytes;

namespace Scaleform
{
namespace GFx
{

class NumberUtil
{
public:
    static double POSITIVE_ZERO();
};

}  // namespace GFx
}  // namespace Scaleform

double Scaleform::GFx::NumberUtil::POSITIVE_ZERO()
{
    double v;
    memcpy(&v, &GFxPOSITIVE_ZERO_Bytes, sizeof(v));
    return v;
}
}   // namespace ns_Scaleform_GFx_NumberUtil_POSITIVE_ZERO

// @f4 0x1421ae960  Scaleform/gfx/GFx_ASUtils.cpp:224
namespace ns_Scaleform_GFx_ASUtils_AS3_Formatter_ReadHex {
// src: PC_PDB_2019 0x1421ae960

namespace Scaleform
{
    namespace GFx
    {
        namespace ASUtils
        {
            namespace AS3
            {
                class Formatter
                {
                private:
                    unsigned short ReadHex(const char*& pStr, const char* end, unsigned char max_chars);
                };
            }
        }
    }
}

unsigned short Scaleform::GFx::ASUtils::AS3::Formatter::ReadHex(const char*& pStr, const char* end, unsigned char max_chars)
{
    const char* start = pStr;
    unsigned short value = 0;

    for (int i = 0; i < max_chars; ++i)
    {
        const char* p = pStr;
        if (p >= end)
            break;

        char c = *p;
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')))
            break;

        pStr = p + 1;

        unsigned char digit;
        if (c >= '0' && c <= '9')
            digit = c - '0';
        else if (c >= 'A' && c <= 'F')
            digit = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f')
            digit = c - 'a' + 10;
        else
            digit = 0;

        value <<= 4;
        value |= digit;
    }

    if (pStr - start < max_chars)
        pStr = start;

    return value;
}
}   // namespace ns_Scaleform_GFx_ASUtils_AS3_Formatter_ReadHex

// @f4 0x1421aea50  Scaleform/kernel/SF_Std.h:488
namespace ns_Scaleform_SFtoupper {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{

int SFtoupper(int c)
{
    return ((uint32_t)c - 0x61 <= 0x19) ? (c - 0x20) : c;
}

}
}   // namespace ns_Scaleform_SFtoupper

// @f4 0x1421aea60  Scaleform/gfx/GFx_ASUtils.cpp:28
namespace ns_Scaleform_GFx_ASUtils_SkipWhiteSpace_String {
namespace Scaleform {

class String
{
public:
    struct DataDesc;
    DataDesc* pData;

    unsigned __int64 GetLength() const;
    unsigned long GetCharAt(unsigned __int64 index) const;
};

namespace GFx {
namespace ASUtils {

// src: PC_PDB_2019 0x1421aea60
unsigned long SkipWhiteSpace(String const& str)
{
    unsigned long i = 0;
    unsigned int len = (unsigned int)str.GetLength();
    if (len > 0)
    {
        unsigned __int64 const mask = 0x30000000fffULL;
        while (i < len)
        {
            unsigned long c = str.GetCharAt(i);
            if (c == 0x20 || (unsigned long)(c - 9) <= 4) ;
            else {
                unsigned long idx = c - 0x2000;
                if (idx <= 0x29 && (mask & (1ULL << idx))) ;
                else if (c == 0x205f) ;
                else if (c != 0x3000) break;
            }
            ++i;
        }
    }
    return i;
}

} // namespace ASUtils
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ASUtils_SkipWhiteSpace_String

// @f4 0x1421aeb00  Scaleform/gfx/GFx_ASUtils.cpp:43
namespace ns_Scaleform_GFx_ASUtils_SkipWhiteSpace_char {
// ?DecodeNextChar_Advance0@UTF8Util@Scaleform@@YAKPEAPEBD@Z
extern "C" unsigned long Scaleform_UTF8Util_DecodeNextChar_Advance0(char const** p);

namespace Scaleform {
namespace GFx {
namespace ASUtils {

// src: PC_PDB_2019 0x1421aeb00
char const* SkipWhiteSpace(char const* str, unsigned __int64 len)
{
    char const* end = str + len;
    char const* result = str;
    while (str < end)
    {
        unsigned long c = Scaleform_UTF8Util_DecodeNextChar_Advance0(&str);
        if (c == 0x20 || (unsigned long)(c - 9) <= 4) ;
        else {
            unsigned long idx = c - 0x2000;
            if (idx <= 0x29 && (0x30000000fffULL & (1ULL << idx))) ;
            else if (c == 0x205f) ;
            else if (c != 0x3000) break;
        }
        result = str;
    }
    return result;
}

} // namespace ASUtils
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ASUtils_SkipWhiteSpace_char

// @f4 0x1421af570  Scaleform/gfx/GFx_ASUtils.cpp:323
namespace ns_Scaleform_GFx_ASUtils_AS3_Formatter_Unescape {
namespace Scaleform {

class String
{
public:
    struct DataDesc;
    DataDesc* pData;

    void AppendString(char const* pstr, __int64 len = -1);
};

namespace UTF8Util {
void EncodeChar(char* buf, __int64* ppos, unsigned int ucs4Char);
}

namespace GFx {
namespace ASUtils {
namespace AS3 {

class Formatter
{
public:
    char Buf[512];
    char* Endp;
    char* pBuf;

    // src: PC_PDB_2019 0x1421af570
    bool Unescape(char const* psrc, unsigned __int64 length, Scaleform::String& unescapedStr, bool useUtf8);

private:
    __forceinline unsigned short ReadHex(char const*& psrc, char const* pend, unsigned char digits);
};

__forceinline unsigned short Formatter::ReadHex(char const*& psrc, char const* pend, unsigned char digits)
{
    unsigned short val = 0;
    char const* pstart = psrc;
    int count = 0;
    while (count < digits)
    {
        if (psrc >= pend)
            break;
        char c = *psrc;
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')))
            break;
        psrc++;
        unsigned char digit;
        if (c >= '0' && c <= '9')
            digit = c - '0';
        else if (c >= 'A' && c <= 'F')
            digit = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f')
            digit = c - 'a' + 10;
        else
            digit = 0;
        val = (val << 4) | digit;
        count++;
    }
    if (psrc - pstart < digits)
        psrc = pstart;
    return val;
}

bool Formatter::Unescape(char const* psrc, unsigned __int64 length, Scaleform::String& unescapedStr, bool useUtf8)
{
    pBuf = Buf;
    char const* pend = psrc + length;
    while (psrc < pend)
    {
        int c = *psrc++;
        if (pBuf + 7 >= Endp)
        {
            *pBuf = 0;
            unescapedStr.AppendString(Buf, -1);
            pBuf = Buf;
        }

        if (c == '%')
        {
            char const* pstart = psrc;
            bool rawByte = useUtf8 && *psrc != 'u';
            unsigned int code;
            if (*psrc == 'u')
                code = ReadHex(psrc, pend, 4);
            else
                code = ReadHex(psrc, pend, 2);

            if (psrc == pstart)
                return false;

            if (rawByte)
            {
                *pBuf++ = (char)code;
            }
            else
            {
                __int64 pos = pBuf - Buf;
                Scaleform::UTF8Util::EncodeChar(Buf, &pos, code);
                pBuf = Buf + pos;
            }
        }
        else
        {
            *pBuf++ = (char)c;
        }
    }

    *pBuf = 0;
    unescapedStr.AppendString(Buf, pBuf - Buf);
    return true;
}

} // namespace AS3
} // namespace ASUtils
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ASUtils_AS3_Formatter_Unescape

// @f4 0x1421af810  Scaleform/gfx/GFx_ASUtils.cpp:193
namespace ns_Scaleform_GFx_ASUtils_AS3_Formatter_WriteHexWord {
namespace Scaleform
{
namespace GFx
{
namespace ASUtils
{
namespace AS3
{

class Formatter
{
public:
    void WriteHexWord(unsigned short v);

private:
    char Buf[512];
    char* Endp;
    char* pBuf;
};

}
}
}
}

// src: PC_PDB_2019 0x1421af810
void Scaleform::GFx::ASUtils::AS3::Formatter::WriteHexWord(unsigned short v)
{
    unsigned char high = static_cast<unsigned char>(v >> 8);

    unsigned char digit = static_cast<unsigned char>(high >> 4);
    if (digit < 10)
        *pBuf = static_cast<char>(digit + 0x30);
    else
        *pBuf = static_cast<char>(digit + 0x37);
    ++pBuf;

    digit = static_cast<unsigned char>(high & 0x0F);
    if (digit < 10)
        *pBuf = static_cast<char>(digit + 0x30);
    else
        *pBuf = static_cast<char>(digit + 0x37);
    ++pBuf;

    unsigned char low = static_cast<unsigned char>(v);
    digit = static_cast<unsigned char>(low >> 4);
    if (digit < 10)
        *pBuf = static_cast<char>(digit + 0x30);
    else
        *pBuf = static_cast<char>(digit + 0x37);
    ++pBuf;

    digit = static_cast<unsigned char>(low & 0x0F);
    if (digit < 10)
        *pBuf = static_cast<char>(digit + 0x30);
    else
        *pBuf = static_cast<char>(digit + 0x37);
    ++pBuf;
}
}   // namespace ns_Scaleform_GFx_ASUtils_AS3_Formatter_WriteHexWord

// @f4 0x1421af8c0  Scaleform/gfx/GFx_ASUtils.cpp:737
int Scaleform_GFx_NumberUtil_readDigit(char c)
{
    if ((uint8_t)(c - 0x30) <= 9)
        return c - 0x30;
    if ((uint8_t)(c - 0x61) <= 0x19)
        return c - 0x57;
    if ((uint8_t)(c - 0x41) <= 0x19)
        return c - 0x37;
    return -1;
}
