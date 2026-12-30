// Functions of bshavok/bhkCharacterStateJumping in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateJumping
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSTEventSource.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "BSTArray.h"
#include "types/BSTriShape.h"
#include "shared/CFilter.h"
#include "Setting.h"
#include "NiAVObject.h"
#include "types/NiCloningProcess.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "types/NiCollisionObject.h"
#include "types/NiControllerManager.h"
#include "types/NiGeometry.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticles.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/NiUpdateData.h"
#include "NiPointer.h"

// @f4 0x141e155b0  bshavok/bhkCharacterStateJumping.cpp:35
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateJumping
#define HKMASKALIGN_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)
struct MoveData;
class NiLight;
class bhkBlendCollisionObject;
class bhkCharacterController;
class bhkCharacterControllerCinfo;
class bhkCharacterMoveFinishEvent;
class bhkCharacterState;
class bhkCharacterStateChangeEvent;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNPCollisionObjectBase;
class bhkNPCollisionObjectUnlinked;
class bhkNiCollisionObject;
class bhkNonSupportContactEvent;
class bhkPhysicsSystem;
class bhkRigidBody;
class bhkWorld;
class hknpCharacterContext;
struct hknpCharacterInput;
struct hknpCharacterOutput;
class hknpCharacterStateManager;
class hknpBody;
struct hknpBodyId;
class hknpShape;
template <class T> class BSScrapArray;

// src: PDB 1.10.155 (enumeration CHARACTER_FLAGS, the enumerators)
enum CHARACTER_FLAGS
{
    CC_QUADRUPED = 1,
    CC_NO_GRAVITY_ONGROUND = 2,
    CC_TRYSTEP = 4,
    CC_NOFRICTION = 8,
    CC_STUCKQUAD = 0x20,
    CC_ALLOW_JUMP_NO_CONTACT = 0x10,
    CC_ANIM_ANGLE_MOD = 0x40,
    CC_HITDAMAGE = 0x80,
    CC_HITFLAGS = 0x80,
    CC_SUPPORT = 0x100,
    CC_HAS_POTENTIAL_SUPPORT_MANIFOLD = 0x200,
    CC_CANJUMP = 0x400,
    CC_CHASEBIP = 0x800,
    CC_FOLLOWRAGDOLL = 0x1000,
    CC_JUMPING = 0x2000,
    CC_NOTPUSHABLE = 0x4000,
    CC_FLOATLAND = 0x8000,
    CC_CHECKSUPPORT = 0x10000,
    CC_NO_SIM = 0x20000,
    CC_FAR_AWAY = 0x40000,
    CC_ON_STILTS = 0x80000,
    CC_QUICK_SIMULATE = 0x100000,
    CC_RECORD_HITS = 0x200000,
    CC_COMPUTE_TILT_PRE_INTEGRATE = 0x400000,
    CC_SHOULDERS_UNDER_WATER = 0x800000,
    CC_ON_STAIRS = 0x1000000,
    CC_CAN_PITCH = 0x2000000,
    CC_CAN_ROLL = 0x4000000,
    CC_NO_CHARACTER_COLLISIONS = 0x8000000,
    CC_NOTPUSHABLE_PERMANENT = 0x10000000,
    CC_POSSIBLEPATHOBSTACLE = 0x20000000,
    CC_SHAPE_REQUIRES_ZROT = 0x40000000,
    CC_SWIM_AT_WATER_SURFACE = -2147483647 - 1
};


// src: PDB 1.10.155 (base, the constructor, virtual slot 44, methods void, parameter names, static members, the size, 0x20, gaps named by their offset)
class bhkNPCollisionObjectBase : public NiCollisionObject
{
public:
    bhkNPCollisionObjectBase();

    virtual void LockMotionImpl() = 0;

    static const NiRTTI ms_RTTI;
    static void (* pTransChangeFunc)(bhkNPCollisionObjectBase*, unsigned int);
    static bool bAlwaysReportTransform;

    unsigned char unknown018[0x8];
};

// src: PDB 1.10.155 (base, the destructor, the constructors, virtual slots 45 to 48 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x30, gaps named by their offset)
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    bhkNPCollisionObject(unsigned int auiSystemBodyIdx, bhkPhysicsSystem& arSystem);
    bhkNPCollisionObject();

    virtual ~bhkNPCollisionObject();
    virtual void CreateInstance(bhkWorld& arWorld);
    virtual void AddToWorld(bhkWorld& arWorld);
    virtual void RemoveFromWorld();
    virtual bool SetCollisionFilterInfo(CFilter auiFilterInfo);
    virtual void UpdateWorldData(NiUpdateData&);
    virtual void LockMotionImpl();

    static const NiRTTI ms_RTTI;

    unsigned char unknown020[0x10];
};

// src: PDB 1.10.155 (base, the constructors, parameter names, static members, the size, 0x30)
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject
{
public:
    bhkNPCollisionObjectUnlinked(unsigned int auiSystemBodyIdx, bhkPhysicsSystem& arSystem);
    bhkNPCollisionObjectUnlinked();

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (class, the enumeration and its enumerators)
class hknpCharacterState : public hkReferencedObject
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING = 1,
        HK_CHARACTER_IN_AIR = 2,
        HK_CHARACTER_CLIMBING = 3,
        HK_CHARACTER_FLYING = 4,
        HK_CHARACTER_USER_STATE_0 = 5,
        HK_CHARACTER_USER_STATE_1 = 6,
        HK_CHARACTER_USER_STATE_2 = 7,
        HK_CHARACTER_USER_STATE_3 = 8,
        HK_CHARACTER_USER_STATE_4 = 9,
        HK_CHARACTER_USER_STATE_5 = 10,
        HK_CHARACTER_MAX_STATE_ID = 11
    };

    virtual hknpCharacterState::hknpCharacterStateType getType() const = 0;
    virtual void update(hknpCharacterContext&, const hknpCharacterInput&, hknpCharacterOutput&) = 0;
    virtual void change(hknpCharacterContext&, const hknpCharacterInput&, hknpCharacterOutput&) = 0;
    virtual void enterState(hknpCharacterContext& context, hknpCharacterState::hknpCharacterStateType prevState, const hknpCharacterInput& input, hknpCharacterOutput& output);
    virtual void leaveState(hknpCharacterContext& context, hknpCharacterState::hknpCharacterStateType nextState, const hknpCharacterInput& input, hknpCharacterOutput& output);
};

// src: PDB 1.10.155 (base, the enumeration and its enumerators, parameter names, members, getState and getCharacterStateManager; the size, 0x60)
class hknpCharacterContext : public hkReferencedObject
{
public:
    enum CharacterType
    {
        HK_CHARACTER_PROXY = 0,
        HK_CHARACTER_RIGIDBODY = 1
    };

    virtual ~hknpCharacterContext();

    hknpCharacterState::hknpCharacterStateType getState() const;
    const hknpCharacterStateManager* getCharacterStateManager() const { return m_stateManager; }

    hknpCharacterContext::CharacterType m_characterType;
    const hknpCharacterStateManager* m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState;
    hknpCharacterState::hknpCharacterStateType m_previousState;
    hkBool m_filterEnable;
    unsigned char unknown029[0x3];
    float m_maxLinearAcceleration;
    float m_maxLinearSpeed;
    float m_gain;
    unsigned char unknown038[0x8];
    hkVector4f m_previousSurfaceVelocity;
    int m_numUpdatesInCurrentState;
    unsigned char unknown054[0xc];
};

// src: PDB 1.10.155 (base, member, getState with its parameter; the size, 0x68)
class hknpCharacterStateManager : public hkReferencedObject
{
public:
    hknpCharacterState* getState(hknpCharacterState::hknpCharacterStateType stateType) const;

    hknpCharacterState* m_states[11];
};

// src: PDB 1.10.155 (class, the member used)
class bhkWorld
{
public:
    const hkVector4f& GetGravity() const;
};

// a global with no name in the shared map: the Havok-to-Bethesda scale (src: PDB 1.10.155)
static const float fHk2BSScale = 69.99125f; // Havok to game units

// src: PDB 1.10.155 (bases, the destructor, the constructors, the copy assignment, virtual slots 49 to 76 (overload groups in descending slot order), static members, the members the code uses, the size, 0x450)
class bhkCharacterController : public bhkNPCollisionObjectUnlinked, public BSTEventSource<bhkCharacterMoveFinishEvent>, public BSTEventSource<bhkNonSupportContactEvent>, public BSTEventSource<bhkCharacterStateChangeEvent>
{
public:
    bhkCharacterController(const bhkCharacterController&);
    bhkCharacterController(const bhkCharacterControllerCinfo& arInfo);
    bhkCharacterController& operator=(const bhkCharacterController&);

    virtual ~bhkCharacterController();
    virtual float GetKeepDistanceImpl() const = 0;
    virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo&) = 0;
    virtual void GetPositionImpl(hkVector4f&, bool) const = 0;
    virtual void SetPositionImpl(const hkVector4f&, bool, bool) = 0;
    virtual void GetPredictedPositionImpl(hkVector4f&, bool) const = 0;
    virtual void ClearPreviousStepCachedDataImpl() = 0;
    virtual void GetTransformImpl(hkTransformf&) const = 0;
    virtual void SetTransformImpl(const hkTransformf&) = 0;
    virtual void GetLinearVelocityImpl(hkVector4f&) const = 0;
    virtual void SetLinearVelocityImpl(const hkVector4f&) = 0;
    virtual bool CheckPenetrationImpl() = 0;
    virtual bool IntegrateStepImpl(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>*) = 0;
    virtual void FinishMoveImpl(const MoveData&) = 0;
    virtual void CheckSupportImpl() = 0;
    virtual void SetWorldImpl(bhkWorld*) = 0;
    virtual bhkWorld* GetWorldImpl() const = 0;
    virtual hknpBodyId GetBodyIdImpl() const = 0;
    virtual const hknpBody* GetBodyImpl() const = 0;
    virtual bool SetShapeImpl(hknpShape*, const hkVector4f&) = 0;
    virtual float GetVDBAlpha() const = 0;
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<hknpBody const*>&) = 0;
    virtual bool HasPhysicsStepSubscriptionsImpl() const = 0;
    virtual bool AddPhysicsStepSubscriptionsImpl() = 0;
    virtual bool RemovePhysicsStepSubscriptionsImpl() = 0;
    virtual void RotateImpl(const hkTransformf&, bool) = 0;
    virtual void SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent>&, bool) = 0;
    virtual void ApplyMoveImmediately() = 0;
    virtual void ClearCollectorDataImpl() = 0;

    static const hkVector4f UpVecSC;
    static const hkVector4f DownVecSC;
    static float fMoveLimitMass;
    static SettingT<INISettingCollection> fCharControllerWarpDistSqr;
    static SettingT<INISettingCollection> bUseCharacterRBS;
    static unsigned int uiBumperMaterialIDS;
    static float fJumpMoveBase;
    static float fJumpMoveMult;
    static float fJumpFallVelocityMin;
    static float fMaxSlopeDefaultS;
    static float fCalculatePitchTimeOut;
    static float fMultipleStepSpeedSquared;
    static float fMinHurtfulMass;
    static float fGravFrictionDampSpeed;

    bhkWorld* GetWorld() const { return GetWorldImpl(); }
    void GetPosition(hkVector4f& arPos, bool abApplyCenterOffset) const { GetPositionImpl(arPos, abApplyCenterOffset); }
    void GetLinearVelocity(hkVector4f& arLinVel) const { GetLinearVelocityImpl(arLinVel); }
    void MarkFlag(unsigned int auiFlags) { iFlags |= auiFlags; }
    void ClearFlag(unsigned int auiFlags) { iFlags &= ~auiFlags; }
    void SetWantState(hknpCharacterState::hknpCharacterStateType aeType) { eWantState = aeType; }
    hknpCharacterState::hknpCharacterStateType QWantState() const { return eWantState; }
    void UpdateState();
    bhkCharacterState* GetCurrentState();

    unsigned char unknown138[0x28];
    hkVector4f OutVelocity;
    unsigned char unknown170[0x130];
    hknpCharacterContext Context;
    unsigned int iFlags;
    hknpCharacterState::hknpCharacterStateType eWantState;
    unsigned char unknown308[0x1c];
    float fJumpHeight;
    float fFallStartHeight;
    unsigned char unknown32c[0x4];
    float fGravity;
    unsigned char unknown334[0x11c];
};

// src: PDB 1.10.155 (base, virtual slot 9, the overrides declared, the size, 0x10)
class bhkCharacterState : public hknpCharacterState
{
public:
    virtual void Update(bhkCharacterController&) = 0;
    virtual void update(hknpCharacterContext&, const hknpCharacterInput&, hknpCharacterOutput&);
    virtual void change(hknpCharacterContext&, const hknpCharacterInput&, hknpCharacterOutput&);
};

// src: PDB 1.10.155 (base, the constructor, the overrides declared, the size, 0x10)
class bhkCharacterStateJumping : public bhkCharacterState
{
public:
    virtual hknpCharacterState::hknpCharacterStateType getType() const;
    virtual void Update(bhkCharacterController& arInput);
};

inline bhkCharacterState* bhkCharacterController::GetCurrentState()
{
    return static_cast<bhkCharacterState*>(Context.getCharacterStateManager()->getState(Context.getState()));
}

// src: PC_PDB_2019 0x141e155b0
void bhkCharacterStateJumping::Update(bhkCharacterController& arInput)
{
    if (arInput.QWantState() != hknpCharacterState::HK_CHARACTER_MAX_STATE_ID)
    {
        switch (arInput.QWantState())
        {
        case hknpCharacterState::HK_CHARACTER_ON_GROUND:
        case hknpCharacterState::HK_CHARACTER_CLIMBING:
            arInput.UpdateState();
            return;
        default:
            break;
        }
    }

    arInput.MarkFlag(CC_JUMPING);

    hkVector4f impulse = arInput.GetWorld()->GetGravity();
    impulse.mul(arInput.fGravity);
    const float acceleration = impulse.normalizeWithLength3().getReal();
    const float jumpHeight = hkMath::fabs(arInput.fJumpHeight);
    const float jumpSpeed = hkMath::sqrt(2.0f * acceleration * jumpHeight);

    hkVector4f curVelocity;
    arInput.GetLinearVelocity(curVelocity);
    impulse.mul(-jumpSpeed);
    *curVelocity.getComponentAddress(2) = 0.0f;
    arInput.OutVelocity.setAdd(curVelocity, impulse);

    hkVector4f curPosition; // Q14: Use a separate position vector for the fall height.
    arInput.GetPosition(curPosition, true);
    arInput.fFallStartHeight = curPosition.getComponent(2).getReal() * fHk2BSScale;

    arInput.SetWantState(hknpCharacterState::HK_CHARACTER_IN_AIR);
    arInput.UpdateState();
    arInput.ClearFlag(CC_SUPPORT);
    arInput.GetCurrentState()->Update(arInput);
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
