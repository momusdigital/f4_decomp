// Functions of Scaleform/kernel/SF_Random in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x142355780  Scaleform/kernel/SF_Random.cpp:73
namespace ns_Scaleform_Alg_Random_Generator_ctor {
uint64_t Scaleform_Timer_GetTicksMs();
uint64_t Scaleform_Alg_Random_Generator_SeedRandom(uint64_t, uint32_t);

uint64_t Scaleform_Alg_Random_Generator_ctor(uint64_t self)
{
    *reinterpret_cast<uint32_t*>(self + 0x20) = 0x587c4;
    *reinterpret_cast<uint32_t*>(self + 0x24) = 7;
    const uint64_t callResult1 = Scaleform_Timer_GetTicksMs();
    Scaleform_Alg_Random_Generator_SeedRandom(self, static_cast<uint32_t>(callResult1));
    return self;
}
}   // namespace ns_Scaleform_Alg_Random_Generator_ctor

// @f4 0x1423557b0  Scaleform/kernel/SF_Random.cpp:125
namespace ns_Scaleform_Alg_Random_Generator_GetUnitFloat {
namespace Scaleform { namespace Alg { namespace Random {

class Generator
{
public:
    uint32_t Q[8];
    uint32_t C;
    uint32_t I;

    uint32_t NextRandom()
    {
        uint64_t t, a = 716514398U;
        uint32_t x, r = 0xfffffffe;
        I = (I + 1) & 7;
        t = a * Q[I] + C;
        C = uint32_t(t >> 32);
        x = uint32_t(t + C);
        if (x < C)
        {
            x++;
            C++;
        }
        return (Q[I] = r - x);
    }

    float GetUnitFloat();
};

// src: PC_PDB_2019 0x1423557b0
float Generator::GetUnitFloat()
{
    return (NextRandom() >> 8) / 16777215.0f;
}

}}}
}   // namespace ns_Scaleform_Alg_Random_Generator_GetUnitFloat

// @f4 0x142355810  Scaleform/kernel/SF_Random.cpp:35
// State for the small PRNG that backs this helper.
extern "C" {
extern uint32_t Generator_1_I;      // ring index
extern uint32_t Generator_1[8];   // ring of saved generator values
extern uint32_t Generator_1_C;      // multiplier/seed accumulator
extern float real_4b7fffff;         // normalization divisor
}

// Scaleform_Alg_Random_GetUnitFloat: 108 bytes.
float Scaleform_Alg_Random_GetUnitFloat(void)
{
    uint32_t index = (Generator_1_I + 1u) & 7u;
    Generator_1_I = index;

    uint64_t value = Generator_1[index];
    uint64_t product = value * 0x2ab5245eULL + Generator_1_C;
    uint32_t high = (uint32_t)(product >> 32);
    Generator_1_C = high;

    uint32_t mixed = (uint32_t)(product >> 32) + (uint32_t)product;
    if (mixed < high) {
        ++mixed;
        ++high;
        Generator_1_C = high;
    }

    uint32_t next = (uint32_t)-2 - mixed;
    Generator_1[index] = next;
    return (float)(next >> 8) / real_4b7fffff;
}

// @f4 0x142355880  Scaleform/kernel/SF_Random.cpp:100
struct RandomGenerator {
    uint32_t Scaleform_Alg_Random_Generator_NextRandom();

    uint32_t state[8];
    uint32_t carry;
    uint32_t index;
};

// Returns the next value of the multiply-with-carry sequence.
uint32_t RandomGenerator::Scaleform_Alg_Random_Generator_NextRandom() {
    index = (index + 1) & 7;
    uint32_t* slot = &state[index];
    uint64_t product = static_cast<uint64_t>(*slot) * 0x2ab5245e + carry;
    carry = static_cast<uint32_t>(product >> 32);
    uint32_t value = static_cast<uint32_t>(product) + carry;
    if (value < carry) {
        ++value;
        ++carry;
    }
    return *slot = 0xfffffffe - value;
}

// @f4 0x1423558d0  Scaleform/kernel/SF_Random.cpp:25
namespace ns_Scaleform_Alg_Random_NextRandom {
extern unsigned int Generator_1[8];
extern unsigned int Generator_1_C;
extern unsigned int Generator_1_I;
namespace Scaleform { namespace Alg {
class Random
{
public:
    static unsigned long NextRandom();
};
// src: PC_PDB_2019 0x1423558d0
unsigned long Random::NextRandom()
{
    Generator_1_I = (Generator_1_I + 1) & 7;
    unsigned int* pSeed = &Generator_1[Generator_1_I];
    unsigned long long t = (unsigned long long)0x2ab5245e * *pSeed + Generator_1_C;
    Generator_1_C = (unsigned int)(t >> 32);
    unsigned int x = (unsigned int)t + Generator_1_C;
    if (x < Generator_1_C)
    {
        x++;
        Generator_1_C++;
    }
    return *pSeed = 0xfffffffe - x;
}
}}
}   // namespace ns_Scaleform_Alg_Random_NextRandom

// @f4 0x142355930  Scaleform/kernel/SF_Random.cpp:84
namespace ns_Scaleform_Alg_Random_Generator_SeedRandom {
// src: reasoned name (complement-multiply-with-carry generator, lag 8: Marsaglia's start carry 362436)
class CMWCRandom {
public:
    void Seed(uint32_t seed);

    uint32_t state[8];
    uint32_t carry;
    uint32_t index;
};

// fills the lag table from an xorshift sequence started at seed, then resets the carry and the index
void CMWCRandom::Seed(uint32_t seed)
{
    uint32_t x = seed;
    for (int i = 0; i < 8; i++) {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        state[i] = x;
    }
    carry = 362436;
    index = 7;
}
}   // namespace ns_Scaleform_Alg_Random_Generator_SeedRandom

// @f4 0x142355a40  Scaleform/kernel/SF_Random.cpp:30
namespace ns_Scaleform_Alg_Random_SeedRandom {
extern unsigned char Generator_1[];
void Scaleform_Alg_Random_Generator_SeedRandom(void*, int);

void Scaleform_Alg_Random_SeedRandom(unsigned long seed)
{
    Scaleform_Alg_Random_Generator_SeedRandom(Generator_1, seed);
}
}   // namespace ns_Scaleform_Alg_Random_SeedRandom

// @f4 0x142355a50
namespace f4m_142355a50 {
extern "C" __int64 __cdecl _time64(__int64* timeValue);

// src: reasoned tail-call wrapper for _time64
__int64 __cdecl Time64Thunk(__int64* timeValue)
{
    return _time64(timeValue);
}
}   // namespace f4m_142355a50

// @f4 0x142356f80
namespace f4m_142356f80 {
// src: REASONED initializes selected object fields from the argument and defaults.
void InitializeFieldsFromArgumentAt8And20And10And18And0(uint8_t* fields, uint64_t value) {
    fields[8] = 0x0;
    *reinterpret_cast<uint64_t*>(fields + 32) = value;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
}
}   // namespace f4m_142356f80

// @f4 0x142357000
namespace f4m_142357000 {
// src: REASONED initializes selected object fields from the argument and defaults.
void InitializeFieldsFromArgumentAt28And0And8And20And18And10(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 40) = value;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
}
}   // namespace f4m_142357000

// @f4 0x142b31710  Scaleform/kernel/SF_Random.cpp:22
namespace ns_init_Scaleform_Alg_Generator_1 {
// src: reasoned name (complement-multiply-with-carry generator, lag 8: Marsaglia's start carry 362436)
class CMWCRandom {
public:
    uint32_t state[8];
    uint32_t carry;
    uint32_t index;
};

uint32_t Scaleform_Timer_GetTicksMs();
void Scaleform_Alg_Random_Generator_SeedRandom(CMWCRandom* random, uint32_t seed);
extern CMWCRandom Generator_1;

// seeds the shared generator from the system tick count at startup
void init_Scaleform_Alg_Generator_1()
{
    Scaleform_Alg_Random_Generator_SeedRandom(&Generator_1, Scaleform_Timer_GetTicksMs());
}
}   // namespace ns_init_Scaleform_Alg_Generator_1
