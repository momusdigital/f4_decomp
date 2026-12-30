#include "f4_common.h"
#include <xmmintrin.h>
#include "types/hkVector4f.h"


template <int N>
class hkMxVectorfStorage {
public:
    hkVector4f m_vec[N];
};

template <int N>
class hkMxVectorf {
public:
    hkMxVectorfStorage<N> m_vec;

    template <int I>
    void scatter(hkVector4f* base, unsigned short const* indices) const;
};

// src: PC_PDB_2019 0x141f7a6d0
template <>
template <>
void hkMxVectorf<4>::scatter<16>(hkVector4f* base, unsigned short const* indices) const
{
    __m128* d3 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[3]) << 4));
    __m128* d2 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[2]) << 4));
    __m128* d1 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[1]) << 4));
    __m128* d0 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[0]) << 4));
    *d0 = m_vec.m_vec[0].m_quad;
    *d1 = m_vec.m_vec[1].m_quad;
    *d2 = m_vec.m_vec[2].m_quad;
    *d3 = m_vec.m_vec[3].m_quad;
}
