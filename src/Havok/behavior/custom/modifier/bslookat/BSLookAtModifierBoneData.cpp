// Functions of Havok/behavior/custom/modifier/bslookat/BSLookAtModifierBoneData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f777b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot_BSLookAtModifierBoneData(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}

// @f4 0x141f777e0  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierBoneData.cpp:52
namespace ns_BSLookAtModifierBoneData_ctor_2 {
// src: PC_PDB_2019 0x141f777e0
// BSLookAtModifierBoneData::BSLookAtModifierBoneData()
// Default state of one bone entry of the look-at modifier: forward/up axes in
// local space, per-axis color coding, symmetric angle limits, gains and the
// three identity reference transforms (default, custom, current).


typedef unsigned char hkBool;

// Identity rotation and unit scale shared by the Havok math library: the two
// constant vectors the modifier's reference transforms start from.
extern const __m128 g_vectorfConstants_32_m128_f32_0;   // (0, 0, 0, 1)
extern const __m128 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)


typedef hkVector4f hkQuaternionf;


enum AXIS_COLOR
{
    AXIS_COLOR_RED = 1,
    AXIS_COLOR_GREEN = 2,
    AXIS_COLOR_BLUE = 3
};

class BSLookAtModifierBoneData
{
public:
    BSLookAtModifierBoneData();

    short m_index;                            // 0x000
    hkVector4f m_fwdAxisLS;                   // 0x010
    hkVector4f m_upAxisLS;                    // 0x020
    hkBool m_specifyAxesByColor;              // 0x030
    signed char m_forwardAxisColor;           // 0x031
    signed char m_upAxisColor;                // 0x032
    float m_limitAngleDegrees;                // 0x034
    float m_limitAngleDegreesLeft;            // 0x038
    float m_limitAngleDegreesRight;           // 0x03c
    float m_limitAngleDegreesUp;              // 0x040
    float m_limitAngleDegreesDown;            // 0x044
    float m_onGain;                           // 0x048
    float m_offGain;                          // 0x04c
    float m_onLeadIn;                         // 0x050
    float m_offLeadIn;                        // 0x054
    hkBool m_rotateAboutAxes;                 // 0x058
    hkBool m_enabled;                         // 0x059
    hkBool m_drawDebugInfo;                   // 0x05a
    hkVector4f m_axisFwdLS;                   // 0x060
    hkVector4f m_axisUpLS;                    // 0x070
    hkVector4f m_axisSideLS;                  // 0x080
    hkVector4f m_currentFwdAxisLS;            // 0x090
    hkQuaternionf m_currentRotMS;             // 0x0a0
    float m_currentGain;                      // 0x0b0
    hkQsTransformf m_defaultRefTransformMS;   // 0x0c0
    hkQsTransformf m_defaultRefTransformLS;   // 0x0f0
    float m_defaultOffsetFwd;                 // 0x120
    float m_defaultOffsetVert;                // 0x124
    hkQsTransformf m_customRefTransformMS;    // 0x130
    hkQsTransformf m_customRefTransformLS;    // 0x160
    float m_customOffsetFwd;                  // 0x190
    float m_customOffsetVert;                 // 0x194
    hkQsTransformf m_currentRefTransformMS;   // 0x1a0
    hkQsTransformf m_currentRefTransformLS;   // 0x1d0
    float m_currentOffsetFwd;                 // 0x200
    float m_currentOffsetVert;                // 0x204
};

BSLookAtModifierBoneData::BSLookAtModifierBoneData()
    : m_index(-1)
    , m_fwdAxisLS(0.0f, 1.0f, 0.0f, 0.0f)
    , m_upAxisLS(0.0f, 0.0f, 1.0f, 0.0f)
    , m_specifyAxesByColor(0)
    , m_forwardAxisColor(AXIS_COLOR_RED)
    , m_upAxisColor(AXIS_COLOR_GREEN)
    , m_limitAngleDegrees(180.0f)
    , m_limitAngleDegreesLeft(180.0f)
    , m_limitAngleDegreesRight(180.0f)
    , m_limitAngleDegreesUp(90.0f)
    , m_limitAngleDegreesDown(90.0f)
    , m_onGain(0.05f)
    , m_offGain(0.05f)
    , m_onLeadIn(1.0f)
    , m_offLeadIn(1.0f)
    , m_rotateAboutAxes(1)
    , m_enabled(1)
    , m_drawDebugInfo(0)
    , m_axisFwdLS(0.0f, 1.0f, 0.0f, 0.0f)
    , m_axisUpLS(0.0f, 0.0f, 1.0f, 0.0f)
    , m_axisSideLS(1.0f, 0.0f, 0.0f, 0.0f)
    , m_currentFwdAxisLS(0.0f, 1.0f, 0.0f, 0.0f)
    , m_currentGain(0.0f)
{
    m_defaultRefTransformMS.setIdentity();
    m_defaultRefTransformLS.setIdentity();
    m_defaultOffsetFwd = 0.0f;
    m_defaultOffsetVert = 0.0f;
    m_customRefTransformMS.setIdentity();
    m_customRefTransformLS.setIdentity();
    m_customOffsetFwd = 0.0f;
    m_customOffsetVert = 0.0f;
    m_currentRefTransformMS.setIdentity();
    m_currentRefTransformLS.setIdentity();
    m_currentOffsetFwd = 0.0f;
    m_currentOffsetVert = 0.0f;
}
}   // namespace ns_BSLookAtModifierBoneData_ctor_2

// @f4 0x141f77970  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierBoneData.cpp:75
namespace ns_BSLookAtModifierBoneData_ctor_hkFinishLoadedObjectFlag {
extern __m128 xmm_00000000000000003f80000000000000;
extern __m128 xmm_000000003f8000000000000000000000;
extern __m128 xmm_0000000000000000000000003f800000;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;

struct BSLookAtModifierBoneData
{
    uint8_t pad0[0x60];
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    hkVector4f m_currentFwdAxisLS;
    uint8_t pada0[0x10];
    float m_currentGain;
    uint8_t padb4[0xc];
    hkQsTransformf m_defaultRefTransformMS;
    hkQsTransformf m_defaultRefTransformLS;
    float m_defaultOffsetFwd;
    float m_defaultOffsetVert;
    uint8_t pad128[0x8];
    hkQsTransformf m_customRefTransformMS;
    hkQsTransformf m_customRefTransformLS;
    float m_customOffsetFwd;
    float m_customOffsetVert;
    uint8_t pad198[0x8];
    hkQsTransformf m_currentRefTransformMS;
    hkQsTransformf m_currentRefTransformLS;
    float m_currentOffsetFwd;
    float m_currentOffsetVert;
    uint8_t pad208[0x8];
};

static inline void setIdentity(hkQsTransformf& transform)
{
    transform.m_translation.m_quad = _mm_setzero_ps();
    transform.m_rotation.m_vec.m_quad = g_vectorfConstants_32_m128_f32_0;
    transform.m_scale.m_quad = g_vectorfConstants_3_m128_f32_0;
}

BSLookAtModifierBoneData* BSLookAtModifierBoneData_ctor_hkFinishLoadedObjectFlag(BSLookAtModifierBoneData* apArg1)
{
    hkVector4f fwd(xmm_00000000000000003f80000000000000);
    hkVector4f up(xmm_000000003f8000000000000000000000);
    hkVector4f side(xmm_0000000000000000000000003f800000);

    apArg1->m_axisFwdLS = fwd;
    apArg1->m_axisUpLS = up;
    apArg1->m_axisSideLS = side;
    (&apArg1->m_currentFwdAxisLS)[0] = fwd;
    apArg1->m_currentGain = 0.0f;

    setIdentity(apArg1->m_defaultRefTransformMS);
    setIdentity(apArg1->m_defaultRefTransformLS);
    apArg1->m_defaultOffsetFwd = 0.0f;
    apArg1->m_defaultOffsetVert = 0.0f;

    setIdentity(apArg1->m_customRefTransformMS);
    setIdentity(apArg1->m_customRefTransformLS);
    apArg1->m_customOffsetFwd = 0.0f;
    apArg1->m_customOffsetVert = 0.0f;

    setIdentity(apArg1->m_currentRefTransformMS);
    setIdentity(apArg1->m_currentRefTransformLS);
    apArg1->m_currentOffsetFwd = 0.0f;
    apArg1->m_currentOffsetVert = 0.0f;

    return apArg1;
}
}   // namespace ns_BSLookAtModifierBoneData_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f77d50  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierBoneData.cpp:123
namespace ns_BSLookAtModifierBoneData_Reset {
// (0, 0, 0, 1)
extern const __m128 g_vectorfConstants_32_m128_f32_0;



struct BSLookAtModifierBoneData
{
    void Reset();

    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    bool m_specifyAxesByColor;
    int8_t m_forwardAxisColor;
    int8_t m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    bool m_rotateAboutAxes;
    bool m_enabled;
    bool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    hkVector4f m_currentFwdAxisLS;
    hkQuaternionf m_currentRotMS;
    float m_currentGain;
};

// src: PC_PDB_2019 0x141f77d50
void BSLookAtModifierBoneData::Reset()
{
    m_currentGain = 0.0f;
    m_currentFwdAxisLS = m_axisFwdLS;
    m_currentRotMS.setIdentity();
}
}   // namespace ns_BSLookAtModifierBoneData_Reset

// @f4 0x141f77d80  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierBoneData.cpp:138
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSLookAtModifierBoneData_GetFwdAxisMS {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


struct BSLookAtModifierBoneData {
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    hkEnum<int, signed char> m_forwardAxisColor;
    hkEnum<int, signed char> m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_rotateAboutAxes;
    hkBool m_enabled;
    hkBool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    void GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
};

// src: PC_PDB_2019 0x141f77d80
void BSLookAtModifierBoneData::GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const {
    arOut.setRotatedDir(arBoneMS.m_rotation, m_axisFwdLS);
    arOut.normalize<3>();
}
}   // namespace ns_BSLookAtModifierBoneData_GetFwdAxisMS
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f77e00  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierBoneData.cpp:147
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSLookAtModifierBoneData_GetUpAxisMS {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


struct BSLookAtModifierBoneData {
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    hkEnum<int, signed char> m_forwardAxisColor;
    hkEnum<int, signed char> m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_rotateAboutAxes;
    hkBool m_enabled;
    hkBool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    void GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
};

// src: PC_PDB_2019 0x141f77e00
void BSLookAtModifierBoneData::GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const {
    arOut.setRotatedDir(arBoneMS.m_rotation, m_axisUpLS);
    arOut.normalize<3>();
}
}   // namespace ns_BSLookAtModifierBoneData_GetUpAxisMS
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f77e80  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierBoneData.cpp:156
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


struct BSLookAtModifierBoneData {
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    hkEnum<int, signed char> m_forwardAxisColor;
    hkEnum<int, signed char> m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_rotateAboutAxes;
    hkBool m_enabled;
    hkBool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    void GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
};

// src: PC_PDB_2019 0x141f77e80
void BSLookAtModifierBoneData::GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const {
    arOut.setRotatedDir(arBoneMS.m_rotation, m_axisSideLS);
    arOut.normalize<3>();
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
