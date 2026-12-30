// Functions of Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <math.h>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkaRaycastInterface.h"

// @f4 0x14171eb60  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.cpp:26
unsigned char* hkaRaycastInterface_castRay_hkaFootPlacementIkSolver(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}

// @f4 0x14171eb70  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.cpp:33
// hkaRaycastInterface::castRay -- ray cast stub that refuses the cast.
// hkaRaycastInterface_castRay_uint: hkaRaycastInterface, virtual function slot 1.
char* hkaRaycastInterface_castRay_uint(void* self, char* result) {
    *result = 0;
    return result;
}

// @f4 0x14171eb80  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.cpp:103
namespace ns_hkaFootPlacementIkSolver_Setup_ctor {
// src: PC_PDB_2019 0x14171eb80
// Havok/Animation/Animation/Ik/FootPlacement/hkaFootPlacementIkSolver.cpp

class hkaSkeleton;

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

extern __declspec(align(16)) const hkVector4f g_vectorfConstants_2_m128_f32_0;

class hkaFootPlacementIkSolver
{
public:
    struct Setup
    {
        Setup();

        const hkaSkeleton* m_skeleton;      // +0x00
        short m_hipIndex;                   // +0x08
        short m_kneeIndex;                  // +0x0A
        short m_ankleIndex;                 // +0x0C
        hkVector4f m_kneeAxisLS;            // +0x10
        hkVector4f m_footEndLS;             // +0x20
        hkVector4f m_worldUpDirectionWS;    // +0x30
        hkVector4f m_modelUpDirectionMS;    // +0x40
        float m_originalGroundHeightMS;     // +0x50
        float m_footPlantedAnkleHeightMS;   // +0x54
        float m_footRaisedAnkleHeightMS;    // +0x58
        float m_maxAnkleHeightMS;           // +0x5C
        float m_minAnkleHeightMS;           // +0x60
        float m_cosineMaxKneeAngle;         // +0x64
        float m_cosineMinKneeAngle;         // +0x68
        float m_raycastDistanceUp;          // +0x6C
        float m_raycastDistanceDown;        // +0x70
        bool m_useFootLocking;              // +0x74
    };
};

hkaFootPlacementIkSolver::Setup::Setup()
{
    m_skeleton = nullptr;
    m_hipIndex = -1;
    m_kneeIndex = -1;
    m_ankleIndex = -1;
    m_kneeAxisLS = g_vectorfConstants_2_m128_f32_0;
    m_footEndLS = g_vectorfConstants_2_m128_f32_0;
    m_worldUpDirectionWS = g_vectorfConstants_2_m128_f32_0;
    m_modelUpDirectionMS = g_vectorfConstants_2_m128_f32_0;
    m_originalGroundHeightMS = 0.0f;
    m_footPlantedAnkleHeightMS = 0.0f;
    m_footRaisedAnkleHeightMS = 0.0f;
    m_maxAnkleHeightMS = 0.7f;
    m_minAnkleHeightMS = -0.1f;
    m_cosineMaxKneeAngle = -1.0f;
    m_cosineMinKneeAngle = 1.0f;
    m_raycastDistanceUp = 0.5f;
    m_raycastDistanceDown = 0.8f;
    m_useFootLocking = false;
}
}   // namespace ns_hkaFootPlacementIkSolver_Setup_ctor

// @f4 0x14171ec00  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.cpp:122
namespace ns_hkaFootPlacementIkSolver_Input_ctor {
// src: PC_PDB_2019 0x14171ec00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0xe];
};

namespace hkaFootPlacementIkSolver {
class Input
{
public:
    Input();

    uint8_t m_originalAnkleTransformMS[0x30];   // 00 hkQsTransformf
    uint8_t m_worldFromModel[0x30];   // 30 hkQsTransformf
    bool m_footPlacementOn;   // 60
    hkaRaycastInterface* m_raycastInterface;   // 68
    float m_onOffGain;   // 70
    float m_groundAscendingGain;   // 74
    float m_groundDescendingGain;   // 78
    float m_footPlantedGain;   // 7C
    float m_footRaisedGain;   // 80
    float m_footLockingGain;   // 84
    float m_maxKneeAngleDifference;   // 88
    unsigned int m_collisionFilterInfo;   // 8C
    bool m_useCollisionFilterInfo;   // 90
    hkBool m_keepSourceFootEndAboveGround;   // 91 hkBool
};
}


hkaFootPlacementIkSolver::Input::Input()
    : m_footPlacementOn(true), m_raycastInterface(0), m_onOffGain(0.2f), m_groundAscendingGain(1.0f), m_groundDescendingGain(1.0f), m_footPlantedGain(1.0f), m_footRaisedGain(1.0f), m_footLockingGain(1.0f), m_maxKneeAngleDifference(0.0f), m_collisionFilterInfo(0), m_useCollisionFilterInfo(false), m_keepSourceFootEndAboveGround()
{
}
}   // namespace ns_hkaFootPlacementIkSolver_Input_ctor

// @f4 0x14171ec60  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.cpp:64
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkaSkeleton;
class hkaFootPlacementIkSolver : public hkReferencedObject {
public:
    struct Setup {
        const hkaSkeleton* m_skeleton;
        short m_hipIndex, m_kneeIndex, m_ankleIndex;
        hkVector4f m_kneeAxisLS, m_footEndLS, m_worldUpDirectionWS, m_modelUpDirectionMS;
        float m_originalGroundHeightMS, m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS, m_minAnkleHeightMS, m_cosineMaxKneeAngle, m_cosineMinKneeAngle;
        float m_raycastDistanceUp, m_raycastDistanceDown;
        bool m_useFootLocking;
    };
    Setup m_setup;
    float m_currentWeight, m_previousGroundHeightWS;
    hkVector4f m_previousGroundNormalWS;
    float m_previousVerticalDisplacement;
    hkBool m_isFootLocked;
    hkVector4f m_lockedFootPositionInWS;
    float m_footLockUnlockFactor;
    hkBool m_firstTime;
    hkVector4f m_footUnlockingOffset;
    hkaFootPlacementIkSolver(const Setup& setup);
    virtual ~hkaFootPlacementIkSolver();
};
// src: PC_PDB_2019 0x14171ec60
hkaFootPlacementIkSolver::hkaFootPlacementIkSolver(const Setup& setup)
    : m_setup(setup), m_currentWeight(0), m_previousGroundHeightWS(0),
      m_previousGroundNormalWS(setup.m_worldUpDirectionWS), m_previousVerticalDisplacement(0), m_isFootLocked(false),
      m_lockedFootPositionInWS(hkVector4f::getZero()), m_footLockUnlockFactor(0), m_firstTime(true),
      m_footUnlockingOffset(hkVector4f::getZero())
{}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14171f9f0  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.cpp:515
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaFootPlacementIkSolver_castFoot {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaRaycastInterface;
class hkaSkeleton;
class hkaFootPlacementIkSolver : public hkReferencedObject
{
public:
    struct Input;
    struct Setup;
    struct Setup
    {
        const hkaSkeleton* m_skeleton;   // 0x0
        short m_hipIndex;   // 0x8
        short m_kneeIndex;   // 0xa
        short m_ankleIndex;   // 0xc
        hkVector4f m_kneeAxisLS;   // 0x10
        hkVector4f m_footEndLS;   // 0x20
        hkVector4f m_worldUpDirectionWS;   // 0x30
        hkVector4f m_modelUpDirectionMS;   // 0x40
        float m_originalGroundHeightMS;   // 0x50
        float m_footPlantedAnkleHeightMS;   // 0x54
        float m_footRaisedAnkleHeightMS;   // 0x58
        float m_maxAnkleHeightMS;   // 0x5c
        float m_minAnkleHeightMS;   // 0x60
        float m_cosineMaxKneeAngle;   // 0x64
        float m_cosineMinKneeAngle;   // 0x68
        float m_raycastDistanceUp;   // 0x6c
        float m_raycastDistanceDown;   // 0x70
        bool m_useFootLocking;   // 0x74
    };
    struct Input
    {
        hkQsTransformf m_originalAnkleTransformMS;   // 0x0
        hkQsTransformf m_worldFromModel;   // 0x30
        bool m_footPlacementOn;   // 0x60
        hkaRaycastInterface* m_raycastInterface;   // 0x68
        float m_onOffGain;   // 0x70
        float m_groundAscendingGain;   // 0x74
        float m_groundDescendingGain;   // 0x78
        float m_footPlantedGain;   // 0x7c
        float m_footRaisedGain;   // 0x80
        float m_footLockingGain;   // 0x84
        float m_maxKneeAngleDifference;   // 0x88
        unsigned int m_collisionFilterInfo;   // 0x8c
        bool m_useCollisionFilterInfo;   // 0x90
        hkBool m_keepSourceFootEndAboveGround;   // 0x91
    };
    virtual ~hkaFootPlacementIkSolver();   // slot 0 (+0x0)
private:
    bool castFoot(hkaFootPlacementIkSolver::Input const & input, hkVector4f const & footWS, hkVector4f const & footEndWS, hkVector4f & projectedFootWSOut, hkVector4f & groundNormalWSOut) const;   // the target
public:
    hkaFootPlacementIkSolver::Setup m_setup;   // 0x10
    float m_currentWeight;   // 0x90
    float m_previousGroundHeightWS;   // 0x94
    hkVector4f m_previousGroundNormalWS;   // 0xa0
    float m_previousVerticalDisplacement;   // 0xb0
    hkBool m_isFootLocked;   // 0xb4
    hkVector4f m_lockedFootPositionInWS;   // 0xc0
    float m_footLockUnlockFactor;   // 0xd0
    hkBool m_firstTime;   // 0xd4
    hkVector4f m_footUnlockingOffset;   // 0xe0
};
class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();
    virtual hkBool castRay(hkVector4f const & fromWS, hkVector4f const & toWS, hkReal & hitFractionOut, hkVector4f & normalWSOut);
    virtual hkBool castRay(hkVector4f const & fromWS, hkVector4f const & toWS, hkUint32 collisionFilterInfo, hkReal & hitFractionOut, hkVector4f & normalWSOut);
};

// src: PC_PDB_2019 fcos45S and its initialization flag in the function pack.
extern hkSimdFloat32 fcos45S_hkaFootPlacementIkSolver;
extern unsigned int S1_hkaFootPlacementIkSolver;
extern const float real_42340000;   // pi/4
extern const float real_7f7fffee;   // FLT_MAX ray sentinel
extern const hkVector4f xmm_3a83126f3a83126f3a83126f3a83126f;
extern const float real_3c23d70a;
extern const float real_bc23d70a;

// Tests the heel and toe rays against the minimum ground slope and selects the projected foot position.
// src: f3_decomp f3staging/f3blk_00940000_o2.cpp:25199 hkaFootPlacementIkSolver::castFoot (Havok 5.5 twin; structure and names)
// src: PC_PDB_2019 0x14171f9f0 (locals, line map: hkaFootPlacementIkSolver.cpp 515-736)
bool hkaFootPlacementIkSolver::castFoot(const hkaFootPlacementIkSolver::Input& input, const hkVector4f& footWS, const hkVector4f& footEndWS, hkVector4f& projectedFootWSOut, hkVector4f& groundNormalWSOut) const
{
    const hkSimdFloat32 rayUpDistance = hkSimdFloat32::fromFloat(m_setup.m_raycastDistanceUp);
    const hkSimdFloat32 rayDownDistance = hkSimdFloat32::fromFloat(m_setup.m_raycastDistanceDown);
    const hkSimdFloat32 rayLength = rayDownDistance + rayUpDistance;
    if (!(S1_hkaFootPlacementIkSolver & 1u)) {
        S1_hkaFootPlacementIkSolver |= 1u;
        fcos45S_hkaFootPlacementIkSolver = hkSimdFloat32::fromFloat(cosf(real_42340000));
    }
    const hkSimdFloat32& fcos45S = fcos45S_hkaFootPlacementIkSolver;

    hkVector4f secondRayNormalWS;
    hkVector4f footEndHitPointWS;

    float footRayFraction = real_7f7fffee;
    hkVector4f firstRayNormalWS;
    hkVector4f footToWS; footToWS.setAddMul(footWS, m_setup.m_worldUpDirectionWS, -rayDownDistance);
    hkVector4f footFromWS; footFromWS.setAddMul(footWS, m_setup.m_worldUpDirectionWS, rayUpDistance);
    bool firstRayOk;
    if (input.m_useCollisionFilterInfo) firstRayOk = input.m_raycastInterface->castRay(footFromWS, footToWS, input.m_collisionFilterInfo, footRayFraction, firstRayNormalWS);
    else firstRayOk = input.m_raycastInterface->castRay(footFromWS, footToWS, footRayFraction, firstRayNormalWS);
    firstRayOk &= (firstRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS).isGreater(fcos45S) != 0);
    hkVector4f footRayWS; footRayWS.setSub(footToWS, footFromWS);
    hkVector4f footHitPointWS; footHitPointWS.setAddMul(footFromWS, footRayWS, hkSimdFloat32::fromFloat(footRayFraction));

    bool secondRayOk = false;
    hkVector4f footDiffWS; footDiffWS.setSub(footEndWS, footWS);
    footDiffWS.setAbs(footDiffWS);
    if (!footDiffWS.lessEqual(xmm_3a83126f3a83126f3a83126f3a83126f).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
    {
        hkVector4f footEndToWS; footEndToWS.setAddMul(footEndWS, m_setup.m_worldUpDirectionWS, -rayDownDistance);
        hkVector4f footEndFromWS; footEndFromWS.setAddMul(footEndWS, m_setup.m_worldUpDirectionWS, rayUpDistance);
        float footEndRayFraction;
        if (input.m_useCollisionFilterInfo) secondRayOk = input.m_raycastInterface->castRay(footEndFromWS, footEndToWS, input.m_collisionFilterInfo, footEndRayFraction, secondRayNormalWS);
        else secondRayOk = input.m_raycastInterface->castRay(footEndFromWS, footEndToWS, footEndRayFraction, secondRayNormalWS);
        secondRayOk &= (secondRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS).isGreater(fcos45S) != 0);
        hkVector4f footEndRayWS; footEndRayWS.setSub(footEndToWS, footEndFromWS);
        footEndHitPointWS.setAddMul(footEndFromWS, footEndRayWS, hkSimdFloat32::fromFloat(footEndRayFraction));
    }

    const float maxCosDifference = real_3c23d70a;
    const float minCosDifference = real_bc23d70a;
    bool groundFound = true;
    hkSimdFloat32 fraction;
    for (;;)
    {
        if (!firstRayOk && !secondRayOk)
        {
            groundFound = false;
            break;
        }
        else if (firstRayOk && !secondRayOk)
        {
            fraction = hkSimdFloat32::fromFloat(footRayFraction);
            groundNormalWSOut = firstRayNormalWS;
            break;
        }
        else if (!firstRayOk && secondRayOk)
        {
            const hkSimdFloat32 d = -footEndHitPointWS.dot<3>(secondRayNormalWS);
            hkVector4f footFromAgainWS; footFromAgainWS.setAddMul(footWS, m_setup.m_worldUpDirectionWS, rayUpDistance);
            const hkSimdFloat32 Vd = secondRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS) * -rayLength;
            const hkSimdFloat32 Vo = -(secondRayNormalWS.dot<3>(footFromAgainWS) + d);
            groundNormalWSOut = secondRayNormalWS;
            fraction = Vo / Vd;
            break;
        }
        else
        {
            if (!secondRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS).isGreaterZero())
            {
                secondRayOk = false;
                continue;
            }
            hkVector4f hitDiffWS; hitDiffWS.setSub(footEndHitPointWS, footHitPointWS);
            const hkSimdFloat32 firstDist = hitDiffWS.dot<3>(firstRayNormalWS);
            const hkSimdFloat32 secondDist = -hitDiffWS.dot<3>(secondRayNormalWS);
            if (firstDist.isGreaterEqualZero() && secondDist.isGreaterEqualZero())
            {
                hkVector4f footToFootEndWS; footToFootEndWS.setSub(footEndHitPointWS, footHitPointWS);
                hkVector4f sideWS; sideWS.setCross(footToFootEndWS, firstRayNormalWS);
                groundNormalWSOut.setCross(sideWS, footToFootEndWS);
                groundNormalWSOut.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                fraction = hkSimdFloat32::fromFloat(footRayFraction);
                break;
            }
            else if (firstDist.isGreaterEqualZero())
            {
                firstRayOk = false;
            }
            else if (secondDist.isGreaterEqualZero())
            {
                secondRayOk = false;
            }
            else
            {
                const float cosDifference = firstRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS).getReal() - secondRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS).getReal();
                if (cosDifference >= maxCosDifference)
                {
                    secondRayOk = false;
                }
                else if (!(cosDifference > minCosDifference))
                {
                    firstRayOk = false;
                }
                else if (!footHitPointWS.dot<3>(m_setup.m_worldUpDirectionWS).isGreater(footEndHitPointWS.dot<3>(m_setup.m_worldUpDirectionWS)))
                {
                    secondRayOk = false;
                }
                else
                {
                    firstRayOk = false;
                }
            }
        }
    }

    if (groundFound)
    {
        const hkSimdFloat32 verticalDistance = fraction * rayLength - rayUpDistance;
        projectedFootWSOut.setAddMul(footWS, m_setup.m_worldUpDirectionWS, -verticalDistance);
    }
    return groundFound;
}

}   // namespace ns_hkaFootPlacementIkSolver_castFoot
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141720130  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.cpp:436
namespace ns_hkaFootPlacementIkSolver_setFootNotPlanted {
// src: PC_PDB_2019 0x141720130
// hkaFootPlacementIkSolver::setFootNotPlanted -- clear the planted-foot state and
// refresh the ground normal / target position / ground height outputs.


class hkaFootPlacementIkSolver {
public:
    struct Output {
        hkVector4f m_groundNormal;          // 0x00
        float m_verticalError;              // 0x10
        char m_pad14[0x4];                  // 0x14
        hkVector4f m_targetProjectedPositionWS; // 0x20
        bool m_hitSomething;                // 0x30
        char m_pad31[0x0f];                 // 0x31
    };

    char m_pad00[0x40];                     // 0x00..0x3f (base + m_setup)
    hkVector4f m_groundNormalMS;            // 0x40 (Setup member)
    char m_pad50[0x50];                     // 0x50..0x9f
    hkVector4f m_previousGroundNormalWS;    // 0xa0
    float m_previousVerticalDisplacement;   // 0xb0
    bool m_isFootLocked;                    // 0xb4
    char m_padB5[0x4b];                     // 0xb5..0xff

private:
    void setFootNotPlanted(hkVector4f const& worldUpMS,
        hkSimdFloat32 const& desiredFootHeightMS,
        hkQsTransformf const& footCurrentMS,
        hkVector4f const& footCurrentPosWS,
        Output& output,
        bool& footPlacementOn,
        hkSimdFloat32& blendedGroundHeightWS,
        hkSimdFloat32& actualGroundHeightWS,
        hkVector4f& groundNormalWS,
        hkVector4f& footTargetPosMS);
};

void hkaFootPlacementIkSolver::setFootNotPlanted(hkVector4f const& worldUpMS,
    hkSimdFloat32 const& desiredFootHeightMS,
    hkQsTransformf const& footCurrentMS,
    hkVector4f const& footCurrentPosWS,
    Output& output,
    bool& footPlacementOn,
    hkSimdFloat32& blendedGroundHeightWS,
    hkSimdFloat32& actualGroundHeightWS,
    hkVector4f& groundNormalWS,
    hkVector4f& footTargetPosMS)
{
    output.m_hitSomething = false;
    output.m_verticalError = 0.0f;
    groundNormalWS.m_quad = m_previousGroundNormalWS.m_quad;

    __m128 disp = _mm_load_ss(&m_previousVerticalDisplacement);
    __m128 up = worldUpMS.m_quad;
    disp = _mm_shuffle_ps(disp, disp, 0);
    __m128 target = _mm_mul_ps(up, disp);
    target = _mm_add_ps(target, footCurrentMS.m_translation.m_quad);
    footTargetPosMS.m_quad = target;

    __m128 scaled = _mm_mul_ps(m_groundNormalMS.m_quad, footCurrentPosWS.m_quad);
    __m128 y = _mm_shuffle_ps(scaled, scaled, 0x55);
    __m128 x = _mm_shuffle_ps(scaled, scaled, 0x00);
    __m128 z = _mm_shuffle_ps(scaled, scaled, 0xaa);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), disp);
    sum = _mm_sub_ps(sum, desiredFootHeightMS.m_real);
    actualGroundHeightWS.m_real = sum;
    blendedGroundHeightWS.m_real = sum;

    footPlacementOn = false;
    m_isFootLocked = false;
}
}   // namespace ns_hkaFootPlacementIkSolver_setFootNotPlanted

// @f4 0x1417201c0  Havok/animation/animation/ik/twojoints/hkaTwoJointsIkSolver.h:109
namespace ns_hkaTwoJointsIkSolver_Setup_ctor {
extern "C" __m128 g_vectorfConstants_2_m128_f32_0;
extern "C" __m128 g_vectorfConstants_32_m128_f32_0;

namespace hkaTwoJointsIkSolver
{

struct hkVector4f
{
    float x, y, z, w;
};

struct hkQuaternionf
{
    float x, y, z, w;
};

struct hkBool
{
    hkBool() : value(0) {}
    hkBool(bool abValue) : value(abValue ? 1 : 0) {}
    uint8_t value;
};

struct Setup
{
    Setup();

    int16_t m_firstJointIdx;
    int16_t m_secondJointIdx;
    int16_t m_endBoneIdx;
    int16_t m_firstJointTwistIdx;
    int16_t m_secondJointTwistIdx;
    uint8_t pad0A[6];
    hkVector4f m_hingeAxisLS;
    float m_cosineMaxHingeAngle;
    float m_cosineMinHingeAngle;
    float m_maxHingeAngleDifference;
    float m_firstJointIkGain;
    float m_secondJointIkGain;
    float m_endJointIkGain;
    uint8_t pad38[8];
    hkVector4f m_endTargetMS;
    hkQuaternionf m_endTargetRotationMS;
    hkVector4f m_endBoneOffsetLS;
    hkQuaternionf m_endBoneRotationOffsetLS;
    hkBool m_enforceEndPosition;
    hkBool m_enforceEndRotation;
    uint8_t pad82[14];
};

// src: PC_PDB_2019 0x1417201c0
Setup::Setup()
    : m_firstJointIdx(-1)
    , m_secondJointIdx(-1)
    , m_endBoneIdx(-1)
    , m_firstJointTwistIdx(-1)
    , m_secondJointTwistIdx(-1)
    , m_hingeAxisLS(*reinterpret_cast<hkVector4f*>(&g_vectorfConstants_2_m128_f32_0))
    , m_cosineMaxHingeAngle(-1.0f)
    , m_cosineMinHingeAngle(1.0f)
    , m_maxHingeAngleDifference(0.0f)
    , m_firstJointIkGain(1.0f)
    , m_secondJointIkGain(1.0f)
    , m_endJointIkGain(1.0f)
    , m_endTargetMS(*reinterpret_cast<hkVector4f*>(&g_vectorfConstants_2_m128_f32_0))
    , m_endTargetRotationMS(*reinterpret_cast<hkQuaternionf*>(&g_vectorfConstants_32_m128_f32_0))
    , m_endBoneOffsetLS(*reinterpret_cast<hkVector4f*>(&g_vectorfConstants_2_m128_f32_0))
    , m_endBoneRotationOffsetLS(*reinterpret_cast<hkQuaternionf*>(&g_vectorfConstants_32_m128_f32_0))
    , m_enforceEndPosition(true)
    , m_enforceEndRotation(false)
{
}

}
}   // namespace ns_hkaTwoJointsIkSolver_Setup_ctor

// @f4 0x141720240
namespace ns_hkaFootPlacementIkSolver_dtor {
struct hkaFootPlacementIkSolver;

struct hkaFootPlacementIkSolver
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkaFootPlacementIkSolver_dtor(hkaFootPlacementIkSolver* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkaFootPlacementIkSolver_dtor

// @f4 0x141720250  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.h:54
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaFootPlacementIkSolver_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1417202b0
namespace ns_hkaFootPlacementIkSolver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaFootPlacementIkSolver_scalar_deleting_dtor

// @f4 0x141720310  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.cpp:41
namespace ns_hkaFootPlacementIkSolver_castRay {
class hkaFootPlacementIkSolver;
// The out-parameter block handed to the virtual method.  src: reasoned name
struct Local
{
    uint32_t value;
};

// The forwarded interface reached through the object at +0x68.  src: reasoned name
struct hkaRaycastInterface
{
    virtual void slot0();
    virtual bool* withLimit(Local* out, uint64_t a3, uint64_t a4, uint32_t limit,
                            uint64_t a5, uint64_t a6);
    virtual bool* plain(Local* out, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6);
};

// The object carrying the interface, the limit and the selector byte.
// src: reasoned name
struct Input
{
    uint8_t  pad000[0x68];
    hkaRaycastInterface*    m_raycastInterface;      // +0x68
    uint8_t  pad070[0x1c];
    uint32_t m_collisionFilterInfo;     // +0x8c
    uint8_t  m_useCollisionFilterInfo;  // +0x90
};

// Forwards the arguments to one of two interface methods.  src: reasoned name
bool hkaFootPlacementIkSolver_castRay(const hkaFootPlacementIkSolver* context, Input* object, uint64_t fromWS, uint64_t toWS,
                   uint64_t hitFractionOut, uint64_t normalWSOut)
{
    Local local;
    if (object->m_useCollisionFilterInfo)
        return *object->m_raycastInterface->withLimit(&local, fromWS, toWS, object->m_collisionFilterInfo, hitFractionOut, normalWSOut) != 0;
    return *object->m_raycastInterface->plain(&local, fromWS, toWS, hitFractionOut, normalWSOut) != 0;
}
}   // namespace ns_hkaFootPlacementIkSolver_castRay
