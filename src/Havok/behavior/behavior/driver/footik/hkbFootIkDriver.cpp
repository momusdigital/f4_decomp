// Functions of Havok/behavior/behavior/driver/footik/hkbFootIkDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <Windows.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "havok_base.h"
#include <type_traits>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkFixedArray.h"
#include "shared/hkObj.h"
#include "shared/HkReferencedObject.h"

// @f4 0x141723bf0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1415
namespace ns_hkMath_quadCos_hkbFootIkDriver {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141723bf0
__m128 quadCos(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadCos_hkbFootIkDriver

// @f4 0x141723d20  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2124
namespace ns_hkMath_cos_hkbFootIkDriver {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadCosInl(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x141723d20
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hkbFootIkDriver

// @f4 0x141723e60  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:72
namespace ns_hkbFootIkDriver_ctor {
// addr: 0x141723e60
// src: RTTI (hkbFootIkDriver vtable and field layout)

extern void* hkbFootIkDriver_vftable[];
extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;

struct Array
{
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Array() : m_data(0), m_size(0), m_capacityAndFlags((int32_t)0x80000000) {}
};

struct BitField
{
    Array m_words;
    int32_t m_numBits;
    BitField() : m_numBits(0) {}
};

struct ReferencedObject
{
    void** vftable;                  // 00
    uint32_t m_memSizeAndRefCount;   // 08
    ReferencedObject() : vftable(hkbFootIkDriver_vftable), m_memSizeAndRefCount(0xffff0001) {}
};

class LocalHkbFootIkDriver : public ReferencedObject
{
public:
    LocalHkbFootIkDriver();

    Array m_internalLegData;   // 10
    __m128 m_errorOutTranslation;        // 20
    __m128 m_alignWithGroundRotation;    // 30
    Array m_prevAnkleRotLSA;   // 40
    BitField m_prevSetup;      // 50
    float m_worldFromModelFeedback;      // 68
    float m_prevIsFootIkEnabled;         // 6C
    bool m_isSetUp;                      // 70
    bool m_isGroundPositionValid;        // 71
    bool m_isDisabled;                   // 72
    float m_timeStep;                    // 74
    float m_worldFromModelFeedbackGain;  // 78
};

LocalHkbFootIkDriver::LocalHkbFootIkDriver()
    : m_errorOutTranslation(g_vectorfConstants_2_m128_f32_0)
    , m_alignWithGroundRotation(g_vectorfConstants_32_m128_f32_0)
{
    m_worldFromModelFeedback = 0.0f;
    m_prevIsFootIkEnabled = 0.0f;
    m_isSetUp = false;
    m_isGroundPositionValid = false;
    m_isDisabled = false;
    m_timeStep = 0.0f;
    m_worldFromModelFeedbackGain = 0.0f;
}
}   // namespace ns_hkbFootIkDriver_ctor

// @f4 0x1417262a0  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:590
namespace ns_hkbFootIkDriver_getErrorOutTranslation {
// src: PC_PDB_2019 0x1417262a0
// Havok/Behavior/Behavior/Driver/FootIk/hkbFootIkDriver.cpp



class hkbFootIkDriver {
public:
    void getAlignWithGroundRotation(hkQuaternionf& alignWithGroundRotation) const;

    uint8_t pad00[0x20];                        // hkReferencedObject, m_internalLegData
    hkVector4f m_errorOutTranslation;
    hkQuaternionf m_alignWithGroundRotation;
};

// Copies out the vector stored at 0x20. The symbol names this getAlignWithGroundRotation, but the code reads the
// field the layout calls m_errorOutTranslation; the next function (0x1417262b0) reads m_alignWithGroundRotation.
void hkbFootIkDriver::getAlignWithGroundRotation(hkQuaternionf& errorOutTranslation) const
{
    errorOutTranslation.m_vec.m_quad = m_errorOutTranslation.m_quad;
}
}   // namespace ns_hkbFootIkDriver_getErrorOutTranslation

// @f4 0x1417262b0  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:597
namespace ns_hkbFootIkDriver_getAlignWithGroundRotation {
// src: PC_PDB_2019 0x1417262b0
// Havok/Behavior/Behavior/Driver/FootIk/hkbFootIkDriver.cpp



class hkbFootIkDriver {
public:
    void getAlignWithGroundRotation(hkQuaternionf& alignWithGroundRotation) const;

    uint8_t pad00[0x20];                        // hkReferencedObject, m_internalLegData
    hkVector4f m_errorOutTranslation;
    hkQuaternionf m_alignWithGroundRotation;
};

// Copies out the rotation that aligns the feet with the ground.
void hkbFootIkDriver::getAlignWithGroundRotation(hkQuaternionf& alignWithGroundRotation) const
{
    alignWithGroundRotation.m_vec.m_quad = m_alignWithGroundRotation.m_vec.m_quad;
}
}   // namespace ns_hkbFootIkDriver_getAlignWithGroundRotation

// @f4 0x1417262c0  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:604
struct Element
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e;
    uint8_t unk2f;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    Element* elements;
    int32_t count;
};

bool* hkbFootIkDriver_getHitSomething(Container* container, bool* result)
{
    int64_t count = container->count;
    *result = false;
    for (int64_t index = 0; index < count; ++index)
    {
        if (*result)
            break;
        bool value;
        if (container->elements[index].unk20 != 0 && container->elements[index].unk2c != 0)
            value = true;
        else
            value = false;
        *result = value;
    }
    return result;
}

// @f4 0x141726310  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:617
namespace ns_hkbFootIkDriver_getWorldFromModelFeedback {
struct hkbFootIkDriver
{
    char pad[104];
    float f;
    float hkbFootIkDriver_getWorldFromModelFeedback();
};

float hkbFootIkDriver::hkbFootIkDriver_getWorldFromModelFeedback()
{
    return f;
}
}   // namespace ns_hkbFootIkDriver_getWorldFromModelFeedback

// @f4 0x141726320  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:622



class hkaFootPlacementIkSolver
{
public:
    virtual ~hkaFootPlacementIkSolver();
};


class hkbFootIkDriver : public hkReferencedObject
{
public:
    struct InternalLegData
    {
        hkVector4f m_groundPosition;
        char pad10[16];
        hkaFootPlacementIkSolver* m_footIkSolver;
        float m_verticalError;
        bool m_hitSomething;
        bool m_isPlantedMS;
    };

    void reset();

    hkArray<InternalLegData> m_internalLegData;     // 0x10
    char pad20[0x48];
    float m_worldFromModelFeedback;                 // 0x68
    float m_prevIsFootIkEnabled;                    // 0x6c
    bool m_isSetUp;                                 // 0x70
    bool m_isGroundPositionValid;                   // 0x71
    bool m_isDisabled;                              // 0x72
    float m_timeStep;                               // 0x74
};

// src: PC_PDB_2019 0x141726320
void hkbFootIkDriver::reset()
{
    for (int i = 0; i < m_internalLegData.getSize(); i++)
    {
        if (m_internalLegData[i].m_footIkSolver)
        {
            delete m_internalLegData[i].m_footIkSolver;
            m_internalLegData[i].m_footIkSolver = 0;
            m_internalLegData[i].m_groundPosition.setZero4();
            m_internalLegData[i].m_verticalError = 0.0f;
            m_internalLegData[i].m_hitSomething = false;
            m_internalLegData[i].m_isPlantedMS = false;
        }
    }
    m_worldFromModelFeedback = 0.0f;
    m_prevIsFootIkEnabled = 0.0f;
    m_isSetUp = false;
    m_isGroundPositionValid = false;
    m_timeStep = 0.0f;
}

// @f4 0x1417263c0  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:651
namespace ns_hkbFootIkDriver_setDisabled {
class hkbFootIkDriver;

struct hkBool
{
    char m_bool;

    operator bool() const { return m_bool != 0; }
};

struct hkVector4f
{
    float m_x, m_y, m_z, m_w;
};

struct hkQuaternionf
{
    float m_x, m_y, m_z, m_w;
};

template <typename T>
struct HkArray
{
    void* m_data;   // 0x00
    int m_size;     // 0x08
    int m_capacity; // 0x0c
};

struct hkBitField
{
    void* m_storage_m_words_m_data;  // 0x00
    int m_storage_m_words_m_size;  // 0x08
    int m_storage_m_words_m_capacityAndFlags; // 0x0c
    void* m_unk10;  // 0x10
};


void hkbFootIkDriver_disableFootIk(hkbFootIkDriver* apDriver);

class hkbFootIkDriver : public HkReferencedObject
{
public:
    // src: PC_PDB_2019 0x1417263c0
    void setDisabled(hkBool abDisabled);

private:
    HkArray<int> m_internalLegData;              // 0x10
    hkVector4f m_errorOutTranslation;            // 0x20
    hkQuaternionf m_alignWithGroundRotation;     // 0x30
    HkArray<hkQuaternionf> m_prevAnkleRotLSA;    // 0x40
    hkBitField m_prevSetup;                      // 0x50
    float m_worldFromModelFeedback;              // 0x68
    float m_prevIsFootIkEnabled;                 // 0x6c
    hkBool m_isSetUp;                            // 0x70
    hkBool m_isGroundPositionValid;              // 0x71
    hkBool m_isDisabled;                         // 0x72
    float m_timeStep;                            // 0x74
    float m_worldFromModelFeedbackGainGain;      // 0x78
};

void hkbFootIkDriver::setDisabled(hkBool abDisabled)
{
    m_isDisabled = abDisabled;
    if (abDisabled)
        hkbFootIkDriver_disableFootIk(this);
}
}   // namespace ns_hkbFootIkDriver_setDisabled

// @f4 0x1417263e0  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:661
namespace ns_hkbFootIkDriver_setTimestep {
struct hkbFootIkDriver
{
    char pad[116];
    float m_timeStep;
    void hkbFootIkDriver_setTimestep(float v);
};

void hkbFootIkDriver::hkbFootIkDriver_setTimestep(float timestep)
{
    m_timeStep = timestep;
}
}   // namespace ns_hkbFootIkDriver_setTimestep

// @f4 0x1417263f0  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:669
namespace ns_hkbFootIkDriver_getTimestep {
struct hkbFootIkDriver
{
    char pad[116];
    float m_timeStep;
    float hkbFootIkDriver_getTimestep();
};

float hkbFootIkDriver::hkbFootIkDriver_getTimestep()
{
    return m_timeStep;
}
}   // namespace ns_hkbFootIkDriver_getTimestep

// @f4 0x141726400  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:676
struct FunHost {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
};

uint64_t* hkbFootIkDriver_getInternalLegData(FunHost* host) {
    return &host->field10;
}

// @f4 0x141726410  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:514
void hkbFootIkDriver_reset();

void hkbFootIkDriver_disableFootIk(void)
{
    hkbFootIkDriver_reset();
    return;
}

// @f4 0x141728c20  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:1320
namespace ns_hkbFootIkDriver_calcCentroid {

class hkbFootIkDriver
{
private:
    void calcCentroid(const hkVector4f* const points, int numPoints, hkVector4f& centroid);
};

void hkbFootIkDriver::calcCentroid(const hkVector4f* const points, int numPoints, hkVector4f& centroid)
{
    centroid.m_quad = points[0].m_quad;
    for (int i = 1; i < numPoints; i++)
        centroid.add(points[i]);
    __m128 inv = _mm_set1_ps(1.0f / (float)numPoints);
    centroid.m_quad = _mm_mul_ps(inv, centroid.m_quad);
}
}   // namespace ns_hkbFootIkDriver_calcCentroid

// @f4 0x141728c80  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:1334
namespace ns_hkbFootIkDriver_computeError {
// src: PC_PDB_2019 0x141728c80
extern "C" { extern float real_3f800000; }
struct Leg { char pad[0x28]; float field; char pad2[4]; };
struct Arr { Leg* data; int size; int cap; };
class hkbFootIkDriver { char pad[16]; Arr m_legs; float computeError(float); };

static inline float mn2(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&b), _mm_load_ss(&a))); }
static inline float mx2(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&b), _mm_load_ss(&a))); }
float hkbFootIkDriver::computeError(float errorUpDownBias) {
    Leg* d = m_legs.data;
    int n = m_legs.size;
    float hi = d[0].field;
    float lo = hi;
    for (int i = 1; i < n; ++i) {
        float v = d[i].field;
        lo = mn2(lo, v);
        hi = mx2(hi, v);
    }
    return (real_3f800000 - errorUpDownBias) * hi + lo * errorUpDownBias;
}
}   // namespace ns_hkbFootIkDriver_computeError

// @f4 0x141728d00  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:1352
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbFootIkDriver_computeAxis {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

class hkbFootIkDriver
{
    static void computeAxis(hkFloat32 alignFraction, const hkVector4f& referenceAxis, hkVector4f& axisInOut);
};

// src: PC_PDB_2019 0x141728d00
void hkbFootIkDriver::computeAxis(hkFloat32 alignFraction, const hkVector4f& from, hkVector4f& toInOut)
{
    if (alignFraction >= 1.0f) {
        return;
    }

    hkQuaternionf rotation;
    const hkSimdFloat32 dot = toInOut.dot<3>(from);
    const hkSimdFloat32 parallel = hkSimdFloat32::fromFloat(0.99999f);
    if (dot.isGreater(parallel)) {
        rotation.setIdentity();
    } else if (dot.isLess(-parallel)) {
        rotation.setFlippedRotation(from);
    } else {
        const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        const hkSimdFloat32 cosHalfSquared = half * dot + half;
        const hkSimdFloat32 invCosHalf = cosHalfSquared.sqrtInverse();
        hkVector4f cross;
        cross.setCross(from, toInOut);
        hkSimdFloat32 imagScale = invCosHalf * half;

        // Close to antiparallel, recover the imaginary magnitude independently of the cross length.
        if (dot.isLess(hkSimdFloat32::fromFloat(-0.999f))) {
            const hkSimdFloat32 sinHalfSquared = cosHalfSquared - dot;
            const hkSimdFloat32 invCrossLength = cross.lengthInverse<3>();
            const hkSimdFloat32 sinHalf = sinHalfSquared.sqrtInverse() * sinHalfSquared;
            imagScale = sinHalf * invCrossLength;
        }

        cross.mul(imagScale);
        rotation.m_vec.setXYZ_W(cross, invCosHalf * cosHalfSquared);
    }

    const hkFloat32 angle = alignFraction * rotation.getAngle();
    if (rotation.getAngle() > 0.0f) {
        hkVector4f rotationAxis;
        rotation.getAxis(rotationAxis);
        rotation.setAxisAngle(rotationAxis, angle);
        toInOut.setRotatedDir(rotation, from);
        toInOut.normalize<3>();
    } else {
        toInOut = from;
    }
}
}   // namespace ns_hkbFootIkDriver_computeAxis
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1417290e0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_bool {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator
{
    uint64_t unk00;
    uint64_t m_impl;
    int32_t m_slabSize;
    uint32_t unk14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* allocator, int32_t alignedSize);

void* hkAllocateStack_bool(uint32_t n)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t aligned = (n + 0x7f) & ~0x7f;
    uint8_t* current = allocator->m_cur;
    uint8_t* next = current + aligned;
    if (aligned > allocator->m_slabSize || next > allocator->m_end)
        return hkLifoAllocator_allocateFromNewSlab(allocator, aligned);
    allocator->m_cur = next;
    return current;
}
}   // namespace ns_hkAllocateStack_bool

// @f4 0x141729130  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_bool {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x141729130
void hkDeallocateStack_bool(bool* ptr, int n)
{
    int numBytes = (n + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && ptr + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, ptr, alignedBytes);
    }
}
}   // namespace ns_hkDeallocateStack_bool

// @f4 0x1417292c0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_bool_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
// src: PC_PDB_2019 0x1417292c0
template <>
hkLocalBuffer<bool>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(bool)) + 127) & ~127;
    m_data = reinterpret_cast<bool*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_bool_ctor

// @f4 0x141729380  Havok/common/base/math/matrix/hkMatrixfNm.h:113
namespace ns_hkMatrixfNm_ctor_int {
struct hkMatrixfNm;

class hkVector4f;
struct hkMatrixfNm
{
    hkVector4f* m_elements_m_data; // +0x0
    int m_elements_m_size; // +0x8
    unsigned int m_elements_m_capacityAndFlags; // +0xc
};

void hkMatrixfNm_setSize_2(hkMatrixfNm*);

void* hkMatrixfNm_ctor(hkMatrixfNm* apArg1)
{
    apArg1->m_elements_m_capacityAndFlags = 0x80000000;
    apArg1->m_elements_m_data = 0;
    apArg1->m_elements_m_size = 0;
    hkMatrixfNm_setSize_2(apArg1);
    return apArg1;
}
}   // namespace ns_hkMatrixfNm_ctor_int

// @f4 0x1417293d0  Havok/common/base/math/quaternion/hkQuaternionf.inl:59
void hkQuaternionf_setAxisAngle_float(void*);

void* hkQuaternionf_ctor_hkVector4f(void* apArg1)
{
    hkQuaternionf_setAxisAngle_float(apArg1);
    return apArg1;
}

// @f4 0x1417294d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417294d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_dtor

// @f4 0x141729530  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkQuaternionf { public: __m128 m_vec; };

// src: PC_PDB_2019 0x141729530
template <>
hkArray<hkQuaternionf, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_dtor

// @f4 0x1417295b0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_bool_dtor {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x1417295b0

template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* m_impl;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* m_end;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void hkLifoAllocator_slowBlockFree(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int hkMemoryRouter_s_memoryRouter;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void hkLocalBuffer_bool_dtor(hkLocalBuffer<bool>* pBuffer) {
    bool* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        pData + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        hkLifoAllocator_slowBlockFree(pAllocator, pData, iAligned);
    }
}
}   // namespace ns_hkLocalBuffer_bool_dtor

// @f4 0x141729620
namespace ns_hkMatrixfNm_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141729620)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};


template struct hkArray<Elem>;
}   // namespace ns_hkMatrixfNm_dtor

// @f4 0x141729780  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.h:54
namespace ns_hkaFootPlacementIkSolver_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkaFootPlacementIkSolver_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkaFootPlacementIkSolver_operator_new

// @f4 0x1417297b0  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.h:28
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbFootIkDriver_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141729890
namespace ns_hkbFootIkDriver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbFootIkDriver_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbFootIkDriver_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbFootIkDriver_scalar_deleting_dtor

// @f4 0x141729930  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_clearAndDeallocate {
struct InternalLegData { unsigned int values[12]; };
struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    InternalLegData* data;
    int count;
    int capacity;
    void hkArrayBase_hkbFootIkDriver_InternalLegData_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_hkbFootIkDriver_InternalLegData_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(InternalLegData));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_clearAndDeallocate

// @f4 0x141729980  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkQuaternionf_clearAndDeallocate {
struct hkQuaternionf { void* agent; void* collidable; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    hkQuaternionf* data;
    int count;
    int capacity;
    void hkArrayBase_hkQuaternionf_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hkQuaternionf_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(hkQuaternionf));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkQuaternionf_clearAndDeallocate

// @f4 0x1417299e0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkbFootIkDriver_InternalLegData_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_reserve

// @f4 0x141729a30  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkQuaternionf_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkQuaternionf_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkQuaternionf_reserve

// @f4 0x141729a80  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_setSize {
struct Allocator;
extern __m128 g_vectorfConstants_2_m128_f32_0;
struct Vector{__m128 value;Vector(){value=g_vectorfConstants_2_m128_f32_0;}};struct InternalLegData{Vector first,second;void* data;unsigned count;unsigned short flags,unknown2e;InternalLegData():data(0),count(0),flags(0){}};
struct Array;void hkArrayUtil_reserve(int*,Allocator*,Array*,int,int);
struct Array{InternalLegData* data;int count,capacity;void hkArrayBase_hkbFootIkDriver_InternalLegData_setSize(Allocator&,int);};
void Array::hkArrayBase_hkbFootIkDriver_InternalLegData_setSize(Allocator& alloc,int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int status;hkArrayUtil_reserve(&status,&alloc,this,n<twice?twice:n,48);}int added=n-count;InternalLegData* first=data+count;for(int i=0;i<added;++i)new(first+i)InternalLegData;count=n;}
}   // namespace ns_hkArrayBase_hkbFootIkDriver_InternalLegData_setSize

// @f4 0x141729b30  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkQuaternionf_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hkQuaternionf_setSize(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hkQuaternionf_setSize

// @f4 0x141729be0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbFootIkDriver {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hkbFootIkDriver(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbFootIkDriver

// @f4 0x141729c40  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkQuaternionf_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141729cc0  Havok/animation/animation/rig/hkaPose.inl:100
extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // 2.0f in each lane
extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0; // 0.5f in each lane

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
};

class hkaPose
{
    enum BoneFlag
    {
        LOCAL_DIRTY = 1,
        MODEL_DIRTY = 2
    };

    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;
    const hkQsTransformf& getBoneModelSpace(int boneIdx) const;
public:
    const hkQsTransformf& getBoneLocalSpace(int boneIdx) const;

private:
    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

inline const hkQsTransformf& hkaPose::getBoneModelSpace(int boneIdx) const
{
    if (!(m_boneFlags[boneIdx] & MODEL_DIRTY)) {
        return m_modelPose[boneIdx];
    }
    return calculateBoneModelSpace(boneIdx);
}

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}

// src: PC_PDB_2019 0x141729cc0
const hkQsTransformf& hkaPose::getBoneLocalSpace(int boneIdx) const
{
    if (!(m_boneFlags[boneIdx] & LOCAL_DIRTY)) {
        return m_localPose[boneIdx];
    }

    const hkQsTransformf& modelFromBone = m_modelPose[boneIdx];
    const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
    if (parentIdx != -1) {
        const hkQsTransformf& modelFromParent = getBoneModelSpace(parentIdx);
        setRelativeTransform(m_localPose[boneIdx], modelFromParent, modelFromBone);
    } else {
        m_localPose[boneIdx] = modelFromBone;
    }

    m_boneFlags[boneIdx] &= ~LOCAL_DIRTY;
    return m_localPose[boneIdx];
}

// @f4 0x141729f60  Havok/behavior/behavior/character/hkbCharacter.inl:60
namespace ns_hkbCharacter_getCapabilities {
void hkbCharacter_clearUnsupportedBits(void* object, unsigned int* flags, void* extra);

struct hkbCharacter {
    char unk00[0xd4];
    unsigned int m_effectiveCapabilities;  // d4
    unsigned int getCapabilities();
};

// src: reasoned; the flags after hkbCharacter_clearUnsupportedBits updates a copy. Name unknown.
unsigned int hkbCharacter::getCapabilities()
{
    unsigned int currentCapabilities = m_effectiveCapabilities;
    hkbCharacter_clearUnsupportedBits(this, &currentCapabilities, 0);
    return currentCapabilities;
}
}   // namespace ns_hkbCharacter_getCapabilities

// @f4 0x14172a020  Havok/behavior/behavior/character/hkbCharacter.inl:69
void hkbCharacter_clearUnsupportedBits(void* object, unsigned int* flags, void* extra);

struct hkbCharacter {
    char unk00[0xd4];
    unsigned int m_effectiveCapabilities;  // d4
    bool isCapableOf(int mask);
};

// src: reasoned; true when all the mask bits are set in the flags hkbCharacter_clearUnsupportedBits computes. Name unknown.
bool hkbCharacter::isCapableOf(int mask)
{
    unsigned int flags = m_effectiveCapabilities;
    hkbCharacter_clearUnsupportedBits(this, &flags, 0);
    return (flags & mask) == mask;
}

// @f4 0x14172a060  Havok/animation/animation/rig/hkaPose.inl:135
namespace ns_hkaPose_makeAllChildrenLocalSpace {
// src: PC_PDB_2019 0x14172a060; Havok 2014.1.0 r1 Animation/Animation/Rig/hkaPose.h:97,101,203-240 & hkaPose.inl:86,99,134,189

class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;                 // +0x10
	hkArray<hkInt16> m_parentIndices;   // +0x18
	hkArray<hkaBone> m_bones;           // +0x28
};

class hkaPose
{
public:
	typedef hkQsTransformf hkQsTransform;

private:
	const hkQsTransform& calculateBoneModelSpace(int boneIdx) const;
	typedef hkUint32 hkaPoseFlag;

	const hkaSkeleton* m_skeleton;
	mutable hkArray<hkQsTransform> m_localPose;
	mutable hkArray<hkQsTransform> m_modelPose;
	mutable hkArray<hkaPoseFlag> m_boneFlags;
	mutable hkBool m_modelInSync;
	mutable hkBool m_localInSync;

	enum
	{
		F_BONE_LOCAL_DIRTY = 0x1,
		F_BONE_MODEL_DIRTY = 0x2,
		F_BONE_INTERNAL_FLAG1 = 0x4
	};

	// src: Havok 2014.1.0 r1 hkaPose.h:230-236 (HK_FORCE_INLINE)
	__forceinline int isFlagOn(int boneIdx, hkaPoseFlag f) const { return m_boneFlags[boneIdx] & f; }
	__forceinline void setFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] |= f; }
	__forceinline void clearFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] &= ~f; }
	__forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag f) const { return flag & f; }
	__forceinline void setFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag |= f; }
	__forceinline void clearFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag &= ~f; }

	// src: Havok 2014.1.0 r1 hkaPose.h:101 (HK_FORCE_INLINE), hkaPose.inl:86
	__forceinline const hkQsTransform& getBoneModelSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
			return m_modelPose[boneIdx];
		return calculateBoneModelSpace(boneIdx);
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:97 (HK_FORCE_INLINE), hkaPose.inl:99
	__forceinline const hkQsTransform& getBoneLocalSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY))
			return m_localPose[boneIdx];
		const hkQsTransform& modelFromBone = m_modelPose[boneIdx];
		const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
		if (parentIdx != -1)
		{
			const hkQsTransform& modelFromParent = getBoneModelSpace(parentIdx);
			m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
		}
		else
		{
			m_localPose[boneIdx] = modelFromBone;
		}
		clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
		return m_localPose[boneIdx];
	}

	void makeAllChildrenLocalSpace(int boneIdx) const;
};

// src: Havok 2014.1.0 r1 hkaPose.inl:134
void hkaPose::makeAllChildrenLocalSpace(int boneIdx) const
{
	const int numBones = m_skeleton->m_bones.getSize();
	setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
	for (int i = boneIdx + 1; i < numBones; ++i)
	{
		const hkInt16 parentId = m_skeleton->m_parentIndices[i];
		if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1))
		{
			getBoneLocalSpace(i);
			setFlag(i, F_BONE_INTERNAL_FLAG1);
			m_modelInSync = false;
		}
	}
	for (int i = boneIdx + 1; i < numBones; ++i)
	{
		hkaPoseFlag f = m_boneFlags[i];
		if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1))
		{
			setFlagExplicit(f, F_BONE_MODEL_DIRTY);
			clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
			m_boneFlags[i] = f;
		}
	}
}
}   // namespace ns_hkaPose_makeAllChildrenLocalSpace

// @f4 0x14172a380  Havok/animation/animation/rig/hkaPose.inl:190
namespace ns_hkaPose_setBoneLocalSpace {
// src: PC_PDB_2019 0x14172a380; Havok 2014.1.0 r1 Animation/Animation/Rig/hkaPose.h:97,101,203-240 & hkaPose.inl:86,99,134,189

class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;                 // +0x10
	hkArray<hkInt16> m_parentIndices;   // +0x18
	hkArray<hkaBone> m_bones;           // +0x28
};

class hkaPose
{
public:
	typedef hkQsTransformf hkQsTransform;
	void setBoneLocalSpace(int boneIdx, const hkQsTransform& boneLocal);

private:
	const hkQsTransform& calculateBoneModelSpace(int boneIdx) const;
	typedef hkUint32 hkaPoseFlag;

	const hkaSkeleton* m_skeleton;
	mutable hkArray<hkQsTransform> m_localPose;
	mutable hkArray<hkQsTransform> m_modelPose;
	mutable hkArray<hkaPoseFlag> m_boneFlags;
	mutable hkBool m_modelInSync;
	mutable hkBool m_localInSync;

	enum
	{
		F_BONE_LOCAL_DIRTY = 0x1,
		F_BONE_MODEL_DIRTY = 0x2,
		F_BONE_INTERNAL_FLAG1 = 0x4
	};

	// src: Havok 2014.1.0 r1 hkaPose.h:230-236 (HK_FORCE_INLINE)
	__forceinline int isFlagOn(int boneIdx, hkaPoseFlag f) const { return m_boneFlags[boneIdx] & f; }
	__forceinline void setFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] |= f; }
	__forceinline void clearFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] &= ~f; }
	__forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag f) const { return flag & f; }
	__forceinline void setFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag |= f; }
	__forceinline void clearFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag &= ~f; }

	// src: Havok 2014.1.0 r1 hkaPose.h:101 (HK_FORCE_INLINE), hkaPose.inl:86
	__forceinline const hkQsTransform& getBoneModelSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
			return m_modelPose[boneIdx];
		return calculateBoneModelSpace(boneIdx);
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:97 (HK_FORCE_INLINE), hkaPose.inl:99
	__forceinline const hkQsTransform& getBoneLocalSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY))
			return m_localPose[boneIdx];
		const hkQsTransform& modelFromBone = m_modelPose[boneIdx];
		const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
		if (parentIdx != -1)
		{
			const hkQsTransform& modelFromParent = getBoneModelSpace(parentIdx);
			m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
		}
		else
		{
			m_localPose[boneIdx] = modelFromBone;
		}
		clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
		return m_localPose[boneIdx];
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:240 (HK_FORCE_INLINE), hkaPose.inl:134
	__forceinline void makeAllChildrenLocalSpace(int boneIdx) const
	{
		const int numBones = m_skeleton->m_bones.getSize();
		setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
		for (int i = boneIdx + 1; i < numBones; ++i)
		{
			const hkInt16 parentId = m_skeleton->m_parentIndices[i];
			if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1))
			{
				getBoneLocalSpace(i);
				setFlag(i, F_BONE_INTERNAL_FLAG1);
				m_modelInSync = false;
			}
		}
		for (int i = boneIdx + 1; i < numBones; ++i)
		{
			hkaPoseFlag f = m_boneFlags[i];
			if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1))
			{
				setFlagExplicit(f, F_BONE_MODEL_DIRTY);
				clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
				m_boneFlags[i] = f;
			}
		}
	}
};

// src: Havok 2014.1.0 r1 hkaPose.inl:189
void hkaPose::setBoneLocalSpace(int boneIdx, const hkQsTransform& boneLocal)
{
	makeAllChildrenLocalSpace(boneIdx);
	m_localPose[boneIdx] = boneLocal;
	m_boneFlags[boneIdx] = F_BONE_MODEL_DIRTY;
	m_modelInSync = false;
}
}   // namespace ns_hkaPose_setBoneLocalSpace

// @f4 0x14172a6f0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_setSize {
// Reference: saved FNV hkarrayutil.cpp _setSize. Target element construction inferred from two constant vector stores and zero scalar fields.
extern const __m128 g_vectorfConstants_2_m128_f32_0;
struct Vector {__m128 value;Vector():value(g_vectorfConstants_2_m128_f32_0){}};
struct InternalLegData {Vector first,second;unsigned __int64 field20;unsigned field28;unsigned short field2c,field2e;InternalLegData():field20(0),field28(0),field2c(0){}};
struct Heap;extern Heap hkContainerHeapAllocator_s_alloc;struct Array;extern void hkArrayUtil_reserve(int*,Heap&,Array*,int,int);
struct Array {InternalLegData* data;int count,capacity;void hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_setSize(int);};
void Array::hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_setSize(int total){int cap=capacity&0x3fffffff;if(cap<total){int twice=cap*2;int result;hkArrayUtil_reserve(&result,hkContainerHeapAllocator_s_alloc,this,total<twice?twice:total,sizeof(InternalLegData));}int added=total-count;InternalLegData* p=data+count;for(int i=0;i<added;++i)::new(p+i)InternalLegData();count=total;}
}   // namespace ns_hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_setSize

// @f4 0x14172a7a0  Havok/common/base/container/array/hkarray.h:348
// The array this routine grows: data, element count and capacity (the top two
// capacity bits are flags).
struct ResizeTarget {
    void* data;      // 0x00
    int size;        // 0x08
    int capacity;    // 0x0c
};

// A global allocator functor object; its first word is its vtable pointer.
struct AllocatorFunctor {
    void* vtable;
};

extern "C" {
extern AllocatorFunctor hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(bool* succeeded, AllocatorFunctor* functor, ResizeTarget* array, int newCapacity, int itemSize);
}

// Resizes the array, growing its storage geometrically when the requested
// element count exceeds the current capacity.
void hkArray_hkQuaternionf_hkContainerHeapAllocator_setSize(ResizeTarget* self, int newSize)
{
    int capacity = self->capacity & 0x3fffffff;
    if (capacity < newSize) {
        int grown = capacity + capacity;
        int newCapacity = newSize < grown ? grown : newSize;
        bool succeeded;
        hkArrayUtil_reserve(&succeeded, &hkContainerHeapAllocator_s_alloc, self, newCapacity, 16);
        self->size = newSize;
    } else {
        self->size = newSize;
    }
}
