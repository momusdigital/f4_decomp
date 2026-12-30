// Functions of Havok/common/serialize/util/xml/hkFloatParseUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkFloatParseUtil.h"

// @f4 0x1419432b0  Havok/common/serialize/util/xml/hkFloatParseUtil.cpp:47
int hkFloatParseUtil_getFloatType(float value)
{
    uint32_t bits = *(uint32_t*)&value;

    if ((bits & 0x7f800000) != 0x7f800000)
        return 5;

    if (bits == 0x7f800000)
        return 1;

    if (bits == 0xff800000)
        return 0;

    if (bits == 0xffc00000)
        return 4;

    return ((~(bits >> 31)) & 1) | 2;
}

// @f4 0x141943310  Havok/common/serialize/util/xml/hkFloatParseUtil.cpp:73
namespace ns_hkFloatParseUtil_getFloatType_double {
class hkFloatParseUtil
{
public:
    enum Type
    {
        TYPE_INFINITY_NEGATIVE = 0,
        TYPE_INFINITY_POSITIVE = 1,
        TYPE_NAN_NEGATIVE     = 2,
        TYPE_NAN_POSITIVE     = 3,
        TYPE_NAN_CANONICAL    = 4,
        TYPE_NUMBER           = 5
    };

    static Type getFloatType(double f);
};

// src: PC_PDB_2019 0x141943310
hkFloatParseUtil::Type hkFloatParseUtil::getFloatType(double f)
{
    const unsigned long long bits = *reinterpret_cast<const unsigned long long *>(&f);

    if ((bits & 0x7ff0000000000000ULL) != 0x7ff0000000000000ULL)
    {
        return TYPE_NUMBER;
    }
    if (bits == 0x7ff0000000000000ULL)
    {
        return TYPE_INFINITY_POSITIVE;
    }
    if (bits == 0xfff0000000000000ULL)
    {
        return TYPE_INFINITY_NEGATIVE;
    }
    if (bits == 0xfff8000000000000ULL)
    {
        return TYPE_NAN_CANONICAL;
    }
    if ((bits & 0x8000000000000000ULL) != 0)
    {
        return TYPE_NAN_NEGATIVE;
    }
    return TYPE_NAN_POSITIVE;
}
}   // namespace ns_hkFloatParseUtil_getFloatType_double

// @f4 0x141943490  Havok/common/serialize/util/xml/hkFloatParseUtil.cpp:129
namespace ns_hkFloatParseUtil_calcFloatText_float {
extern const char* const s_textLut[];
const char* hkStringBuf_operator_assign_char(hkStringBuf& buf, const char* text);
void hkStringBuf_printf(hkStringBuf& buf, const char* format, ...);

enum FloatType
{
    FLT_FINITE = 5
};

FloatType hkFloatParseUtil_getFloatType(float value);

static inline void CalcFloatText(float a, hkStringBuf& buf)
{
    FloatType type = hkFloatParseUtil_getFloatType(a);
    if (type == FLT_FINITE)
        hkStringBuf_printf(buf, "%g", a);
    else
        hkStringBuf_operator_assign_char(buf, s_textLut[type]);
}

void hkFloatParseUtil_calcFloatText(float a, hkStringBuf& buf)
{
    CalcFloatText(a, buf);
}
}   // namespace ns_hkFloatParseUtil_calcFloatText_float

// @f4 0x141943500  Havok/common/serialize/util/xml/hkFloatParseUtil.cpp:142
namespace ns_hkFloatParseUtil_calcFloatText_double {

// src: PC_PDB_2019
class hkFloatParseUtil {
public:
    enum Type { TYPE_NORMAL = 5 };   // type name from the callee symbol; enumerator named here, value from the compare

    static Type getFloatType(double a);
    static void calcFloatText(double a, hkStringBuf& buf);
};

extern const char* const s_textLut[];   // the text of each special (non-normal) float type

// Writes a double as text: "%g" for ordinary values, the fixed text of its type otherwise.
// src: PC_PDB_2019 0x141943500
void hkFloatParseUtil::calcFloatText(double a, hkStringBuf& buf)
{
    Type type = getFloatType(a);
    if (type == TYPE_NORMAL) {
        buf.printf("%g", a);
        return;
    }
    buf = s_textLut[type];
}
}   // namespace ns_hkFloatParseUtil_calcFloatText_double

// @f4 0x141943560  Havok/common/serialize/util/xml/hkFloatParseUtil.cpp:155
namespace ns_hkFloatParseUtil_calcFloatTextWithPoint_float {

class hkFloatParseUtil
{
public:
    enum Type { T0, T1, T2, T3, T4, T5, T6 };
    static Type getFloatType(float a);
    static void calcFloatTextWithPoint(float a, hkStringBuf& buf);
};

extern const char* s_textLut[];

// src: PC_PDB_2019 0x141943560
void hkFloatParseUtil::calcFloatTextWithPoint(float a, hkStringBuf& buf)
{
    Type t = getFloatType(a);
    if (t == 5)
    {
        buf.printf("%g", (double)a);
        if (buf.indexOf('.', 0, 0x7fffffff) == -1)
            buf += ".0";
    }
    else
    {
        buf = s_textLut[t];
    }
}
}   // namespace ns_hkFloatParseUtil_calcFloatTextWithPoint_float

// @f4 0x1419435f0  Havok/common/serialize/util/xml/hkFloatParseUtil.cpp:170
namespace ns_hkFloatParseUtil_calcFloatTextWithPoint_double {

class hkFloatParseUtil
{
public:
    enum Type { T0, T1, T2, T3, T4, TYPE_NORMAL };
    static Type getFloatType(double a);
    static void calcFloatTextWithPoint(double a, hkStringBuf& buf);
};

extern const char* s_textLut[];

// src: PC_PDB_2019 0x1419435f0
void hkFloatParseUtil::calcFloatTextWithPoint(double a, hkStringBuf& buf)
{
    Type type = getFloatType(a);
    if (type == TYPE_NORMAL)
    {
        buf.printf("%g", a);
        if (buf.indexOf('.', 0, 0x7fffffff) == -1)
            buf += ".0";
    }
    else
        buf = s_textLut[type];
}
}   // namespace ns_hkFloatParseUtil_calcFloatTextWithPoint_double

// @f4 0x141943680  Havok/common/serialize/util/xml/hkFloatParseUtil.cpp:185
// src: PC_PDB_2019 0x141943680
// Havok/Common/Serialize/Util/Xml/hkFloatParseUtil.cpp

struct hkSubString
{
    const char* m_start;
    const char* m_end;
    hkBool operator==(const char* rhs) const;
};

extern const char* const s_textLut[];
extern const int hkFloatParseUtil_s_valuesLut[];


hkResult hkFloatParseUtil::parseFloat(const hkSubString& str, float& valueOut)
{
    if ((int)(str.m_end - str.m_start) > 0x40)
        return HK_FAILURE;

    const char* start = str.m_start;
    const char* end = str.m_end;
    char buffer[0x50];
    const char* p = start;
    for (; p < end; ++p)
    {
        if (*p == '#')
            goto special;
    }
    hkString::strNcpy(buffer, start, (int)(end - start));
    buffer[end - start] = 0;
    valueOut = hkString::atof(buffer);
    return HK_SUCCESS;

special:
    int i = 0;
    const char* const* text = s_textLut;
    do
    {
        if ((str == *text))
        {
            *(unsigned int*)&valueOut = hkFloatParseUtil_s_valuesLut[i];
            return HK_SUCCESS;
        }
        ++text;
        ++i;
    } while ((intptr_t)text < (intptr_t)"-1.#INF00");
    return HK_FAILURE;
}
