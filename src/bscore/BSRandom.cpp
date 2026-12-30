// Functions of bscore/BSRandom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x141b12b10  bscore/BSRandom.cpp:44
namespace ns_BSRandom_Init {
// src: PC_PDB_2019 0x141b12b10

extern std::mt19937 Generator_2;
extern const float Float01Dist;
extern const float Float01Dist_Par_Max;
extern const float real_2f800000;
extern float Float0To1DistA[512];
extern bool bInitialized_4;

namespace BSRandom {
void Init(unsigned int aSeed);
}

void BSRandom::Init(unsigned int aSeed)
{
    if (!bInitialized_4) {
        Generator_2.seed(1);
        float fRange = Float01Dist_Par_Max - Float01Dist;
        for (float* pValue = Float0To1DistA; pValue != Float0To1DistA + 512; ++pValue)
            *pValue = static_cast<float>(Generator_2()) * real_2f800000 * fRange + Float01Dist;
        bInitialized_4 = true;
    }
    Generator_2.seed(aSeed ? aSeed : 1);
}
}   // namespace ns_BSRandom_Init

// @f4 0x141b12c80  bscore/BSRandom.cpp:64
namespace ns_BSRandom_UnsignedInt_uint {
extern char Generator_2;
extern float Float01Dist_Par_Max;
extern float Float01Dist;
extern float real_2f800000;
extern uint32_t std_mersenne_twister_operator_call(char* generator);

uint32_t BSRandom_UnsignedInt_uint(uint32_t aMax)
{
    if (aMax <= 1)
        return 0;
    float f = ((Float01Dist_Par_Max - Float01Dist) * ((float)(uint64_t)std_mersenne_twister_operator_call(&Generator_2) * real_2f800000) + Float01Dist) * (float)(uint64_t)aMax;
    return (uint32_t)(int64_t)f;
}
}   // namespace ns_BSRandom_UnsignedInt_uint

// @f4 0x141b12cf0  bscore/BSRandom.cpp:75
namespace ns_BSRandom_UnsignedInt {
extern int MaxU32;
extern int MaxU32_Par_Max;
extern unsigned char Generator_2[];
void std_uniform_int_Eval(void*, void*, int, int);

void BSRandom_UnsignedInt()
{
    std_uniform_int_Eval(&MaxU32, Generator_2, MaxU32, MaxU32_Par_Max);
}
}   // namespace ns_BSRandom_UnsignedInt

// @f4 0x141b12d20  bscore/BSRandom.cpp:85
namespace ns_BSRandom_UnsignedInt_uint_2 {
extern char Generator_2;
extern float Float01Dist;
extern float Float01Dist_Par_Max;
extern float real_2f800000;
uint32_t std_mersenne_twister_operator_call(void* generator);

int BSRandom_UnsignedInt_uint_2(unsigned int aMin, unsigned int aMax)
{
    if (aMax == 0)
        return 0;
    uint32_t range = aMax - aMin;
    float scale = (float)(std_mersenne_twister_operator_call(&Generator_2)) * real_2f800000 * (Float01Dist_Par_Max - Float01Dist) + Float01Dist;
    return (int)(int64_t)(scale * (float)range) + aMin;
}
}   // namespace ns_BSRandom_UnsignedInt_uint_2

// @f4 0x141b12db0  bscore/BSRandom.cpp:102
namespace ns_BSRandom_Int {
extern unsigned char Generator_2[];
extern uint32_t MaxU32;
extern uint32_t MaxU32_Par_Max;

void std_uniform_int_Eval(void*, void*, uint32_t, uint32_t);

void BSRandom_Int()
{
    std_uniform_int_Eval(&MaxU32, Generator_2, MaxU32, MaxU32_Par_Max);
}
}   // namespace ns_BSRandom_Int

// @f4 0x141b12de0  bscore/BSRandom.cpp:112
namespace ns_BSRandom_Int_2 {
// src: reasoned name -- RNG-driven interpolation of an integer interval
extern "C" {
extern unsigned char Generator_2[];
extern float Float01Dist;
extern float Float01Dist_Par_Max;
extern float real_2f800000;
unsigned int std_mersenne_twister_operator_call(void* state);
}

int BSRandom_Int_2(int aMin, int aMax)
{
    int64_t r = std_mersenne_twister_operator_call(Generator_2);
    float f = (float)r * real_2f800000;
    f = f * (Float01Dist_Par_Max - Float01Dist) + Float01Dist;
    return aMin + (int)(f * (float)(aMax - aMin));
}
}   // namespace ns_BSRandom_Int_2

// @f4 0x141b12e50  bscore/BSRandom.cpp:128
namespace ns_BSRandom_Float {
extern uint8_t Generator_2[];
extern float real_2f800000;
extern float Float01Dist;
extern float Float01Dist_Par_Max;
uint64_t std_mersenne_twister_operator_call(uint64_t);

float BSRandom_Float(float aMin,float aMax)
{
  uint32_t value1;

  value1 = (uint32_t)(std_mersenne_twister_operator_call((uint64_t)(Generator_2)));
  return ((Float01Dist_Par_Max - Float01Dist) * ((float)value1 * real_2f800000) + Float01Dist) *
         (aMax - aMin) + aMin;
}
}   // namespace ns_BSRandom_Float

// @f4 0x141b12ec0  bscore/BSRandom.cpp:137
namespace ns_BSRandom_Float0To1 {
struct RandomGenerator;
extern RandomGenerator Generator_2;
uint32_t std_mersenne_twister_operator_call(RandomGenerator* generator);
extern float Float01Dist;
extern float Float01Dist_Par_Max;
extern const float real_2f800000;

// A random float in the configured [min, max) range.
float BSRandom_Float0To1() {
    return static_cast<float>(std_mersenne_twister_operator_call(&Generator_2)) * real_2f800000 * (Float01Dist_Par_Max - Float01Dist) + Float01Dist;
}
}   // namespace ns_BSRandom_Float0To1

// @f4 0x141b12f10  bscore/BSRandom.cpp:146
// src: reasoned name — indexed float table lookup, target index masked to 9 bits.
extern "C" {
    extern float Float0To1DistA[];
}

float BSRandom_Float0To1Seed(int index)
{
    return Float0To1DistA[index & 0x1ff];
}

// @f4 0x141b12f30  bscore/BSRandom.cpp:155
namespace ns_BSRandom_FloatNeg1To1 {
extern "C" uint32_t std_mersenne_twister_operator_call(void* self);
extern "C" char Generator_2;
extern "C" float FloatNeg1To1Dist_Par_Max;
extern "C" float FloatNeg1To1Dist;
extern "C" float real_2f800000;

extern "C" float BSRandom_FloatNeg1To1()
{
    uint32_t n = std_mersenne_twister_operator_call(&Generator_2);
    float a = FloatNeg1To1Dist_Par_Max;
    float b = FloatNeg1To1Dist;
    float x = static_cast<float>(n);
    x = x * real_2f800000;
    x = x * (a - b);
    x = x + b;
    return x;
}
}   // namespace ns_BSRandom_FloatNeg1To1

// @f4 0x141b12f80  bscore/BSRandom.cpp:163
namespace ns_BSRandom_FloatTwoPi {
extern "C" uint32_t std_mersenne_twister_operator_call(void* self);
extern "C" char Generator_2;
extern "C" float Float2PIDist_Par_Max;
extern "C" float Float2PIDist;
extern "C" float real_2f800000;

extern "C" float BSRandom_FloatTwoPi()
{
    uint32_t n = std_mersenne_twister_operator_call(&Generator_2);
    float a = Float2PIDist_Par_Max;
    float b = Float2PIDist;
    float x = static_cast<float>(n);
    x = x * real_2f800000;
    x = x * (a - b);
    x = x + b;
    return x;
}
}   // namespace ns_BSRandom_FloatTwoPi

// @f4 0x141b12fd0  bscore/BSRandom.cpp:171
namespace ns_BSRandom_FloatNegPiToPi {
extern "C" uint32_t std_mersenne_twister_operator_call(void* self);
extern "C" char Generator_2;
extern "C" float Float2PIDist_Par_Max;
extern "C" float Float2PIDist;
extern "C" float real_2f800000;
extern "C" float real_40490fdb;

extern "C" float BSRandom_FloatNegPiToPi()
{
    uint32_t n = std_mersenne_twister_operator_call(&Generator_2);
    float a = Float2PIDist_Par_Max;
    float b = Float2PIDist;
    float x = static_cast<float>(n);
    x = x * real_2f800000;
    x = x * (a - b);
    x = x + b;
    x = x - real_40490fdb;
    return x;
}
}   // namespace ns_BSRandom_FloatNegPiToPi

// @f4 0x141b13030  VC/Random:3564
namespace ns_std_uniform_real_float_operator_call {
extern const float real_2f800000;

uint32_t std_mersenne_twister_operator_call(void* source);

// A float range.
struct Range
{
    float std_uniform_real_float_operator_call(void* source) const;

    float min; // 0x00
    float max; // 0x04
};

// Interpolates across the range by the source's value scaled by real_2f800000.
float Range::std_uniform_real_float_operator_call(void* _Eng) const
{
    float t = (float)std_mersenne_twister_operator_call(_Eng) * real_2f800000;
    return (max - min) * t + min;
}
}   // namespace ns_std_uniform_real_float_operator_call

// @f4 0x141b13140  VC/Random:3598
namespace ns_std_uniform_real_Eval {
struct RandomSampler;
struct RandomState;

struct FloatRange {
    float minimum;
    float maximum;
};

uint32_t std_mersenne_twister_operator_call(RandomState* state);

float std_uniform_real_Eval(RandomSampler*, RandomState* _Eng, const FloatRange* _Par0)
{
    const uint32_t draw = std_mersenne_twister_operator_call(_Eng);
    const float fraction = static_cast<float>(draw) * (1.0f / 4294967296.0f);
    return (_Par0->maximum - _Par0->minimum) * fraction + _Par0->minimum;
}
}   // namespace ns_std_uniform_real_Eval

// @f4 0x141b13180  VC/Random:50
namespace ns_std_Nrand {
// The object the frame range is queried from.  src: reasoned name
struct Timeline;

// Total length of the animation in seconds.  src: reasoned name
extern "C" float real_4f800000;

extern "C" int std_mersenne_twister_operator_call(Timeline* self);

// Fraction of the animation remaining at the given moment.
float std_Nrand(Timeline* _Eng, uint32_t _Emin, float _Inc)
{
    int32_t total = std_mersenne_twister_operator_call(_Eng);
    uint32_t remaining = (uint32_t)total - _Emin;
    return (float)remaining / ((real_4f800000 - (float)_Emin) + _Inc);
}
}   // namespace ns_std_Nrand

// @f4 0x141b13390  VC/Random:1375
namespace ns_std_mersenne_twister_operator_call {
// Returns the next value of the engine's 32-bit Mersenne Twister (the standard mt19937 parameters): refills the
// history when it is used up, then tempers the next history word.

struct RandomMT
{
	enum
	{
		kN = 624,
		kM = 397
	};

	void std_mersenne_twister_Refill_lower();  // refills the lower half of the history
	uint32_t std_mersenne_twister_operator_call();

	void RefillUpper()
	{
		for (int32_t i = kN; i < 2 * kN; ++i) {
			uint32_t mixed = (history[i - kN] & 0x80000000) | (history[i - kN + 1] & 0x7FFFFFFF);
			history[i] = (mixed >> 1) ^ (mixed & 1 ? 0x9908B0DF : 0) ^ history[i - kN + kM];
		}
	}

	uint32_t index;               // 0000
	uint32_t history[2 * kN];     // 0004
	uint32_t temperMask;          // 1384
};

uint32_t RandomMT::std_mersenne_twister_operator_call()
{
	if (index == kN)
		RefillUpper();
	else if (2 * kN <= index)
		std_mersenne_twister_Refill_lower();

	uint32_t result = history[index++];
	result ^= (result >> 11) & temperMask;
	result ^= (result << 7) & 0x9D2C5680;
	result ^= (result << 15) & 0xEFC60000;
	result ^= result >> 18;
	return result;
}
}   // namespace ns_std_mersenne_twister_operator_call

// @f4 0x141b13460  VC/xutility:3489
namespace ns_std_Rng_from_urng_Get_all_bits {
struct Context
{
    void* unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
};

uint32_t std_mersenne_twister_operator_call(void* object);

uint32_t std_Rng_from_urng_Get_all_bits(Context* context)
{
    uint32_t result = 0;
    uint64_t position = 0;
    do
    {
        result <<= context->unknown008;
        uint32_t value;
        do
        {
            value = std_mersenne_twister_operator_call(context->unknown000);
        } while (value > context->unknown010);
        position += context->unknown008;
        result |= value;
    } while (position < 0x20);
    return result;
}
}   // namespace ns_std_Rng_from_urng_Get_all_bits

// @f4 0x141b134c0  VC/xutility:3504
// src: PC_PDB_2019 0x141b134c0
//
// The uniform-range adapter around a Mersenne twister engine: draw the next
// engine value and retry until it fits the mask.

struct RngFromUrng
{
    std::mt19937* m_ref;     // 0x00
    unsigned __int64 m_bits; // 0x08
    unsigned int m_bmask;    // 0x10
};

unsigned int std_Rng_from_urng_Get_bits(RngFromUrng* self)
{
    for (;;)
    {
        unsigned int value = (*self->m_ref)() - (std::mt19937::min)();
        if (value <= self->m_bmask)
            return value;
    }
}

// @f4 0x141b136e0  VC/Random:1597
// Always returns -1.
int32_t std_mersenne_twister_engine_max()
{
    return -1;
}

// @f4 0x141b136f0  VC/Random:1592
int std_mersenne_twister_engine_min()
{
    return 0;
}

// @f4 0x141b13700  VC/Random:1335
namespace ns_std_mersenne_twister_seed {
struct DataBlock
{
    uint32_t count;
    uint32_t seed;
    uint32_t values[0x26f];
};

void std_mersenne_twister_seed(DataBlock* block, uint32_t _X0, uint32_t _Fx)
{
    block->seed = _X0;
    uint32_t offset = 1;
    uint32_t* current = block->values;
    for (uint64_t remaining = 0x26f; remaining != 0; --remaining)
    {
        _X0 ^= _X0 >> 0x1e;
        _X0 = _X0 * _Fx + offset++;
        *current = _X0;
        ++current;
    }
    block->count = 0x270;
}
}   // namespace ns_std_mersenne_twister_seed

// @f4 0x141b13750  VC/Random:1558
struct std_mersenne_twister_engine_seed_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t state[0x270];
};

extern "C" void std_mersenne_twister_engine_seed(std_mersenne_twister_engine_seed_Struct* self, uint32_t seed)
{
    self->unk04 = seed;
    uint32_t value = seed;
    uint32_t i = 1;
    uint32_t* p = self->state;
    uint64_t n = 0x26F;
    do {
        uint32_t high = value >> 30;
        value ^= high;
        value = value * 0x6C078965U + i;
        ++i;
        *p = value;
        ++p;
    } while (--n);
    self->unk00 = 0x270;
}

// @f4 0x142aecd40  bscore/BSRandom.cpp:32
namespace ns_init_Float2PIDist {
extern float TWOPI_BSRandom;
extern float Float2PIDist_Par_Max;

float init_Float2PIDist()
{
    Float2PIDist_Par_Max = TWOPI_BSRandom - 1e-05f;
    return TWOPI_BSRandom - 1e-05f;
}
}   // namespace ns_init_Float2PIDist

// @f4 0x142aecd60  bscore/BSRandom.cpp:27
extern uint32_t Generator_2;
extern uint32_t Generator_Ax_1[];
extern uint32_t Generator_Ax_624;

// src: PC_PDB_2019 0x142aecd60 (`anonymous namespace'::`dynamic initializer for 'Generator'')
void GeneratorDynamicInitializer()
{
    intptr_t value = 0x1571;
    uint32_t index = 1;
    uint32_t* current = Generator_Ax_1;
    uint32_t* end = &Generator_Ax_624;

    do
    {
        uint32_t shifted = (uint32_t)value >> 30;
        value = (intptr_t)((uint32_t)value ^ shifted);
        value = (intptr_t)((uint32_t)value * 0x6c078965 + index);
        ++index;
        *current++ = (uint32_t)value;
    } while ((intptr_t)current < (intptr_t)end);

    Generator_2 = 0x270;
}
