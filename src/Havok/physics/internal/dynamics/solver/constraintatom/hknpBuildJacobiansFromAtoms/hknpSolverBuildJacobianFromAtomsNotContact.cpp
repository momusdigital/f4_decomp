// Build one constraint by dispatching each atom to its Jacobian builder.
// The solver stores rows in the schema stream and advances two runtime cursors.
// The schema, row and helper names without symbol records are inferred.
// Q14: Use the unit's math switches and inline the builders except for the ball socket.
// Q14: Restrict the ball socket schema pointer.
// Q14: Write mass and body A rotations through the first angular row and the pulley error through the first linear row.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpBuildJacobiansFromAtoms	// hkVector4fComparison_maskToComparison
#include <float.h>
#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkpConstraintInstance;
class hkpConstraintMotor;
class hkpViolatedConstraintArray;
class hkpJacobianSchema;
struct hkpConstraintRuntime;

typedef hkVector4UtilImpl<hkFloat32> hkVector4Util;

// Byte offsets of the columns (i, i + 1, i + 2) of a rotation, for i = 0, 1, 2.
extern const hkUint8 modulo3Table[5];

class hkpSolverResults
{
public:
	// Q14: Initialize both result fields before the runtime copy in the motor cases.
	__forceinline hkpSolverResults() : m_impulseApplied(0.0f), m_internalSolverData(0.0f) {}

	hkFloat32 m_impulseApplied;
	hkFloat32 m_internalSolverData;
};

class hkpVelocityAccumulator {
public:
  enum hkpAccumulatorType { HK_RIGID_BODY, HK_KEYFRAMED_RIGID_BODY, HK_NO_GRAVITY_RIGID_BODY, HK_END };
  enum hkpAccumulatorContext { ACCUMULATOR_CONTEXT_BUILD_JACOBIANS, ACCUMULATOR_CONTEXT_SOLVER };
  hkEnum<hkpAccumulatorType, hkUint8> m_type;
  hkEnum<hkpAccumulatorContext, hkUint8> m_context;
  hkUint32 m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  // Q14: Read the four scratch vectors as a transform during Jacobian setup.
  hkTransformf m_coreFromWorld;
  __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return m_coreFromWorld.getRotation(); }
  __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_coreFromWorld.getTranslation(); }
};

// The extended accumulator name is ours. The solver reads the orientation at offset 0x80.
class hknpVelocityAccumulator : public hkpVelocityAccumulator {
public:
  hkQuaternionf m_coreQworld;
};
static_assert(sizeof(hkpVelocityAccumulator) == 128, "Accumulator stride");

class __declspec(align(16)) hkpConstraintQueryStepInfo {
public:
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps;
  hkPadSpu<float> m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
	hkPadSpu<const hkpVelocityAccumulator*> m_bodyA;
	hkPadSpu<const hkpVelocityAccumulator*> m_bodyB;
	hkPadSpu<const hkTransformf*> m_transformA;
	hkPadSpu<const hkTransformf*> m_transformB;
	hkPadSpu<hkFloat32> m_tau;
	hkPadSpu<hkFloat32> m_damping;
	hkSimdFloat32 m_maxConstraintViolationSqrd;
	hkPadSpu<hkpConstraintInstance*> m_constraintInstance;
	hkPadSpu<hkpViolatedConstraintArray*> m_violatedConstraints;
	hkPadSpu<hkUint32> m_accumulatorAIndex;
	hkPadSpu<hkUint32> m_accumulatorBIndex;
	void (*m_beginConstraints)();
};

class hkpConstraintQueryOut
{
public:
	hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
	hkPadSpu<hkpConstraintRuntime*> m_constraintRuntime;
	hkPadSpu<void*> m_constraintRuntimeInMainMemory;
};

// Only the place of buildJacobian among the virtual functions matters here.
class hkpConstraintData : public hkReferencedObject
{
public:
	struct ConstraintInfo;
	struct RuntimeInfo;

	virtual int getType() const = 0;
	virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
	virtual hkBool isValid() const = 0;
	virtual void setMaximumLinearImpulse(hkFloat32 maxImpulse);
	virtual void setMaximumAngularImpulse(hkFloat32 maxImpulse);
	virtual void setBreachImpulse(hkFloat32 breachImpulse);
	virtual hkFloat32 getMaximumLinearImpulse() const;
	virtual hkFloat32 getMaximumAngularImpulse() const;
	virtual hkFloat32 getBreachImpulse() const;
	virtual void setBodyToNotify(int bodyIndex);
	virtual hkUint8 getNotifiedBodyIndex() const;
	virtual void setSolvingMethod(int method);
	virtual hkResult setInertiaStabilizationFactor(const hkFloat32 inertiaStabilizationFactor);
	virtual hkResult getInertiaStabilizationFactor(hkFloat32& inertiaStabilizationFactorOut) const;
	virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
	virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
	virtual void addInstance(hkpConstraintRuntime* runtime, int sizeOfRuntime) const;
	virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
	virtual hkBool isBuildJacobianCallbackRequired() const;
	virtual void buildJacobianCallback(const hkpConstraintQueryIn& in, const hkpConstraintQueryOut& out);
};

// ---------------------------------------------------------------- constraint atoms
// Names, types and offsets of the members come from the class reflection data in the executable.

struct hkpConstraintAtom
{
	enum AtomType
	{
		TYPE_INVALID = 0,
		TYPE_BRIDGE = 1,
		TYPE_SET_LOCAL_TRANSFORMS = 2,
		TYPE_SET_LOCAL_TRANSLATIONS = 3,
		TYPE_SET_LOCAL_ROTATIONS = 4,
		TYPE_BALL_SOCKET = 5,
		TYPE_STIFF_SPRING = 6,
		TYPE_LIN = 7,
		TYPE_LIN_SOFT = 8,
		TYPE_LIN_LIMIT = 9,
		TYPE_LIN_FRICTION = 10,
		TYPE_LIN_MOTOR = 11,
		TYPE_2D_ANG = 12,
		TYPE_ANG = 13,
		TYPE_ANG_LIMIT = 14,
		TYPE_TWIST_LIMIT = 15,
		TYPE_CONE_LIMIT = 16,
		TYPE_ANG_FRICTION = 17,
		TYPE_ANG_MOTOR = 18,
		TYPE_RAGDOLL_MOTOR = 19,
		TYPE_PULLEY = 20,
		TYPE_RACK_AND_PINION = 21,
		TYPE_COG_WHEEL = 22,
		TYPE_SETUP_STABILIZATION = 23,
		TYPE_3D_ANG = 24,
		TYPE_DEFORMABLE_3D_LIN = 25,
		TYPE_DEFORMABLE_3D_ANG = 26,
		TYPE_OVERWRITE_PIVOT = 27,
		TYPE_WHEEL_FRICTION = 28,
		TYPE_CONTACT = 29
	};

	enum SolvingMethod
	{
		METHOD_STABILIZED = 0,
		METHOD_OLD = 1
	};

	hkEnum<AtomType, hkUint16> m_type;

	__forceinline hkpConstraintAtom() {}
	__forceinline hkpConstraintAtom(AtomType type) : m_type(type) {}
};

struct hknpBridgeConstraintAtom : public hkpConstraintAtom
{
	hkInt32 m_numSolverResults;             // 0x04
	hkpConstraintData* m_constraintData;    // 0x08
	hkUint8 m_padding[4];                   // 0x10

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return m_numSolverResults; }
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
	hkTransformf m_transformA;              // 0x10
	hkTransformf m_transformB;              // 0x50

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 0; }
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
	hkVector4f m_translationA;              // 0x10
	hkVector4f m_translationB;              // 0x20

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 0; }
};

struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom
{
	hkRotationf m_rotationA;                // 0x10
	hkRotationf m_rotationB;                // 0x40

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 0; }
};

struct hkpSetupStabilizationAtom : public hkpConstraintAtom
{
	hkBool m_enabled;                       // 0x02
	hkUint8 m_padding[1];
	hkFloat32 m_maxLinImpulse;              // 0x04
	hkFloat32 m_maxAngImpulse;              // 0x08
	hkFloat32 m_maxAngle;                   // 0x0c

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 0; }
};

struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
	hkEnum<SolvingMethod, hkUint8> m_solvingMethod;     // 0x02
	hkUint8 m_bodiesToNotify;                           // 0x03
	hkUFloat8 m_velocityStabilizationFactor;            // 0x04
	hkBool m_enableLinearImpulseLimit;                  // 0x05
	hkFloat32 m_breachImpulse;                          // 0x08
	hkFloat32 m_inertiaStabilizationFactor;             // 0x0c

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 3; }
};

struct hkpStiffSpringConstraintAtom : public hkpConstraintAtom
{
	hkFloat32 m_length;                     // 0x04
	hkFloat32 m_maxLength;                  // 0x08

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 1; }
};

struct hkpLinConstraintAtom : public hkpConstraintAtom
{
	hkUint8 m_axisIndex;                    // 0x02
	hkUint8 m_padding[12];

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 1; }
};

struct hkpLinSoftConstraintAtom : public hkpConstraintAtom
{
	hkUint8 m_axisIndex;                    // 0x02
	hkFloat32 m_tau;                        // 0x04
	hkFloat32 m_damping;                    // 0x08
	hkUint8 m_padding[4];

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 1; }
};

struct hkpLinLimitConstraintAtom : public hkpConstraintAtom
{
	hkUint8 m_axisIndex;                    // 0x02
	hkFloat32 m_min;                        // 0x04
	hkFloat32 m_max;                        // 0x08
	hkUint8 m_padding[4];

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 1; }
};

class hkpLinFrictionConstraintAtom : public hkpConstraintAtom
{
public:
	hkUint8 m_isEnabled;                    // 0x02
	hkUint8 m_frictionAxis;                 // 0x03
	hkFloat32 m_maxFrictionForce;           // 0x04
	hkUint8 m_padding[8];

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 2; }
};

struct hkpLinMotorConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled;                             // 0x02
	hkUint8 m_motorAxis;                            // 0x03
	hkInt16 m_initializedOffset;                    // 0x04
	hkInt16 m_previousTargetPositionOffset;         // 0x06
	hkFloat32 m_targetPosition;                     // 0x08
	hkpConstraintMotor* m_motor;                    // 0x10

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 2; }
};

struct hkp2dAngConstraintAtom : public hkpConstraintAtom
{
	hkUint8 m_freeRotationAxis;             // 0x02
	hkUint8 m_padding[12];

	__forceinline hkp2dAngConstraintAtom() : hkpConstraintAtom(TYPE_2D_ANG) {}

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 2; }
};

struct hkpAngConstraintAtom : public hkpConstraintAtom
{
	hkUint8 m_firstConstrainedAxis;         // 0x02
	hkUint8 m_numConstrainedAxes;           // 0x03
	hkUint8 m_padding[12];

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return m_numConstrainedAxes; }
};

struct hkp3dAngConstraintAtom : public hkpConstraintAtom
{
	hkUint8 m_padding[14];

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 3; }
};

struct hkpAngLimitConstraintAtom : public hkpConstraintAtom
{
	hkUint8 m_isEnabled;                    // 0x02
	hkUint8 m_limitAxis;                    // 0x03
	hkFloat32 m_minAngle;                   // 0x04
	hkFloat32 m_maxAngle;                   // 0x08
	hkFloat32 m_angularLimitsTauFactor;     // 0x0c

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 1; }
};

struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
	hkUint8 m_isEnabled;                    // 0x02
	hkUint8 m_twistAxis;                    // 0x03
	hkUint8 m_refAxis;                      // 0x04
	hkFloat32 m_minAngle;                   // 0x08
	hkFloat32 m_maxAngle;                   // 0x0c
	hkFloat32 m_angularLimitsTauFactor;     // 0x10
	hkUint8 m_padding[12];

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 1; }
};

struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
	enum MeasurementMode
	{
		ZERO_WHEN_VECTORS_ALIGNED = 0,
		ZERO_WHEN_VECTORS_PERPENDICULAR = 1
	};

	hkUint8 m_isEnabled;                                // 0x02
	hkUint8 m_twistAxisInA;                             // 0x03
	hkUint8 m_refAxisInB;                               // 0x04
	hkEnum<MeasurementMode, hkUint8> m_angleMeasurementMode; // 0x05
	hkUint8 m_memOffsetToAngleOffset;                   // 0x06
	hkFloat32 m_minAngle;                               // 0x08
	hkFloat32 m_maxAngle;                               // 0x0c
	hkFloat32 m_angularLimitsTauFactor;                 // 0x10
	hkUint8 m_padding[12];

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 1; }
};

struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom
{
	hkUint8 m_isEnabled;                    // 0x02
	hkUint8 m_firstFrictionAxis;            // 0x03
	hkUint8 m_numFrictionAxes;              // 0x04
	hkFloat32 m_maxFrictionTorque;          // 0x08
	hkUint8 m_padding[4];

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return m_numFrictionAxes * 2; }
};

struct hkpAngMotorConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled;                             // 0x02
	hkUint8 m_motorAxis;                            // 0x03
	hkInt16 m_initializedOffset;                    // 0x04
	hkInt16 m_previousTargetAngleOffset;            // 0x06
	hkInt16 m_correspondingAngLimitSolverResultOffset;  // 0x08
	hkFloat32 m_targetAngle;                        // 0x0c
	hkpConstraintMotor* m_motor;                    // 0x10
	hkUint8 m_padding[12];

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 2; }
};

struct hkpRagdollMotorConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled;                             // 0x02
	hkInt16 m_initializedOffset;                    // 0x04
	hkInt16 m_previousTargetAnglesOffset;           // 0x06
	hkMatrix3f m_target_bRca;                       // 0x10
	hkpConstraintMotor* m_motors[3];                // 0x40

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 6; }
};

struct hkpPulleyConstraintAtom : public hkpConstraintAtom
{
	hkVector4f m_fixedPivotAinWorld;        // 0x10
	hkVector4f m_fixedPivotBinWorld;        // 0x20
	hkFloat32 m_ropeLength;                 // 0x30
	hkFloat32 m_leverageOnBodyB;            // 0x34

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 1; }
};

struct hkpRackAndPinionConstraintAtom : public hkpConstraintAtom
{
	hkFloat32 m_pinionRadiusOrScrewPitch;               // 0x04
	hkBool m_isScrew;                                   // 0x08
	hkInt8 m_memOffsetToInitialAngleOffset;             // 0x09
	hkInt8 m_memOffsetToPrevAngle;                      // 0x0a
	hkInt8 m_memOffsetToRevolutionCounter;              // 0x0b
	hkUint8 m_padding[4];

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 1; }
};

struct hkpCogWheelConstraintAtom : public hkpConstraintAtom
{
	hkFloat32 m_cogWheelRadiusA;                        // 0x04
	hkFloat32 m_cogWheelRadiusB;                        // 0x08
	hkBool m_isScrew;                                   // 0x0c
	hkInt8 m_memOffsetToInitialAngleOffset;             // 0x0d
	hkInt8 m_memOffsetToPrevAngle;                      // 0x0e
	hkInt8 m_memOffsetToRevolutionCounter;              // 0x0f

	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 1; }
};

struct hkpDeformableLinConstraintAtom : public hkpConstraintAtom
{
	hkVector4f m_offset;                        // 0x10, w: maximum offset length
	hkVector4f m_yieldStrengthDiag;             // 0x20
	hkVector4f m_yieldStrengthOffDiag;          // 0x30
	hkVector4f m_ultimateStrengthDiag;          // 0x40
	hkVector4f m_ultimateStrengthOffDiag;       // 0x50

	__forceinline const hkVector4f& getOffset() const { return m_offset; }
	__forceinline const hkVector4f& getYieldStrengthDiag() const { return m_yieldStrengthDiag; }
	__forceinline const hkVector4f& getYieldStrengthOffDiag() const { return m_yieldStrengthOffDiag; }
	__forceinline const hkVector4f& getUltimateStrengthDiag() const { return m_ultimateStrengthDiag; }
	__forceinline const hkVector4f& getUltimateStrengthOffDiag() const { return m_ultimateStrengthOffDiag; }
	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 3; }
};

struct hkpDeformableAngConstraintAtom : public hkpConstraintAtom
{
	hkQuaternionf m_offset;                     // 0x10
	hkVector4f m_yieldStrengthDiag;             // 0x20, w: cosine of the maximum offset angle
	hkVector4f m_yieldStrengthOffDiag;          // 0x30
	hkVector4f m_ultimateStrengthDiag;          // 0x40
	hkVector4f m_ultimateStrengthOffDiag;       // 0x50

	__forceinline const hkQuaternionf& getOffset() const { return m_offset; }
	__forceinline const hkVector4f& getYieldStrengthDiag() const { return m_yieldStrengthDiag; }
	__forceinline const hkVector4f& getYieldStrengthOffDiag() const { return m_yieldStrengthOffDiag; }
	__forceinline const hkVector4f& getUltimateStrengthDiag() const { return m_ultimateStrengthDiag; }
	__forceinline const hkVector4f& getUltimateStrengthOffDiag() const { return m_ultimateStrengthOffDiag; }
	__forceinline hkpConstraintAtom* next() const { return (hkpConstraintAtom*)(this + 1); }
	__forceinline int numSolverResults() const { return 3; }
};

static_assert(sizeof(hknpBridgeConstraintAtom) == 0x18, "bridge atom");
static_assert(sizeof(hkpSetLocalTransformsConstraintAtom) == 0x90, "local transforms atom");
static_assert(sizeof(hkpSetLocalTranslationsConstraintAtom) == 0x30, "local translations atom");
static_assert(sizeof(hkpSetLocalRotationsConstraintAtom) == 0x70, "local rotations atom");
static_assert(sizeof(hkpSetupStabilizationAtom) == 0x10, "stabilization atom");
static_assert(sizeof(hkpBallSocketConstraintAtom) == 0x10, "ball socket atom");
static_assert(sizeof(hkpStiffSpringConstraintAtom) == 0xc, "stiff spring atom");
static_assert(sizeof(hkpLinConstraintAtom) == 0x10, "linear atom");
static_assert(sizeof(hkpLinSoftConstraintAtom) == 0x10, "soft linear atom");
static_assert(sizeof(hkpLinLimitConstraintAtom) == 0x10, "linear limit atom");
static_assert(sizeof(hkpLinFrictionConstraintAtom) == 0x10, "linear friction atom");
static_assert(sizeof(hkpLinMotorConstraintAtom) == 0x18, "linear motor atom");
static_assert(sizeof(hkp2dAngConstraintAtom) == 0x10, "2d angular atom");
static_assert(sizeof(hkpAngConstraintAtom) == 0x10, "angular atom");
static_assert(sizeof(hkp3dAngConstraintAtom) == 0x10, "3d angular atom");
static_assert(sizeof(hkpAngLimitConstraintAtom) == 0x10, "angular limit atom");
static_assert(sizeof(hkpTwistLimitConstraintAtom) == 0x20, "twist limit atom");
static_assert(sizeof(hkpConeLimitConstraintAtom) == 0x20, "cone limit atom");
static_assert(sizeof(hkpAngFrictionConstraintAtom) == 0x10, "angular friction atom");
static_assert(sizeof(hkpAngMotorConstraintAtom) == 0x28, "angular motor atom");
static_assert(sizeof(hkpRagdollMotorConstraintAtom) == 0x60, "ragdoll motor atom");
static_assert(sizeof(hkpPulleyConstraintAtom) == 0x40, "pulley atom");
static_assert(sizeof(hkpRackAndPinionConstraintAtom) == 0x10, "rack and pinion atom");
static_assert(sizeof(hkpCogWheelConstraintAtom) == 0x10, "cog wheel atom");
static_assert(sizeof(hkpDeformableLinConstraintAtom) == 0x60, "deformable linear atom");
static_assert(sizeof(hkpDeformableAngConstraintAtom) == 0x60, "deformable angular atom");

// ---------------------------------------------------------------- Jacobian rows
// The names of the members and of the setters are inferred. Those of the init functions follow hkpJacobian1dLinearMotorSchema::init1dLinearMotor (0x141a7b080).

class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;       // w: right hand side
	hkVector4f m_angular[2];    // w of [0]: effective mass, w of [1]: inverse mass or a user value

	__forceinline void setRHS(hkSimdFloat32Parameter rhs) { m_linear0.setW(rhs); }
	__forceinline void setRHS(hkFloat32 rhs) { m_linear0(3) = rhs; }
	__forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular->setW(mass); }
	__forceinline void setUserValue(hkSimdFloat32Parameter x) { m_angular[1].setW(x); }

	// Q14: Read both angular rows by constant index in the linear and gear diagonals. Name inferred.
	template <int body> __forceinline const hkVector4f& getAngular() const { return m_angular[body]; }

	// Inverse of the effective mass, both linear terms included.
	__forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
	{
		// Q14: Bind the second inverse mass before the first in the shared gear diagonal.
		const hkVector4f& invMassesB = mB.m_invMasses;
		const hkVector4f& invMassesA = mA.m_invMasses;
		hkVector4f diagA; diagA.setMul(getAngular<0>(), getAngular<0>());
		diagA.mul(invMassesA);
		hkVector4f diagB; diagB.setMul(getAngular<1>(), getAngular<1>());
		diagB.mul(invMassesB);
		hkVector4f linear; linear.setAdd(invMassesA, invMassesB);
		linear.setMax(linear, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
		hkVector4f diag; diag.setAdd(diagA, diagB);
		diag.setW(linear);
		return diag.horizontalAdd<4>();
	}
};

// name inferred
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];    // w of [0]: effective mass, w of [1]: right hand side

	__forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular->setW(mass); }
	__forceinline void setRHS(hkSimdFloat32Parameter rhs) { getAngular<1>().setW(rhs); }
	__forceinline void setAngularRhs(hkFloat32 rhs, hkFloat32 factor) { getAngular<1>()(3) = rhs * factor; }

	// Q14: Use constant indices for the angular diagonal, body B rotation and error stores. Name inferred.
	template <int body> __forceinline hkVector4f& getAngular() { return m_angular[body]; }
	template <int body> __forceinline const hkVector4f& getAngular() const { return m_angular[body]; }

	__forceinline const hkSimdFloat32 getAngularDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
	{
		hkVector4f diagB; diagB.setMul(getAngular<1>(), getAngular<1>());
		diagB.mul(mB.m_invMasses);
		hkVector4f diagA; diagA.setMul(getAngular<0>(), getAngular<0>());
		diagA.mul(mA.m_invMasses);
		hkVector4f diag; diag.setAdd(diagA, diagB);
		return diag.horizontalAdd<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
	}
};

class hkp2Lin2AngJacobian
{
public:
	hkVector4f m_linear[2];     // w of [0]: right hand side
	hkVector4f m_angular[2];    // w of [0]: effective mass

	__forceinline void setRHS(hkSimdFloat32Parameter rhs) { m_linear->setW(rhs); }
	__forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular->setW(mass); }

	// Q14: Use the angular row template in the pulley diagonal. Name inferred.
	template <int body> __forceinline const hkVector4f& getAngular() const { return m_angular[body]; }

	// Q14: Take the pulley endpoints by reference in the row setter. Name inferred.
	__forceinline void setPulleyRHS(hkVector4fParameter positionA, hkVector4fParameter positionB,
		hkVector4fParameter pivotA, hkVector4fParameter pivotB,
		hkSimdFloat32Parameter leverageRatio, const hkFloat32& ropeLength, const hkFloat32& rhsFactor)
	{
		// how much the two rope ends together are longer than the rope
		// Q14: Measure the fixed end first with length3 and pass the ratio before the second length.
		hkVector4f diff; diff.setSub(pivotA, positionA);
		hkVector4f diff2; diff2.setSub(positionB, pivotB);
		hkSimdFloat32 rhs; rhs.setAddMul(diff.length3(), leverageRatio, diff2.length3());
		rhs.sub(hkSimdFloat32::fromFloat(ropeLength));
		// Q14: Scale the rope error in place before storing it.
		rhs.mul(hkSimdFloat32::fromFloat(rhsFactor));
		setRHS(rhs);
	}

	__forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB, hkSimdFloat32Parameter leverageOnBodyB) const
	{
		// Q14: Read each inverse mass next to the corresponding inertia.
		hkVector4f diagB; diagB.setMul(getAngular<1>(), getAngular<1>());
		diagB.mul(mB.m_invMasses);
		const hkSimdFloat32 invMassB = mB.m_invMasses.getW();
		hkVector4f diagA; diagA.setMul(getAngular<0>(), getAngular<0>());
		diagA.mul(mA.m_invMasses);
		const hkSimdFloat32 invMassA = mA.m_invMasses.getW();
		hkVector4f diag; diag.setAdd(diagA, diagB);
		const hkSimdFloat32 linear = invMassB * (leverageOnBodyB * leverageOnBodyB) + invMassA + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
		return linear + diag.horizontalAdd<3>();
	}
};

// Every schema starts with a float whose lowest byte is replaced by the schema type.
// The builder adds a small number to that float first; init() of each schema does both.
class hkpJacobianSchema
{
public:
	// The numbers are the ones that the code writes; the names are inferred.
	enum SchemaType
	{
		SCHEMA_TYPE_NOP = 3,
		SCHEMA_TYPE_1D_BILATERAL_USER_TAU = 7,
		SCHEMA_TYPE_1D_FRICTION = 9,
		SCHEMA_TYPE_1D_PULLEY = 0xb,
		SCHEMA_TYPE_1D_ANGULAR = 0xc,
		SCHEMA_TYPE_1D_ANGULAR_LIMITS = 0xd,
		SCHEMA_TYPE_1D_ANGULAR_FRICTION = 0xe,
		SCHEMA_TYPE_1D_ANGULAR_MOTOR = 0xf,
		SCHEMA_TYPE_STABLE_BALL_SOCKET = 0x11,
		SCHEMA_TYPE_STABLE_STIFF_SPRING = 0x13,
		SCHEMA_TYPE_STABLE_ANGULAR = 0x21,
		SCHEMA_TYPE_DEFORMABLE_LIN = 0x24,
		SCHEMA_TYPE_DEFORMABLE_ANG = 0x25
	};
};

// name inferred
// The schema cursor advances by one aligned 16-byte record.
class __declspec(align(16)) hkpJacobianNopSchema : public hkpJacobianSchema
{
public:
	hkFloat32 m_header;
	hkUint8 m_numSolverResults;             // 0x04

	__forceinline void initNop(int numSolverResults)
	{
		*reinterpret_cast<hkFloat32*>(this) += 1.192092896e-07f;
		*reinterpret_cast<hkUint8*>(this) = SCHEMA_TYPE_NOP;
		m_numSolverResults = hkUint8(numSolverResults);
	}
};

class hkpJacobian1dBilateralUserTauSchema : public hkpJacobianSchema
{
public:
	hkp1Lin2AngJacobian m_jacobian;
	hkFloat32 m_tau;                        // 0x30
	hkFloat32 m_damping;                    // 0x34
	hkFloat32 m_padding[2];

	__forceinline void init1dBilateralUserTau(hkFloat32 tau, hkFloat32 damping)
	{
		m_tau = tau;
		m_damping = damping;
		*reinterpret_cast<hkFloat32*>(this) += 1.192092896e-07f;
		*reinterpret_cast<hkUint8*>(this) = SCHEMA_TYPE_1D_BILATERAL_USER_TAU;
	}
};

class hkpJacobian1dFrictionSchema : public hkpJacobianSchema
{
public:
	hkp1Lin2AngJacobian m_jacobian;
	hkFloat32 m_maxImpulsePerSubstep;       // 0x30
	hkFloat32 m_padding[3];

	__forceinline void init1dFriction(hkFloat32 maxImpulse)
	{
		m_maxImpulsePerSubstep = maxImpulse;
		*reinterpret_cast<hkFloat32*>(this) += 1.192092896e-07f;
		*reinterpret_cast<hkUint8*>(this) = SCHEMA_TYPE_1D_FRICTION;
	}
};

class hkpJacobian1dPulleySchema : public hkpJacobianSchema
{
public:
	hkp2Lin2AngJacobian m_jacobian;

	__forceinline void init1dPulley()
	{
		*reinterpret_cast<hkFloat32*>(this) += 1.192092896e-07f;
		*reinterpret_cast<hkUint8*>(this) = SCHEMA_TYPE_1D_PULLEY;
	}
};

class hkpJacobian1dAngularLimitsSchema : public hkpJacobianSchema
{
public:
	hkp2AngJacobian m_jacobian;
	hkFloat32 m_min;                        // 0x20
	hkFloat32 m_max;                        // 0x24
	hkFloat32 m_tau;                        // 0x28
	hkFloat32 m_padding;

	__forceinline void init1dAngularLimits(hkFloat32 min, hkFloat32 max, hkFloat32 tau)
	{
		m_min = min;
		m_max = max;
		m_tau = tau;
		*reinterpret_cast<hkFloat32*>(this) += 1.192092896e-07f;
		*reinterpret_cast<hkUint8*>(this) = SCHEMA_TYPE_1D_ANGULAR_LIMITS;
	}
};

// name inferred
class hkpJacobian1dAngularFrictionSchema : public hkpJacobianSchema
{
public:
	hkp2AngJacobian m_jacobian;
	hkFloat32 m_maxImpulsePerSubstep;       // 0x20
	hkUint32 m_frictionIndex;                // 0x24
	hkUint32 m_padding[2];

	__forceinline void init1dAngularFriction(hkFloat32 maxImpulse)
	{
		m_maxImpulsePerSubstep = maxImpulse;
		*reinterpret_cast<hkFloat32*>(this) += 1.192092896e-07f;
		*reinterpret_cast<hkUint8*>(this) = SCHEMA_TYPE_1D_ANGULAR_FRICTION;
	}
};

// The motor's limits and factors for one solver step.
struct hkp1dMotorSolverInfo
{
	hkFloat32 m_minImpulsePerSubstep;
	hkFloat32 m_maxImpulsePerSubstep;
	hkFloat32 m_targetPosition;
	hkFloat32 m_tau;
	hkFloat32 m_damping;
};

class hkpJacobian1dAngularMotorSchema : public hkpJacobianSchema
{
public:
	hkp2AngJacobian m_jacobian;
	hkp1dMotorSolverInfo m_motorSolverInfo;       // 0x20
	hkUint32 m_motorIndex;                    // 0x34

	__forceinline hkp1dMotorSolverInfo* init1dAngularMotor()
	{
		*reinterpret_cast<hkFloat32*>(this) += 1.192092896e-07f;
		*reinterpret_cast<hkUint8*>(this) = SCHEMA_TYPE_1D_ANGULAR_MOTOR;
		return &m_motorSolverInfo;
	}
};

class hkpJacobian1dLinearMotorSchema : public hkpJacobianSchema
{
public:
	hkp1Lin2AngJacobian m_jacobian;
	hkp1dMotorSolverInfo m_motorInfo;       // 0x30
};

struct hkpStableBallSocketSchema {
  hkVector4f m_data0, m_armVecA, m_armVecB, m_data1;

  hkSimdFloat32 getArmLengthA() const { return m_armVecA.getComponent<3>(); }
  hkSimdFloat32 getArmLengthB() const { return m_armVecB.getComponent<3>(); }

  __forceinline void setArms(const hkVector4f& vArmA, const hkVector4f& vArmB) {
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    const hkVector4f axis = hkVector4f::getConstant<HK_QUADREAL_1000>();
    const hkSimdFloat32 armLenA = vArmA.lengthSquared<3>();
    const hkSimdFloat32 armLenB = vArmB.lengthSquared<3>();
    const hkVector4fComparison cmpA = armLenA.greater(eps);
    const hkVector4fComparison cmpB = armLenB.greater(eps);
    const hkSimdFloat32 invArmLenA = armLenA.sqrtInverse();
    const hkSimdFloat32 invArmLenB = armLenB.sqrtInverse();

    hkVector4f dA;
    dA.setMul(vArmA, invArmLenA);
    hkVector4f dB;
    dB.setMul(vArmB, invArmLenB);
    dA.setSelect(cmpA, dA, axis);
    dB.setSelect(cmpB, dB, axis);
    m_armVecA.setXYZ_W(dA, armLenA * invArmLenA);
    m_armVecB.setXYZ_W(dB, armLenB * invArmLenB);
  }
};

class hknpStableBallSocketSchema : public hkpStableBallSocketSchema {
public:
  hkVector4f m_comAinWorld;
  hkQuaternionf m_coreQworldA;
  hkVector4f m_comBinWorld;
  hkQuaternionf m_coreQworldB;
};

class hkpStableStiffSpringSchema : public hkpJacobianSchema
{
public:
	hkVector4f m_params;                    // header, length, maximum length, tau / dt
	hkVector4f m_directionLengthA;          // 0x10
	hkVector4f m_directionLengthB;          // 0x20
	hkVector4f m_comA_virtMassFactor;       // 0x30
	hkQuaternionf m_coreFromWorldA;         // 0x40
	hkVector4f m_comB;                      // 0x50
	hkQuaternionf m_coreFromWorldB;         // 0x60

	__forceinline void init()
	{
		*reinterpret_cast<hkFloat32*>(this) += 1.192092896e-07f;
		*reinterpret_cast<hkUint8*>(this) = SCHEMA_TYPE_STABLE_STIFF_SPRING;
	}

	__forceinline void setArms(hkVector4fParameter vArmA, hkVector4fParameter vArmB);

	__forceinline void setSpringLengths(hkSimdFloat32Parameter length, hkSimdFloat32Parameter maxLength)
	{
		m_params.setComponent<1>(length);
		m_params.setComponent<2>(maxLength);
	}
};

// These two helper names are inferred. The formulas are from hkQuaternion_setFromRotationFpu.
// Q14: Keep the dominant index at pointer width for the second pivot in both schemas.
static __forceinline const hkFloat32& pivotElement(const hkRotationf& r, hkLong row, hkLong column)
{
	return (&r.getColumn<0>())[column].m_quad.m128_f32[row];
}

// Q14: Convert both pivots together and initialize the second axis index before computing the trace.
// Q14: Use the first column template for every access through the dominant index.
static __forceinline void setLocalPivots(const hkRotationf& pivotA, const hkRotationf& pivotB, hkQuaternionf& outA, hkQuaternionf& outB)
{
	outA.setAndNormalize(pivotA);
	hkLong i = 0;
	const hkFloat32 trace = pivotB(0, 0) + pivotB(1, 1) + pivotB(2, 2);
	const hkFloat32 half = hkFloat32(0.5f);
	__declspec(align(16)) hkFloat32 v[4];
	if (trace > hkFloat32(0))
	{
		hkFloat32 s = hkMath::sqrt(trace + hkFloat32(1));
		hkFloat32 t = half / s;
		v[0] = (pivotB(2, 1) - pivotB(1, 2)) * t;
		v[1] = (pivotB(0, 2) - pivotB(2, 0)) * t;
		v[2] = (pivotB(1, 0) - pivotB(0, 1)) * t;
		v[3] = half * s;
	}
	else
	{
		const int next[] = {1, 2, 0};
		if (pivotB(1, 1) > pivotB(0, 0)) i = 1;
		if (pivotB(2, 2) > pivotElement(pivotB, i, i)) i = 2;
		int j = next[i];
		int k = next[j];
		hkFloat32 s = hkMath::sqrt(pivotElement(pivotB, i, i) - (pivotB(j, j) + pivotB(k, k)) + hkFloat32(1));
		hkFloat32 t = half / s;
		v[i] = half * s;
		v[3] = (pivotB(k, j) - pivotB(j, k)) * t;
		v[j] = (pivotElement(pivotB, j, i) + pivotElement(pivotB, i, j)) * t;
		v[k] = (pivotElement(pivotB, k, i) + pivotElement(pivotB, i, k)) * t;
	}
	outB.m_vec.load<4>(v);
	outB.normalize<HK_ACC_MID, HK_SQRT_IGNORE>();
}

// name inferred
class hkpStableAngularSchema : public hkpJacobianSchema
{
public:
	hkVector4f m_params;                    // header, tau / dt, maximum impulse
	hkQuaternionf m_pivotA;                 // 0x10
	hkQuaternionf m_pivotB;                 // 0x20
	hkVector4f m_comA_virtMassFactor;       // 0x30
	hkVector4f m_comB;                      // 0x40
	hkQuaternionf m_coreFromWorldA;         // 0x50
	hkQuaternionf m_coreFromWorldB;         // 0x60

	__forceinline void init()
	{
		*reinterpret_cast<hkFloat32*>(this) += 1.192092896e-07f;
		*reinterpret_cast<hkUint8*>(this) = SCHEMA_TYPE_STABLE_ANGULAR;
	}

	__forceinline void setConstants(hkSimdFloat32Parameter tauDivDt, hkSimdFloat32Parameter maxImpulse)
	{
		m_params.set(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), tauDivDt, maxImpulse, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	}
};

class hkpDeformableLinSchema : public hkpJacobianSchema
{
public:
	hkVector4f m_yieldStrengthDiag;             // 0x00, header in the first float
	hkVector4f m_yieldStrengthOffDiag;          // 0x10
	hkVector4f m_ultimateStrengthDiag;          // 0x20, w: tau
	hkVector4f m_ultimateStrengthOffDiag;       // 0x30, w: tau / dt
	hkVector4f m_pivotA;                        // 0x40, w: length
	hkVector4f m_pivotB;                        // 0x50, w: length
	hkVector4f m_offsetA;                       // 0x60, w: length of the whole offset
	hkVector4f m_offsetB;                       // 0x70, w: maximum length of the offset
	hkVector4f m_comA;                          // 0x80
	hkVector4f m_comB;                          // 0x90
	hkQuaternionf m_coreFromWorldA;             // 0xa0
	hkQuaternionf m_coreFromWorldB;             // 0xb0

	__forceinline void init()
	{
		*reinterpret_cast<hkFloat32*>(this) += 1.192092896e-07f;
		*reinterpret_cast<hkUint8*>(this) = SCHEMA_TYPE_DEFORMABLE_LIN;
	}

	__forceinline void setConstants(hkSimdFloat32Parameter tauDivDt, hkSimdFloat32Parameter tau, hkSimdFloat32Parameter offsetLength, hkSimdFloat32Parameter maxOffsetLength)
	{
		m_ultimateStrengthDiag.setW(tau);
		m_ultimateStrengthOffDiag.setW(tauDivDt);
		m_offsetA.setW(offsetLength);
		m_offsetB.setW(maxOffsetLength);
	}

	__forceinline void setOffsets(hkVector4fParameter offsetA, hkVector4fParameter offsetB)
	{
		m_offsetA = offsetA;
		m_offsetB = offsetB;
	}

	// src: PC_PDB_2019 0x1419df1e0
	__forceinline void setPivots(hkVector4fParameter vArmA, hkVector4fParameter vArmB)
	{
		m_pivotA.setXYZ_W(vArmA, vArmA.length<3>());
		m_pivotB.setXYZ_W(vArmB, vArmB.length<3>());
	}

	__forceinline void setStrength(hkSimdFloat32Parameter dt, const hkSymmetricMatrix3f& yieldStrength, const hkSymmetricMatrix3f& ultimateStrength)
	{
		hkSymmetricMatrix3f maxImpulse;
		maxImpulse.setMul(dt, yieldStrength);
		m_yieldStrengthDiag = maxImpulse.m_diag;
		m_yieldStrengthOffDiag = maxImpulse.m_offDiag;
		maxImpulse.setMul(dt, ultimateStrength);
		m_ultimateStrengthDiag = maxImpulse.m_diag;
		m_ultimateStrengthOffDiag = maxImpulse.m_offDiag;
	}
};

class hkpDeformableAngSchema : public hkpJacobianSchema
{
public:
	hkVector4f m_yieldStrengthDiag;             // 0x00, header in the first float, w: tau
	hkVector4f m_yieldStrengthOffDiag;          // 0x10, w: tau / dt
	hkVector4f m_ultimateStrengthDiag;          // 0x20, w: cosine of the offset angle
	hkVector4f m_ultimateStrengthOffDiag;       // 0x30, w: cosine of the maximum offset angle
	hkQuaternionf m_pivotA;                     // 0x40
	hkQuaternionf m_pivotB;                     // 0x50
	hkQuaternionf m_offsetA;                    // 0x60
	hkQuaternionf m_offsetB;                    // 0x70
	hkVector4f m_comA;                          // 0x80
	hkVector4f m_comB;                          // 0x90
	hkQuaternionf m_coreFromWorldA;             // 0xa0
	hkQuaternionf m_coreFromWorldB;             // 0xb0

	__forceinline void init()
	{
		*reinterpret_cast<hkFloat32*>(this) += 1.192092896e-07f;
		*reinterpret_cast<hkUint8*>(this) = SCHEMA_TYPE_DEFORMABLE_ANG;
	}

	__forceinline void setConstants(hkSimdFloat32Parameter tauDivDt, hkSimdFloat32Parameter tau, hkSimdFloat32Parameter cosOffset, hkSimdFloat32Parameter cosMaxOffset)
	{
		m_yieldStrengthDiag.setW(tau);
		m_yieldStrengthOffDiag.setW(tauDivDt);
		m_ultimateStrengthDiag.setW(cosOffset);
		m_ultimateStrengthOffDiag.setW(cosMaxOffset);
	}

	__forceinline void setOffsets(hkQuaternionfParameter offsetA, hkQuaternionfParameter offsetB)
	{
		m_offsetA = offsetA;
		m_offsetB = offsetB;
	}

	// src: PC_PDB_2019 0x1419dee60
	__forceinline void setPivots(const hkRotationf& pivotA, const hkRotationf& pivotB)
	{
		setLocalPivots(pivotA, pivotB, m_pivotA, m_pivotB);
	}

	__forceinline void setStrength(hkSimdFloat32Parameter dt, const hkSymmetricMatrix3f& yieldStrength, const hkSymmetricMatrix3f& ultimateStrength)
	{
		hkSymmetricMatrix3f maxImpulse;
		maxImpulse.setMul(dt, yieldStrength);
		m_yieldStrengthDiag = maxImpulse.m_diag;
		m_yieldStrengthOffDiag = maxImpulse.m_offDiag;
		maxImpulse.setMul(dt, ultimateStrength);
		m_ultimateStrengthDiag = maxImpulse.m_diag;
		m_ultimateStrengthOffDiag = maxImpulse.m_offDiag;
	}
};

static_assert(sizeof(hkpJacobianNopSchema) == 0x10, "nop schema");
static_assert(sizeof(hkpJacobian1dBilateralUserTauSchema) == 0x40, "user tau schema");
static_assert(sizeof(hkpJacobian1dFrictionSchema) == 0x40, "friction schema");
static_assert(sizeof(hkpJacobian1dPulleySchema) == 0x40, "pulley schema");
static_assert(sizeof(hkpJacobian1dAngularLimitsSchema) == 0x30, "angular limits schema");
static_assert(sizeof(hkpJacobian1dAngularFrictionSchema) == 0x30, "angular friction schema");
static_assert(sizeof(hkpJacobian1dAngularMotorSchema) == 0x40, "angular motor schema");
static_assert(sizeof(hknpStableBallSocketSchema) == 0x80, "stable ball socket schema");
static_assert(sizeof(hkpStableStiffSpringSchema) == 0x70, "stiff spring schema");
static_assert(sizeof(hkpStableAngularSchema) == 0x70, "stable angular schema");
static_assert(sizeof(hkpDeformableLinSchema) == 0xc0, "deformable linear schema");
static_assert(sizeof(hkpDeformableAngSchema) == 0xc0, "deformable angular schema");

// ---------------------------------------------------------------- builder parameters
// The names of the members are inferred.

class hkp1dLinearBilateralConstraintInfo
{
public:
	hkVector4f m_pivotA;
	hkVector4f m_pivotB;
	hkVector4f m_constrainedDofW;
};

class hkp1dLinearBilateralUserTauConstraintInfo : public hkp1dLinearBilateralConstraintInfo
{
public:
	hkPadSpu<hkFloat32> m_tau;
	hkPadSpu<hkFloat32> m_damping;
};

// name inferred
class hkp1dLinearLimitInfo : public hkp1dLinearBilateralConstraintInfo
{
public:
	hkPadSpu<hkFloat32> m_min;
	hkPadSpu<hkFloat32> m_max;
};

class hkp1dAngularBilateralConstraintInfo
{
public:
	hkVector4f m_constrainedDofW;
	hkVector4f m_zeroErrorAxisInAW;
	hkVector4f m_perpToAngularMeasurementAxisInBW;
};

class hkp1dLinearFrictionInfo
{
public:
	hkVector4f m_pivot;
	hkVector4f m_constrainedDofW;
	hkPadSpu<hkFloat32> m_maxFrictionForce;                 // 0x20
	hkPadSpu<const hkpSolverResults*> m_lastSolverResults;  // 0x28
};

struct AngularFrictionInfo
{
	hkPadSpu<const hkVector4f*> m_constrainedDofs;          // 0x00
	hkPadSpu<const hkpSolverResults*> m_lastSolverResults;  // 0x08
	hkPadSpu<hkFloat32> m_maxFrictionTorque;                // 0x10
	hkInt32 m_numFriction;                                  // 0x14
};

struct AngularLimitInfo
{
	hkVector4f m_constrainedDofW;
	hkFloat32 m_min;              // 0x10
	hkFloat32 m_max;              // 0x14
	hkPadSpu<hkFloat32> m_computedAngle;    // 0x18
	hkFloat32 m_tau;              // 0x1c
};

struct hkpPulleyConstraintInfo
{
	hkVector4f m_positionA;
	hkVector4f m_positionB;
	hkVector4f m_pulleyPivotA;
	hkVector4f m_pulleyPivotB;
	hkPadSpu<hkFloat32> m_ropeLength;       // 0x40
	hkPadSpu<hkFloat32> m_leverageOnBodyB;  // 0x44
};

// The first field represents the effective mass in hkp1dBilateralConstraintStatus.
struct hkpConstraintMotorInput
{
	__forceinline hkpConstraintMotorInput() {}

	hkFloat32 m_virtMass;                                        // 0x00
	hkPadSpu<const hkpConstraintQueryStepInfo*> m_stepInfo;         // 0x08
	hkpSolverResults m_lastResults;                                 // 0x10
	hkPadSpu<hkFloat32> m_deltaTarget;                              // 0x18
	hkPadSpu<hkFloat32> m_positionError;                            // 0x1c
};

struct hkpConstraintMotorOutput
{
	hkPadSpu<hkFloat32> m_targetVelocity;
	hkPadSpu<hkFloat32> m_targetPosition;
	hkPadSpu<hkFloat32> m_minForce;
	hkPadSpu<hkFloat32> m_maxForce;
	hkPadSpu<hkFloat32> m_tau;
	hkPadSpu<hkFloat32> m_damping;
};

// Functions of the neighbouring units, declared with C linkage: their plain names are the known ones.
extern "C" void hk1dLinearBilateralConstraintBuildJacobian(const hkp1dLinearBilateralConstraintInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
extern "C" void hk1dLinearBilateralConstraintUserTauBuildJacobian(const hkp1dLinearBilateralUserTauConstraintInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
extern "C" void hk1dLinearLimitBuildJacobian(const hkp1dLinearLimitInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
extern "C" void hk1dAngularBilateralConstraintBuildJacobian(const hkp1dAngularBilateralConstraintInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
extern "C" void hk1dLinearVelocityMotorBeginJacobian(const hkVector4f& constrainedDofW, const hkVector4f& pivot, const hkpConstraintQueryIn& in, hkp1Lin2AngJacobian* jac, hkpConstraintMotorInput& motorInput);
extern "C" void hk1dLinearVelocityMotorCommitJacobian(const hkpConstraintMotorOutput& motorOutput, const hkpConstraintQueryIn& in, hkp1Lin2AngJacobian* jac, hkpConstraintQueryOut& out);
extern "C" void hkCalcMotorData(const hkpConstraintMotor* motor, const hkpConstraintMotorInput& motorInput, hkpConstraintMotorOutput& motorOutput);

namespace NpJacobianBuilder
{
	// src: 0x1419d7b40 (name inferred)
	// Placeholder row for a constraint that is switched off: keeps the solver results in step.
	__forceinline void buildNopSchema(int numSolverResults, hkpConstraintQueryOut& out)
	{
		hkpJacobianNopSchema* schema = reinterpret_cast<hkpJacobianNopSchema*>(out.m_jacobianSchemas.val());
		schema->initNop(numSolverResults);
		out.m_jacobianSchemas = schema + 1;
	}

	// src: 0x1419d7e00 (name inferred)
	__forceinline void setWorldFromAtom(const hkTransformf& atomTransform, const hkTransformf& worldFromBody, hkTransformf& baseOut)
	{
		hkVector4Util::rotatePoints(worldFromBody.getRotation(), &atomTransform.getColumn(0), 4, &baseOut.getColumn(0));
		baseOut.getTranslation().add(worldFromBody.getTranslation());
	}

	// src: 0x1419d7e70 (name inferred)
	__forceinline void setLocalTransformsFromAtom(const hkpSetLocalTransformsConstraintAtom& atom, const hkpConstraintQueryIn& in, hkTransformf& baseA, hkTransformf& baseB)
	{
		setWorldFromAtom(atom.m_transformA, *in.m_transformA, baseA);
		setWorldFromAtom(atom.m_transformB, *in.m_transformB, baseB);
	}

	// src: 0x1419d7f70 (name inferred)
	__forceinline void setLocalTranslationsFromAtom(const hkpSetLocalTranslationsConstraintAtom& atom, const hkpConstraintQueryIn& in, hkTransformf& baseA, hkTransformf& baseB)
	{
		baseA.getTranslation()._setTransformedPos(*in.m_transformA, atom.m_translationA);
		baseB.getTranslation()._setTransformedPos(*in.m_transformB, atom.m_translationB);
	}

	// src: 0x1419d7fe0 (name inferred)
	__forceinline void setLocalRotationsFromAtom(const hkpSetLocalRotationsConstraintAtom& atom, const hkpConstraintQueryIn& in, hkRotationf& baseA, hkRotationf& baseB)
	{
		hkVector4Util::rotatePoints(in.m_transformA->getRotation(), &atom.m_rotationA.getColumn(0), 4, &baseA.getColumn(0));
		hkVector4Util::rotatePoints(in.m_transformB->getRotation(), &atom.m_rotationB.getColumn(0), 4, &baseB.getColumn(0));
	}

	// src: PC_PDB_2019 0x1419d80a0
	__forceinline void buildJacobianFromLinAtom(const hkpLinConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		hkp1dLinearBilateralConstraintInfo info;
		info.m_pivotA = baseA.getTranslation();
		info.m_pivotB = baseB.getTranslation();
		info.m_constrainedDofW = baseB.getColumn(atom.m_axisIndex);
		hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
	}

	// src: 0x1419d80f0 (name inferred)
	__forceinline void buildJacobianFromLinSoftAtom(const hkpLinSoftConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		hkp1dLinearBilateralUserTauConstraintInfo info;
		info.m_pivotA = baseA.getTranslation();
		info.m_pivotB = baseB.getTranslation();
		info.m_constrainedDofW = baseB.getColumn(atom.m_axisIndex);
		info.m_tau = atom.m_tau;
		info.m_damping = atom.m_damping;
		hk1dLinearBilateralConstraintUserTauBuildJacobian(info, in, out);
	}

	// src: 0x1419d8780 (name inferred)
	__forceinline void buildJacobianFromLinLimitAtom(const hkpLinLimitConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		hkp1dLinearLimitInfo info;
		info.m_pivotA = baseA.getTranslation();
		info.m_pivotB = baseB.getTranslation();
		info.m_min = atom.m_min;
		info.m_max = atom.m_max;
		info.m_constrainedDofW = baseB.getColumn(atom.m_axisIndex);
		hk1dLinearLimitBuildJacobian(info, in, out);
	}

}

namespace NpJacobianBuilder
{
	// src: 0x1419db3b0 (name inferred)
	__forceinline void buildJacobianFromBridgeAtom(const hknpBridgeConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		atom.m_constraintData->buildJacobian(in, out);
	}
}

// src: PC_PDB_2019 0x1419de580
static __forceinline void hkInternalConstraintUtils_computeInertiaScaleFactors(
    const hkVector4f& invInertiaA, const hkVector4f& invInertiaB, const hkSimdFloat32& armLenA,
    const hkSimdFloat32& armLenB, const hkSimdFloat32& scaleFactor, hkSimdFloat32& fOutA, hkSimdFloat32& fOutB) {
  const hkSimdFloat32 maxInvInertiaA = invInertiaA.horizontalMax<3>();
  const hkSimdFloat32 maxInvInertiaB = invInertiaB.horizontalMax<3>();
  hkSimdFloat32 fA = maxInvInertiaA * armLenA * scaleFactor;
  hkSimdFloat32 fB = maxInvInertiaB * armLenB * scaleFactor;

  const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  hkVector4fComparison cmpA = fA.greater(eps);
  hkVector4fComparison cmpB = fB.greater(eps);
  fA.setDiv(invInertiaA.getComponent<3>(), fA);
  fB.setDiv(invInertiaB.getComponent<3>(), fB);

  const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  fA.setSelect(cmpA, fA, one);
  fB.setSelect(cmpB, fB, one);
  fA.setMin(fA, one);
  fB.setMin(fB, one);
  fOutA = armLenA * fA;
  fOutB = armLenB * fB;
}

// Q14: Keep the ball socket body visible so the caller can see which inputs it reads.
// Its symbol uses struct tags for the two query classes.
// src: PC_PDB_2019 0x1419d83b0 NpJacobianBuilder::buildSchemaFromBallSocketAtomNewPhysics
// @f4-second-body 0x1419d83b0
void NpJacobianBuilder_buildSchemaFromBallSocketAtomNewPhysics(const hkpBallSocketConstraintAtom& atom, const hkpConstraintQueryIn& in,
                   const hkTransformf& baseA, const hkTransformf& baseB, const hkVector4f& vLocalArmA,
                   const hkVector4f& vLocalArmB, const hkSimdFloat32& maxAngularImpulse,
                   const hkSimdFloat32& maxLinearImpulse, hkpConstraintQueryOut& out) {
  // The new schema occupies its own slot in the output stream.
  hknpStableBallSocketSchema* __restrict schema =
      reinterpret_cast<hknpStableBallSocketSchema*>(out.m_jacobianSchemas.val());
  schema->setArms(vLocalArmA, vLocalArmB);

  const hknpVelocityAccumulator* velA = static_cast<const hknpVelocityAccumulator*>(in.m_bodyA.val());
  const hknpVelocityAccumulator* velB = static_cast<const hknpVelocityAccumulator*>(in.m_bodyB.val());
  schema->m_comAinWorld = velA->getCenterOfMassInWorld();
  schema->m_comAinWorld(3) = in.m_virtMassFactor;
  schema->m_comBinWorld = velB->getCenterOfMassInWorld();
  schema->m_coreQworldA = velA->m_coreQworld;
  schema->m_coreQworldB = velB->m_coreQworld;

  const hkSimdFloat32 armLenB = schema->getArmLengthB();
  const float stabilization = atom.m_inertiaStabilizationFactor;
  hkSimdFloat32 armA, armB;
  hkInternalConstraintUtils_computeInertiaScaleFactors(velA->m_invMasses, velB->m_invMasses,
                                                       schema->getArmLengthA(), armLenB,
                                                       hkSimdFloat32::fromFloat(stabilization), armA, armB);

  hkSimdFloat32 erp =
      hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime.val()) * hkSimdFloat32::fromFloat(in.m_tau.val());
  hkSimdFloat32 breachImpulse = hkSimdFloat32::fromFloat(atom.m_breachImpulse);
  // Preserve the unlimited impulse sentinel when squaring would overflow.
  hkSimdFloat32 squared;
  const hkVector4fComparison large = breachImpulse.greaterEqual(hkSimdFloat32::fromFloat(1.8446726e19f));
  squared.setSelect(large, breachImpulse, breachImpulse * breachImpulse);

  hkVector4fComparison cmpmi;
  cmpmi.set(static_cast<hkVector4ComparisonMask::Mask>(hkVector4ComparisonMask::MASK_XYZW *
                                                       static_cast<int>(bool(atom.m_enableLinearImpulseLimit))));
  hkSimdFloat32 maxLinImpulse;
  maxLinImpulse.setSelect(cmpmi, maxLinearImpulse, hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

  schema->m_data0.setAll(squared);
  schema->m_data0.setComponent<2>(maxLinImpulse);
  schema->m_data1.set(erp, maxLinearImpulse, armA, armB);

  // Bias the header before packing the ball-and-socket type into its low byte.
  schema->m_data0(0) += FLT_EPSILON;
  *reinterpret_cast<hkUint8*>(schema) = 0x11;
  // Q14: Advance the ball socket cursor through the wrapper reference.
  out.m_jacobianSchemas.ref() = reinterpret_cast<hkpJacobianSchema*>(schema + 1);
}

// src: PC_PDB_2019 0x1419deb40
// Direction and length of both local arms; a zero arm gets the x axis.
__forceinline void hkpStableStiffSpringSchema::setArms(hkVector4fParameter vArmA, hkVector4fParameter vArmB)
{
	const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
	const hkVector4f unitX = hkVector4f::getConstant<HK_QUADREAL_1000>();

	const hkSimdFloat32 lenA = vArmA.length<3>();
	const hkSimdFloat32 lenB = vArmB.length<3>();
	const hkVector4fComparison okA = lenA.greater(eps);
	const hkVector4fComparison okB = lenB.greater(eps);

	const hkSimdFloat32 invLenA = lenA.reciprocal();
	const hkSimdFloat32 invLenB = lenB.reciprocal();
	hkVector4f dirA; dirA.setMul(vArmA, invLenA);
	hkVector4f dirB; dirB.setMul(vArmB, invLenB);
	dirA.setSelect(okA, dirA, unitX);
	dirB.setSelect(okB, dirB, unitX);
	m_directionLengthA.setXYZ_W(dirA, lenA);
	m_directionLengthB.setXYZ_W(dirB, lenB);
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419d7ba0
	__forceinline void buildJacobianFromStiffSpringAtom(const hkpStiffSpringConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB,
		const hkVector4f& vLocalArmA, const hkVector4f& vLocalArmB, const hkSimdFloat32& maxAngularImpulse, const hkSimdFloat32& maxLinearImpulse, hkpConstraintQueryOut& out)
	{
		hkpStableStiffSpringSchema* schema = reinterpret_cast<hkpStableStiffSpringSchema*>(out.m_jacobianSchemas.val());
		schema->setArms(vLocalArmA, vLocalArmB);

		const hkpVelocityAccumulator* mA = in.m_bodyA;
		const hkpVelocityAccumulator* mB = in.m_bodyB;
		schema->m_comA_virtMassFactor = mA->getCenterOfMassInWorld();
		schema->m_comB = mB->getCenterOfMassInWorld();
		schema->m_coreFromWorldA = static_cast<const hknpVelocityAccumulator*>(mA)->m_coreQworld;
		schema->m_coreFromWorldB = static_cast<const hknpVelocityAccumulator*>(mB)->m_coreQworld;
		schema->m_comA_virtMassFactor(3) = in.m_virtMassFactor;

		schema->m_params.setW(hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime) * hkSimdFloat32::fromFloat(in.m_tau));
		schema->setSpringLengths(hkSimdFloat32::fromFloat(atom.m_length), hkSimdFloat32::fromFloat(atom.m_maxLength));

		schema->init();
		out.m_jacobianSchemas = schema + 1;
	}
}

namespace hkJacobianBuilder
{
	// src: 0x1419dde40 (name inferred)
	// Angular row: both bodies turn about the same axis.
	__forceinline void buildAngularJacobian(const hkpVelocityAccumulator* mA, const hkpVelocityAccumulator* mB, const hkVector4f& constrainedDofW, hkFloat32 virtMassFactor, hkp2AngJacobian* jac)
	{
		hkVector4f dofB; dofB.setNeg<4>(constrainedDofW);
		jac->m_angular->_setRotatedDir(mA->getCoreFromWorldMatrix(), constrainedDofW);
		jac->getAngular<1>()._setRotatedDir(mB->getCoreFromWorldMatrix(), dofB);

		const hkSimdFloat32 invMass = jac->getAngularDiag(*mA, *mB);
		hkSimdFloat32 effMass = hkSimdFloat32::fromFloat(virtMassFactor);
		effMass.div<HK_ACC_MID, HK_DIV_IGNORE>(invMass);
		jac->setEffMass(effMass);
	}
}

namespace NpJacobianBuilder
{
	// src: 0x1419d7a40 (name inferred)
	__forceinline void _1dAngularVelocityMotorBeginJacobian(const hkVector4f& constrainedDofW, const hkpConstraintQueryIn& in, hkp2AngJacobian* jac, hkpConstraintMotorInput& motorIn)
	{
		hkJacobianBuilder::buildAngularJacobian(in.m_bodyA, in.m_bodyB, constrainedDofW, 1.0f, jac);
		motorIn.m_virtMass = jac->m_angular[0](3);
	}
}

namespace hkJacobianBuilder
{
	// src: 0x1419dd6d0 (name inferred)
	// Inverse of the effective mass of a row that is given by its vectors; the length of the linear part is one.
	__forceinline const hkSimdFloat32 computeRowDiag(const hkVector4f& linear0, const hkVector4f& angular0, const hkVector4f& angular1,
		const hkpVelocityAccumulator* const& mA, const hkpVelocityAccumulator* const& mB)
	{
		hkVector4f diagA; diagA.setMul(angular0, angular0);
		diagA.mul(mA->m_invMasses);
		hkVector4f diagB; diagB.setMul(angular1, angular1);
		diagB.mul(mB->m_invMasses);
		hkVector4f linear; linear.setAdd(mA->m_invMasses, mB->m_invMasses);
		linear.setMax(linear, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
		hkVector4f diag; diag.setAdd(diagA, diagB);
		diag.setW(linear);
		return diag.horizontalAdd<4>();
	}

	// src: PC_PDB_2019 0x1419de280
	// Linear row with the same pivot on both bodies.
	__forceinline void buildLinearJacobian(const hkpVelocityAccumulator* mA, const hkpVelocityAccumulator* mB, const hkVector4f& pos, const hkVector4f& direction, hkFloat32 virtMassFactor, hkp1Lin2AngJacobian* jac)
	{
		jac->m_linear0 = direction;
		hkVector4f posMinusMassA; posMinusMassA.setSub(pos, mA->getCenterOfMassInWorld());
		hkVector4f crossA; crossA.setCross(posMinusMassA, direction);
		hkVector4f posMinusMassB; posMinusMassB.setSub(pos, mB->getCenterOfMassInWorld());
		hkVector4f crossB; crossB.setCross(direction, posMinusMassB);
		jac->m_angular->_setRotatedDir(mA->getCoreFromWorldMatrix(), crossA);
		jac->m_angular[1]._setRotatedDir(mB->getCoreFromWorldMatrix(), crossB);

		const hkSimdFloat32 invMass = computeRowDiag(jac->m_linear0, jac->getAngular<0>(), jac->getAngular<1>(), mA, mB);
		jac->setUserValue(invMass);
		hkSimdFloat32 effMass; effMass.setFromFloat(virtMassFactor);
		effMass.div<HK_ACC_MID, HK_DIV_IGNORE>(invMass);
		jac->setEffMass(effMass);
	}
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419dd520
	template <typename ConstraintQueryIn>
	__forceinline void _1dLinearFrictionBuildJacobian(const hkp1dLinearFrictionInfo& info, const ConstraintQueryIn& in, hkpConstraintQueryOut& out)
	{
		const hkpVelocityAccumulator* mA = in.m_bodyA;
		const hkpVelocityAccumulator* mB = in.m_bodyB;
		hkp1Lin2AngJacobian* jac = reinterpret_cast<hkp1Lin2AngJacobian*>(out.m_jacobianSchemas.val());
		hkJacobianBuilder::buildLinearJacobian(mA, mB, info.m_pivot, info.m_constrainedDofW, in.m_virtMassFactor, jac);

		// Q14: Bind the previous friction results before reading the scalar.
		const hkpSolverResults* lastResults = info.m_lastSolverResults;
		const hkSimdFloat32 rhs = hkSimdFloat32::fromFloat(lastResults->m_internalSolverData);
		jac->setRHS(rhs * hkSimdFloat32::fromFloat(in.m_rhsFactor));

		hkpJacobian1dFrictionSchema* schema = reinterpret_cast<hkpJacobian1dFrictionSchema*>(out.m_jacobianSchemas.val());
		out.m_jacobianSchemas = schema + 1;
		schema->init1dFriction(info.m_maxFrictionForce * in.m_microStepDeltaTime);
	}

	// src: PC_PDB_2019 0x1419dbeb0
	template <typename ConstraintQueryIn>
	__forceinline void buildJacobianFromLinFrictionAtom(const hkpLinFrictionConstraintAtom* atom, const ConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		if (atom->m_isEnabled && atom->m_maxFrictionForce > 0.0f)
		{
			hkp1dLinearFrictionInfo info;
			info.m_pivot = baseA.getTranslation();
			info.m_constrainedDofW = baseB.getColumn(atom->m_frictionAxis);
			info.m_maxFrictionForce = atom->m_maxFrictionForce;
			info.m_lastSolverResults = reinterpret_cast<const hkpSolverResults*>(out.m_constraintRuntime.val());
			_1dLinearFrictionBuildJacobian(info, in, out);
		}
		else
		{
			buildNopSchema(atom->numSolverResults(), out);
		}
	}
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419dc0d0
	template <typename ConstraintQueryIn>
	__forceinline void buildJacobianFromLinMotorAtom(const hkpLinMotorConstraintAtom* atom, const ConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		if (atom->m_isEnabled && atom->m_motor)
		{
			const hkpConstraintMotor* motor = atom->m_motor;
			hkBool* initialized = reinterpret_cast<hkBool*>(hkAddByteOffset(out.m_constraintRuntime.val(), atom->m_initializedOffset));
			hkFloat32* previousTargetPosition = reinterpret_cast<hkFloat32*>(hkAddByteOffset(out.m_constraintRuntime.val(), atom->m_previousTargetPositionOffset));
			if (!*initialized)
			{
				*previousTargetPosition = atom->m_targetPosition;
			}

			hkpJacobian1dLinearMotorSchema* schema = reinterpret_cast<hkpJacobian1dLinearMotorSchema*>(out.m_jacobianSchemas.val());
			hkp1Lin2AngJacobian* jac = &schema->m_jacobian;
			hkpConstraintMotorInput motorIn;
			hk1dLinearVelocityMotorBeginJacobian(baseB.getColumn(atom->m_motorAxis), baseA.getTranslation(), in, jac, motorIn);

			const hkpSolverResults* lastResults = reinterpret_cast<const hkpSolverResults*>(out.m_constraintRuntime.val());
			motorIn.m_stepInfo = &in;
			motorIn.m_lastResults = *lastResults;
			motorIn.m_deltaTarget = atom->m_targetPosition - *previousTargetPosition;
			hkVector4f relativePosition; relativePosition.setSub(baseA.getTranslation(), baseB.getTranslation());
			motorIn.m_positionError = *previousTargetPosition - relativePosition.dot<3>(baseB.getColumn(atom->m_motorAxis)).getReal();

			hkpConstraintMotorOutput motorOut;
			hkCalcMotorData(motor, motorIn, motorOut);
			hk1dLinearVelocityMotorCommitJacobian(motorOut, in, jac, out);

			if (atom->m_targetPosition != *previousTargetPosition || !*initialized)
			{
				*previousTargetPosition = atom->m_targetPosition;
				*initialized = true;
			}
		}
		else
		{
			buildNopSchema(atom->numSolverResults(), out);
		}
	}
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419d87e0
	__forceinline void buildJacobianFrom2dAngAtom(const hkp2dAngConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		const hkVector4f& freeAxisInA = baseA.getColumn(atom.m_freeRotationAxis);
		const int perpOffset1 = modulo3Table[atom.m_freeRotationAxis + 1];
		const int perpOffset2 = modulo3Table[atom.m_freeRotationAxis + 2];

		hkp1dAngularBilateralConstraintInfo info;
		info.m_constrainedDofW = freeAxisInA;
		info.m_perpToAngularMeasurementAxisInBW = *hkAddByteOffsetConst(&baseB.getColumn(0), perpOffset1);
		info.m_zeroErrorAxisInAW = *hkAddByteOffsetConst(&baseB.getColumn(0), perpOffset2);
		hk1dAngularBilateralConstraintBuildJacobian(info, in, out);

		info.m_perpToAngularMeasurementAxisInBW = *hkAddByteOffsetConst(&baseB.getColumn(0), perpOffset2);
		info.m_zeroErrorAxisInAW.setNeg<4>(*hkAddByteOffsetConst(&baseB.getColumn(0), perpOffset1));
		hk1dAngularBilateralConstraintBuildJacobian(info, in, out);
	}

	// src: 0x1419d8890 (name inferred)
	__forceinline void buildJacobianFromAngAtom(const hkpAngConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		if (atom.m_numConstrainedAxes != 2)
		{
			for (int axis = atom.m_firstConstrainedAxis; axis < atom.m_firstConstrainedAxis + atom.m_numConstrainedAxes; axis++)
			{
				hkp1dAngularBilateralConstraintInfo info;
				info.m_zeroErrorAxisInAW = *hkAddByteOffsetConst(&baseA.getColumn(0), modulo3Table[axis]);
				info.m_constrainedDofW = *hkAddByteOffsetConst(&baseA.getColumn(0), modulo3Table[axis + 1]);
				info.m_perpToAngularMeasurementAxisInBW = *hkAddByteOffsetConst(&baseB.getColumn(0), modulo3Table[axis + 2]);
				hk1dAngularBilateralConstraintBuildJacobian(info, in, out);
			}
		}
		else
		{
			hkp2dAngConstraintAtom atom2d;
			// a column takes 16 bytes: this turns its offset back into its number
			atom2d.m_freeRotationAxis = hkUint8(modulo3Table[atom.m_firstConstrainedAxis + 2] >> 4);
			buildJacobianFrom2dAngAtom(atom2d, in, baseA, baseB, out);
		}
	}
}

// src: PC_PDB_2019 0x1419322e0
// Angle of body A about the twist axis, relative to body B. The twist axis lies halfway between the axes of the two bodies.
__forceinline void hkInternalConstraintUtils_inlineCalcRelativeAngle(const hkVector4f& twistAxisInA, const hkVector4f& twistAxisInB, const hkVector4f& refAxisInA, const hkVector4f& refAxisInB, hkVector4f& twistAxisOut, hkPadSpu<hkFloat32>& angleOut, hkPadSpu<hkFloat32>& cosHalfConeAngleOut)
{
	hkVector4f constraintBase[3];
	hkVector4f twistAxis; twistAxis.setAdd(twistAxisInA, twistAxisInB);
	const hkSimdFloat32 length = twistAxis.length<3>();
	hkSimdFloat32 minLength; minLength.setFromFloat(1e-16f);
	if (length > minLength)
	{
		(length * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).store<1>(&cosHalfConeAngleOut.ref());
		hkSimdFloat32 invLength; invLength.setReciprocal(length);
		twistAxis.mul(invLength);
	}
	else
	{
		cosHalfConeAngleOut = 0.0f;
		twistAxis = twistAxisInB;
	}

	// Q14: Keep all three basis stores from the twist and ragdoll calculations.
	constraintBase[0] = twistAxis;
	constraintBase[1].setCross(twistAxis, refAxisInB);
	constraintBase[2].setCross(constraintBase[1], twistAxis);
	const hkSimdFloat32 sinAngle = refAxisInA.dot<3>(constraintBase[1]);
	const hkSimdFloat32 cosAngle = refAxisInA.dot<3>(constraintBase[2]);
	hkVector4Util::atan2(sinAngle, cosAngle).store<1>(&angleOut.ref());
	twistAxisOut = twistAxis;
}

namespace NpJacobianBuilder
{
	// src: 0x1419dd8a0 (name inferred)
	// Row that keeps an angle between two limits.
	__forceinline void _1dAngularLimitBuildJacobian(const AngularLimitInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
	{
		const hkFloat32 tau = info.m_tau;
		hkpJacobian1dAngularLimitsSchema* schema = reinterpret_cast<hkpJacobian1dAngularLimitsSchema*>(out.m_jacobianSchemas.val());
		hkp2AngJacobian* jac = &schema->m_jacobian;
		hkJacobianBuilder::buildAngularJacobian(in.m_bodyA, in.m_bodyB, info.m_constrainedDofW, tau, jac);

		// Q14: Read the computed angle and inverse step before the bounds.
		const hkFloat32 angle = info.m_computedAngle;
		const hkFloat32 rhsFactor = -in.m_subStepInvDeltaTime;
		hkFloat32 min = info.m_min;
		hkFloat32 max = info.m_max;
		jac->setAngularRhs(angle, rhsFactor);
		out.m_jacobianSchemas = schema + 1;
		// Q14: Scale the lower bound in place before the upper bound.
		min *= rhsFactor;
		max *= rhsFactor;
		schema->init1dAngularLimits(min * tau, max * tau, tau);
	}

	// src: PC_PDB_2019 0x1419d8e80
	// Angle about one axis of body A, counted in full turns from the angle of the last step.
	__forceinline hkResult buildJacobianFromAngLimitAtom(const hkpAngLimitConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, AngularLimitInfo& info, hkpConstraintQueryOut* out)
	{
		if (atom.m_isEnabled)
		{
			const int limitAxis = atom.m_limitAxis;
			const int perpOffset1 = modulo3Table[atom.m_limitAxis + 1];
			const int perpOffset2 = modulo3Table[atom.m_limitAxis + 2];

			info.m_tau = in.m_tau * atom.m_angularLimitsTauFactor;
			// Q14: Fetch the constrained axis at the point of use.
			info.m_constrainedDofW = baseA.getColumn(limitAxis);

			const hkVector4f perpAxisInA = *hkAddByteOffsetConst(&baseA.getColumn(0), perpOffset1);
			const hkVector4f perpAxisInB = *hkAddByteOffsetConst(&baseB.getColumn(0), perpOffset2);
			const hkVector4f limitAxisInB = baseB.getColumn(limitAxis);

			info.m_min = atom.m_minAngle;
			info.m_max = atom.m_maxAngle;

			const hkSimdFloat32 sinAngle = perpAxisInB.dot<3>(perpAxisInA);
			hkVector4f zeroErrorAxis; zeroErrorAxis.setCross(perpAxisInB, limitAxisInB);
			// Q14: Set the limit cosine in place.
			hkSimdFloat32 cosAngle; cosAngle.setDot<3>(zeroErrorAxis, perpAxisInA);
			hkSimdFloat32 angle = hkVector4Util::atan2(sinAngle, cosAngle);

			// the solver stores the negative angle
			const hkSimdFloat32 previousAngle = hkSimdFloat32::fromFloat(reinterpret_cast<const hkpSolverResults*>(out->m_constraintRuntime.val())->m_internalSolverData * -1.0f);
			hkSimdFloat32 numTurns;
			hkVector4Util::toRange(angle - previousAngle, hkSimdFloat32::getConstant<HK_QUADREAL_PI>(), hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>(), numTurns);
			// Q14: Subtract full turns in place in both the angular limit and motor.
			angle.subMul(numTurns, hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>());
			angle.store<1>(&info.m_computedAngle.ref());
			return HK_SUCCESS;
		}
		return HK_FAILURE;
	}
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419d91f0
	__forceinline hkResult bulidJacobianFromTwistLimitAtom(const hkpTwistLimitConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, AngularLimitInfo& info, hkpConstraintQueryOut* out)
	{
		// Q14: Store the original twist axis before the normalized one as in case 15.
		info.m_constrainedDofW = baseA.getColumn(atom.m_twistAxis);	// replaced below by the axis halfway between the two bodies
		info.m_min = atom.m_minAngle;
		info.m_max = atom.m_maxAngle;
		hkPadSpu<hkFloat32> cosHalfConeAngle;
		hkInternalConstraintUtils_inlineCalcRelativeAngle(baseA.getColumn(atom.m_twistAxis), baseB.getColumn(atom.m_twistAxis), baseA.getColumn(atom.m_refAxis), baseB.getColumn(atom.m_refAxis), info.m_constrainedDofW, info.m_computedAngle, cosHalfConeAngle);
		// Q14: Copy the cosine to a scalar before computing the twist limit strength.
		const hkFloat32 cosHalfAngle = cosHalfConeAngle;
		const hkFloat32 tau = in.m_tau * atom.m_angularLimitsTauFactor * cosHalfAngle * cosHalfAngle;
		info.m_tau = tau;
		return HK_SUCCESS;
	}
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419d9530
	// Angle between an axis of body A and an axis of body B; the row turns about their cross product.
	__forceinline hkResult buildJacobianFromConeLimitAtom(const hkpConeLimitConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, AngularLimitInfo& info, hkpConstraintQueryOut* out)
	{
		const hkVector4f& twistAxisInA = baseA.getColumn(atom.m_twistAxisInA);
		const hkVector4f& refAxisInB = baseB.getColumn(atom.m_refAxisInB);

		hkVector4f constrainedDofW; constrainedDofW.setCross(twistAxisInA, refAxisInB);
		const hkSimdFloat32 lengthSquared = constrainedDofW.lengthSquared<3>();
		if (lengthSquared < hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
		{
			return HK_FAILURE;
		}

		const hkSimdFloat32 sinAngle = lengthSquared.sqrt<HK_ACC_MID, HK_SQRT_IGNORE>();
		const hkSimdFloat32 cosAngle = twistAxisInA.dot<3>(refAxisInB);
		hkSimdFloat32 angle = hkVector4Util::atan2(sinAngle, cosAngle);

		// measured from the perpendicular direction the angle runs the other way
		hkVector4fComparison zeroWhenPerpendicular;
		zeroWhenPerpendicular.set(atom.m_angleMeasurementMode ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);
		angle.setSelect(zeroWhenPerpendicular, hkSimdFloat32::getConstant<HK_QUADREAL_PI_HALF>() - angle, angle);
		hkSimdFloat32 sign; sign.setFlipSign(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), zeroWhenPerpendicular);

		info.m_tau = in.m_tau * atom.m_angularLimitsTauFactor;
		info.m_constrainedDofW.setMul(constrainedDofW, lengthSquared.sqrtInverse<HK_ACC_MID, HK_SQRT_IGNORE>());
		info.m_constrainedDofW.mul(sign);
		angle.store<1>(&info.m_computedAngle.ref());
		info.m_min = atom.m_minAngle;
		info.m_max = atom.m_maxAngle;
		return HK_SUCCESS;
	}

	// src: PC_PDB_2019 0x1419d9850
	// Same limit with an offset in the runtime that lets a violated limit return slowly.
	__forceinline hkResult buildJacobianFromStabilizedConeLimitAtom(const hkpConeLimitConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, AngularLimitInfo& info, hkpConstraintQueryOut* out)
	{
		const hkResult result = buildJacobianFromConeLimitAtom(atom, in, baseA, baseB, info, out);
		if (result == HK_SUCCESS && atom.m_memOffsetToAngleOffset > 1)
		{
			hkpConstraintRuntime* runtime = out->m_constraintRuntime;
			hkFloat32* angleOffsetInRuntime = reinterpret_cast<hkFloat32*>(hkAddByteOffset(runtime, atom.m_memOffsetToAngleOffset));

			hkFloat32 angleOffset = *angleOffsetInRuntime;
			hkFloat32 angle = info.m_computedAngle - angleOffset;
			const hkFloat32 previousAngle = -reinterpret_cast<const hkpSolverResults*>(runtime)->m_internalSolverData;
			const hkFloat32 correction = previousAngle - angle;

			const hkFloat32 minDecay = in.m_frameDeltaTime * 0.5f;
			const hkFloat32 decay = hkMath::max2(angleOffset * 0.05f, minDecay);
			angleOffset -= decay;
			angle += decay;

			if (-correction > (2.0f * decay + minDecay) * 0.5f && previousAngle != 0.0f)
			{
				angleOffset -= correction;
				angle += correction;
			}

			// Q14: Name the clamped cone offset before storing it.
			const hkFloat32 newAngleOffset = hkMath::max2(angleOffset, 1.192092896e-07f);
			*angleOffsetInRuntime = newAngleOffset;
			info.m_computedAngle = angle;
		}
		return result;
	}
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419dd2c0
	template <typename ConstraintQueryIn>
	__forceinline void _1dAngularFrictionBuildJacobian(const AngularFrictionInfo& info, const ConstraintQueryIn& in, hkpConstraintQueryOut& out)
	{
		const hkVector4f* constrainedDofs = info.m_constrainedDofs;
		const hkpSolverResults* lastSolverResults = info.m_lastSolverResults;
		hkpJacobian1dAngularFrictionSchema* schema = reinterpret_cast<hkpJacobian1dAngularFrictionSchema*>(out.m_jacobianSchemas.val());
		for (int i = 0; i < info.m_numFriction; i++)
		{
			// Q14: Take the angular friction row at the start of the schema.
			hkp2AngJacobian* jac = reinterpret_cast<hkp2AngJacobian*>(schema);
			hkJacobianBuilder::buildAngularJacobian(in.m_bodyA, in.m_bodyB, *constrainedDofs, 1.0f, jac);
			hkSimdFloat32 rhs; rhs.setFromFloat(lastSolverResults->m_internalSolverData);
			rhs.mul(hkSimdFloat32::fromFloat(in.m_rhsFactor));
			jac->setRHS(rhs);

			schema->init1dAngularFriction(info.m_maxFrictionTorque * in.m_microStepDeltaTime);
			schema->m_frictionIndex = i;

			schema++;
			constrainedDofs++;
			lastSolverResults += 2;
		}
		out.m_jacobianSchemas = schema;
	}

	// src: PC_PDB_2019 0x1419dc290
	template <typename ConstraintQueryIn>
	__forceinline void buildJacobianFromAngFrictionAtom(const hkpAngFrictionConstraintAtom& atom, const ConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut* out)
	{
		if (atom.m_isEnabled && atom.m_maxFrictionTorque != 0.0f)
		{
			AngularFrictionInfo info;
			info.m_constrainedDofs = &baseA.getColumn(atom.m_firstFrictionAxis);
			info.m_lastSolverResults = reinterpret_cast<const hkpSolverResults*>(out->m_constraintRuntime.val());
			info.m_maxFrictionTorque = atom.m_maxFrictionTorque;
			info.m_numFriction = atom.m_numFrictionAxes;
			_1dAngularFrictionBuildJacobian(info, in, *out);
		}
		else
		{
			buildNopSchema(atom.numSolverResults(), *out);
		}
	}
}

namespace NpJacobianBuilder
{
	// src: 0x1419dd9f0 (name inferred)
	__forceinline void _1dAngularVelocityMotorCommitJacobian(const hkpConstraintMotorOutput& motorOut, const hkpConstraintQueryIn& in, hkp2AngJacobian* jac, hkpConstraintQueryOut& out)
	{
		jac->setAngularRhs(motorOut.m_targetVelocity, in.m_subStepInvDeltaTime);

		hkpJacobian1dAngularMotorSchema* schema = reinterpret_cast<hkpJacobian1dAngularMotorSchema*>(out.m_jacobianSchemas.val());
		hkp1dMotorSolverInfo* motorInfo = schema->init1dAngularMotor();
		motorInfo->m_minImpulsePerSubstep = motorOut.m_minForce * in.m_microStepDeltaTime;
		motorInfo->m_maxImpulsePerSubstep = motorOut.m_maxForce * in.m_microStepDeltaTime;
		motorInfo->m_targetPosition = motorOut.m_targetPosition;
		motorInfo->m_tau = motorOut.m_tau;
		motorInfo->m_damping = motorOut.m_damping;
		out.m_jacobianSchemas = schema + 1;
	}

	// src: PC_PDB_2019 0x1419dc4a0
	template <typename ConstraintQueryIn>
	__forceinline void buildJacobianFromAngMotorAtom(const hkpAngMotorConstraintAtom& atom, const ConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut* out)
	{
		if (atom.m_motor && atom.m_isEnabled)
		{
			hkBool* initialized = reinterpret_cast<hkBool*>(hkAddByteOffset(out->m_constraintRuntime.val(), atom.m_initializedOffset));
			hkFloat32* previousTargetAngle = reinterpret_cast<hkFloat32*>(hkAddByteOffset(out->m_constraintRuntime.val(), atom.m_previousTargetAngleOffset));
			const hkpConstraintMotor* motor = atom.m_motor;

			hkFloat32 currentAngle;
			{
				const int perpOffset1 = modulo3Table[atom.m_motorAxis + 1];
				const int perpOffset2 = modulo3Table[atom.m_motorAxis + 2];
				const int motorAxis = atom.m_motorAxis;
				const hkVector4f& perpAxisA = *hkAddByteOffsetConst(&baseA.getColumn(0), perpOffset1);
				const hkVector4f& perpAxisB = *hkAddByteOffsetConst(&baseB.getColumn(0), perpOffset2);
				const hkSimdFloat32 sinAngle = perpAxisA.dot<3>(perpAxisB);
				hkVector4f zeroErrorAxis; zeroErrorAxis.setCross(perpAxisB, baseB.getColumn(motorAxis));
				// Q14: Take the cosine through dot3 and assign the motor angle after declaration.
				const hkSimdFloat32 cosAngle = zeroErrorAxis.dot3(perpAxisA);
				hkSimdFloat32 angle; angle = hkVector4Util::atan2(sinAngle, cosAngle);

				if (atom.m_correspondingAngLimitSolverResultOffset)
				{
					// follow the angle of the limit, which counts full turns
					const hkpSolverResults* limitResults = reinterpret_cast<const hkpSolverResults*>(hkAddByteOffset(out->m_constraintRuntime.val(), atom.m_correspondingAngLimitSolverResultOffset));
					// Q14: Set the limit angle in place.
					hkSimdFloat32 limitAngle; limitAngle.setFromFloat(limitResults->m_internalSolverData * -1.0f);
					hkSimdFloat32 relativeAngle; relativeAngle.setSub(angle, limitAngle);
					hkSimdFloat32 numTurns;
					hkVector4Util::toRange(relativeAngle, hkSimdFloat32::getConstant<HK_QUADREAL_PI>(), hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>(), numTurns);
					angle.subMul(numTurns, hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>());
				}
				angle.store<1>(&currentAngle);
			}

			if (!*initialized)
			{
				*previousTargetAngle = currentAngle;
			}

			hkpConstraintMotorInput motorIn;
			hkpJacobian1dAngularMotorSchema* schema = reinterpret_cast<hkpJacobian1dAngularMotorSchema*>(out->m_jacobianSchemas.val());
			hkp2AngJacobian* jac = &schema->m_jacobian;
			const hkVector4f& constrainedDofW = baseA.getColumn(atom.m_motorAxis);
			_1dAngularVelocityMotorBeginJacobian(constrainedDofW, in, jac, motorIn);

			const hkpSolverResults* lastResults = reinterpret_cast<const hkpSolverResults*>(out->m_constraintRuntime.val());
			motorIn.m_stepInfo = &in;
			motorIn.m_lastResults = *lastResults;
			motorIn.m_deltaTarget = atom.m_targetAngle - *previousTargetAngle;
			motorIn.m_positionError = *previousTargetAngle - currentAngle;

			hkpConstraintMotorOutput motorOut;
			hkCalcMotorData(motor, motorIn, motorOut);
			_1dAngularVelocityMotorCommitJacobian(motorOut, in, jac, *out);

			if (atom.m_targetAngle != *previousTargetAngle || !*initialized)
			{
				*previousTargetAngle = atom.m_targetAngle;
				*initialized = true;
			}
		}
		else
		{
			buildNopSchema(atom.numSolverResults(), *out);
		}
	}
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419dca40
	template <typename ConstraintQueryIn>
	__forceinline void buildJacobianFromRagdollMotorAtom(const hkpRagdollMotorConstraintAtom& atom, const ConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		if (atom.m_isEnabled)
		{
			// Q14: Bind the rotation of body B before the runtime pointers. The declaration order decides the angle address operands.
			const hkRotationf& rotationB = in.m_transformB->getRotation();
			hkBool* initialized = reinterpret_cast<hkBool*>(hkAddByteOffset(out.m_constraintRuntime.val(), atom.m_initializedOffset));
			hkFloat32* previousTargetAngles = reinterpret_cast<hkFloat32*>(hkAddByteOffset(out.m_constraintRuntime.val(), atom.m_previousTargetAnglesOffset));

			hkMatrix3f targetA; hkMatrix3_setMulMat3Mat3(&targetA, rotationB, atom.m_target_bRca);

			hkpConstraintMotorInput motorIn;
			motorIn.m_stepInfo = &in;

			const int twistAxes[3] = { 0, 1, 2 };
			const int refAxes[3] = { 1, 0, 0 };

			for (int i = 0; i < 3; i++)
			{
				if (atom.m_motors[i])
				{
					const hkpConstraintMotor* motor = atom.m_motors[i];
					hkVector4f constrainedDofW;
					hkPadSpu<hkFloat32> currentAngle;
					hkPadSpu<hkFloat32> targetAngle;
					hkPadSpu<hkFloat32> cosHalfConeAngle;
					// Q14: Both half lengths occur in the loop at +0x3336 and +0x35a1. Only the angles and final axis feed the motor.
					hkInternalConstraintUtils_inlineCalcRelativeAngle(baseA.getRotation().getColumn(twistAxes[i]), baseB.getRotation().getColumn(twistAxes[i]), baseA.getRotation().getColumn(refAxes[i]), baseB.getRotation().getColumn(refAxes[i]), constrainedDofW, currentAngle, cosHalfConeAngle);
					hkInternalConstraintUtils_inlineCalcRelativeAngle(targetA.getColumn(twistAxes[i]), baseB.getRotation().getColumn(twistAxes[i]), targetA.getColumn(refAxes[i]), baseB.getRotation().getColumn(refAxes[i]), constrainedDofW, targetAngle, cosHalfConeAngle);

					if (!initialized[i])
					{
						previousTargetAngles[i] = currentAngle;
						initialized[i] = true;
					}

					hkpJacobian1dAngularMotorSchema* schema = reinterpret_cast<hkpJacobian1dAngularMotorSchema*>(out.m_jacobianSchemas.val());
					hkp2AngJacobian* jac = &schema->m_jacobian;
					_1dAngularVelocityMotorBeginJacobian(constrainedDofW, in, jac, motorIn);
					// Q14: Set the motor index before looking up the previous results.
					schema->m_motorIndex = i;
					const hkpSolverResults* lastResults = reinterpret_cast<const hkpSolverResults*>(out.m_constraintRuntime.val());
					motorIn.m_lastResults = lastResults[2 * i];
					motorIn.m_deltaTarget = targetAngle - previousTargetAngles[i];
					motorIn.m_positionError = previousTargetAngles[i] - currentAngle;

					hkpConstraintMotorOutput motorOut;
					hkCalcMotorData(motor, motorIn, motorOut);
					_1dAngularVelocityMotorCommitJacobian(motorOut, in, jac, out);

					if (targetAngle != previousTargetAngles[i])
					{
						previousTargetAngles[i] = targetAngle;
					}
				}
				else
				{
					buildNopSchema(2, out);
				}
			}
		}
		else
		{
			buildNopSchema(atom.numSolverResults(), out);
		}
	}
}

namespace hkJacobianBuilder
{
	struct build2LinearAndRhsInfo
	{
		const hkpVelocityAccumulator* m_opaA;
		const hkpVelocityAccumulator* m_opaB;
		hkVector4f m_positionA;                    // 0x10
		hkVector4f m_positionB;                    // 0x20
		hkVector4f m_direction0;                // 0x30
		hkVector4f m_direction1;                // 0x40
		hkVector4f m_pulleyPivotA;               // 0x50
		hkVector4f m_pulleyPivotB;               // 0x60
		hkFloat32 m_ropeLength;                 // 0x70
		hkFloat32 m_leverageRatio;            // 0x74
		hkFloat32 m_rhsFactor;                  // 0x78
		hkFloat32 m_virtMassFactor;             // 0x7c
	};

	// src: PC_PDB_2019 0x1419ddbe0
	// One row with two linear directions: the rope runs from each body to its own fixed pivot.
	__forceinline void build2LinearAndRhs(const build2LinearAndRhsInfo& info, hkp2Lin2AngJacobian* jac)
	{
		const hkSimdFloat32 leverageRatio = hkSimdFloat32::fromFloat(info.m_leverageRatio);
		hkVector4f direction1 = info.m_direction1;
		direction1.mul(leverageRatio);
		jac->m_linear[0] = info.m_direction0;
		jac->m_linear[1] = direction1;

		hkVector4f massCenterRelative0; massCenterRelative0.setSub(info.m_positionA, info.m_opaA->getCenterOfMassInWorld());
		hkVector4f massCenterRelative1; massCenterRelative1.setSub(info.m_positionB, info.m_opaB->getCenterOfMassInWorld());
		hkVector4f cross0; cross0.setCross(massCenterRelative0, info.m_direction0);
		hkVector4f cross1; cross1.setCross(direction1, massCenterRelative1);
		jac->m_angular->_setRotatedDir(info.m_opaA->getCoreFromWorldMatrix(), cross0);
		jac->m_angular[1]._setRotatedDir(info.m_opaB->getCoreFromWorldMatrix(), cross1);

		const hkSimdFloat32 invMass = jac->getDiag(*info.m_opaA, *info.m_opaB, leverageRatio);
		jac->setEffMass(hkSimdFloat32::fromFloat(info.m_virtMassFactor) / invMass);

		jac->setPulleyRHS(info.m_positionA, info.m_positionB, info.m_pulleyPivotA, info.m_pulleyPivotB,
			leverageRatio, info.m_ropeLength, info.m_rhsFactor);
	}
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419d9c80
	__forceinline void hkPulleyConstraintBuildJacobian(const hkpPulleyConstraintInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
	{
		const hkpVelocityAccumulator* mA = in.m_bodyA;
		const hkpVelocityAccumulator* mB = in.m_bodyB;
		hkp2Lin2AngJacobian* jac = reinterpret_cast<hkp2Lin2AngJacobian*>(out.m_jacobianSchemas.val());
		hkJacobianBuilder::build2LinearAndRhsInfo rowInfo;

		// a body that sits on its fixed pivot gets the x axis
		rowInfo.m_direction0.setSub(info.m_pulleyPivotA, info.m_positionA);
		rowInfo.m_direction1.setSub(info.m_positionB, info.m_pulleyPivotB);
		if (rowInfo.m_direction0.lengthSquared<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
		{
			rowInfo.m_direction0.normalize<3>();
		}
		else
		{
			rowInfo.m_direction0 = hkVector4f::getConstant<HK_QUADREAL_1000>();
		}

		if (rowInfo.m_direction1.lengthSquared<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
		{
			rowInfo.m_direction1.normalize<3>();
		}
		else
		{
			rowInfo.m_direction1.setNeg<1>(hkVector4f::getConstant<HK_QUADREAL_1000>());
		}

		rowInfo.m_opaA = mA;
		rowInfo.m_opaB = mB;
		rowInfo.m_positionA = info.m_positionA;
		rowInfo.m_positionB = info.m_positionB;
		rowInfo.m_pulleyPivotA = info.m_pulleyPivotA;
		rowInfo.m_pulleyPivotB = info.m_pulleyPivotB;
		rowInfo.m_ropeLength = info.m_ropeLength;
		rowInfo.m_leverageRatio = info.m_leverageOnBodyB;
		rowInfo.m_rhsFactor = in.m_subStepInvDeltaTime;
		rowInfo.m_virtMassFactor = in.m_virtMassFactor;
		hkJacobianBuilder::build2LinearAndRhs(rowInfo, jac);

		hkpJacobian1dPulleySchema* schema = reinterpret_cast<hkpJacobian1dPulleySchema*>(out.m_jacobianSchemas.val());
		out.m_jacobianSchemas = schema + 1;
		schema->init1dPulley();
	}

	// src: PC_PDB_2019 0x1419da060
	__forceinline void buildJacobianFromPulleyAtom(const hkpPulleyConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		hkpPulleyConstraintInfo info;
		info.m_positionA = baseA.getTranslation();
		info.m_positionB = baseB.getTranslation();
		info.m_pulleyPivotA = atom.m_fixedPivotAinWorld;
		info.m_pulleyPivotB = atom.m_fixedPivotBinWorld;
		info.m_ropeLength = atom.m_ropeLength;
		info.m_leverageOnBodyB = atom.m_leverageOnBodyB;
		hkPulleyConstraintBuildJacobian(info, in, out);
	}
}

#ifndef HK_FLOAT_PI
#define HK_FLOAT_PI 3.14159265358979f
#endif
#ifndef HK_FLOAT_EPSILON
#define HK_FLOAT_EPSILON 1.192092896e-07f
#endif

namespace hkJacobianBuilder
{
	// src: PC_PDB_2019 0x1419ddf20
	// Linear row between two pivots; the right hand side is their distance along the direction.
	// Q14: Keep the linear velocity in both row builders before the gear cases replace it.
	__forceinline void buildLinearAndRhs(const hkpVelocityAccumulator* mA, const hkpVelocityAccumulator* mB, const hkVector4f& posA, const hkVector4f& posB, const hkVector4f& direction,
		const hkFloat32& rhsFactor, hkFloat32 virtMassFactor, hkp1Lin2AngJacobian* jac)
	{
		jac->m_linear0 = direction;
		const hkVector4f& massA = mA->getCenterOfMassInWorld();
		hkVector4f posMinusMassA; posMinusMassA.setSub(posA, massA);
		const hkVector4f& massB = mB->getCenterOfMassInWorld();
		hkVector4f posMinusMassB; posMinusMassB.setSub(posB, massB);
		hkVector4f crossA; crossA.setCross(posMinusMassA, direction);
		hkVector4f crossB; crossB.setCross(direction, posMinusMassB);
		jac->m_angular->_setRotatedDir(mA->getCoreFromWorldMatrix(), crossA);
		jac->m_angular[1]._setRotatedDir(mB->getCoreFromWorldMatrix(), crossB);

		const hkSimdFloat32 invMass = jac->getDiag(*mA, *mB);
		jac->setUserValue(invMass);
		hkSimdFloat32 effMass = hkSimdFloat32::fromFloat(virtMassFactor);
		effMass.div<HK_ACC_MID, HK_DIV_IGNORE>(invMass);
		jac->setEffMass(effMass);

		hkVector4f diff; diff.setSub(posB, posA);
		jac->setRHS(diff.dot<3>(direction) * hkSimdFloat32::fromFloat(rhsFactor));
	}

	// src: PC_PDB_2019 0x1419de0c0
	// The same for a screw: both bodies also turn about the direction, one full turn moves them by the pitch.
	__forceinline void buildLinearAndRhsForScrew(const hkpVelocityAccumulator* mA, const hkpVelocityAccumulator* mB, const hkVector4f& posA, const hkVector4f& posB, const hkVector4f& direction,
		hkFloat32 rhsFactor, hkFloat32 virtMassFactor, hkFloat32 screwPitch, hkp1Lin2AngJacobian* jac)
	{
		jac->m_linear0 = direction;
		const hkVector4f& massA = mA->getCenterOfMassInWorld();
		hkVector4f posMinusMassA; posMinusMassA.setSub(posA, massA);
		const hkVector4f& massB = mB->getCenterOfMassInWorld();
		hkVector4f posMinusMassB; posMinusMassB.setSub(posB, massB);
		hkVector4f crossA; crossA.setCross(posMinusMassA, direction);
		hkVector4f crossB; crossB.setCross(direction, posMinusMassB);
		hkSimdFloat32 pitch; pitch.setFromFloat(screwPitch);
		crossA.addMul(pitch, direction);
		crossB.subMul(pitch, direction);
		jac->m_angular->_setRotatedDir(mA->getCoreFromWorldMatrix(), crossA);
		jac->m_angular[1]._setRotatedDir(mB->getCoreFromWorldMatrix(), crossB);

		const hkSimdFloat32 invMass = computeRowDiag(jac->m_linear0, jac->getAngular<0>(), jac->getAngular<1>(), mA, mB);
		jac->setUserValue(invMass);
		jac->setEffMass(hkSimdFloat32::fromFloat(virtMassFactor) / invMass);

		const hkSimdFloat32 rhsScale = hkSimdFloat32::fromFloat(rhsFactor);
		hkVector4f diff; diff.setSub(posB, posA);
		jac->setRHS(diff.dot<3>(direction) * rhsScale);
	}
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419da4b0
	__forceinline void buildJacobianFromRackAndPinionAtom(const hkpRackAndPinionConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		void* runtime = out.m_constraintRuntime;
		hkFloat32* initialAngle = reinterpret_cast<hkFloat32*>(hkAddByteOffset(runtime, atom.m_memOffsetToInitialAngleOffset));
		hkFloat32* prevAngle = reinterpret_cast<hkFloat32*>(hkAddByteOffset(runtime, atom.m_memOffsetToPrevAngle));
		hkInt32* revolutionCounter = reinterpret_cast<hkInt32*>(hkAddByteOffset(runtime, atom.m_memOffsetToRevolutionCounter));

		hkpJacobian1dBilateralUserTauSchema* schema = reinterpret_cast<hkpJacobian1dBilateralUserTauSchema*>(out.m_jacobianSchemas.val());
		out.m_jacobianSchemas = schema + 1;
		hkp1Lin2AngJacobian* jac = &schema->m_jacobian;

		hkVector4f pivotA = baseA.getTranslation();
		// Q14: Assign the second contact position and copy both axes on construction.
		hkVector4f pivotB; pivotB = baseB.getTranslation();
		const hkVector4f pinionAxis = baseA.getColumn(0);
		const hkVector4f rackAxis = baseB.getColumn(0);
		hkVector4f radialDir; radialDir.setZero();
		hkVector4f zeroAngleDir;

		if (!atom.m_isScrew)
		{
			radialDir.setCross(rackAxis, pinionAxis);
			const hkSimdFloat32 lengthSqrd = radialDir.lengthSquared<3>();
			if (lengthSqrd < hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>())
			{
				out.m_jacobianSchemas = schema;
				return;
			}
			radialDir.mul(lengthSqrd.sqrtInverse<HK_ACC_MID, HK_SQRT_IGNORE>());
			const hkSimdFloat32 radius = hkSimdFloat32::fromFloat(atom.m_pinionRadiusOrScrewPitch);
			pivotA.addMul(radius, radialDir);
			pivotB.addMul(radius, radialDir);
			zeroAngleDir = radialDir;
		}
		else
		{
			hkSimdFloat32 cosAngle; cosAngle.setAbs(pinionAxis.dot<3>(rackAxis));
			if (cosAngle < hkSimdFloat32::fromFloat(0.1f))
			{
				out.m_jacobianSchemas = schema;
				return;
			}
			zeroAngleDir = baseB.getColumn(1);
		}

		hkFloat32 angle;
		{
			const hkSimdFloat32 sinAngle = baseA.getColumn(1).dot<3>(zeroAngleDir);
			const hkSimdFloat32 cosAngle = baseA.getColumn(2).dot<3>(zeroAngleDir);
			hkVector4Util::atan2(sinAngle, cosAngle).store<1>(&angle);
		}

		hkVector4f pivotDiff; pivotDiff.setSub(pivotB, pivotA);
		const hkFloat32 distance = pivotDiff.dot<3>(rackAxis).getReal();

		if (*initialAngle == 0.0f)
		{
			*initialAngle = angle - distance / atom.m_pinionRadiusOrScrewPitch;
			*initialAngle = (*initialAngle == 0.0f) ? HK_FLOAT_EPSILON * 0.1f : *initialAngle;
			*prevAngle = angle;
		}

		if (angle - *prevAngle > HK_FLOAT_PI)
		{
			(*revolutionCounter)--;
		}
		if (angle - *prevAngle < -HK_FLOAT_PI)
		{
			(*revolutionCounter)++;
		}
		*prevAngle = angle;

		hkFloat32 travel = (angle - *initialAngle + hkFloat32(*revolutionCounter) * (2.0f * HK_FLOAT_PI)) * atom.m_pinionRadiusOrScrewPitch;

		if (!atom.m_isScrew)
		{
			hkVector4f tangent; tangent.setCross(pinionAxis, radialDir);
			travel *= tangent.dot<3>(rackAxis).getReal();
			hkJacobianBuilder::buildLinearAndRhs(in.m_bodyA, in.m_bodyB, pivotA, pivotB, rackAxis, in.m_rhsFactor.ref(), in.m_virtMassFactor, jac);
		}
		else
		{
			travel *= 1.0f / (2.0f * HK_FLOAT_PI);
			hkJacobianBuilder::buildLinearAndRhsForScrew(in.m_bodyA, in.m_bodyB, pivotA, pivotB, rackAxis, in.m_rhsFactor, in.m_virtMassFactor, atom.m_pinionRadiusOrScrewPitch, jac);
		}

		jac->setRHS((distance - travel) * in.m_rhsFactor);
		schema->init1dBilateralUserTau(in.m_tau, in.m_damping);
	}
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419dac30
	__forceinline void buildJacobianFromCogWheelAtom(const hkpCogWheelConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		void* runtime = out.m_constraintRuntime;
		hkFloat32* initialAngles = reinterpret_cast<hkFloat32*>(hkAddByteOffset(runtime, atom.m_memOffsetToInitialAngleOffset));
		hkFloat32* prevAngles = reinterpret_cast<hkFloat32*>(hkAddByteOffset(runtime, atom.m_memOffsetToPrevAngle));
		hkInt32* revolutionCounters = reinterpret_cast<hkInt32*>(hkAddByteOffset(runtime, atom.m_memOffsetToRevolutionCounter));

		hkpJacobian1dBilateralUserTauSchema* schema = reinterpret_cast<hkpJacobian1dBilateralUserTauSchema*>(out.m_jacobianSchemas.val());
		out.m_jacobianSchemas = schema + 1;
		hkp1Lin2AngJacobian* jac = &schema->m_jacobian;

		hkVector4f pivotA = baseA.getTranslation();
		hkVector4f pivotB = baseB.getTranslation();
		const hkVector4f axisA = baseA.getColumn(0);
		const hkVector4f axisB = baseB.getColumn(0);
		const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();

		hkVector4f centerDiff; centerDiff.setSub(pivotB, pivotA);
		if (centerDiff.lengthSquared<3>() < eps)
		{
			out.m_jacobianSchemas = schema;
			return;
		}

		// directions from the wheel centers to the point where the wheels touch
		hkVector4f sideA; sideA.setCross(centerDiff, axisA);
		hkVector4f radialDirA; radialDirA.setCross(axisA, sideA);
		hkVector4f sideB; sideB.setCross(axisB, centerDiff);
		hkVector4f radialDirB; radialDirB.setCross(axisB, sideB);
		const hkSimdFloat32 lengthSqrdA = radialDirA.lengthSquared<3>();
		const hkSimdFloat32 lengthSqrdB = radialDirB.lengthSquared<3>();
		if (lengthSqrdA < eps || lengthSqrdB < eps)
		{
			out.m_jacobianSchemas = schema;
			return;
		}
		radialDirA.mul(lengthSqrdA.sqrtInverse<HK_ACC_MID, HK_SQRT_IGNORE>());
		radialDirB.mul(lengthSqrdB.sqrtInverse<HK_ACC_MID, HK_SQRT_IGNORE>());
		pivotA.addMul(hkSimdFloat32::fromFloat(atom.m_cogWheelRadiusA), radialDirA);
		pivotB.addMul(hkSimdFloat32::fromFloat(atom.m_cogWheelRadiusB), radialDirB);

		hkFloat32 angles[2];
		{
			const hkSimdFloat32 sinAngleA = baseA.getColumn(1).dot<3>(radialDirA);
			const hkSimdFloat32 cosAngleA = baseA.getColumn(2).dot<3>(radialDirA);
			const hkSimdFloat32 sinAngleB = baseB.getColumn(1).dot<3>(radialDirB);
			const hkSimdFloat32 cosAngleB = baseB.getColumn(2).dot<3>(radialDirB);
			hkSimdFloat32 zero; zero.setZero();
			hkVector4f sinAngles; sinAngles.set(sinAngleA, sinAngleB, zero, zero);
			hkVector4f cosAngles; cosAngles.set(cosAngleA, cosAngleB, zero, zero);
			hkVector4f currentAngles; hkVector4Util::atan2(sinAngles, cosAngles, currentAngles);
			currentAngles.store<2>(&angles[0]);
		}

		if (initialAngles[0] == 0.0f)
		{
			initialAngles[0] = (angles[0] != 0.0f) ? angles[0] : HK_FLOAT_EPSILON * 0.1f;
			initialAngles[1] = (angles[1] != 0.0f) ? angles[1] : HK_FLOAT_EPSILON * 0.1f;
			prevAngles[0] = angles[0];
			prevAngles[1] = angles[1];
		}

		for (int i = 0; i < 2; i++)
		{
			hkInt32& revolutionCounter = revolutionCounters[i];
			if (angles[i] - prevAngles[i] > HK_FLOAT_PI)
			{
				revolutionCounter--;
			}
			if (angles[i] - prevAngles[i] < -HK_FLOAT_PI)
			{
				revolutionCounter++;
			}
		}
		prevAngles[0] = angles[0];
		prevAngles[1] = angles[1];

		// Q14: Scale both wheel turn counts before adding either angle difference.
		const hkFloat32 turnsA = hkFloat32(revolutionCounters[0]) * (2.0f * HK_FLOAT_PI);
		const hkFloat32 turnsB = hkFloat32(revolutionCounters[1]) * (2.0f * HK_FLOAT_PI);
		const hkFloat32 travelA = (angles[0] - initialAngles[0] + turnsA) * atom.m_cogWheelRadiusA;
		hkFloat32 travelB = (angles[1] - initialAngles[1] + turnsB) * atom.m_cogWheelRadiusB;

		hkVector4f tangentA; tangentA.setCross(axisA, radialDirA);
		hkVector4f tangentB; tangentB.setCross(axisB, radialDirB);
		hkSimdFloat32 zero; zero.setZero();
		hkVector4f direction;
		if (tangentB.dot<3>(tangentA) <= zero)
		{
			direction.setSub(tangentA, tangentB);
			direction.normalize<3>();
		}
		else
		{
			travelB *= -1.0f;
			direction.setAdd(tangentA, tangentB);
			direction.normalize<3>();
		}

		hkJacobianBuilder::buildLinearAndRhs(in.m_bodyA, in.m_bodyB, pivotA, pivotB, direction, in.m_rhsFactor.ref(), in.m_virtMassFactor, jac);
		// Q14: Name the combined wheel velocity as in the cog builder.
		const hkFloat32 rhs = -(travelA + travelB) * in.m_rhsFactor;
		jac->setRHS(rhs);
		schema->init1dBilateralUserTau(in.m_tau, in.m_damping);
	}
}

namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419d8150
	// Limits the impulses of the following atoms so that they turn the bodies by at most the angle of the atom in one substep.
	__forceinline void setupStabilizationFromAtom(const hkpSetupStabilizationAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB,
		hkVector4f& vLocalArmA, hkVector4f& vLocalArmB, hkSimdFloat32& maxAngularImpulse, hkSimdFloat32& maxLinearImpulse)
	{
		const hkpVelocityAccumulator* mA = in.m_bodyA;
		const hkpVelocityAccumulator* mB = in.m_bodyB;
		hkVector4f vArmA; vArmA.setSub(baseA.getTranslation(), mA->getCenterOfMassInWorld());
		hkVector4f vArmB; vArmB.setSub(baseB.getTranslation(), mB->getCenterOfMassInWorld());
		vLocalArmA._setRotatedDir(mA->getCoreFromWorldMatrix(), vArmA);
		vLocalArmB._setRotatedDir(mB->getCoreFromWorldMatrix(), vArmB);

		const hkVector4f& invMassesA = in.m_bodyA->m_invMasses;
		const hkVector4f& invMassesB = in.m_bodyB->m_invMasses;
		const hkSimdFloat32 maxInvInertiaA = invMassesA.horizontalMax<3>();
		const hkSimdFloat32 maxInvInertiaB = invMassesB.horizontalMax<3>();
		hkSimdFloat32 maxInvInertia; maxInvInertia.setMax(maxInvInertiaA, maxInvInertiaB);
		const hkSimdFloat32 perArmA = maxInvInertiaA * vLocalArmA.lengthInverse<3>();
		const hkSimdFloat32 perArmB = maxInvInertiaB * vLocalArmB.lengthInverse<3>();
		hkSimdFloat32 maxInvInertiaPerArm; maxInvInertiaPerArm.setMax(perArmA, perArmB);
		maxInvInertia.setMax(maxInvInertia, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
		maxInvInertiaPerArm.setMax(maxInvInertiaPerArm, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());

		const hkSimdFloat32 maxAngularVelocity = hkSimdFloat32::fromFloat(atom.m_maxAngle) * hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime.ref());
		maxAngularImpulse.setMin(maxAngularVelocity / maxInvInertia, hkSimdFloat32::fromFloat(atom.m_maxAngImpulse));
		maxLinearImpulse.setMin(maxAngularVelocity / maxInvInertiaPerArm, hkSimdFloat32::fromFloat(atom.m_maxLinImpulse));
	}
}

namespace NpJacobianBuilder
{
	// Q14: Express the local rotation as a product. Name inferred.
	__forceinline void rotationProduct(hkRotationf& result, const hkRotationf& left, const hkRotationf& right)
	{
		result._setMul(left, right);
	}

	// Q14: Form the second deformable pivot from its transform and pass the result by reference. Name inferred.
	__forceinline void coreFromPivot(hkRotationf& result, const hkRotationf& coreFromWorld, const hkTransformf& base)
	{
		rotationProduct(result, coreFromWorld, base.getRotation());
	}

	// src: PC_PDB_2019 0x1419d8a00
	__forceinline void buildJacobianFrom3dAngularAtom(const hkp3dAngConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB,
		const hkVector4f& vLocalArmA, const hkVector4f& vLocalArmB, const hkSimdFloat32& maxAngularImpulse, const hkSimdFloat32& maxLinearImpulse, hkpConstraintQueryOut& out)
	{
		hkpStableAngularSchema* schema = reinterpret_cast<hkpStableAngularSchema*>(out.m_jacobianSchemas.val());
		const hkpVelocityAccumulator* mA = in.m_bodyA;
		const hkpVelocityAccumulator* mB = in.m_bodyB;

		hkRotationf coreFromPivotA; coreFromPivotA.setMul(mA->getCoreFromWorldMatrix(), baseA.getRotation());
		hkRotationf coreFromPivotB; coreFromPivotB.setMul(mB->getCoreFromWorldMatrix(), baseB.getRotation());
		hkQuaternionf pivotA;
		hkQuaternionf pivotB;
		setLocalPivots(coreFromPivotA, coreFromPivotB, pivotA, pivotB);
		schema->m_pivotA = pivotA;
		schema->m_pivotB = pivotB;

		const hkSimdFloat32 invDt = hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime);
		const hkSimdFloat32 tau = hkSimdFloat32::fromFloat(in.m_tau);
		schema->setConstants(tau * invDt, maxAngularImpulse);
		schema->m_comA_virtMassFactor = mA->getCenterOfMassInWorld();
		schema->m_comA_virtMassFactor(3) = in.m_virtMassFactor;
		schema->m_comB = mB->getCenterOfMassInWorld();
		schema->m_coreFromWorldA = static_cast<const hknpVelocityAccumulator*>(mA)->m_coreQworld;
		schema->m_coreFromWorldB = static_cast<const hknpVelocityAccumulator*>(mB)->m_coreQworld;
		schema->init();
		out.m_jacobianSchemas = schema + 1;
	}
}
namespace NpJacobianBuilder
{
	// src: PC_PDB_2019 0x1419db3d0
	template <typename ConstraintQueryIn>
	__forceinline void buildJacobianFromLinDeformableAtom(const hkpDeformableLinConstraintAtom& atom, const ConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		hkpDeformableLinSchema* schema = reinterpret_cast<hkpDeformableLinSchema*>(out.m_jacobianSchemas.val());
		const hkpVelocityAccumulator* mA = in.m_bodyA;
		const hkpVelocityAccumulator* mB = in.m_bodyB;
		const hkRotationf& coreFromWorldA = mA->getCoreFromWorldMatrix();
		const hkRotationf& coreFromWorldB = mB->getCoreFromWorldMatrix();

		schema->m_comA = mA->getCenterOfMassInWorld();
		schema->m_comB = mB->getCenterOfMassInWorld();
		schema->m_coreFromWorldA = static_cast<const hknpVelocityAccumulator*>(mA)->m_coreQworld;
		schema->m_coreFromWorldB = static_cast<const hknpVelocityAccumulator*>(mB)->m_coreQworld;

		hkSymmetricMatrix3f yieldStrength;
		hkSymmetricMatrix3f ultimateStrength;
		const hkSimdFloat32 microStepDeltaTime = hkSimdFloat32::fromFloat(in.m_microStepDeltaTime);
		yieldStrength.m_diag = atom.getYieldStrengthDiag();
		yieldStrength.m_offDiag = atom.getYieldStrengthOffDiag();
		ultimateStrength.m_diag = atom.getUltimateStrengthDiag();
		ultimateStrength.m_offDiag = atom.getUltimateStrengthOffDiag();
		schema->setStrength(microStepDeltaTime, yieldStrength, ultimateStrength);

		{
			const hkVector4f& pivotA = baseA.getTranslation();
			const hkVector4f& pivotB = baseB.getTranslation();
			hkVector4f vArmA; vArmA.setSub(pivotA, mA->getCenterOfMassInWorld());
			vArmA._setRotatedDir(coreFromWorldA, vArmA);
			hkVector4f vArmB; vArmB.setSub(pivotB, mB->getCenterOfMassInWorld());
			vArmB._setRotatedDir(coreFromWorldB, vArmB);
			schema->setPivots(vArmA, vArmB);
		}

		// Each body takes a share of the offset in proportion to its mass.
		{
			hkVector4f vOffset; vOffset._setRotatedDir(in.m_transformA->getRotation(), atom.getOffset());
			hkVector4f vOffsetA; vOffsetA._setRotatedDir(coreFromWorldA, vOffset);
			hkVector4f vOffsetB; vOffsetB._setRotatedDir(coreFromWorldB, vOffset);
			// Q14: Read each mass alongside its vector for the offset weights.
			const hkVector4f& invMassesA = mA->m_invMasses;
			const hkSimdFloat32 invMassA = invMassesA.getComponent<3>();
			const hkVector4f& invMassesB = mB->m_invMasses;
			const hkSimdFloat32 invMassB = invMassesB.getComponent<3>();
			hkSimdFloat32 mass; mass.setReciprocal<HK_ACC_MID, HK_DIV_IGNORE>(invMassA + invMassB);
			vOffsetA.mul(mass * invMassB);
			vOffsetB.mul(mass * invMassA);
			schema->setOffsets(vOffsetA, vOffsetB);
		}

		const hkSimdFloat32 tau = hkSimdFloat32::fromFloat(in.m_tau);
		const hkSimdFloat32 invDt = hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime);
		const hkSimdFloat32 tauDivDt = tau * invDt;
		schema->setConstants(tauDivDt, tau, atom.getOffset().length<3>(), atom.getOffset().getComponent<3>());
		schema->init();
		out.m_jacobianSchemas = schema + 1;
	}
}

namespace NpJacobianBuilder
{
	// src: 0x1419dd840 (name inferred)
	// Normalized linear interpolation from q0 to q1.
	__forceinline void interpolateRotation(hkQuaternionfParameter q0, hkQuaternionfParameter q1, hkSimdFloat32Parameter t, hkQuaternionf& qOut)
	{
		hkVector4f v; v.setInterpolate(q0.m_vec, q1.m_vec, t);
		v.normalize<4>();
		qOut.m_vec = v;
	}

	// src: PC_PDB_2019 0x1419db780
	template <typename ConstraintQueryIn>
	__forceinline void buildJacobianFromAngDeformableAtom(const hkpDeformableAngConstraintAtom& atom, const ConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
	{
		hkpDeformableAngSchema* schema = reinterpret_cast<hkpDeformableAngSchema*>(out.m_jacobianSchemas.val());
		const hkpVelocityAccumulator* mA = in.m_bodyA;
		const hkpVelocityAccumulator* mB = in.m_bodyB;
		const hkRotationf& coreFromWorldA = mA->getCoreFromWorldMatrix();
		const hkRotationf& coreFromWorldB = mB->getCoreFromWorldMatrix();

		schema->m_comA = mA->getCenterOfMassInWorld();
		schema->m_comB = mB->getCenterOfMassInWorld();
		schema->m_coreFromWorldA = static_cast<const hknpVelocityAccumulator*>(mA)->m_coreQworld;
		schema->m_coreFromWorldB = static_cast<const hknpVelocityAccumulator*>(mB)->m_coreQworld;

		hkSymmetricMatrix3f yieldStrength;
		hkSymmetricMatrix3f ultimateStrength;
		const hkSimdFloat32 microStepDeltaTime = hkSimdFloat32::fromFloat(in.m_microStepDeltaTime);
		yieldStrength.m_diag = atom.getYieldStrengthDiag();
		yieldStrength.m_offDiag = atom.getYieldStrengthOffDiag();
		ultimateStrength.m_diag = atom.getUltimateStrengthDiag();
		ultimateStrength.m_offDiag = atom.getUltimateStrengthOffDiag();
		schema->setStrength(microStepDeltaTime, yieldStrength, ultimateStrength);

		{
			hkRotationf coreFromPivotA; coreFromPivotA._setMul(coreFromWorldA, baseA.getRotation());
			hkRotationf coreFromPivotB; coreFromPivot(coreFromPivotB, coreFromWorldB, baseB);
			schema->setPivots(coreFromPivotA, coreFromPivotB);
		}

		// Each body takes a share of the offset in proportion to its mass.
		{
			const hkSimdFloat32 invMassA = mA->m_invMasses.getComponent<3>();
			const hkSimdFloat32 invMassB = mB->m_invMasses.getComponent<3>();
			hkSimdFloat32 mass; mass.setReciprocal<HK_ACC_MID, HK_DIV_IGNORE>(invMassA + invMassB);
			const hkQuaternionf qOffset = atom.getOffset();
			// Q14: Initialize the unit quaternion before selecting its sign.
			hkQuaternionf qIdentity; qIdentity.m_vec = hkQuaternionf::getIdentity().m_vec;
			qIdentity.setClosest(qIdentity, qOffset);
			hkQuaternionf qOffsetA; interpolateRotation(qIdentity, qOffset, mass * invMassB, qOffsetA);
			hkQuaternionf qOffsetB; qOffsetB.setInverseMul(qOffset, qOffsetA);
			schema->setOffsets(qOffsetA, qOffsetB);
		}

		const hkSimdFloat32 tau = hkSimdFloat32::fromFloat(in.m_tau);
		const hkSimdFloat32 invDt = hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime);
		const hkSimdFloat32 tauDivDt = tau * invDt;
		const hkSimdFloat32 cosOffset = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - hkSimdFloat32::getConstant<HK_QUADREAL_2>() * atom.getOffset().getImag().lengthSquared<3>();
		schema->setConstants(tauDivDt, tau, cosOffset, atom.getYieldStrengthDiag().getComponent<3>());
		schema->init();
		out.m_jacobianSchemas = schema + 1;
	}
}

// src: PC_PDB_2019 0x1419d2be0
void hknpSolverBuildJacobianFromAtomsNotContact(const hkpConstraintAtom* atoms, int sizeOfAllAtoms, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
{
	const hkpConstraintAtom* atom = atoms;
	const hkpConstraintAtom* const atomsEnd = hkAddByteOffsetConst(atoms, sizeOfAllAtoms);

	hkTransformf baseA = *in.m_transformA;
	hkTransformf baseB = *in.m_transformB;

	// Q14: Initialize the angular cap first and copy it to the linear cap.
	hkSimdFloat32 maxAngularImpulse = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	hkSimdFloat32 maxLinearImpulse = maxAngularImpulse;
	hkVector4f vLocalArmA; vLocalArmA.setZero();
	hkVector4f vLocalArmB; vLocalArmB.setZero();

	AngularLimitInfo angularLimitInfoBuffer;

	while (atom < atomsEnd)
	{
	// Q14: Keep the jump table order and dispatch again immediately after aligning the cursor.
	switchOnType:
		switch (atom->m_type)
		{
		case hkpConstraintAtom::TYPE_INVALID:
			{
				// skip the padding up to the next aligned atom
				atom = reinterpret_cast<const hkpConstraintAtom*>(HK_NEXT_MULTIPLE_OF(16, hkUlong(atom)));
				goto switchOnType;
			}
		case hkpConstraintAtom::TYPE_SET_LOCAL_TRANSFORMS:
			{
				const hkpSetLocalTransformsConstraintAtom* transforms = static_cast<const hkpSetLocalTransformsConstraintAtom*>(atom);
				NpJacobianBuilder::setLocalTransformsFromAtom(*transforms, in, baseA, baseB);
				atom = transforms->next();
				const int numSolverResults = transforms->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_SETUP_STABILIZATION:
			{
				const hkpSetupStabilizationAtom* setup = static_cast<const hkpSetupStabilizationAtom*>(atom);
				NpJacobianBuilder::setupStabilizationFromAtom(*setup, in, baseA, baseB, vLocalArmA, vLocalArmB, maxAngularImpulse, maxLinearImpulse);
				atom = setup->next();
				const int numSolverResults = setup->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_BALL_SOCKET:
			{
				const hkpBallSocketConstraintAtom* ballSocket = static_cast<const hkpBallSocketConstraintAtom*>(atom);
				NpJacobianBuilder_buildSchemaFromBallSocketAtomNewPhysics(*ballSocket, in, baseA, baseB, vLocalArmA, vLocalArmB, maxAngularImpulse, maxLinearImpulse, out);
				atom = ballSocket->next();
				const int numSolverResults = ballSocket->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_3D_ANG:
			{
				const hkp3dAngConstraintAtom* angular = static_cast<const hkp3dAngConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFrom3dAngularAtom(*angular, in, baseA, baseB, vLocalArmA, vLocalArmB, maxAngularImpulse, maxLinearImpulse, out);
				atom = angular->next();
				const int numSolverResults = angular->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_DEFORMABLE_3D_LIN:
			{
				const hkpDeformableLinConstraintAtom* deformable = static_cast<const hkpDeformableLinConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromLinDeformableAtom(*deformable, in, baseA, baseB, out);
				atom = deformable->next();
				const int numSolverResults = deformable->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_DEFORMABLE_3D_ANG:
			{
				const hkpDeformableAngConstraintAtom* deformable = static_cast<const hkpDeformableAngConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromAngDeformableAtom(*deformable, in, baseA, baseB, out);
				atom = deformable->next();
				const int numSolverResults = deformable->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_BRIDGE:
			{
				const hknpBridgeConstraintAtom* bridge = static_cast<const hknpBridgeConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromBridgeAtom(*bridge, in, baseA, baseB, out);
				atom = bridge->next();
				const int numSolverResults = bridge->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_SET_LOCAL_TRANSLATIONS:
			{
				const hkpSetLocalTranslationsConstraintAtom* translations = static_cast<const hkpSetLocalTranslationsConstraintAtom*>(atom);
				NpJacobianBuilder::setLocalTranslationsFromAtom(*translations, in, baseA, baseB);
				atom = translations->next();
				const int numSolverResults = translations->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_SET_LOCAL_ROTATIONS:
			{
				const hkpSetLocalRotationsConstraintAtom* rotations = static_cast<const hkpSetLocalRotationsConstraintAtom*>(atom);
				NpJacobianBuilder::setLocalRotationsFromAtom(*rotations, in, baseA.getRotation(), baseB.getRotation());
				atom = rotations->next();
				const int numSolverResults = rotations->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_STIFF_SPRING:
			{
				const hkpStiffSpringConstraintAtom* spring = static_cast<const hkpStiffSpringConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromStiffSpringAtom(*spring, in, baseA, baseB, vLocalArmA, vLocalArmB, maxAngularImpulse, maxLinearImpulse, out);
				atom = spring->next();
				const int numSolverResults = spring->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_LIN:
			{
				const hkpLinConstraintAtom* linear = static_cast<const hkpLinConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromLinAtom(*linear, in, baseA, baseB, out);
				atom = linear->next();
				const int numSolverResults = linear->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_LIN_SOFT:
			{
				const hkpLinSoftConstraintAtom* linear = static_cast<const hkpLinSoftConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromLinSoftAtom(*linear, in, baseA, baseB, out);
				atom = linear->next();
				const int numSolverResults = linear->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_LIN_LIMIT:
			{
				const hkpLinLimitConstraintAtom* limit = static_cast<const hkpLinLimitConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromLinLimitAtom(*limit, in, baseA, baseB, out);
				atom = limit->next();
				const int numSolverResults = limit->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_LIN_FRICTION:
			{
				const hkpLinFrictionConstraintAtom* friction = static_cast<const hkpLinFrictionConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromLinFrictionAtom(friction, in, baseA, baseB, out);
				atom = friction->next();
				const int numSolverResults = friction->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_LIN_MOTOR:
			{
				const hkpLinMotorConstraintAtom* motor = static_cast<const hkpLinMotorConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromLinMotorAtom(motor, in, baseA, baseB, out);
				atom = motor->next();
				const int numSolverResults = motor->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_2D_ANG:
			{
				const hkp2dAngConstraintAtom* angular = static_cast<const hkp2dAngConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFrom2dAngAtom(*angular, in, baseA, baseB, out);
				atom = angular->next();
				const int numSolverResults = angular->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_ANG:
			{
				const hkpAngConstraintAtom* angular = static_cast<const hkpAngConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromAngAtom(*angular, in, baseA, baseB, out);
				atom = angular->next();
				// Q14: Compute the byte count once for both runtime cursors.
				const hkUlong runtimeSize = angular->numSolverResults() * sizeof(hkpSolverResults);
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), runtimeSize);
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), runtimeSize);
				break;
			}
		case hkpConstraintAtom::TYPE_ANG_LIMIT:
			{
				const hkpAngLimitConstraintAtom* limit = static_cast<const hkpAngLimitConstraintAtom*>(atom);
				const hkResult result = NpJacobianBuilder::buildJacobianFromAngLimitAtom(*limit, in, baseA, baseB, angularLimitInfoBuffer, &out);
				atom = limit->next();
				const int numSolverResults = limit->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				if (result == HK_SUCCESS)
				{
					goto buildAngularLimit;
				}
				else
				{
					goto skipAngularLimit;
				}
			}
		case hkpConstraintAtom::TYPE_CONE_LIMIT:
			{
				const hkpConeLimitConstraintAtom* limit = static_cast<const hkpConeLimitConstraintAtom*>(atom);
				const hkResult result = NpJacobianBuilder::buildJacobianFromStabilizedConeLimitAtom(*limit, in, baseA, baseB, angularLimitInfoBuffer, &out);
				atom = limit->next();
				const int numSolverResults = limit->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				if (result == HK_SUCCESS)
				{
					goto buildAngularLimit;
				}
				else
				{
					goto skipAngularLimit;
				}
			}
		case hkpConstraintAtom::TYPE_TWIST_LIMIT:
			{
				const hkpTwistLimitConstraintAtom* limit = static_cast<const hkpTwistLimitConstraintAtom*>(atom);
				const hkResult result = NpJacobianBuilder::bulidJacobianFromTwistLimitAtom(*limit, in, baseA, baseB, angularLimitInfoBuffer, &out);
				atom = limit->next();
				const int numSolverResults = limit->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				if (result == HK_SUCCESS)
				{
					goto buildAngularLimit;
				}
				else
				{
					goto skipAngularLimit;
				}
			}
		case hkpConstraintAtom::TYPE_ANG_FRICTION:
			{
				const hkpAngFrictionConstraintAtom* friction = static_cast<const hkpAngFrictionConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromAngFrictionAtom(*friction, in, baseA, baseB, &out);
				atom = friction->next();
				const int numSolverResults = friction->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_ANG_MOTOR:
			{
				const hkpAngMotorConstraintAtom* motor = static_cast<const hkpAngMotorConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromAngMotorAtom(*motor, in, baseA, baseB, &out);
				atom = motor->next();
				const int numSolverResults = motor->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_RAGDOLL_MOTOR:
			{
				const hkpRagdollMotorConstraintAtom* motor = static_cast<const hkpRagdollMotorConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromRagdollMotorAtom(*motor, in, baseA, baseB, out);
				atom = motor->next();
				const int numSolverResults = motor->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_PULLEY:
			{
				const hkpPulleyConstraintAtom* pulley = static_cast<const hkpPulleyConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromPulleyAtom(*pulley, in, baseA, baseB, out);
				atom = pulley->next();
				const int numSolverResults = pulley->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_RACK_AND_PINION:
			{
				const hkpRackAndPinionConstraintAtom* rackAndPinion = static_cast<const hkpRackAndPinionConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromRackAndPinionAtom(*rackAndPinion, in, baseA, baseB, out);
				atom = rackAndPinion->next();
				const int numSolverResults = rackAndPinion->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		case hkpConstraintAtom::TYPE_COG_WHEEL:
			{
				const hkpCogWheelConstraintAtom* cogWheel = static_cast<const hkpCogWheelConstraintAtom*>(atom);
				NpJacobianBuilder::buildJacobianFromCogWheelAtom(*cogWheel, in, baseA, baseB, out);
				atom = cogWheel->next();
				const int numSolverResults = cogWheel->numSolverResults();
				out.m_constraintRuntime = hkAddByteOffset<hkpConstraintRuntime>(out.m_constraintRuntime.val(), numSolverResults * sizeof(hkpSolverResults));
				out.m_constraintRuntimeInMainMemory = hkAddByteOffset<void>(out.m_constraintRuntimeInMainMemory.val(), numSolverResults * sizeof(hkpSolverResults));
				break;
			}
		default:
			break;
		}
		continue;

	buildAngularLimit:
		{
			NpJacobianBuilder::_1dAngularLimitBuildJacobian(angularLimitInfoBuffer, in, out);
			continue;
		}
	skipAngularLimit:
		{
			NpJacobianBuilder::buildNopSchema(1, out);
			continue;
		}
	}
}

