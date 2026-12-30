// Functions of bspathfinding/MovementSelectIdleUtils in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <math.h>
#include <float.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/DesiredMovementData.h"

// @f4 0x1424f47c0  bspathfinding/MovementSelectIdleUtils.cpp:455
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_MovementSelectIdleUtils_SelectClosestIdleToMovementSelectionData_operator_call {
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424f47c0

extern const __m128 DirectX_g_XMInfinity;   // DirectX::g_XMInfinity

namespace Movement
{
    // src: PC_PDB_2019 (Movement::MaxSpeeds, 0x70 bytes)
    struct MaxSpeeds
    {
        // Q14: stand-in constructor: the game zeroes the 0x1c floats in place (one string store)
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = 0.0f;
        }

        float Speeds[7][4];
    };
}

// src: PC_PDB_2019 (IdleMovementData, 0xd0 bytes)
struct __declspec(align(16)) IdleMovementData
{
    NiPoint3A Translation;                       // 00
    NiPoint3A Rotation;                          // 10
    NiPoint3A StartVelocity;                     // 20
    NiPoint3A EndVelocity;                       // 30
    NiPoint3A StartRotSpeed;                     // 40
    NiPoint3A EndRotSpeed;                       // 50
    NiPoint3A AverageRotSpeed;                   // 60
    NiPoint3A TranslationUntilAllowRotation;     // 70
    NiPoint3A VelocityAtAllowRotation;           // 80
    NiPoint3A RotSpeedAtAllowRotation;           // 90
    float fDuration;                             // A0
    float fTweenStart;                           // A4
    float fTweenEnd;                             // A8
    float fRotationTweenStart;                   // AC
    float fRotationTweenEnd;                     // B0
    float SyncAnimTimes[4];                      // B4
    bool bUsesAllowRotation;                     // C4
};

// src: PC_PDB_2019 (IdleResultMovementData, 0xe0 bytes)
struct IdleResultMovementData
{
    IdleMovementData MovementData;               // 00
    BSFixedString DynamicAnimationFilename;      // D0
    unsigned int IdleFormID;                     // D8
};

struct __declspec(align(16)) CurrentMovementData
{
    NiPoint3A MovementSpeed;                     // 00
    NiPoint3A RotationSpeed;                     // 10
};


// src: PC_PDB_2019 (IdleSelectionMovementData)
struct __declspec(align(16)) IdleSelectionMovementData
{
    unsigned int eType;                          // 00
    CurrentMovementData CurrentMovement;         // 10
    DesiredMovementData DesiredMovement;         // 30
    Movement::MaxSpeeds Speeds;                  // 70
    bool bRequestQuickTurn;                      // E0
};


// src: PC_PDB_2019 (BSTObjectArenaScrapAlignAlloc<Alignment>)
template <unsigned int Alignment>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>)
template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    // Q14: stand-in for the arena's iterator: begin, end and the page-crossing increment
    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        T* operator->() const { return pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32> PotentialIdleArena;

// src: PC_PDB_2019 (IMovementQueryPathFollowing: the slots used here)
struct IMovementQueryPathFollowing
{
    virtual ~IMovementQueryPathFollowing();
    virtual void QLastGoalReached();
    virtual void QLastPathInterrupted();
    virtual void QCurrentPathParameter();
    virtual void IsPathing();
    virtual void IsMoving();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void GetCurrentGoalAndRadius();
    virtual void GetDistanceToCurrentGoal();
    virtual void HasCurrentGoalAngle();
    virtual void CalculateAnticipatedLocation();
    virtual void CalculateAnticipatedLocationAndDirection();
    virtual void CalculateMaximumSpeedToFollowPath();
    virtual bool QPointAndTangentAtDistance(float afDistance, NiPoint3A& arPoint, NiPoint3A& arTangent,
                                            const float& afParameter) const;   // 70
    // Q14: the three-argument form passes a parameter of -1 by address to the virtual query
    bool QPointAndTangentAtDistance(float afDistance, NiPoint3A& arPoint, NiPoint3A& arTangent) const
    {
        float fParameter = -1.0f;
        return QPointAndTangentAtDistance(afDistance, arPoint, arTangent, fParameter);
    }
    virtual void Unknown78();
    virtual void FindClosestPointOnPath();
    virtual void GetDistanceToParameter();
    virtual void GetDistanceToStoppingPoint();
    virtual void GetStoppingPoint();
    virtual void GetNextAction();
    virtual void GetNumNodesRemaining();
    virtual void GetNextNode();
    virtual void GetLastNode();
    virtual void GetLastNodeIndex();
    virtual void IterateOverNextNodes();
    virtual bool QCurrentPathDirection(NiPoint3A& arDirection) const;                  // D0
};

// src: PC_PDB_2019 (IMovementState: the slots and members used here)
struct IMovementState
{
    virtual ~IMovementState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles(NiPoint3A& arAngles) const;                          // 20
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arMaxSpeeds) const;        // 50

    float DenormalizeAcceleration(float afAcceleration) const;
    float DenormalizeAngleAcceleration(float afAcceleration) const;
};

float BSAngleWrap(float afAngle);
float BSAngleWrapAndAbs(float afAngle);

namespace MovementUtils
{
    void WrapEulerAngleVector(NiPoint3A& arAngles);
    float NormalizeSpeed(float afSpeed, const Movement::MaxSpeeds& arMaxSpeeds);
    void GetMaxRotationSpeedFromNormalizedSpeed(float afNormalizedSpeed, const Movement::MaxSpeeds& arMaxSpeeds,
                                                NiPoint3& arRotationSpeed);
    bool ComputeTimeAndDistanceToStop(float afSpeed, float afDeceleration, float& arTime, float& arDistance);
    float ComputeSpeedToReachMaxSpeedOnCurveAtDistance(float afSpeed, float afAngleAcceleration,
                                                       float afMaxRotationSpeed, float afDistance,
                                                       float afAngle);
}

struct ISelectIdleFilter
{
    virtual ~ISelectIdleFilter();
    virtual const IdleResultMovementData* operator()(const PotentialIdleArena& arPotentialIdleA) = 0;
};

namespace MovementSelectIdleUtils
{
    // src: PC_PDB_2019 (MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData, 0x28 bytes)
    struct SelectClosestIdleToMovementSelectionData : public ISelectIdleFilter
    {
        virtual const IdleResultMovementData* operator()(const PotentialIdleArena& arPotentialIdleA);

        const IdleSelectionMovementData& rIdleSelectionMovementDataC;    // 08
        const IMovementState& rStateC;                                   // 10
        const IMovementQueryPathFollowing* pPathFollowingInterfaceC;     // 18
        const float fDistanceToGoalC;                                    // 20
        const bool bCheckFinalHeadingC;                                  // 24
        const bool bCheckFinalMovementRotationC;                         // 25
    };
}

static const float NI_PI = 3.1415927f;
static const float fMinPathDistance = 10.0f;
static const float fStopDistanceFraction = 0.3f;

// the speed below which a movement counts as standing still
// Q14: a unit-local constant: the game hoists it into a saved register and reloads it from read-only data after calls
static const float fMinMovingSpeed = 5.0f;
extern const float DEG_1_MovementSelectIdleUtils;
extern const float DEG_15_MovementSelectIdleUtils;
// Q14: unit-local statics with dynamic initializers (the game's start-up code copies them from DEG_1_MovementSelectIdleUtils and
// DEG_15_MovementSelectIdleUtils into zero-initialized data); the function reads each one from memory at every use
static const float fSmallAngleS_MovementSelectIdleUtils = DEG_1_MovementSelectIdleUtils; // fSmallAngleS
static const float fMaxAngleToConsiderForwardC_MovementSelectIdleUtils = DEG_15_MovementSelectIdleUtils; // fMaxAngleToConsiderForwardC
extern float fIdleSelectMovementAngleMaxDifferenceSC; // fIdleSelectMovementAngleMaxDifferenceSC
extern float fIdleSelectMaxAngleDifferenceInPathSC; // fIdleSelectMaxAngleDifferenceInPathSC

extern SettingT<INISettingCollection> DefaultRotationSpeedMultS_MovementSelectIdleUtils; // +8 = DefaultRotationSpeedMultS_z_MovementSelectIdleUtils
extern SettingT<INISettingCollection> fMaxPercentDesiredOrientationAngleToTweenS; // +8 = fMaxPercentDesiredOrientationAngleToTweenS_uValue_str
extern SettingT<INISettingCollection> fMaxAcceptablePercentDesiredSpeedS; // +8 = fMaxAcceptablePercentDesiredSpeedS_uValue_str
extern SettingT<INISettingCollection> fMaxAcceptablePercentStartSpeedS; // +8 = fMaxAcceptablePercentStartSpeedS_uValue_str
extern SettingT<INISettingCollection> fWeightOfOrientationPercentageToTiesS; // +8 = fWeightOfOrientationPercentageToTiesS_uValue_str
extern SettingT<INISettingCollection> fWeightOfMovementAnglePercentageToTiesS; // +8 = fWeightOfMovementAnglePercentageToTiesS_uValue_str
extern SettingT<INISettingCollection> fWeightOfSpeedPercentageToTiesS; // +8 = fWeightOfSpeedPercentageToTiesS_uValue_str
extern SettingT<INISettingCollection> fWrongRotationalDirectionAdditiveToTiesS; // +8 = fWrongRotationalDirectionAdditiveToTiesS_uValue_str

// Q14: stand-in for the engine's inline wrap of a value into a range (fmodf on either side)
inline void BSWrap(float& aVal, const float aMin, const float aMax)
{
    if (aMin <= aMax)
    {
        if (aVal > aMax)
            aVal = fmodf(aVal - aMin, aMax - aMin) + aMin;
        else if (aVal < aMin)
            aVal = fmodf(aVal - aMin, aMax - aMin) + aMax;
    }
}

// Q14: stand-in for the engine's SIMD unitize of an aligned point that returns the length (zero when the length is
// zero or infinite), with the same masks as DirectXMath
inline float UnitizeXM(NiPoint3A& arPoint)
{
    // Q14: keep the length and the two masks separate until both outputs are computed.
    __m128 notInfinite = DirectX_g_XMInfinity;
    __m128 v = _mm_mul_ps(arPoint, arPoint);
    __m128 s = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, s);
    s = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
    v = _mm_add_ss(v, s);
    __m128 vLen = _mm_sqrt_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)));
    notInfinite = _mm_cmpneq_ps(vLen, notInfinite);
    __m128 nonzero = _mm_cmpneq_ps(_mm_setzero_ps(), vLen);
    __m128 result = _mm_div_ps(arPoint, vLen);
    result = _mm_and_ps(result, nonzero);
    result = _mm_and_ps(result, notInfinite);
    _mm_store_ps(&arPoint.x, result);
    return _mm_cvtss_f32(_mm_and_ps(vLen, notInfinite));
}
// Q14: the same unitize with explicit aligned loads of the point; only the potential end direction goes through this form
inline float UnitizeLoadedXM(NiPoint3A& arPoint)
{
    // Q14: keep the length and the two masks separate until both outputs are computed.
    __m128 notInfinite = DirectX_g_XMInfinity;
    __m128 v = _mm_mul_ps(_mm_load_ps(&arPoint.x), _mm_load_ps(&arPoint.x));
    __m128 s = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, s);
    s = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
    v = _mm_add_ss(v, s);
    __m128 vLen = _mm_sqrt_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)));
    notInfinite = _mm_cmpneq_ps(vLen, notInfinite);
    __m128 nonzero = _mm_cmpneq_ps(_mm_setzero_ps(), vLen);
    __m128 result = _mm_div_ps(_mm_load_ps(&arPoint.x), vLen);
    result = _mm_and_ps(result, nonzero);
    result = _mm_and_ps(result, notInfinite);
    _mm_store_ps(&arPoint.x, result);
    return _mm_cvtss_f32(_mm_and_ps(vLen, notInfinite));
}

// Q14: stand-in for the engine's SIMD length of an aligned point (zero when infinite)
inline float LengthXM(const __m128& aXM)
{
    __m128 length = _mm_mul_ps(aXM, aXM);
    __m128 temp = _mm_shuffle_ps(length, length, _MM_SHUFFLE(1, 2, 1, 2));
    length = _mm_add_ss(length, temp);
    temp = _mm_shuffle_ps(temp, temp, _MM_SHUFFLE(1, 1, 1, 1));
    length = _mm_add_ss(length, temp);
    length = _mm_sqrt_ps(_mm_shuffle_ps(length, length, _MM_SHUFFLE(0, 0, 0, 0)));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
}

// src: PC_PDB_2019 0x14070b4d0 (a shared header inline, visible to this unit)
// @f4-second-body 0x14070b4d0
float BSAngleWrap(float afAngle)
{
    BSWrap(afAngle, -NI_PI, NI_PI);
    return afAngle;
}
// src: PC_PDB_2019 0x14070b530 (a shared header inline, visible to this unit)
// @f4-second-body 0x14070b530
float BSAngleWrapAndAbs(float afAngle)
{
    return fabsf(BSAngleWrap(afAngle));
}


// src: PC_PDB_2019 0x140f4d0b0
// @f4-second-body 0x140f4d0b0
void MovementUtils::WrapEulerAngleVector(NiPoint3A& arAngles)
{
    BSWrap(arAngles.x, -NI_PI, NI_PI);
    BSWrap(arAngles.y, -NI_PI, NI_PI);
    BSWrap(arAngles.z, -NI_PI, NI_PI);
}

// Q14: a 16-byte aligned point for the direction and angle locals; it stands in for the 16-byte alignment the shared
// NiPoint3A header does not declare (the game moves these locals with aligned 16-byte loads and stores)
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(const __m128& kV) : NiPoint3A(kV) {}
    AlignedPoint3A(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    AlignedPoint3A& operator=(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
};

const IdleResultMovementData* MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData::operator()(
    const PotentialIdleArena& arPotentialIdleA)
{
    float fBestScore = FLT_MAX;
    const IdleResultMovementData* pBestIdle = 0;

    for (PotentialIdleArena::Iterator it = arPotentialIdleA.begin(), itEnd = arPotentialIdleA.end(); it != itEnd; ++it)
    {
        const IdleMovementData& rMovementData = it->MovementData;

        AlignedPoint3A orientationDifference = rIdleSelectionMovementDataC.DesiredMovement.Orientation - rMovementData.Rotation;
        MovementUtils::WrapEulerAngleVector(orientationDifference);
        AlignedPoint3A currentMovementAngle_BS;
        currentMovementAngle_BS = rIdleSelectionMovementDataC.CurrentMovement.MovementSpeed;
        const float fCurrentSpeed = UnitizeXM(currentMovementAngle_BS);
        AlignedPoint3A potentialMovementStartAngle_WS;
        potentialMovementStartAngle_WS = rMovementData.StartVelocity;
        const float fPotentialStartSpeed = UnitizeXM(potentialMovementStartAngle_WS);
        AlignedPoint3A desiredMovementAngle_BS;
        desiredMovementAngle_BS = rIdleSelectionMovementDataC.DesiredMovement.MovementSpeed;
        const float fDesiredSpeed = UnitizeXM(desiredMovementAngle_BS);
        AlignedPoint3A potentialMovementAngle_WS;
        potentialMovementAngle_WS = rMovementData.EndVelocity;
        const float fPotentialSpeed = UnitizeLoadedXM(potentialMovementAngle_WS);

        float fDesiredAngle;
        if (fDesiredSpeed >= fMinMovingSpeed && (desiredMovementAngle_BS.x != 0.0f || desiredMovementAngle_BS.y != 0.0f))
            fDesiredAngle = desiredMovementAngle_BS.GetZAngleFromVector();
        else
            fDesiredAngle = 0.0f;

        float fPotentialAngle;
        if (fPotentialSpeed >= fMinMovingSpeed && (potentialMovementAngle_WS.x != 0.0f || potentialMovementAngle_WS.y != 0.0f))
            fPotentialAngle = potentialMovementAngle_WS.GetZAngleFromVector() - rMovementData.Rotation.z;
        else
            fPotentialAngle = 0.0f;
        // Q14: the wrap written once after the choice (the zero path skips it after folding)
        BSWrap(fPotentialAngle, -NI_PI, NI_PI);

        float fAngleDifference = fDesiredAngle - fPotentialAngle;
        BSWrap(fAngleDifference, -NI_PI, NI_PI);

        const float fAbsAngleDifference = fabsf(fAngleDifference);
        const float fScaledOrientationDifference = fabsf(rMovementData.Rotation.z) * fMaxPercentDesiredOrientationAngleToTweenS.Float();
        const float fAbsOrientationDifference = fabsf(orientationDifference.z);
        const float fEndSpeedDifference = fabsf(fDesiredSpeed - fPotentialSpeed);
        const float fStartSpeedDifference = fabsf(fCurrentSpeed - fPotentialStartSpeed);
        const float fAbsDesiredSpeed = fabsf(fDesiredSpeed);
        const float fAbsCurrentSpeed = fabsf(fCurrentSpeed);
        const float fAbsDesiredAngle = fabsf(fDesiredAngle);
        const float fAbsDesiredOrientation = fabsf(rIdleSelectionMovementDataC.DesiredMovement.Orientation.z);

        // Q14: the larger value chosen into a local
        const float fMaxOrientationDifference = fScaledOrientationDifference > fMaxAngleToConsiderForwardC_MovementSelectIdleUtils ? fScaledOrientationDifference : fMaxAngleToConsiderForwardC_MovementSelectIdleUtils;

        if (fAbsOrientationDifference > fMaxOrientationDifference)
            continue;
        if (fAbsAngleDifference > fIdleSelectMovementAngleMaxDifferenceSC)
            continue;
        // Q14: each limit computed right before its test
        const float fMaxEndSpeedDifference = fMaxAcceptablePercentDesiredSpeedS.Float() * fPotentialSpeed;
        if (fEndSpeedDifference > (fMaxEndSpeedDifference > fMinMovingSpeed ? fMaxEndSpeedDifference : fMinMovingSpeed))
            continue;
        const float fMaxStartSpeedDifference = fMaxAcceptablePercentStartSpeedS.Float() * fPotentialStartSpeed;
        if (fStartSpeedDifference > (fMaxStartSpeedDifference > fMinMovingSpeed ? fMaxStartSpeedDifference : fMinMovingSpeed))
            continue;

        const float fDistance = LengthXM(rMovementData.Translation);
        const float fScaledDistance = fDistance * fStopDistanceFraction;
        // Q14: the larger value chosen into a local
        const float fStopDistanceGuess = fScaledDistance > fMinPathDistance ? fScaledDistance : fMinPathDistance;
        bool bValid = fDistance - fStopDistanceGuess <= fDistanceToGoalC;

        if (bValid && pPathFollowingInterfaceC && fDesiredSpeed >= fMinMovingSpeed && (bCheckFinalHeadingC || bCheckFinalMovementRotationC))
        {
            AlignedPoint3A unusedClosestPathPoint(NiPoint3::ZERO);
            AlignedPoint3A tangentWhenGameCanModifyRotation(NiPoint3::ZERO);
            const float fDistanceToAllowRotation = rMovementData.bUsesAllowRotation ? LengthXM(rMovementData.TranslationUntilAllowRotation) : fDistance;
            if (fDistanceToAllowRotation <= fMinPathDistance)
                bValid = pPathFollowingInterfaceC->QCurrentPathDirection(tangentWhenGameCanModifyRotation);
            else
                bValid = pPathFollowingInterfaceC->QPointAndTangentAtDistance(fDistanceToAllowRotation, unusedClosestPathPoint, tangentWhenGameCanModifyRotation);

            if (bValid && (tangentWhenGameCanModifyRotation.x != 0.0f || tangentWhenGameCanModifyRotation.y != 0.0f))
            {
                AlignedPoint3A stateRot;
                rStateC.DoGetEulerAngles(stateRot);
                const float fPathAngle = BSAngleWrap(tangentWhenGameCanModifyRotation.GetZAngleFromVector() - stateRot.z);

                if (bCheckFinalHeadingC)
                {
                    Movement::MaxSpeeds maxSpeeds;
                    if (fDistance > fMinPathDistance && rStateC.DoGetCurrentMaxSpeeds(maxSpeeds))
                    {
                        const float fAcceleration = rStateC.DenormalizeAcceleration(2.0f);
                        const float fAngleAcceleration = rStateC.DenormalizeAngleAcceleration(DefaultRotationSpeedMultS_MovementSelectIdleUtils.Float());
                        const float fEndSpeed = LengthXM(rMovementData.EndVelocity);
                        float fEndAngle = BSAngleWrap(stateRot.z + rIdleSelectionMovementDataC.DesiredMovement.Orientation.z);
                        float stopTime = FLT_MAX;
                        float stopDistance = FLT_MAX;
                        bValid = MovementUtils::ComputeTimeAndDistanceToStop(fEndSpeed, fAcceleration, stopTime, stopDistance);
                        if (bValid && rMovementData.bUsesAllowRotation)
                        {
                            AlignedPoint3A tangentAtAnimationEnd(NiPoint3::ZERO);
                            bValid = pPathFollowingInterfaceC->QPointAndTangentAtDistance(fDistance, unusedClosestPathPoint, tangentAtAnimationEnd)
                                && (tangentAtAnimationEnd.x != 0.0f || tangentAtAnimationEnd.y != 0.0f);
                            const float fDistanceAfterAllowRotation = fDistance - fDistanceToAllowRotation;
                            if (bValid && fDistanceAfterAllowRotation >= stopDistance)
                            {
                                fEndAngle = tangentAtAnimationEnd.GetZAngleFromVector();
                                const float fAllowRotationSpeed = LengthXM(rMovementData.VelocityAtAllowRotation);
                                const float fAngle = BSAngleWrap(fEndAngle - tangentWhenGameCanModifyRotation.GetZAngleFromVector());
                                AlignedPoint3A maxRotationSpeedsAtAllowRotation(NiPoint3::ZERO);
                                MovementUtils::GetMaxRotationSpeedFromNormalizedSpeed(MovementUtils::NormalizeSpeed(fAllowRotationSpeed, maxSpeeds), maxSpeeds, maxRotationSpeedsAtAllowRotation);
                                bValid = MovementUtils::ComputeSpeedToReachMaxSpeedOnCurveAtDistance(rMovementData.RotSpeedAtAllowRotation.z, fAngleAcceleration, maxRotationSpeedsAtAllowRotation.z, fDistanceAfterAllowRotation, fAngle) >= fAllowRotationSpeed;
                            }
                        }
                        AlignedPoint3A tangentAtStopDistance(NiPoint3::ZERO);
                        if (bValid && stopDistance + fDistance <= fDistanceToGoalC
                            && pPathFollowingInterfaceC->QPointAndTangentAtDistance(stopDistance + fDistance, unusedClosestPathPoint, tangentAtStopDistance)
                            && (tangentAtStopDistance.x != 0.0f || tangentAtStopDistance.y != 0.0f))
                        {
                            const float fAngle = BSAngleWrap(tangentAtStopDistance.GetZAngleFromVector() - fEndAngle);
                            AlignedPoint3A maxRotationSpeedsAtAnimationEnd(NiPoint3::ZERO);
                            MovementUtils::GetMaxRotationSpeedFromNormalizedSpeed(MovementUtils::NormalizeSpeed(fEndSpeed, maxSpeeds), maxSpeeds, maxRotationSpeedsAtAnimationEnd);
                            bValid = MovementUtils::ComputeSpeedToReachMaxSpeedOnCurveAtDistance(rMovementData.EndRotSpeed.z, fAngleAcceleration, maxRotationSpeedsAtAnimationEnd.z, stopDistance, fAngle) >= fEndSpeed;
                        }
                    }
                    else if (fDistance <= fMinPathDistance)
                    {
                        bValid = BSAngleWrapAndAbs(rIdleSelectionMovementDataC.DesiredMovement.Orientation.z - fPathAngle) <= fIdleSelectMaxAngleDifferenceInPathSC;
                    }
                    else
                    {
                        bValid = false;
                    }
                }

                if (bValid && bCheckFinalMovementRotationC)
                {
                    const NiPoint3A& rDesiredSpeed = rIdleSelectionMovementDataC.DesiredMovement.MovementSpeed;
                    const float fAngle = (rDesiredSpeed.x == 0.0f && rDesiredSpeed.y == 0.0f) ? 0.0f : BSAngleWrapAndAbs(rDesiredSpeed.GetZAngleFromVector() - fPathAngle);
                    bValid = fAngle <= fIdleSelectMaxAngleDifferenceInPathSC;
                }
            }
        }

        // Q14: score only candidates that passed both optional rotation checks
        if (bValid)
        {
            const float fOrientationScore = fAbsOrientationDifference / (fAbsDesiredOrientation > fSmallAngleS_MovementSelectIdleUtils ? fAbsDesiredOrientation : fSmallAngleS_MovementSelectIdleUtils) * 100.0f;
            const float fAngleScore = fAbsAngleDifference / (fAbsDesiredAngle > fSmallAngleS_MovementSelectIdleUtils ? fAbsDesiredAngle : fSmallAngleS_MovementSelectIdleUtils) * 100.0f;
            const float fEndSpeedScore = fEndSpeedDifference / (fAbsDesiredSpeed > fMinMovingSpeed ? fAbsDesiredSpeed : fMinMovingSpeed) * 100.0f;
            const float fStartSpeedScore = (fAbsCurrentSpeed >= fMinMovingSpeed) ? (fStartSpeedDifference / (fAbsCurrentSpeed > fMinMovingSpeed ? fAbsCurrentSpeed : fMinMovingSpeed) * 100.0f) : 100.0f;
            const float fRotationScore = ((rMovementData.AverageRotSpeed.z * rIdleSelectionMovementDataC.DesiredMovement.Orientation.z >= 0.0f) ? 0.0f : fWrongRotationalDirectionAdditiveToTiesS.Float()) * 100.0f;
            const float fScore = fWeightOfMovementAnglePercentageToTiesS.Float() * fAngleScore
                + fWeightOfOrientationPercentageToTiesS.Float() * fOrientationScore
                + fWeightOfSpeedPercentageToTiesS.Float() * fEndSpeedScore
                + fWeightOfSpeedPercentageToTiesS.Float() * fStartSpeedScore
                + fRotationScore;
            if (fScore < fBestScore)
            {
                fBestScore = fScore;
                pBestIdle = &*it;
            }
        }
    }
    return pBestIdle;
}
}   // namespace ns_MovementSelectIdleUtils_SelectClosestIdleToMovementSelectionData_operator_call
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x1424f5380  bspathfinding/MovementSelectIdleUtils.cpp:275
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementSelectIdleUtils_SelectClosestIdleToPath_operator_call {
extern const float real_40a00000;
extern const float real_41200000;
extern SettingT<INISettingCollection> fTweeningMaxPercentSpeedDeltaSC;
extern const float real_7f7fffff;
#define NIPOINT3_SPECIAL_MEMBERS
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  __m128 vector() const { return _mm_load_ps(&x); }
  void set(__m128 value) { _mm_store_ps(&x, value); }
};
extern const __m128 DirectX_g_XMInfinity;
struct IdleMovementData {
  NiPoint3A Translation, Rotation, StartVelocity, EndVelocity, StartRotSpeed,
      EndRotSpeed, AverageRotSpeed;
  NiPoint3A TranslationUntilAllowRotation, VelocityAtAllowRotation,
      RotSpeedAtAllowRotation;
  float fDuration;
  char tweenData[0x2c];
};
struct IdleResultMovementData {
  IdleMovementData MovementData;
  void *pIdle;
};
template <unsigned Align> struct BSTObjectArenaScrapAlignAlloc;
template <class T, class Allocator, unsigned Count> class BSTObjectArena {
public:
  struct Page {
    char items[Count * sizeof(T)];
    Page *pNext;
    T *Begin() { return reinterpret_cast<T *>(items); }
    T *End() { return reinterpret_cast<T *>(items) + Count; }
  };
  struct iterator {
    T *pItem;
    Page *pPage;
    iterator(const iterator &rhs) : pItem(rhs.pItem), pPage(rhs.pPage) {}
    iterator(T *p) : pItem(p), pPage(0) {}
    iterator(Page *pg, T *p) {
      pPage = pg;
      pItem = 0;
      if (pg)
        pItem = p;
    }
  };
  struct const_iterator : iterator {
    const_iterator(const iterator &r) : iterator(r) {}
    const T &operator*() const { return *pItem; }
    bool operator!=(const const_iterator &r) const { return pItem != r.pItem; }
    const_iterator &operator++() {
      ++pItem;
      if (pItem >= pPage->End()) {
        pPage = pPage->pNext;
        if (pPage)
          pItem = pPage->Begin();
      }
      return *this;
    }
  };
  iterator end() const {
    T *p = pEnd;
    Page *pg = pTail;
    if (pg && p >= pg->End()) {
      pg = pg->pNext;
      if (pg)
        p = pg->Begin();
    }
    return iterator(p);
  }
  iterator begin() const {
    return pBegin == pEnd ? end() : iterator(pHead, pBegin);
  }
  void *pHeap;
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned int uiSize;
};
static inline __m128 Length3(__m128 v) {
  __m128 sq = _mm_mul_ps(v, v);
  __m128 rest = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, rest);
  rest = _mm_shuffle_ps(rest, rest, 0x55);
  sq = _mm_add_ss(sq, rest);
  sq = _mm_shuffle_ps(sq, sq, 0);
  __m128 len = _mm_sqrt_ps(sq);
  __m128 finite = _mm_cmpneq_ps(len, DirectX_g_XMInfinity);
  return _mm_and_ps(finite, len);
}

class IMovementQueryPathFollowing {
public:
  virtual void vf00();
  virtual void QLastGoalReached();
  virtual void QLastPathInterrupted();
  virtual void QCurrentPathParameter();
  virtual void IsPathing();
  virtual void IsMoving();
  virtual void GetCurrentRequest();
  virtual void GetCurrentPath();
  virtual void GetCurrentGoalAndRadius();
  virtual void GetDistanceToCurrentGoal();
  virtual void HasCurrentGoalAngle();
  virtual void CalculateAnticipatedLocation();
  virtual void CalculateAnticipatedLocationAndDirection();
  virtual void CalculateMaximumSpeedToFollowPath();
  virtual bool GetPathPointAtDistance(float afDistance, NiPoint3 &arPoint,
                                      NiPoint3 &arTangent,
                                      const float &afStartHeading) const;
  virtual void vf78();
  virtual bool GetClosestPathPoint(const NiPoint3 &, float &, NiPoint3 &,
                                   NiPoint3 &) const;
  virtual bool GetPathLength(float, float &) const;
};

class NiTransform {
public:
  __m128 m_Rotate[3];
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(1.0f) {}
  __m128 TransformPoint(__m128 v) const {
    __m128 rotated =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0), m_Rotate[0]),
                   _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m_Rotate[1]));
    rotated = _mm_add_ps(rotated,
                         _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m_Rotate[2]));
    __m128 translation = _mm_load_ps(&m_Translate.x);
    return _mm_add_ps(
        _mm_mul_ps(rotated, _mm_shuffle_ps(translation, translation, 0xff)),
        translation);
  }
};
class IMovementState {
public:
  virtual ~IMovementState();
  virtual void DoGetNumericID();
  virtual void DoGetPathingLocation();
  virtual void DoGetLocation(NiPoint3 &) const;
  virtual void DoGetRotation(NiPoint3 &) const;
  void GetTransform(NiTransform &) const;
};
extern float NiPoint3_GetZAngleFromVector(const NiPoint3 *);
extern bool SolveAcceleratedMove(float, float, float, float *, float *);
extern SettingT<INISettingCollection> fMaxOffsetFromPathToIgnoreSqrSC, fPathToAnimLengthMaxMultiplierSC;
extern float fPathSelectRotationAngleEpsilonSC;
inline float WrapAngle(float delta) {
  extern const float real_40490fdb;
  const float pi = real_40490fdb;
  if (delta > pi)
    delta = fmodf(delta - (-3.14159265359f), 6.28318530718f) - pi;
  else if (delta < -3.14159265359f)
    delta = fmodf(delta - (-3.14159265359f), 6.28318530718f) + pi;
  return delta;
}
inline float LengthSquared3(__m128 v) {
  __m128 squared = _mm_mul_ps(v, v);
  __m128 rest = _mm_shuffle_ps(squared, squared, 0x99);
  squared = _mm_add_ss(squared, rest);
  rest = _mm_shuffle_ps(rest, rest, 0x55);
  squared = _mm_add_ss(squared, rest);
  return _mm_cvtss_f32(_mm_shuffle_ps(squared, squared, 0));
}
typedef BSTObjectArena<IdleResultMovementData,
                       BSTObjectArenaScrapAlignAlloc<16>, 32>
    IdleArena;
namespace MovementSelectIdleUtils {
class SelectClosestIdleToPath {
public:
  virtual const IdleResultMovementData *
  operator()(const IdleArena &arPotentialIdleA);
  const IMovementState &rState;
  const IMovementQueryPathFollowing &rPathFollowingInterface;
  float fDeceleration, fDistanceToGoal, fSpeedAtGoal;
  bool bIdleRequired, bTweenabilityRequired;
};
// src: PC_PDB_2019 0x1424f5380
const IdleResultMovementData *
SelectClosestIdleToPath::operator()(const IdleArena &arPotentialIdleA) {
  const IdleResultMovementData *best = 0;
  float bestDistance = real_7f7fffff, bestAngle = real_7f7fffff;
  const float fullSpeed = 1.0f;
  NiTransform actorXForm;
  rState.GetTransform(actorXForm);
  NiPoint3 actorEuler;
  rState.DoGetRotation(actorEuler);
  IdleArena::const_iterator it = arPotentialIdleA.begin(),
                            end = arPotentialIdleA.end();
  for (; it != end; ++it) {
    const IdleMovementData &movement = (*it).MovementData;
    float fclosestPointParameter = 0.0f;
    NiPoint3A tangentAtPoint, closestPointOnPath, idleEndLoc;
    idleEndLoc.set(actorXForm.TransformPoint(movement.Translation.vector()));
    if (!rPathFollowingInterface.GetClosestPathPoint(
            idleEndLoc, fclosestPointParameter, closestPointOnPath,
            tangentAtPoint))
      continue;
    NiPoint3A position, actorToPathVector;
    position.x = actorXForm.m_Translate.x;
    position.y = actorXForm.m_Translate.y;
    position.z = actorXForm.m_Translate.z;
    actorToPathVector.set(
        _mm_sub_ps(closestPointOnPath.vector(), position.vector()));
    bool hasHeading = true;
    float angle = 0;
    if ((actorToPathVector.x || actorToPathVector.y) &&
        actorToPathVector.x * actorToPathVector.x +
                actorToPathVector.y * actorToPathVector.y >
            fMaxOffsetFromPathToIgnoreSqrSC.uValue.f)
      angle = NiPoint3_GetZAngleFromVector(&actorToPathVector) - actorEuler.z;
    else if (tangentAtPoint.x || tangentAtPoint.y)
      angle = NiPoint3_GetZAngleFromVector(&tangentAtPoint) - actorEuler.z;
    else
      hasHeading = false;
    if (hasHeading)
      angle = WrapAngle(angle);
    if (movement.AverageRotSpeed.z * angle < 0.0f &&
        fabsf(movement.AverageRotSpeed.z * movement.fDuration - angle) >=
            fPathSelectRotationAngleEpsilonSC)
      continue;
    __m128 magnitude = Length3(movement.Translation.vector());
    float length = _mm_cvtss_f32(magnitude);
    float endSpeedSquared = LengthSquared3(movement.EndVelocity.vector());
    float fignore = 0.0f, fmaxSpeed = FLT_MAX;
    SolveAcceleratedMove(fDeceleration, fDistanceToGoal - length, fSpeedAtGoal,
                         &fignore, &fmaxSpeed);
    float ratio = fullSpeed - fTweeningMaxPercentSpeedDeltaSC.uValue.f;
    if (endSpeedSquared >= real_40a00000 &&
        fmaxSpeed * fmaxSpeed <= endSpeedSquared * ratio * ratio)
      continue;
    float fpathLength = 0.0f;
    rPathFollowingInterface.GetPathLength(fclosestPointParameter, fpathLength);
    if (length >= real_41200000 &&
        fpathLength >= _mm_cvtss_f32(_mm_mul_ss(
                           _mm_load_ss(&fPathToAnimLengthMaxMultiplierSC.uValue.f), magnitude)))
      continue;

    NiPoint3A error;
    error.set(_mm_sub_ps(closestPointOnPath.vector(), idleEndLoc.vector()));
    float distance = error.y * error.y + error.x * error.x;
    float headingError = fabsf(angle - movement.Rotation.z);
    if (distance < bestDistance ||
        (distance == bestDistance && headingError < bestAngle)) {
      bestDistance = distance;
      bestAngle = headingError;
      best = &*it;
    }
  }
  if (bIdleRequired && !best && arPotentialIdleA.uiSize > 0)
    best = arPotentialIdleA.begin().pItem;
  return best;
}
} // namespace MovementSelectIdleUtils
}   // namespace ns_MovementSelectIdleUtils_SelectClosestIdleToPath_operator_call
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
