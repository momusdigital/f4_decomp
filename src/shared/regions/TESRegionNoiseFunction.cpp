// Functions of shared/regions/TESRegionNoiseFunction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include "shared/PolymorphicObject.h"
#include "NiPoint2.h"

// @f4 0x1402933e0  shared/regions/TESRegionNoiseFunction.cpp:222
namespace ns_TESRegionNoiseFunction_SmoothedNoise {
class TESRegionNoiseFunction {
public:
    virtual ~TESRegionNoiseFunction();
    static float SmoothedNoise(int aiX, int aiY, float (*apNoise)(int, int));
    uint16_t sPersistence;   // 08
    uint16_t sOctaves;       // 0a
};

// src: PC_PDB_2019 0x1402933e0
float TESRegionNoiseFunction::SmoothedNoise(int aiX, int aiY, float (*NoiseFunc)(int, int)) {
    float fCorners = (NoiseFunc(aiX - 1, aiY - 1) + NoiseFunc(aiX + 1, aiY - 1) + NoiseFunc(aiX - 1, aiY + 1) + NoiseFunc(aiX + 1, aiY + 1)) / 16.0f;
    float fSides = (NoiseFunc(aiX - 1, aiY) + NoiseFunc(aiX + 1, aiY) + NoiseFunc(aiX, aiY - 1) + NoiseFunc(aiX, aiY + 1)) / 8.0f;
    float fCenter = NoiseFunc(aiX, aiY) / 4.0f;
    return fCorners + fSides + fCenter;
}
}   // namespace ns_TESRegionNoiseFunction_SmoothedNoise

// @f4 0x1402934f0  shared/regions/TESRegionNoiseFunction.cpp:260
namespace ns_TESRegionNoiseFunction_InterpolatedNoise {
class TESRegionNoiseFunction {
public:
    virtual ~TESRegionNoiseFunction();

    uint16_t sPersistence;  // +0x8
    uint16_t sOctaves;      // +0xa

private:
    static float SmoothedNoise(int aiX, int aiY, float (*NoiseFunc)(int, int));
    static float CosineInterpolate(float afA, float afB, float afX);
    static float InterpolatedNoise(float afX, float afY, float (*NoiseFunc)(int, int));
};

// src: PC_PDB_2019 0x1402934f0
float TESRegionNoiseFunction::InterpolatedNoise(float afX, float afY, float (*NoiseFunc)(int, int))
{
    int iX = (int)afX / 64;
    int iY = (int)afY / 64;
    float fFracX = (afX - (float)(iX * 64)) / 64.0f;
    float fV1 = SmoothedNoise(iX, iY, NoiseFunc);
    float fV2 = SmoothedNoise(iX + 64, iY, NoiseFunc);
    float fV3 = SmoothedNoise(iX, iY + 64, NoiseFunc);
    return CosineInterpolate(CosineInterpolate(fV1, fV2, fFracX), CosineInterpolate(fV3, SmoothedNoise(iX + 64, iY + 64, NoiseFunc), fFracX), (afY - (float)(iY * 64)) / 64.0f);
}
}   // namespace ns_TESRegionNoiseFunction_InterpolatedNoise

// @f4 0x1402936a0  shared/regions/TESRegionNoiseFunction.cpp:164
// src: reasoned name (one of the four integer noise functions TESRegionNoiseFunction::GetValue chooses from)
// Returns a repeatable pseudo-random value from 0 to 1 for a lattice point.
float IntegerNoise1(int x, int y)
{
    int n = x + y * 41;
    n = (n << 13) ^ n;
    return static_cast<float>((n * (n * n * 15731 + 789221) + -771171059) & 0x7fffffff) * 9.313225746154785e-10f;
}

// @f4 0x1402936e0  shared/regions/TESRegionNoiseFunction.cpp:178
// src: reasoned name (one of the four integer noise functions TESRegionNoiseFunction::GetValue chooses from)
// Returns a repeatable pseudo-random value from 0 to 1 for a lattice point.
float IntegerNoise2(int x, int y)
{
    int n = x + y * 43;
    n = (n << 13) ^ n;
    return static_cast<float>((n * (n * n * 16931 + 787547) + -777451125) & 0x7fffffff) * 9.313281257306016e-10f;
}

// @f4 0x140293720  shared/regions/TESRegionNoiseFunction.cpp:192
// src: reasoned name (one of the four integer noise functions TESRegionNoiseFunction::GetValue chooses from)
// Returns a repeatable pseudo-random value from 0 to 1 for a lattice point.
float IntegerNoise3(int x, int y)
{
    int n = x + y * 61;
    n = (n << 13) ^ n;
    return static_cast<float>((n * (n * n * 15217 + 786553) + -777471469) & 0x7fffffff) * 9.313393389831504e-10f;
}

// @f4 0x140293760  shared/regions/TESRegionNoiseFunction.cpp:206
// src: reasoned name, the integer lattice noise beside TESRegionNoiseFunction
float RegionLatticeNoise(int aiX, int aiY)
{
    int n = aiX + aiY * 57;
    n = (n << 13) ^ n;
    return ((n * (n * n * 14423 + 781211) - 777449287) & 0x7fffffff) * (1.0f / 1073714432.0f);
}

// @f4 0x140293800  shared/regions/TESRegionNoiseFunction.cpp:68
namespace ns_TESRegionNoiseFunction_GetValue_NiPoint2 {

struct TESRegionNoiseFunction;
void TESRegionNoiseFunction_GetValue_float(TESRegionNoiseFunction* object, float x, float y, bool a, bool b);

// Reasoned: point overload of TESRegionNoiseFunction_GetValue_float.
struct TESRegionNoiseFunction
{
    void TESRegionNoiseFunction_GetValue_NiPoint2(const NiPoint2& point, bool a, bool b);
};

void TESRegionNoiseFunction::TESRegionNoiseFunction_GetValue_NiPoint2(const NiPoint2& arCheck, bool abInterp, bool abSmooth)
{
    TESRegionNoiseFunction_GetValue_float(this, arCheck.x, arCheck.y, abInterp, abSmooth);
}
}   // namespace ns_TESRegionNoiseFunction_GetValue_NiPoint2

// @f4 0x140293830  shared/regions/TESRegionNoiseFunction.cpp:81
// src: reasoned — signature derived from the caller argument registers and the callee prologue.
extern float TESRegionNoiseFunction_GetValue_float(void* owner, float x, float y, unsigned char flag, char mode);

// Forwards the two floats at the pointed-to address and the two byte flags.  src: reasoned (Q9).
float TESRegionNoiseFunction_GetValue_TESRegionPoint(void* owner, float* params, char flag, char mode)
{
    if (!params)
        return 0.0f;
    return TESRegionNoiseFunction_GetValue_float(owner, params[0], params[1], (unsigned char)flag, mode);
}

// @f4 0x140293870  shared/regions/TESRegionNoiseFunction.cpp:98
extern "C" float TESRegionNoiseFunction_GetBasicNoise1(int x, int y);
extern "C" float TESRegionNoiseFunction_GetBasicNoise2(int x, int y);
extern "C" float TESRegionNoiseFunction_GetBasicNoise3(int x, int y);
extern "C" float TESRegionNoiseFunction_GetBasicNoise4(int x, int y);

namespace {

template <unsigned int RowStride, unsigned int Quadratic, unsigned int Linear, unsigned int Constant>
struct LatticeNoise {
    static const unsigned int rowStride = RowStride;

    static inline float ScaleHash(unsigned int n, float scale)
    {
        return static_cast<float>(static_cast<int>((n * (n * n * Quadratic + Linear) + Constant) & 0x7fffffffU)) * scale;
    }

    static inline float Sample(unsigned int x, unsigned int y, float scale)
    {
        unsigned int n = y * RowStride + x;
        n = (n << 13) ^ n;
        return ScaleHash(n, scale);
    }
};

typedef LatticeNoise<41, 0x3d73, 0xc0ae5, 0x5208dd0d> FirstOctave;
typedef LatticeNoise<43, 0x4223, 0xc045b, 0x51a9098b> SecondOctave;
typedef LatticeNoise<61, 0x3b71, 0xc0079, 0x51a8ba13> ThirdOctave;
typedef LatticeNoise<57, 0x3857, 0xbeb9b, 0x51a910b9> FourthOctave;

}

class TESRegionNoiseFunction {
public:
    virtual ~TESRegionNoiseFunction();
    float GetValue(float x, float y, bool interpolate, bool smooth);

private:
    typedef float (*NoiseFunction)(int x, int y);
    static float InterpolatedNoise(float x, float y, NoiseFunction sample);

    unsigned short amplitudeBase;
    unsigned short octaveCount;
};

// src: shared symbol map, 0x140293870
float TESRegionNoiseFunction::GetValue(float x, float y, bool interpolate, bool smooth)
{
    const float firstScale = 9.31322575e-10f;
    const float secondScale = 9.31328126e-10f;
    const float thirdScale = 9.31339339e-10f;
    const float fourthScale = 9.31346333e-10f;

    float total = 0.0f;
    for (unsigned short octave = 0; octave < octaveCount; ++octave) {
        const float frequency = powf(2.0f, static_cast<float>(octave));
        const float amplitude = powf(static_cast<float>(amplitudeBase), static_cast<float>(octave));
        // Only the configured lattice variants contribute to the sum.
        switch (octave) {
        case 4:
            if (interpolate) {
                total += InterpolatedNoise(x * frequency, y * frequency, TESRegionNoiseFunction_GetBasicNoise4) * amplitude;
            } else {
                const float scaledY = y * frequency;
                const unsigned int gridX = static_cast<unsigned int>(static_cast<int>(x * frequency));
                if (smooth) {
                    const unsigned int gridY = static_cast<unsigned int>(static_cast<int>(scaledY));
                    const unsigned int rowStride = FourthOctave::rowStride;
                    unsigned int center = gridY * rowStride + gridX;
                    unsigned int west = center - 1;
                    unsigned int east = center + 1;
                    unsigned int north = center - rowStride;
                    unsigned int south = center + rowStride;
                    unsigned int northeast = center - rowStride + 1;
                    unsigned int northwest = center - rowStride - 1;
                    unsigned int southwest = center + rowStride - 1;
                    unsigned int southeast = center + rowStride + 1;

                    northwest ^= northwest << 13;
                    northeast ^= northeast << 13;
                    southwest ^= southwest << 13;
                    southeast ^= southeast << 13;
                    west ^= west << 13;
                    east ^= east << 13;
                    north ^= north << 13;
                    south ^= south << 13;
                    center ^= center << 13;

                    const float sides =
                        (FourthOctave::ScaleHash(east, fourthScale) + FourthOctave::ScaleHash(west, fourthScale)
                         + FourthOctave::ScaleHash(north, fourthScale) + FourthOctave::ScaleHash(south, fourthScale)) / 8.0f;
                    const float corners =
                        (FourthOctave::ScaleHash(northwest, fourthScale) + FourthOctave::ScaleHash(northeast, fourthScale)
                         + FourthOctave::ScaleHash(southwest, fourthScale) + FourthOctave::ScaleHash(southeast, fourthScale)) / 16.0f;
                    total += (sides + corners + FourthOctave::ScaleHash(center, fourthScale) / 4.0f) * amplitude;
                } else {
                    total += FourthOctave::Sample(gridX, static_cast<unsigned int>(static_cast<int>(scaledY)), fourthScale)
                        * amplitude;
                }
            }
            break;
        case 3:
            if (interpolate) {
                total += InterpolatedNoise(x * frequency, y * frequency, TESRegionNoiseFunction_GetBasicNoise3) * amplitude;
            } else {
                const float scaledY = y * frequency;
                const unsigned int gridX = static_cast<unsigned int>(static_cast<int>(x * frequency));
                if (smooth) {
                    const unsigned int gridY = static_cast<unsigned int>(static_cast<int>(scaledY));
                    const unsigned int rowStride = ThirdOctave::rowStride;
                    unsigned int center = gridY * rowStride + gridX;
                    unsigned int west = center - 1;
                    unsigned int east = center + 1;
                    unsigned int north = center - rowStride;
                    unsigned int south = center + rowStride;
                    unsigned int northwest = center - rowStride - 1;
                    unsigned int northeast = center - rowStride + 1;
                    unsigned int southwest = center + rowStride - 1;
                    unsigned int southeast = center + rowStride + 1;

                    northwest ^= northwest << 13;
                    northeast ^= northeast << 13;
                    southwest ^= southwest << 13;
                    southeast ^= southeast << 13;
                    west ^= west << 13;
                    east ^= east << 13;
                    north ^= north << 13;
                    south ^= south << 13;
                    center ^= center << 13;

                    const float sides =
                        (ThirdOctave::ScaleHash(east, thirdScale) + ThirdOctave::ScaleHash(west, thirdScale)
                         + ThirdOctave::ScaleHash(north, thirdScale) + ThirdOctave::ScaleHash(south, thirdScale)) / 8.0f;
                    const float corners =
                        (ThirdOctave::ScaleHash(northeast, thirdScale) + ThirdOctave::ScaleHash(northwest, thirdScale)
                         + ThirdOctave::ScaleHash(southwest, thirdScale) + ThirdOctave::ScaleHash(southeast, thirdScale)) / 16.0f;
                    total += (sides + corners + ThirdOctave::ScaleHash(center, thirdScale) / 4.0f) * amplitude;
                } else {
                    total += ThirdOctave::Sample(gridX, static_cast<unsigned int>(static_cast<int>(scaledY)), thirdScale)
                        * amplitude;
                }
            }
            break;
        case 2:
            if (interpolate) {
                total += InterpolatedNoise(x * frequency, y * frequency, TESRegionNoiseFunction_GetBasicNoise2) * amplitude;
            } else {
                const float scaledY = y * frequency;
                const unsigned int gridX = static_cast<unsigned int>(static_cast<int>(x * frequency));
                if (smooth) {
                    const unsigned int gridY = static_cast<unsigned int>(static_cast<int>(scaledY));
                    const unsigned int rowStride = SecondOctave::rowStride;
                    unsigned int center = gridY * rowStride + gridX;
                    unsigned int northwest = center - rowStride - 1;
                    unsigned int northeast = center - rowStride + 1;
                    unsigned int southwest = center + rowStride - 1;
                    unsigned int southeast = center + rowStride + 1;
                    unsigned int west = center - 1;
                    unsigned int east = center + 1;
                    unsigned int north = center - rowStride;
                    unsigned int south = center + rowStride;

                    northwest ^= northwest << 13;
                    northeast ^= northeast << 13;
                    southwest ^= southwest << 13;
                    southeast ^= southeast << 13;
                    west ^= west << 13;
                    east ^= east << 13;
                    north ^= north << 13;
                    south ^= south << 13;
                    center ^= center << 13;

                    const float corners =
                        (SecondOctave::ScaleHash(northeast, secondScale) + SecondOctave::ScaleHash(northwest, secondScale) +
                         SecondOctave::ScaleHash(southwest, secondScale) + SecondOctave::ScaleHash(southeast, secondScale)) /
                        16.0f;
                    const float sides =
                        (SecondOctave::ScaleHash(east, secondScale) + SecondOctave::ScaleHash(west, secondScale) +
                         SecondOctave::ScaleHash(north, secondScale) + SecondOctave::ScaleHash(south, secondScale)) /
                        8.0f;
                    total += (corners + sides + SecondOctave::ScaleHash(center, secondScale) / 4.0f) * amplitude;
                } else {
                    total += SecondOctave::Sample(gridX, static_cast<unsigned int>(static_cast<int>(scaledY)), secondScale)
                        * amplitude;
                }
            }
            break;
        case 1:
            if (interpolate) {
                total += InterpolatedNoise(x * frequency, y * frequency, TESRegionNoiseFunction_GetBasicNoise1) * amplitude;
            } else {
                const float scaledY = y * frequency;
                const unsigned int gridX = static_cast<unsigned int>(static_cast<int>(x * frequency));
                if (smooth) {
                    const unsigned int gridY = static_cast<unsigned int>(static_cast<int>(scaledY));
                    const unsigned int rowStride = FirstOctave::rowStride;
                    unsigned int center = gridY * rowStride + gridX;
                    unsigned int northwest = center - rowStride - 1;
                    unsigned int northeast = center - rowStride + 1;
                    unsigned int southwest = center + rowStride - 1;
                    unsigned int southeast = center + rowStride + 1;
                    unsigned int west = center - 1;
                    unsigned int east = center + 1;
                    unsigned int north = center - rowStride;
                    unsigned int south = center + rowStride;

                    northwest ^= northwest << 13;
                    northeast ^= northeast << 13;
                    southwest ^= southwest << 13;
                    southeast ^= southeast << 13;
                    west ^= west << 13;
                    east ^= east << 13;
                    north ^= north << 13;
                    south ^= south << 13;
                    center ^= center << 13;

                    const float corners =
                        (FirstOctave::ScaleHash(northeast, firstScale) + FirstOctave::ScaleHash(northwest, firstScale) +
                         FirstOctave::ScaleHash(southwest, firstScale) + FirstOctave::ScaleHash(southeast, firstScale)) /
                        16.0f;
                    const float sides =
                        (FirstOctave::ScaleHash(east, firstScale) + FirstOctave::ScaleHash(west, firstScale) +
                         FirstOctave::ScaleHash(north, firstScale) + FirstOctave::ScaleHash(south, firstScale)) /
                        8.0f;
                    total += (corners + sides + FirstOctave::ScaleHash(center, firstScale) / 4.0f) * amplitude;
                } else {
                    total += FirstOctave::Sample(gridX, static_cast<unsigned int>(static_cast<int>(scaledY)), firstScale)
                        * amplitude;
                }
            }
            break;
        }
    }
    return total / static_cast<float>(octaveCount);
}

// @f4 0x140294430
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESRegionNoiseFunction_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionNoiseFunction_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESRegionNoiseFunction_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
