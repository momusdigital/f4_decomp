// Functions of Umbra/Random in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <intrin.h>
#include <math.h>

// @f4 0x14291d870
void Umbra_Random_reset(void*, uint32_t);

void* Umbra_Random_ctor(void* object, uint32_t value)
{
    Umbra_Random_reset(object, value | 0xffffffff);
    return object;
}

// @f4 0x14291d890
namespace ns_Umbra_Random_get {
namespace Umbra
{
    // src: PDB 1.10.155
    struct Random
    {
        int32_t unknown000;
        int32_t unknown004;
        uint32_t unknown008[11];

        float get();
    };

    float Random::get()
    {
        uint32_t value = unknown008[unknown004] + unknown008[unknown000];
        value = (value << 13) | (value >> 19);
        unknown008[unknown000] = value;
        unknown000 -= 1;
        unknown000 += (unknown000 >> 31) & 11;
        uint32_t bits = (value & 0x7fffff) | 0x3f800000;
        unknown004 -= 1;
        unknown004 += (unknown004 >> 31) & 11;
        return *reinterpret_cast<float*>(&bits) - 1.0f;
    }
}
}   // namespace ns_Umbra_Random_get

// @f4 0x14291d900
namespace ns_Umbra_Random_getI {
namespace Umbra
{
class Random
{
 public:
    unsigned int getI();

 private:
    int m_i;
    int m_j;
    unsigned int m_table[11];
};

// src: PDB 1.10.155 0x14291d900 (Umbra::Random::getI)
unsigned int Random::getI()
{
    unsigned int result = m_table[m_i] = _rotl(m_table[m_j] + m_table[m_i], 13);
    m_i--;
    m_i += (m_i >> 31) & 11;
    m_j--;
    m_j += (m_j >> 31) & 11;
    return result;
}
}
}   // namespace ns_Umbra_Random_getI

// @f4 0x14291d950
namespace ns_Umbra_Random_reset {
namespace Umbra
{
class Random
{
 public:
    unsigned int getI()
    {
        unsigned int result = m_table[m_i] = _rotl(m_table[m_j] + m_table[m_i], 13);
        m_i--;
        m_i += (m_i >> 31) & 11;
        m_j--;
        m_j += (m_j >> 31) & 11;
        return result;
    }

    float get();
    void reset(unsigned int seed);

 private:
    int m_i;
    int m_j;
    unsigned int m_table[11];
};

// src: PDB 1.10.155 0x14291d950 (Umbra::Random::reset)
void Random::reset(unsigned int seed)
{
    if (!seed)
        seed = 0xffffffff;
    for (int i = 0; i < 11; i++)
    {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        m_table[i] = seed;
    }
    m_i = 0;
    m_j = 7;
    for (int i = 0; i < 9; i++)
        getI();
}
}
}   // namespace ns_Umbra_Random_reset
