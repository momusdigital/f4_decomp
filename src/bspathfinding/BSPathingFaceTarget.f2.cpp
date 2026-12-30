// Functions of bspathfinding/BSPathingFaceTarget in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include <math.h>

// @f4 0x142534790  bspathfinding/BSPathingFaceTarget.cpp:85
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#define NIPOINT3A_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMInfinity;
static inline float VectorLength(__m128 vector) {
    __m128 squares = _mm_mul_ps(vector, vector);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x66);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    __m128 sum = _mm_add_ss(squares, yz);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
    __m128 result = _mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length);
    return result.m128_f32[0];
}

struct BSPathingFaceTarget {
    void ComputeTargetAngle(const NiPoint3A &, const NiPoint3A &, const NiPoint3A &,
                            const NiPoint3A &, NiPoint3 &, bool) const;
    enum FACE_TARGET_TYPE { None, Angle, FacePoint, FacePointXY };
    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
};

extern float fPathingFaceTargetLenToSourcePadScaleSC_uValue_str;
extern const float real_40490fdb;
extern float NiASin(float);
extern void BSWrap(float &, float, float);

// src: PC_PDB_2019 0x142534790
void BSPathingFaceTarget::ComputeTargetAngle(const NiPoint3A &arSourceLocationC,
                                             const NiPoint3A &arSourceOrientationC,
                                             const NiPoint3A &arActorLocationC,
                                             const NiPoint3A &arActorEulerC, NiPoint3 &arRetAngle,
                                             bool abAllowRoll) const {
    float initialHeading = arActorEulerC.z;
    arRetAngle.x = 0;
    arRetAngle.y = 0;
    arRetAngle.z = initialHeading;
    switch (eType) {
    case FacePoint:
    case FacePointXY: {
        __declspec(align(16)) NiPoint3A sourcLocAdj;
        sourcLocAdj = _mm_load_ps(&arSourceLocationC.x);
        float dx = Point.x - arActorLocationC.x;
        __m128 actor = _mm_load_ps(&arActorLocationC.x);
        __m128 separation = _mm_sub_ps(arSourceLocationC, actor);
        __declspec(align(16)) NiPoint3A sourceOrientAdj;
        sourceOrientAdj = _mm_load_ps(&arSourceOrientationC.x);
        float dy = Point.y - arActorLocationC.y;
        float distance = sqrtf(dx * dx + dy * dy);
        float y = separation.m128_f32[1];
        float x = separation.m128_f32[0];
        float limit = sqrtf(y * y + x * x) * fPathingFaceTargetLenToSourcePadScaleSC_uValue_str;
        if (!(distance > limit)) {
            sourcLocAdj = actor;
            sourceOrientAdj = arActorEulerC;
        }

        __declspec(align(16)) NiPoint3A vec;
        vec.x = Point.x - sourcLocAdj.x;
        vec.y = Point.y - sourcLocAdj.y;
        vec.z = Point.z - sourcLocAdj.z;
        float length = VectorLength(_mm_load_ps(&vec.x));
        if (length >= 0.1f) {
            float angle = arActorEulerC.z - sourceOrientAdj.z;
            float pi;
            if (vec.x != 0 || vec.y != 0) {
                float yaw = vec.GetZAngleFromVector();
                pi = real_40490fdb;
                arRetAngle.z = angle + yaw;
                BSWrap(arRetAngle.z, -3.14159265f, pi);
            } else {
                pi = real_40490fdb;
            }
            const unsigned &type = eType;
            if (type == FacePoint) {
                float pitch = -NiASin(vec.z / length);
                if (abAllowRoll) {
                    arRetAngle.x = fabsf(cosf(angle)) * pitch;
                    arRetAngle.y = fabsf(sinf(angle)) * pitch;
                    BSWrap(arRetAngle.y, -3.14159265f, pi);
                } else {
                    arRetAngle.x = pitch;
                }
                BSWrap(arRetAngle.x, -3.14159265f, pi);
            }
        }
    } break;
    case Angle:
        arRetAngle.z = fAngle;
        break;
    }
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x142534a00  bspathfinding/BSPathingFaceTarget.cpp:150
namespace ns_BSPathingFaceTarget_IsWithinTolerance {
extern float real_40490fdb;
extern float real_c0490fdb;
extern float real_40c90fdb;

struct Vec {
    float x, y, z, w;
};

struct IMovementState {
    virtual void Dummy0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void GetRotation(Vec* out);
};

struct BSPathingFaceTarget {
    char pad00[0x14];
    float fAngleToleranceCCW;             // 0x14
    float fAngleToleranceCW;             // 0x18

    bool BSPathingFaceTarget_IsWithinTolerance(IMovementState* target);
};

void BSPathingFaceTarget_ComputeTargetAngle_IMovementState(BSPathingFaceTarget* self, IMovementState* target, Vec* out);

bool BSPathingFaceTarget::BSPathingFaceTarget_IsWithinTolerance(IMovementState* arState) {
    Vec targetAngle;
    Vec euler;
    BSPathingFaceTarget_ComputeTargetAngle_IMovementState(this, arState, &targetAngle);
    arState->GetRotation(&euler);
    float d = targetAngle.z - euler.z;
    if (d > real_40490fdb)
        d = fmodf(d - real_c0490fdb, real_40c90fdb) - real_40490fdb;
    else if (d < real_c0490fdb)
        d = fmodf(d - real_c0490fdb, real_40c90fdb) + real_40490fdb;
    if (-fAngleToleranceCCW > d || d > fAngleToleranceCW)
        return false;
    return true;
}
}   // namespace ns_BSPathingFaceTarget_IsWithinTolerance
