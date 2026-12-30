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
    friend class hkSimdInt<512>;

    hkSimdInt<128> m_hi;
    hkSimdInt<128> m_lo;
};

template <>
class hkSimdInt<512>
{
public:
    int countLeadingZeros() const;

private:
    hkSimdInt<256> m_hi;
    hkSimdInt<256> m_lo;
};

// src: PC_PDB_2019 0x141ffa710
int hkSimdInt<512>::countLeadingZeros() const
{
    int highZeros = m_hi.m_hi.countLeadingZeros();
    if (highZeros >= 128)
        highZeros = 128 + m_hi.m_lo.countLeadingZeros();

    int lowZeros = m_lo.m_hi.countLeadingZeros();
    if (lowZeros >= 128)
        lowZeros = 128 + m_lo.m_lo.countLeadingZeros();

    if (highZeros < 256)
        return highZeros;
    return 256 + lowZeros;
}
