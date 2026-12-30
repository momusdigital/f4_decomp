// Functions of Havok/physics/constraintsolver/constraint/motor/hkpMotorBuildJacobian in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <float.h>
#include "havok_base.h"
#include "types/hkp1dMotorSolverInfo.h"

// @f4 0x141a7ac90  Havok/physics/constraintsolver/constraint/motor/hkpMotorBuildJacobian.cpp:37
struct hkpConstraintQueryParameters
{
    float m_subStepDeltaTime;
    float m_frameDeltaTime;
    float m_invSubStepDeltaTime;
    float m_invFrameDeltaTime;
    float m_invMicroStepDeltaTime;
};

struct hkpMotorSolverInput
{
    float m_effMass;
    const hkpConstraintQueryParameters* m_stepInfo;
    unsigned int m_solverFlags;
    float m_lastResults;
    float m_positionError;
    float m_deltaTarget;
};

struct hkpMotorSolverOutput
{
    float m_targetPosition;
    float m_targetVelocity;
    float m_maxForce;
    float m_minForce;
    float m_tau;
    float m_damping;
};

struct hkpConstraintMotor
{
    enum Type
    {
        TYPE_POSITION = 1,
        TYPE_VELOCITY,
        TYPE_SPRING_DAMPER,
        TYPE_CALLBACK
    };

    const void* m_vtable;
    unsigned int m_memSizeAndRefCount;
    unsigned int m_basePadding;
    signed char m_type;
    unsigned int m_motorPadding;
    float m_minForce;
    float m_maxForce;
};

struct hkpPositionConstraintMotor : hkpConstraintMotor
{
    float m_tau;
    float m_damping;
    float m_proportionalRecoveryVelocity;
    float m_constantRecoveryVelocity;
};

struct hkpVelocityConstraintMotor : hkpConstraintMotor
{
    float m_tau;
    float m_velocityTarget;
    bool m_useVelocityTargetFromConstraint;
};

struct hkpSpringDamperConstraintMotor : hkpConstraintMotor
{
    float m_springConstant;
    float m_springDamping;
};

struct hkpCallbackConstraintMotor : hkpConstraintMotor
{
    void (*m_callback)(const hkpConstraintMotor*, const hkpMotorSolverInput*, hkpMotorSolverOutput*);
};

// src: PC_PDB_2019 0x141a7ac90
extern "C" void hkCalcMotorData(const hkpConstraintMotor* someMotor,
    const hkpMotorSolverInput* input, hkpMotorSolverOutput* output)
{
    float targetPosition;
    float targetVelocity;
    float minForce;
    float maxForce;
    float tau;
    float damping;

    switch (someMotor->m_type)
    {
    case hkpConstraintMotor::TYPE_POSITION:
    {
        const hkpPositionConstraintMotor& motor = *static_cast<const hkpPositionConstraintMotor*>(someMotor);
        const float deltaTarget = input->m_deltaTarget;
        const hkpConstraintQueryParameters& step = *input->m_stepInfo;
        float recovery = deltaTarget * motor.m_proportionalRecoveryVelocity * step.m_invFrameDeltaTime;
        float limit = step.m_invFrameDeltaTime * motor.m_constantRecoveryVelocity;
        const float remaining = deltaTarget - recovery;
        if (hkMath::fabs(remaining) > limit)
        {
            recovery += (remaining > 0.0f) ? limit : -limit;
        }
        else
        {
            recovery = deltaTarget;
        }

        targetPosition = input->m_lastResults;
        const float tp = targetPosition;
        const float distance = hkMath::fabs(deltaTarget);
        const float upper = distance - tp;
        const float lower = -distance - tp;
        targetVelocity = (hkMath::clamp(recovery, lower, upper) + input->m_positionError)
            * step.m_invMicroStepDeltaTime;
        damping = motor.m_damping;
        maxForce = motor.m_maxForce;
        minForce = -maxForce;
        tau = motor.m_tau;
        break;
    }
    case hkpConstraintMotor::TYPE_VELOCITY:
    {
        const hkpVelocityConstraintMotor& motor = *static_cast<const hkpVelocityConstraintMotor*>(someMotor);
        if (motor.m_useVelocityTargetFromConstraint)
            targetVelocity = (input->m_deltaTarget + input->m_positionError) * input->m_stepInfo->m_invMicroStepDeltaTime;
        else
            targetVelocity = motor.m_velocityTarget;

        tau = motor.m_tau;
        targetPosition = input->m_lastResults;
        maxForce = motor.m_maxForce;
        damping = motor.m_tau;
        minForce = motor.m_minForce;
        break;
    }
    case hkpConstraintMotor::TYPE_SPRING_DAMPER:
    {
        const hkpSpringDamperConstraintMotor& motor = *static_cast<const hkpSpringDamperConstraintMotor*>(someMotor);
        const float invMass = 1.0f / input->m_effMass;
        const float timeStep = input->m_stepInfo->m_subStepDeltaTime;
        targetPosition = input->m_deltaTarget + input->m_positionError;
        targetVelocity = 0.0f;
        tau = hkMath::clamp(timeStep * motor.m_springConstant * timeStep * invMass, 0.0f, 1.0f);
        damping = hkMath::clamp(timeStep * motor.m_springDamping * invMass, 0.0f, 1.0f);
        maxForce = motor.m_maxForce;
        minForce = motor.m_minForce;
        break;
    }
    case hkpConstraintMotor::TYPE_CALLBACK:
        static_cast<const hkpCallbackConstraintMotor*>(someMotor)->m_callback(someMotor, input, output);
        return;
    default:
        return;
    }

    output->m_targetVelocity = targetVelocity;
    output->m_targetPosition = targetPosition;
    output->m_maxForce = maxForce;
    output->m_minForce = minForce;
    output->m_tau = tau;
    output->m_damping = damping;
}

// @f4 0x141a7aeb0  Havok/physics/constraintsolver/constraint/motor/hkpMotorBuildJacobian.cpp:167
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hk1dLinearVelocityMotorBeginJacobian {
// src: PC_PDB_2019 0x141a7aeb0 (hk1dLinearVelocityMotorBeginJacobian, motor/hkpmotorbuildjacobian.cpp:167-174 per the PDB line map);
// declaration: Havok 2014.1 SDK Physics/ConstraintSolver/Constraint/Motor/hkpMotorConstraintInfo.h:103;
// accumulator layout: SDK Physics/ConstraintSolver/Accumulator/hkpVelocityAccumulator.h:70,83-85,114,182-185 (PDB-exact offsets)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkpVelocityAccumulator
{
public:
    char m_head[0x30];
    hkVector4f m_invMasses;
    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;
    const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
    const hkMatrix3f& getRotation() const { return *(const hkMatrix3f*)&m_scratch0; }
};

class hkpConstraintQueryIn
{
public:
    char m_head[0x30];
    const hkpVelocityAccumulator* m_bodyA;
    const hkpVelocityAccumulator* m_bodyB;
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];
};

class hkp1dBilateralConstraintStatus
{
public:
    float m_effMass;
};

extern const float real_3f800000; // 1.0f (game float constant table)

void hk1dLinearVelocityMotorBeginJacobian(const hkVector4f& directionOfConstraint, const hkVector4f& pivot, const hkpConstraintQueryIn& in, hkp1Lin2AngJacobian* __restrict jac, hkp1dBilateralConstraintStatus& statusOut);

void hk1dLinearVelocityMotorBeginJacobian(const hkVector4f& directionOfConstraint, const hkVector4f& pivot, const hkpConstraintQueryIn& in, hkp1Lin2AngJacobian* __restrict jac, hkp1dBilateralConstraintStatus& statusOut)
{
    const float oneF = real_3f800000;
    const hkpVelocityAccumulator* bodyA = in.m_bodyA;
    const hkpVelocityAccumulator* bodyB = in.m_bodyB;
    jac->m_linear0 = directionOfConstraint;

    hkVector4f armA; armA.setSub(pivot, bodyA->getCenterOfMassInWorld());
    hkVector4f armB; armB.setSub(pivot, bodyB->getCenterOfMassInWorld());
    hkVector4f angA; angA.setCross(armA, directionOfConstraint);
    hkVector4f angB; angB.setCross(directionOfConstraint, armB);

    hkVector4f rotA; rotA._setRotatedDir(bodyA->getRotation(), angA);
    hkVector4f rotB; rotB._setRotatedDir(bodyB->getRotation(), angB);

    hkVector4f sq; sq.setMul(rotB, rotB); sq.mul(bodyB->m_invMasses);
    hkVector4f sqA; sqA.setMul(rotA, rotA); sqA.mul(bodyA->m_invMasses);
    hkVector4f lin; lin.setAdd(bodyA->m_invMasses, bodyB->m_invMasses);
    lin.setMax(lin, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    sq.add(sqA);
    sq.setW(lin);
    hkSimdFloat32 invEff = sq.horizontalAdd<4>();
    jac->m_angular[1].setXYZ_W(rotB, invEff);
    hkSimdFloat32 one; one.setFromFloat(oneF);
    one.div(invEff);
    jac->m_angular[0].setXYZ_W(rotA, one);
    statusOut.m_effMass = jac->m_angular[0](3);
}
}   // namespace ns_hk1dLinearVelocityMotorBeginJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a7b000  Havok/physics/constraintsolver/constraint/motor/hkpMotorBuildJacobian.cpp:179
struct hk1dLinearVelocityMotorInfo {
    float targetVelocity;
    float tau;
    float minForce;
    float maxForce;
    float damping;
    float velocityTarget;
};

struct hkConstraintQueryIn {
    float pad00;
    float subStepDeltaTime;
    float subStepInvDeltaTime;
};

struct hkJacobian {
    union {
        float f00;
        uint8_t type;
    };
    uint8_t pad04[0x08];
    float rhs;
    uint8_t pad10[0x20];
    float minImpulse;
    float maxImpulse;
    float tau;
    float damping;
    float velocityTarget;
    uint8_t pad44[0x0c];
};

struct hkConstraintQueryOut {
    hkJacobian* jacobianSchemas;
};

// src: PC_PDB_2019 0x141a7b000
extern "C" void hk1dLinearVelocityMotorCommitJacobian(
    const hk1dLinearVelocityMotorInfo* info,
    const hkConstraintQueryIn* in,
    hkJacobian* jac,
    hkConstraintQueryOut* out)
{
    jac->rhs = in->subStepInvDeltaTime * info->targetVelocity;
    hkJacobian* schema = out->jacobianSchemas;
    schema->f00 += FLT_EPSILON;
    schema->type = 10;
    schema->minImpulse = info->minForce * in->subStepDeltaTime;
    schema->maxImpulse = info->maxForce * in->subStepDeltaTime;
    schema->tau = info->tau;
    schema->damping = info->damping;
    schema->velocityTarget = info->velocityTarget;
    out->jacobianSchemas = schema + 1;
}

// @f4 0x141a7b070  Havok/common/base/types/hkBaseTypes.h:878
// src: PC_PDB_2019 0x141a7b070  hkpConstraintQueryStepInfo const* hkPadSpu<hkpConstraintQueryStepInfo const*>::operator->(void) const
struct hkPadSpu_hkpConstraintQueryStepInfo_operator_arrow
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkPadSpu_hkpConstraintQueryStepInfo_operator_arrow::getPtr() const
{
    return ptr;
}

// @f4 0x141a7b080  Havok/physics/constraintsolver/jacobian/hkpJacobian1dLinearMotorSchema.h:23
namespace ns_hkpJacobian1dLinearMotorSchema_init1dLinearMotor {

struct hkp1Lin2AngJacobian
{
    union
    {
        float m_invMass;
        uint8_t m_type;
    };
};

struct hkpJacobian1dLinearMotorSchema
{
    hkp1Lin2AngJacobian m_jac;

    hkp1dMotorSolverInfo& init1dLinearMotor();
};

hkp1dMotorSolverInfo& hkpJacobian1dLinearMotorSchema::init1dLinearMotor()
{
    float invMass = m_jac.m_invMass;
    hkp1dMotorSolverInfo* motorSolverInfo = (hkp1dMotorSolverInfo*)((uint8_t*)this + 0x30);
    m_jac.m_invMass = invMass + 1.1920929e-07f;
    m_jac.m_type = (uint8_t)0xa;
    return *motorSolverInfo;
}
}   // namespace ns_hkpJacobian1dLinearMotorSchema_init1dLinearMotor
