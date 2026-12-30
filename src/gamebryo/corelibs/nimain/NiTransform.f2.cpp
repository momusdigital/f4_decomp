// Functions of gamebryo/corelibs/nimain/NiTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <xmmintrin.h>

// @f4 0x141b8fe30  gamebryo/corelibs/nimain/NiTransform.cpp:58
extern "C" bool NiMatrix3_operator_eq(void* a, void* b);

struct Cls {
    uint8_t unk00[0x30];
    float f30;
    float f34;
    float f38;
    float f3c;
};

extern "C" bool NiTransform_operator_ne(Cls* self, Cls* xform)
{
    if (NiMatrix3_operator_eq(self, xform) &&
        self->f30 == xform->f30 &&
        self->f34 == xform->f34 &&
        self->f38 == xform->f38 &&
        self->f3c == xform->f3c)
    {
        return false;
    }
    return true;
}

// @f4 0x141b8fea0  gamebryo/corelibs/nimain/NiTransform.cpp:48
inline unsigned int XMVector4EqualR_(__m128 V1, __m128 V2)
{
    unsigned int CR = 0;
    __m128 vTemp = _mm_cmpeq_ps(V1, V2);
    int iTest = _mm_movemask_ps(vTemp);
    if (iTest == 0xf)
        CR = 0x80;
    else if (!iTest)
        CR = 0x20;
    return CR;
}

inline bool XMComparisonAllTrue_(unsigned int CR) { return (CR & 0x80) == 0x80; }

class NiPoint3 {
public:
    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    float x, y, z;
};

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    bool operator==(const NiMatrix3& mat) const
    {
        return XMComparisonAllTrue_(XMVector4EqualR_(m_pEntry[0].m_kVector, mat.m_pEntry[0].m_kVector)) &&
            XMComparisonAllTrue_(XMVector4EqualR_(m_pEntry[1].m_kVector, mat.m_pEntry[1].m_kVector)) &&
            XMComparisonAllTrue_(XMVector4EqualR_(m_pEntry[2].m_kVector, mat.m_pEntry[2].m_kVector));
    }
    NiPoint4 m_pEntry[3];
};

extern "C" const NiMatrix3 NiMatrix3_IDENTITY;
extern "C" const NiPoint3 NiPoint3_ZERO;

class NiTransform {
public:
    bool IsIdentity() const;
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 0x141b8fea0
bool NiTransform::IsIdentity() const
{
    bool bResult = false;
    if (m_Rotate == NiMatrix3_IDENTITY && m_Translate == NiPoint3_ZERO)
        bResult = fabsf(m_fScale - 1.0f) <= 0.0001;
    return bResult;
}
