// Functions of bshavok/bhkCharacterStateInAir in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateInAir
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
extern "C"
{
    extern __declspec(align(16)) const int HK_MASKTOCMP_F[64];
}

// @f4 0x141e14e40  bshavok/bhkCharacterStateInAir.cpp:52
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateInAir


class bhkWorld
{
  public:
    const hkVector4f& GetGravity() const;
};
class hknpCharacterMovementUtil
{
  public:
    struct hknpMovementUtilInput
    {
        enum DesiredVelocitySpace
        {
            SURFACE_SPACE,
            WORLD_SPACE
        };
        hknpMovementUtilInput() : m_desiredVelocitySpace(SURFACE_SPACE) {}
        hkVector4f m_forward, m_up, m_surfaceNormal, m_currentVelocity, m_desiredVelocity, m_surfaceVelocity;
        float m_gain, m_maxVelocityDelta;
        hkEnum<DesiredVelocitySpace, unsigned char> m_desiredVelocitySpace;
    };
    static void calculateMovement(const hknpMovementUtilInput& input, hkVector4f& velocityOut);
};

class bhkCharacterController;
class hknpCharacterContext;
struct hknpCharacterInput;
struct hknpCharacterOutput;
class hknpCharacterState : public hkReferencedObject
{
  public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND,
        HK_CHARACTER_JUMPING,
        HK_CHARACTER_IN_AIR,
        HK_CHARACTER_CLIMBING,
        HK_CHARACTER_FLYING,
        HK_CHARACTER_USER_STATE_0,
        HK_CHARACTER_USER_STATE_1,
        HK_CHARACTER_USER_STATE_2,
        HK_CHARACTER_USER_STATE_3,
        HK_CHARACTER_USER_STATE_4,
        HK_CHARACTER_USER_STATE_5,
        HK_CHARACTER_MAX_STATE_ID
    };
    // Only slot 9 is called here. The preceding virtuals reserve the inherited slots.
    virtual hknpCharacterStateType getType() const;
    virtual void update(hknpCharacterContext&, const hknpCharacterInput&, hknpCharacterOutput&);
    virtual void change(hknpCharacterContext&, const hknpCharacterInput&, hknpCharacterOutput&);
    virtual void leaveState(hknpCharacterContext&, hknpCharacterStateType, const hknpCharacterInput&,
                            hknpCharacterOutput&);
    virtual void enterState(hknpCharacterContext&, hknpCharacterStateType, const hknpCharacterInput&,
                            hknpCharacterOutput&);
};
class bhkCharacterState : public hknpCharacterState
{
  public:
    virtual void Update(bhkCharacterController& arInput);
    void UpdateState(bhkCharacterController& arInput) { Update(arInput); }
};
class hknpCharacterStateManager
{
  public:
    hknpCharacterState* getState(hknpCharacterState::hknpCharacterStateType stateType) const;
};
class hknpCharacterContext : public hkReferencedObject
{
  public:
    hknpCharacterState::hknpCharacterStateType getState() const;
    enum CharacterType
    {
    };
    CharacterType m_characterType;
    const hknpCharacterStateManager* m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState, m_previousState;
    hkBool m_filterEnable;
    float m_maxLinearAcceleration, m_maxLinearSpeed, m_gain;
    hkVector4f m_previousSurfaceVelocity;
    int m_numUpdatesInCurrentState;
};

struct hknpCharacterSurfaceInfo
{
    hkBool m_isSurfaceDynamic;
    enum SupportedState
    {
    };
    hkEnum<SupportedState, unsigned char> m_supportedState;
    float m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal, m_surfaceVelocity;
};
class hkStepInfo
{
  public:
    hkPadSpu<float> m_startTime, m_endTime, m_deltaTime, m_invDeltaTime;
};

class bhkCharacterController
{
    // The position and world queries dispatch through slots 51 and 64.
    struct VirtualTable
    {
        void* collisionAndSetup[51];
        void (*GetPositionImpl)(const bhkCharacterController*, hkVector4f&, bool);
        void* movementAndSupport[12];
        bhkWorld* (*GetWorldImpl)(const bhkCharacterController*);
    };
    const VirtualTable* functions;
    char collisionAndEvents[0x138];

  public:
    void GetPosition(hkVector4f& pos, bool applyCenterOffset) const
    {
        functions->GetPositionImpl(this, pos, applyCenterOffset);
    }
    hkVector4f GetPosition() const
    {
        hkVector4f pos;
        GetPosition(pos, true);
        return pos;
    }
    bhkWorld* GetWorld() const { return functions->GetWorldImpl(this); }
    bool TestFlag(unsigned int aiBit) const { return (iFlags >> aiBit) & 1; }
    void UpdateState();
    float GetFallDistance() const;
    void EnableStepHeightMod();
    void UpdateFalling();

    hkVector4f ForwardVec;
    hkStepInfo StepInfo;
    hkVector4f OutVelocity, InitialVelocity, VelocityMod, Direction, RotCenter, PushDelta, FakeSupportStart,
        hkUp, hkSupportNorm;
    char collisionBoundsAndMotion[0x80];
    hknpCharacterSurfaceInfo SurfaceInfo;
    hknpCharacterContext Context;
    unsigned iFlags;
    hknpCharacterState::hknpCharacterStateType eWantState;
    float fVelocityTime, fRotMod, fRotModTime, fCalculatePitchTimer, fAcrobatics, fCenter, fWaterHeight,
        fJumpHeight, fFallStartHeight;
    float fFallTime, fGravity;
    char shapeAndSupportData[0xe4];
    float fMaxSlope;
    unsigned int eSupportMaterial, eSupportLayer;
    float fStepHeight, StepHeightMod, StepHeightModTimer;
    const float fCastDepthC;
    unsigned int iNumCollisions, uiStickyCollisionGroup;
    bool bAllSurfacesStopped, bStickyCollisions, bFakeSupport;
};

class bhkCharacterStateInAir : public bhkCharacterState
{
  public:
    virtual void Update(bhkCharacterController& arInput);
    float fMaxVelocityDelta;
};
extern float fallRatioStepUpS, bhkCharacterController_fJumpMoveMult, bhkCharacterController_fJumpMoveBase, fHk2BSScaleSC_bhkCharacterStateInAir, fInAirFallingCharGravityMult_uValue_str;
extern hkVector4f bhkCharacterController_UpVecSC;

static inline hkVector4f Cross(const hkVector4f& first, const hkVector4f& second)
{
    hkVector4f axis;
    axis.setCross(first, second);
    return axis;
}

// src: PC_PDB_2019 0x141e14e40
void bhkCharacterStateInAir::Update(bhkCharacterController& arInput)
{
    typedef hknpCharacterState State;
    if (arInput.TestFlag(8))
    {
        arInput.iFlags |= 1u << 7;
        arInput.eWantState = State::HK_CHARACTER_ON_GROUND;
    }
    if (arInput.eWantState == State::HK_CHARACTER_MAX_STATE_ID)
    {
        const float fallTime = arInput.fFallTime;
        if (fallTime > 2.f && (arInput.iFlags & 0x200) &&
            arInput.GetFallDistance() / fallTime < fallRatioStepUpS)
            arInput.EnableStepHeightMod();
    }
    if (arInput.eWantState == State::HK_CHARACTER_MAX_STATE_ID && arInput.fFallTime > 1.f &&
        arInput.GetFallDistance() < .1f)
    {
        arInput.eWantState = State::HK_CHARACTER_ON_GROUND;
        arInput.bFakeSupport = true;
        hkVector4f startFakePos;
        arInput.GetPosition(startFakePos, true);
        arInput.FakeSupportStart = startFakePos;
    }
    if (arInput.eWantState != State::HK_CHARACTER_MAX_STATE_ID)
    {
        if (arInput.eWantState != State::HK_CHARACTER_JUMPING)
        {
            arInput.fFallTime = 0;
            arInput.UpdateState();
            if (arInput.Context.getState() == State::HK_CHARACTER_ON_GROUND)
            {
                const hknpCharacterStateManager* manager = arInput.Context.m_stateManager;
                static_cast<bhkCharacterState*>(manager->getState(arInput.Context.getState()))
                    ->UpdateState(arInput);
            }
            return;
        }
        arInput.eWantState = State::HK_CHARACTER_MAX_STATE_ID;
    }
    if (arInput.fAcrobatics > 0.f)
    {
        hknpCharacterMovementUtil::hknpMovementUtilInput muInput;
        muInput.m_desiredVelocity.set(arInput.Direction.getComponent(1).getReal(),
                                      arInput.Direction.getComponent(0).getReal(), 0.f, 0.f);
        if (arInput.TestFlag(9))
        {
            hkVector4f normal = arInput.hkSupportNorm;
            if (normal.dot<3>(hkVector4f::getConstant<HK_QUADREAL_1100>()).notEqualZero().anyIsSet())
            {
                hkMatrix3f characterRot, characterRotInv;
                const hkVector4f forward = arInput.ForwardVec;
                hkVector4f side, up;
                side.setCross(arInput.ForwardVec, bhkCharacterController_UpVecSC);
                up = Cross(arInput.ForwardVec, side);
                characterRot.setCols(forward, side, up);
                characterRotInv.setInverse(characterRot);
                normal.zeroComponent<2>();
                normal.normalize<3>();
                hkVector4f inputDir, inputDirWS;
                inputDir.set((-arInput.Direction.getComponent<1>()).getReal(),
                             (-arInput.Direction.getComponent<0>()).getReal(), 0.f, 0.f);
                inputDirWS.setRotatedDir(characterRot, inputDir);
                hkVector4f tangent, projection, desiredVelMS;
                tangent.setCross(normal, hkVector4f::getConstant<HK_QUADREAL_0010>());
                tangent.normalize<3>();
                projection.setMul(inputDirWS.dot<3>(tangent), tangent);
                desiredVelMS.setRotatedDir(characterRotInv, projection);
                desiredVelMS.zeroComponent<2>();
                muInput.m_desiredVelocity.setNeg<3>(desiredVelMS);
            }
        }
        muInput.m_gain =
            (arInput.iFlags & 0x1800) ? 1.f : bhkCharacterController_fJumpMoveMult * arInput.fAcrobatics + bhkCharacterController_fJumpMoveBase;
        muInput.m_forward = arInput.ForwardVec;
        muInput.m_up = bhkCharacterController_UpVecSC;
        muInput.m_surfaceNormal = bhkCharacterController_UpVecSC;
        muInput.m_surfaceVelocity = arInput.SurfaceInfo.m_surfaceVelocity;
        muInput.m_currentVelocity = arInput.OutVelocity;
        muInput.m_maxVelocityDelta = fMaxVelocityDelta;
        hknpCharacterMovementUtil::calculateMovement(muInput, arInput.OutVelocity);
        arInput.OutVelocity.addMul(-arInput.OutVelocity.dot<3>(bhkCharacterController_UpVecSC), bhkCharacterController_UpVecSC);
        arInput.OutVelocity.addMul(muInput.m_currentVelocity.dot<3>(bhkCharacterController_UpVecSC), bhkCharacterController_UpVecSC);
    }
    float height = arInput.GetPosition().getComponent(2).getReal() * fHk2BSScaleSC_bhkCharacterStateInAir;
    float gravityScale = 1.f;
    if (height > arInput.fFallStartHeight)
        arInput.fFallStartHeight = height;
    else
        gravityScale = fInAirFallingCharGravityMult_uValue_str;
    if (arInput.GetWorld())
    {
        const hkVector4f& gravity = arInput.GetWorld()->GetGravity();
        hkVector4f acceleration;
        acceleration.setMul(hkSimdFloat32(gravityScale * arInput.fGravity), gravity);
        arInput.OutVelocity.addMul(hkSimdFloat32::fromFloat(arInput.StepInfo.m_deltaTime.ref()),
                                   acceleration);
    }
    arInput.UpdateFalling();
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
