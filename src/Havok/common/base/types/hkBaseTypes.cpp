// Functions of Havok/common/base/types/hkBaseTypes in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1416a50f0  Havok/common/base/types/hkBaseTypes.cpp:80
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef int32_t hkInt32;

class hkUFloat8
{
public:
    hkUFloat8& operator=(const float& fv);

protected:
    static hkUint16 getEncodedFloat(hkUint8 index);

    static float decodeFloat(hkUint16 encoded)
    {
        union
        {
            hkInt32 i;
            float f;
        } u;
        u.i = (encoded + 0x3b800) << 12;
        return encoded ? u.f : 0.0f;
    }

public:
    hkUint8 m_value;
};

// Encodes the value as the nearest of the 256 table entries (a binary search over the increasing table).
// src: PC_PDB_2019 0x1416a50f0
hkUFloat8& hkUFloat8::operator=(const float& fv)
{
    if (decodeFloat(getEncodedFloat(1)) > fv)
    {
        m_value = 0;
        return *this;
    }

    int min = 0;
    int max = 256;
    int mid = 128;
    for (int i = 6; i >= 0; i--)
    {
        if (decodeFloat(getEncodedFloat(hkUint8(mid))) < fv)
            min = mid;
        else
            max = mid;
        mid = (min + max) >> 1;
    }
    if (decodeFloat(getEncodedFloat(hkUint8(mid))) < fv && mid < 255)
        mid++;
    m_value = hkUint8(mid);
    return *this;
}
