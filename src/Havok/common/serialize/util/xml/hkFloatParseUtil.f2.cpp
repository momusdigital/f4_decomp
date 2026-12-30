// Functions of Havok/common/serialize/util/xml/hkFloatParseUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141943390  Havok/common/serialize/util/xml/hkFloatParseUtil.cpp:99
namespace ns_hkFloatParseUtil_equals_float {
// src: PC_PDB_2019 0x141943390

// Classifies a float for the text parser: the infinities, the sign of a
// finite value and of a NaN, and one type for every finite value.
class hkFloatParseUtil {
public:
    enum Type {
        kTypeNegativeInfinity = 0,
        kTypePositiveInfinity = 1,
        kTypeNegativeFinite = 2,
        kTypePositiveFinite = 3,
        kTypeNegativeNaN = 4,
        kTypeFinite = 5
    };

    static Type getFloatType(float value);
    static bool equals(float a, float b);
};

bool hkFloatParseUtil::equals(float a, float b)
{
    Type typeA = getFloatType(a);
    Type typeB = getFloatType(b);
    if (typeA != typeB)
        return false;
    return (typeA != kTypeFinite || a == b) ? 1 : 0;
}
}   // namespace ns_hkFloatParseUtil_equals_float

// @f4 0x141943410  Havok/common/serialize/util/xml/hkFloatParseUtil.cpp:114
class hkFloatParseUtil
{
public:
    enum Type
    {
        TYPE_INF,
        TYPE_NEG_INF,
        TYPE_NAN,
        TYPE_IND,
        TYPE_NEG_ZERO,
        TYPE_FINITE
    };

    static Type getFloatType(double v);
    static bool equals(double a, double b);
};

// Two values are equal when they are of the same kind and, for finite values, numerically equal.
// src: PC_PDB_2019 0x141943410
bool hkFloatParseUtil::equals(double a, double b)
{
    Type typeA = getFloatType(a);
    Type typeB = getFloatType(b);
    if (typeA != typeB)
    {
        return false;
    }
    return typeA != TYPE_FINITE || a == b;
}
