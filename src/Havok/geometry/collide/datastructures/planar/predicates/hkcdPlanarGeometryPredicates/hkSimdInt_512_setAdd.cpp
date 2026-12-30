#include "f4_common.h"
#include <emmintrin.h>

template <int N> class hkSimdInt;

template <>
class hkSimdInt<256>
{
public:
    __m128i m_lo;       // 0x00
    __m128i m_hi;       // 0x10
};

template <>
class hkSimdInt<512>
{
public:
    void setAdd(const hkSimdInt<512>& origA, const hkSimdInt<512>& origB);
    void setUnsignedAdd(const hkSimdInt<256>& a, const hkSimdInt<256>& b);

    hkSimdInt<256> m_hi;    // 0x00
    hkSimdInt<256> m_lo;    // 0x20
};

// src: PC_PDB_2019 0x141ffaad0
void hkSimdInt<512>::setAdd(const hkSimdInt<512>& origA, const hkSimdInt<512>& origB)
{
    hkSimdInt<512> a = origA;
    hkSimdInt<512> b = origB;
    hkSimdInt<512> loA_loB;
    loA_loB.setUnsignedAdd(a.m_lo, b.m_lo);
    hkSimdInt<512> hiA_hiB;
    hiA_hiB.setUnsignedAdd(a.m_hi, b.m_hi);
    a.setUnsignedAdd(hiA_hiB.m_lo, loA_loB.m_hi);
    m_lo = loA_loB.m_lo;
    m_hi = a.m_lo;
}
