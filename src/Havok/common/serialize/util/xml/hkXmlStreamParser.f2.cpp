// Functions of Havok/common/serialize/util/xml/hkXmlStreamParser in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x141942860  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:465
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_ENDIAN_BIG")
#pragma push_macro("HK_FLOAT_EPSILON")
#pragma push_macro("HK_FLOAT_HIGH")
#pragma push_macro("HK_FLOAT_MAX")
#pragma push_macro("HK_FLOAT_MIN")
#pragma push_macro("HK_REAL_EPSILON")
#pragma push_macro("HK_REAL_HIGH")
#pragma push_macro("HK_REAL_MAX")
#pragma push_macro("HK_REAL_MIN")
// src: Havok 2013.2 Source/Common/Serialize/Util/Xml/hkXmlStreamParser.cpp:464, hkXmlStreamParser.h:18, Common/Serialize/Util/Xml/hkFloatParseUtil.h:15, Common/Base/Container/SubString/hkSubString.h:18, Common/Base/Types/hkBaseDefs.h:61, Common/Base/Math/Functions/hkMathFuncs.h:19-36
// src: PC_PDB_2019 0x141942860

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#endif

#define HK_ENDIAN_BIG 0
#define HK_FLOAT_EPSILON FLT_EPSILON
#define HK_FLOAT_MIN FLT_MIN
#define HK_FLOAT_MAX 3.40282e+38f
#define HK_FLOAT_HIGH 1.8446726e+019f
#define HK_REAL_MAX HK_FLOAT_MAX
#define HK_REAL_MIN HK_FLOAT_MIN
#define HK_REAL_EPSILON HK_FLOAT_EPSILON
#define HK_REAL_HIGH HK_FLOAT_HIGH

struct hkSubString
{
    __forceinline int length() const { return int(m_end - m_start); }
    const char* m_start;
    const char* m_end;
};

class hkFloatParseUtil
{
public:
    static hkResult __cdecl parseFloat(const hkSubString& str, hkReal& value);
};

class hkXmlStreamParser : public hkReferencedObject
{
public:
    static hkResult __cdecl parseReal(const hkSubString& subString, hkReal& valueOut);
};

hkResult __cdecl hkXmlStreamParser::parseReal(const hkSubString& subString, hkReal& valueOut)
{
    const int maxLen = 32;

    if (subString.length() < 1 || subString.length() > maxLen)
    {
        return HK_FAILURE;
    }

    if (subString.m_start[0] == 'x')
    {
        hkUint64 v = 0;

        if ((subString.length() != 9) && (subString.length() != 17))
        {
            return HK_FAILURE;
        }

        const char* chars = subString.m_start + 1;
        for (int i = 0; i < subString.length() - 1; i++)
        {
            v = v << 4;

            const char c = chars[i];
            if (c >= '0' && c <= '9')
            {
                v |= (c - '0');
            }
            else if (c >= 'A' && c <= 'F')
            {
                v |= (c - 'A') + 10;
            }
            else if (c >= 'a' && c <= 'f')
            {
                v |= (c - 'a') + 10;
            }
            else
            {
                return HK_FAILURE;
            }
        }

        if (subString.length() == 9)
        {
            hkFloat32 v_lo = *(hkFloat32*)(((hkUint32*)&v) + HK_ENDIAN_BIG);
            valueOut = hkReal(v_lo);
        }
        else if (subString.length() == 17)
        {
            hkDouble64 dval = *(hkDouble64*)&v;
            if (dval == 1.7970e+308) valueOut = HK_REAL_MAX;
            else if (dval == DBL_MIN) valueOut = HK_REAL_MIN;
            else if (dval == DBL_EPSILON) valueOut = HK_REAL_EPSILON;
            else if (dval == 1.8446726e+150) valueOut = HK_REAL_HIGH;
            else valueOut = hkReal(dval);
        }

        return HK_SUCCESS;
    }

    return hkFloatParseUtil::parseFloat(subString, valueOut);
}
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_ENDIAN_BIG")
#pragma pop_macro("HK_FLOAT_EPSILON")
#pragma pop_macro("HK_FLOAT_HIGH")
#pragma pop_macro("HK_FLOAT_MAX")
#pragma pop_macro("HK_FLOAT_MIN")
#pragma pop_macro("HK_REAL_EPSILON")
#pragma pop_macro("HK_REAL_HIGH")
#pragma pop_macro("HK_REAL_MAX")
#pragma pop_macro("HK_REAL_MIN")
