// Functions of bshavok/bhkQuadOrientationController in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <float.h>
#include <math.h>
#include "types/bhkICharOrientationController.h"

// @f4 0x141e16b70  bshavok/bhkQuadOrientationController.cpp:271
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkQuadOrientationController_ApplyRotationForBumpedCharacterImpl {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkContactPoint {
public:
    hkVector4f m_position, m_separatingNormal;
};
class bhkCharacterController {
public:
    struct Operations {
        void* collisionAndCharacterMethods[51];
        void (*GetPositionImpl)(const bhkCharacterController*, hkVector4f&, bool);
        void* placementMethods[5];
        void (*GetLinearVelocityImpl)(const bhkCharacterController*, hkVector4f&);
    };
    const Operations* operations;
    char collisionState[0x138];
    hkVector4f ForwardVec;
    char movementState[0x224];
    float fHeight;
    void SetRotationModifier(float afRotationMod, float afTime);
};
class bhkQuadOrientationController {
    virtual void ApplyRotationForBumpedCharacterImpl(bhkCharacterController&, const hkContactPoint&, bhkCharacterController&);
};

// src: PC_PDB_2019 0x141e16b70
void bhkQuadOrientationController::ApplyRotationForBumpedCharacterImpl(
    bhkCharacterController& arCharCon, const hkContactPoint& arContactC, bhkCharacterController& arCharConHit) {
    hkVector4f toContact = arContactC.m_position;
    hkVector4f hkpos;
    arCharConHit.operations->GetPositionImpl(&arCharConHit, hkpos, false);
    hkVector4f curDirection;
    curDirection = arCharConHit.ForwardVec;
    toContact.sub(hkpos);
    curDirection(2) = 0.0f;
    toContact(2) = 0.0f;
    curDirection.normalize<3>();
    float projection = toContact.dot<3>(curDirection).getReal();
    curDirection.mul(hkSimdFloat32(projection));
    float rotation = projection / (arCharConHit.fHeight * 0.5f) - 0.05f;
    hkVector4f normal;
    normal = arContactC.m_separatingNormal;
    normal(2) = 0.0f;
    normal.normalize<3>();
    hkVector4f velocity;
    arCharCon.operations->GetLinearVelocityImpl(&arCharCon, velocity);
    velocity(2) = 0.0f;
    float headOnCheck = 0.0f;
    if (velocity.normalizeIfNotZero<3>())
        headOnCheck = (-velocity.dot<3>(normal)).getReal();
    rotation *= headOnCheck;
    if (rotation > 1.0f)
        rotation = 1.0f;
    else if (rotation < 0.0f)
        rotation = 0.0f;
    if (rotation > 0.0f) {
        hkVector4f cross;
        cross.setCross(toContact, curDirection);
        if (cross.getComponent<2>().getReal() > 0.0f)
            rotation *= -1.0f;
        arCharConHit.SetRotationModifier(rotation * 2.0f, 0.2f);
    }
}
}   // namespace ns_bhkQuadOrientationController_ApplyRotationForBumpedCharacterImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e16eb0  bshavok/bhkQuadOrientationController.cpp:348
namespace ns_bhkQuadOrientationController_CalculatePitchAndRollImpl {
// bhkQuadOrientationController::CalculatePitchAndRollImpl  // src: PC_PDB_2019 0x141e16eb0

extern "C" const float real_42200000;
extern "C" const float real_41400000;

class bhkCharacterController
{
public:
    char pad0[0x300];
    unsigned int uiFlags;      // 0x300
    char pad1[0x30];
    float fPitchAngle;         // 0x334
    float fRollAngle;          // 0x338
    float fPitchMult;          // 0x33c
};

class bhkQuadOrientationController
{
    // ComputeTiltUsingSupport  // src: PC_PDB_2019
    float ComputeTiltUsingSupport(bhkCharacterController& arCharCon, int indexA, int indexB,
                                  float angle, float mult, float maxAngle);
    // CalculatePitchAndRollImpl  // src: PC_PDB_2019 0x141e16eb0
    virtual void CalculatePitchAndRollImpl(bhkCharacterController& arCharCon);
};

void bhkQuadOrientationController::CalculatePitchAndRollImpl(bhkCharacterController& arCharCon)
{
    unsigned int flags = arCharCon.uiFlags;
    unsigned char pitchFlag = (unsigned char)(flags >> 25);
    bool bCharConStatic = ((flags >> 17) & 1) != 0;

    if ((pitchFlag & 1) != 0)
    {
        float fMult = arCharCon.fPitchMult;
        float fAngle = arCharCon.fPitchAngle;
        float fMaxAngle = real_42200000;
        arCharCon.fPitchAngle = ComputeTiltUsingSupport(arCharCon, 0, 1, fAngle, fMult, fMaxAngle);
    }
    else if (!bCharConStatic)
    {
        float fPitchAngle = arCharCon.fPitchAngle;
        if (fPitchAngle != 0.0f)
            arCharCon.fPitchAngle = fPitchAngle - fPitchAngle * arCharCon.fPitchMult;
    }

    unsigned char rollFlag = (unsigned char)(arCharCon.uiFlags >> 26);
    if ((rollFlag & 1) != 0)
    {
        float fMult = arCharCon.fPitchMult;
        float fAngle = arCharCon.fRollAngle;
        float fMaxAngle = real_41400000;
        arCharCon.fRollAngle = ComputeTiltUsingSupport(arCharCon, 2, 3, fAngle, fMult, fMaxAngle);
    }
    else if (!bCharConStatic)
    {
        float fRollAngle = arCharCon.fRollAngle;
        if (fRollAngle != 0.0f)
            arCharCon.fRollAngle = fRollAngle - fRollAngle * arCharCon.fPitchMult;
    }
}
}   // namespace ns_bhkQuadOrientationController_CalculatePitchAndRollImpl

// @f4 0x141e17080  bshavok/bhkQuadOrientationController.cpp:385
namespace ns_bhkQuadOrientationController_AddSupportHeight {
extern const __m128 hkVector4fComparison_maskToComparison_16_bhkQuadOrientationController;
extern const float real_00800000;


class bhkQuadOrientationController
{
public:
    virtual void v0();
    char unk08[8];
    hkVector4f SupportQueryPosA_WS[4];
    hkVector4f SupportQueryPosA_BS[4];
    hkVector4f SupportHeight[4];
    unsigned int SupportHeightCount[4];
    void AddSupportHeight(unsigned int aiIndex, const hkVector4f& arvContactPoint);
};

void bhkQuadOrientationController::AddSupportHeight(unsigned int aiIndex, const hkVector4f& arvContactPoint)
{
    __m128 cur = SupportHeight[aiIndex].m_quad;
    __m128 a = _mm_and_ps(hkVector4fComparison_maskToComparison_16_bhkQuadOrientationController, cur);
    a = _mm_or_ps(a, _mm_shuffle_ps(a, a, 0x4e));
    a = _mm_or_ps(a, _mm_shuffle_ps(a, a, 0xb1));
    __m128 nv;
    if (_mm_cvtss_f32(a) != real_00800000)
        nv = _mm_add_ps(arvContactPoint.m_quad, cur);
    else
        nv = arvContactPoint.m_quad;
    SupportHeight[aiIndex].m_quad = nv;
    ++SupportHeightCount[aiIndex];
}
}   // namespace ns_bhkQuadOrientationController_AddSupportHeight

// @f4 0x141e17120  bshavok/bhkQuadOrientationController.cpp:427
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

class bhkCharacterController
{
public:
    unsigned char pad000[0x300];
    unsigned int iFlags;            // 0x300
    unsigned char pad304[0x48];
    float fSpeedPct;                // 0x34c
};


class bhkQuadOrientationController : public bhkICharOrientationController
{
public:
    float ComputeTiltUsingSupport(bhkCharacterController& arCharCon, int aiSupportIdx0, int aiSupportIdx1, float afPrevAngle, float afTiltMult, float afClamp);

private:
    bool FindSupportPoint(bhkCharacterController& arCharCon, unsigned int auiSupportIdx, const hkVector4f& arQueryPos, hkVector4f& arContact);

public:
    hkVector4f SupportQueryPosA_WS[4];      // 0x10
    hkVector4f SupportQueryPosA_BS[4];      // 0x50
    hkVector4f SupportHeight[4];            // 0x90
    unsigned int SupportHeightCount[4];     // 0xd0
};

extern const float DEG_TO_RAD_bhkQuadOrientationController;

// src: PC_PDB_2019 0x141e17120
float bhkQuadOrientationController::ComputeTiltUsingSupport(bhkCharacterController& arCharCon, int aiSupportIdx0, int aiSupportIdx1, float afPrevAngle, float afTiltMult, float afClamp)
{
    hkVector4f contact;
    bool bUseAverage = ((arCharCon.iFlags >> 18) & 1) != 0;
    float fAngle = 0.0f;
    float fResult = afPrevAngle;

    hkVector4f height0;
    hkVector4f height1;
    height0.setAll(FLT_MIN);
    height1.setAll(FLT_MIN);

    if (bUseAverage) {
        height0 = SupportHeight[(unsigned int)aiSupportIdx0];
        unsigned int uiCount = SupportHeightCount[(unsigned int)aiSupportIdx0];
        if (uiCount > 1)
            height0.mul(hkSimdFloat32(1.0f / uiCount));
    }
    bool bHave0 = bUseAverage && SupportHeightCount[(unsigned int)aiSupportIdx0] != 0;
    if (bUseAverage) {
        height1 = SupportHeight[(unsigned int)aiSupportIdx1];
        unsigned int uiCount = SupportHeightCount[(unsigned int)aiSupportIdx1];
        if (uiCount > 1)
            height1.mul(hkSimdFloat32(1.0f / uiCount));
    }
    bool bHave1 = bUseAverage && SupportHeightCount[(unsigned int)aiSupportIdx1] != 0;

    float fHeight0 = height0.getComponent<2>();
    float fHeight1 = height1.getComponent<2>();

    if (!bHave0) {
        hkVector4f pos;
        pos.setAll(FLT_MIN);
        if (FindSupportPoint(arCharCon, aiSupportIdx0, pos, contact))
            fHeight0 = contact.getComponent<2>();
    }
    if (!bHave1) {
        hkVector4f pos;
        pos.setAll(FLT_MIN);
        if (FindSupportPoint(arCharCon, aiSupportIdx1, pos, contact))
            fHeight1 = contact.getComponent<2>();
    }

    if (fHeight0 != FLT_MIN && fHeight1 != FLT_MIN) {
        hkVector4f delta;
        float fDeltaZ = fHeight1 - fHeight0;
        delta.setSub(SupportQueryPosA_BS[aiSupportIdx0], SupportQueryPosA_BS[aiSupportIdx1]);
        float fDist = delta.length<2>();
        if (fDeltaZ != 0.0f && fDist != 0.0f) {
            fAngle = atanf(fDeltaZ / fDist);
            float fMax = DEG_TO_RAD_bhkQuadOrientationController * afClamp;
            float fMin = -fMax;
            if (fAngle > fMax)
                fAngle = fMax;
            else if (fAngle < fMin)
                fAngle = fMin;
        }
    }

    float fDelta = fAngle - afPrevAngle;
    if (fDelta != 0.0f) {
        float fSpeed = arCharCon.fSpeedPct;
        float fClamped = fSpeed > 1.0f ? 1.0f : fSpeed;
        float fBlend = fClamped < 0.25f ? 0.25f : fClamped;
        fResult = fResult + fDelta * afTiltMult * fBlend;
    }
    return fResult;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
