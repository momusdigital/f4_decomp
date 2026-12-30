#include <emmintrin.h>

template <int BitWidth>
class hkSimdInt;

template <>
class hkSimdInt<128>
{
public:
    int countLeadingZeros() const;

private:
    __m128i m_value;
};

template <>
class hkSimdInt<256>
{
public:
    int countLeadingZeros() const;

private:
    hkSimdInt<128> m_hi;
    hkSimdInt<128> m_lo;
};

// src: PC_PDB_2019 0x141f1ca80
int hkSimdInt<256>::countLeadingZeros() const
{
    const int highZeros = m_hi.countLeadingZeros();
    if (highZeros < 128)
        return highZeros;
    return 128 + m_lo.countLeadingZeros();
}
