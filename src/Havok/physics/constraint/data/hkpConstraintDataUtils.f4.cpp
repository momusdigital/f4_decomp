// Functions of Havok/physics/constraint/data/hkpConstraintDataUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkpConstraintMotor.h"
#include "types/hkpAngLimitConstraintAtom.h"
#include "types/hkpConstraintQueryOut.h"

// @f4 0x1417bf7b0  Havok/physics/constraint/data/hkpConstraintDataUtils.cpp:43
namespace ns_hkpConstraintDataUtils_convertToPowered {


extern const char str_Cannot_convert_constraint_data_to_a_powe[];
void hkError_messageWarning(int id, const char* description, const char* file, int line);


struct hkpConstraintRuntime;


class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    void setMotor(hkpConstraintMotor* motor);
    void setMotorEnabled(hkpConstraintRuntime* runtime, hkBool enabled);
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    void setTwistMotor(hkpConstraintMotor* motor);
    void setPlaneMotor(hkpConstraintMotor* motor);
    void setConeMotor(hkpConstraintMotor* motor);
    void setMotorsEnabled(hkpConstraintRuntime* runtime, hkBool enabled);
};

namespace hkpConstraintDataUtils
{
void convertToPowered(hkpConstraintData* data, hkpConstraintMotor* motor, hkBool enableMotors);
}

// src: PC_PDB_2019 0x1417bf7b0
void hkpConstraintDataUtils::convertToPowered(hkpConstraintData* data, hkpConstraintMotor* motor, hkBool enableMotors)
{
    switch (data->getType())
    {
    case 2:
    {
        hkpLimitedHingeConstraintData* hinge = static_cast<hkpLimitedHingeConstraintData*>(data);
        hinge->setMotor(motor);
        hinge->setMotorEnabled(0, enableMotors);
        return;
    }
    case 7:
    {
        hkpRagdollConstraintData* ragdoll = static_cast<hkpRagdollConstraintData*>(data);
        ragdoll->setTwistMotor(motor);
        ragdoll->setPlaneMotor(motor);
        ragdoll->setConeMotor(motor);
        ragdoll->setMotorsEnabled(0, enableMotors);
        return;
    }
    default:
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << str_Cannot_convert_constraint_data_to_a_powe;
        hkError_messageWarning(0xabba1b34, assertBuf, "Data\\hkpConstraintDataUtils.cpp", 0x42);
        return;
    }
    }
}
}   // namespace ns_hkpConstraintDataUtils_convertToPowered

// @f4 0x1417bf8c0  Havok/physics/constraint/data/hkpConstraintDataUtils.cpp:73
namespace ns_hkpConstraintDataUtils_createLimited {
class hkpConstraintData : public hkReferencedObject {
public:
  virtual int getType() const;
  hkUlong m_userData;
};
struct hkpSetLocalTransformsConstraintAtom {
  hkUint16 m_type;
  hkTransformf m_transformA, m_transformB;
};
struct hkpSetLocalRotationsConstraintAtom {
  hkUint16 m_type;
  hkRotationf m_rotationA, m_rotationB;
};
struct hkpTwistLimitConstraintAtom {
  hkUint16 m_type;
  hkUint8 m_isEnabled, m_twistAxis, m_refAxis;
  float m_minAngle, m_maxAngle, m_angularLimitsTauFactor;
  hkUint8 m_padding[12];
};
struct hkpConeLimitConstraintAtom {
  hkUint16 m_type;
  hkUint8 m_isEnabled, m_twistAxisInA, m_refAxisInB, m_angleMeasurementMode, m_memOffsetToAngleOffset;
  float m_minAngle, m_maxAngle, m_angularLimitsTauFactor;
  hkUint8 m_padding[12];
};
struct hkp2dAngConstraintAtom {
  hkUint16 m_type;
  hkUint8 m_freeRotationAxis, m_padding[12];
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
  hkpSetLocalTransformsConstraintAtom m_transforms;
  char m_stabilizationMotorAndFriction[72];
  hkpAngLimitConstraintAtom m_angLimit;
  hkp2dAngConstraintAtom m_2dAng;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
  hkpSetLocalTransformsConstraintAtom m_transforms;
  char m_stabilizationMotorsAndFriction[128];
  hkpTwistLimitConstraintAtom m_twistLimit;
  hkpConeLimitConstraintAtom m_coneLimit, m_planesLimit;
};
class hkpHingeLimitsData : public hkpConstraintData {
public:
  hkpHingeLimitsData();
  hkpSetLocalRotationsConstraintAtom m_rotations;
  hkpAngLimitConstraintAtom m_angLimit;
  hkp2dAngConstraintAtom m_2dAng;
};
class hkpRagdollLimitsData : public hkpConstraintData {
public:
  hkpRagdollLimitsData();
  void setConeLimitStabilization(hkBool);
  hkpSetLocalRotationsConstraintAtom m_rotations;
  hkpTwistLimitConstraintAtom m_twistLimit;
  hkpConeLimitConstraintAtom m_coneLimit, m_planesLimit;
};
extern void hkReferencedObject_addReference(const hkReferencedObject *);
extern int hkError_messageWarning(int,const char*,const char*,int);
extern const char str_Unsupported_constraint_type_Cannot_gener[];
namespace hkpConstraintDataUtils {
// src: PC_PDB_2019 0x1417bf8c0
hkpConstraintData *createLimited(const hkpConstraintData *data) {
  hkpConstraintData *result = 0;
  switch (data->getType()) {
  case 2: {
    const hkpLimitedHingeConstraintData *hinge = static_cast<const hkpLimitedHingeConstraintData*>(data);
    hkpHingeLimitsData *limits = new hkpHingeLimitsData;
    limits->m_rotations.m_rotationA = hinge->m_transforms.m_transformA.getRotation();
    limits->m_rotations.m_rotationB = hinge->m_transforms.m_transformB.getRotation();
    limits->m_angLimit = hinge->m_angLimit;
    limits->m_2dAng = hinge->m_2dAng;
    result=limits;
    break;
  }
  case 7: {
    const hkpRagdollConstraintData *ragdoll = static_cast<const hkpRagdollConstraintData*>(data);
    hkpRagdollLimitsData *limits = new hkpRagdollLimitsData;
    limits->m_rotations.m_rotationA = ragdoll->m_transforms.m_transformA.getRotation();
    limits->m_rotations.m_rotationB = ragdoll->m_transforms.m_transformB.getRotation();
    limits->m_twistLimit = ragdoll->m_twistLimit;
    limits->m_planesLimit = ragdoll->m_planesLimit;
    limits->m_coneLimit = ragdoll->m_coneLimit;
    limits->setConeLimitStabilization(ragdoll->m_coneLimit.m_memOffsetToAngleOffset != 0);
    result=limits;
    break;
  }
  case 18: case 19:
    hkReferencedObject_addReference(result);
    return 0;
  default: {
    char assertBuf[512];
    hkErrStream ostr(assertBuf,sizeof(assertBuf));
    ostr << str_Unsupported_constraint_type_Cannot_gener;
    hkError_messageWarning(0xabbad7da,assertBuf,"Data\\hkpConstraintDataUtils.cpp",123);
    return 0;
  }
  }
  return result;
}
}
}   // namespace ns_hkpConstraintDataUtils_createLimited

// @f4 0x1417bfbe0  Havok/physics/constraint/data/hkpConstraintDataUtils.cpp:132
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkpConstraintDataUtils_getConstraintPivots {
// hkpConstraintDataUtils::getConstraintPivots  // src: PC_PDB_2019 0x1417bfbe0
#define HK_DISABLE_MATH_CONSTRUCTORS

// hkError::messageWarning (src: PDB 1.10.155): the shared map has no name at this address
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// a .rdata string with no name in the shared map
extern const char str_Unsupported_type_of_constraint_in_getCon[];
// a .rdata string with no name in the shared map
extern const char str_Data_hkpConstraintDataUtils_cpp[];

// src: PDB 1.10.155 (class, nested structs, enum, members, methods, parameter names, layouts, virtual slots)
class hkpSolverResults;
class hkpConstraintRuntime;
class hkpConstraintQueryIn;

// src: PDB 1.10.155 (struct, nested enums, member)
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
        TYPE_CONE_LIMIT = 0x10,
        TYPE_ANG_FRICTION = 0x11,
        TYPE_ANG_MOTOR = 0x12,
        TYPE_RAGDOLL_MOTOR = 0x13,
        TYPE_PULLEY = 0x14,
        TYPE_RACK_AND_PINION = 0x15,
        TYPE_COG_WHEEL = 0x16,
        TYPE_SETUP_STABILIZATION = 0x17,
        TYPE_3D_ANG = 0x18,
        TYPE_DEFORMABLE_3D_LIN = 0x19,
        TYPE_DEFORMABLE_3D_ANG = 0x1a,
        TYPE_OVERWRITE_PIVOT = 0x1b,
        TYPE_WHEEL_FRICTION = 0x1c,
        TYPE_CONTACT = 0x1d,
        FIRST_MODIFIER_TYPE = 0x1e,
        TYPE_MODIFIER_SOFT_CONTACT = 0x1e,
        TYPE_MODIFIER_MASS_CHANGER = 0x1f,
        TYPE_MODIFIER_VISCOUS_SURFACE = 0x20,
        TYPE_MODIFIER_MOVING_SURFACE = 0x21,
        TYPE_MODIFIER_IGNORE_CONSTRAINT = 0x22,
        TYPE_MODIFIER_CENTER_OF_MASS_CHANGER = 0x23,
        LAST_MODIFIER_TYPE = 0x23,
        TYPE_MAX = 0x24,
    };

    enum SolvingMethod
    {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1,
    };

    hkEnum<AtomType, unsigned short> m_type;
};

// src: PDB 1.10.155 (struct, base, members)
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    unsigned char unknown002[0xe];
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

// src: PDB 1.10.155 (struct, base, members)
struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    unsigned char unknown002[0xe];
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

// src: PDB 1.10.155 (class, nested structs, enum, members, methods, parameter names, layouts, virtual slots)
class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALLANDSOCKET = 0,
        CONSTRAINT_TYPE_HINGE = 1,
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_POINTTOPATH = 3,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL = 7,
        CONSTRAINT_TYPE_STIFFSPRING = 8,
        CONSTRAINT_TYPE_WHEEL = 9,
        CONSTRAINT_TYPE_GENERIC = 10,
        CONSTRAINT_TYPE_CONTACT = 11,
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13,
        CONSTRAINT_TYPE_POINTTOPLANE = 14,
        CONSTRAINT_TYPE_PULLEY = 15,
        CONSTRAINT_TYPE_ROTATIONAL = 0x10,
        CONSTRAINT_TYPE_HINGE_LIMITS = 0x12,
        CONSTRAINT_TYPE_RAGDOLL_LIMITS = 0x13,
        CONSTRAINT_TYPE_CUSTOM = 0x14,
        CONSTRAINT_TYPE_RACK_AND_PINION = 0x15,
        CONSTRAINT_TYPE_COG_WHEEL = 0x16,
        CONSTRAINT_TYPE_FIXED = 0x17,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 0x18,
        CONSTRAINT_TYPE_LINEAR_SLACK = 0x19,
        BEGIN_CONSTRAINT_CHAIN_TYPES = 0x64,
        CONSTRAINT_TYPE_STIFF_SPRING_CHAIN = 0x64,
        CONSTRAINT_TYPE_BALL_SOCKET_CHAIN = 0x65,
        CONSTRAINT_TYPE_POWERED_CHAIN = 0x66,
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual ~hkpConstraintData();
    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setMaximumLinearImpulse(float maxLinearImpulse);
    virtual void setMaximumAngularImpulse(float maxAngularImpulse);
    virtual void setBreachImpulse(float breachImpulse);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int bodyIdx);
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);
    virtual hkResult setInertiaStabilizationFactor(const float inertiaStabilizationFactor);
    virtual hkResult getInertiaStabilizationFactor(float& inertiaStabilizationFactorOut) const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int sizeOfRuntime) const;
    virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn& in, const hkpConstraintQueryOut& out);

    hkUlong m_userData;
};

// src: PDB 1.10.155 (classes, nested Atoms structs, members and layouts; atoms past the first are gaps by offset)
class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom m_pivots;
        unsigned char unknown030[0x20];
    };
    Atoms m_atoms;
};

// src: PDB 1.10.155 (class, nested Atoms struct, member)
class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        unsigned char unknown090[0x30];
    };
    Atoms m_atoms;
};

// src: PDB 1.10.155 (class, nested Atoms struct, member)
class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        unsigned char unknown090[0xc0];
    };
    Atoms m_atoms;
};

// src: PDB 1.10.155 (class, nested Atoms struct, member)
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        unsigned char unknown090[0x30];
    };
    Atoms m_atoms;
};

// src: PDB 1.10.155 (class, nested Atoms struct, member)
class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        unsigned char unknown090[0x80];
    };
    Atoms m_atoms;
};

// src: PDB 1.10.155 (class, nested Atoms struct, member)
class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        unsigned char unknown090[0xf0];
    };
    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
    hkResult getConstraintPivots(const hkpConstraintData* data, hkVector4f& pivotInAOut, hkVector4f& pivotInBOut);
}

// src: PC_PDB_2019 0x1417bfbe0
hkResult hkpConstraintDataUtils::getConstraintPivots(const hkpConstraintData* data, hkVector4f& pivotInAOut, hkVector4f& pivotInBOut)
{
    switch (data->getType())
    {
        case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
        {
            const hkpBallAndSocketConstraintData* ballData = static_cast<const hkpBallAndSocketConstraintData*>(data);
            pivotInAOut = ballData->m_atoms.m_pivots.m_translationA;
            pivotInBOut = ballData->m_atoms.m_pivots.m_translationB;
            break;
        }

        case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
        {
            const hkpFixedConstraintData* fixedData = static_cast<const hkpFixedConstraintData*>(data);
            pivotInAOut = fixedData->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotInBOut = fixedData->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }

        case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED:
        {
            const hkpDeformableFixedConstraintData* deformableData = static_cast<const hkpDeformableFixedConstraintData*>(data);
            pivotInAOut = deformableData->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotInBOut = deformableData->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }

        case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        {
            const hkpHingeConstraintData* hingeData = static_cast<const hkpHingeConstraintData*>(data);
            pivotInAOut = hingeData->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotInBOut = hingeData->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }

        case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
        {
            const hkpLimitedHingeConstraintData* limitedHingeData = static_cast<const hkpLimitedHingeConstraintData*>(data);
            pivotInAOut = limitedHingeData->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotInBOut = limitedHingeData->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }

        case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        {
            const hkpRagdollConstraintData* ragdollData = static_cast<const hkpRagdollConstraintData*>(data);
            pivotInAOut = ragdollData->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotInBOut = ragdollData->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }

        default:
        {
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << str_Unsupported_type_of_constraint_in_getCon;
                hkError_messageWarning(0xabbabf3b, assertBuf, str_Data_hkpConstraintDataUtils_cpp, 185);
            }
            pivotInAOut.setZero();
            pivotInBOut.setZero();
            return HK_FAILURE;
        }
    }

    return HK_SUCCESS;
}
}   // namespace ns_hkpConstraintDataUtils_getConstraintPivots
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417bfd10  Havok/physics/constraint/data/hkpConstraintDataUtils.cpp:197
namespace ns_hkpConstraintDataUtils_getConstraintMotors {

class hkpConstraintData : public hkReferencedObject {
public:
    enum ConstraintType {
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_RAGDOLL = 7
    };

    virtual int getType() const = 0;

protected:
    hkUlong m_userData;
};

struct hkpConstraintAtom {
    hkUint16 m_type;
};

struct hkpSetLocalTransformsConstraintAtom : hkpConstraintAtom {
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetupStabilizationAtom : hkpConstraintAtom {
    hkBool m_enabled;
    hkReal m_maxLinearImpulse;
    hkReal m_maxAngularImpulse;
    hkReal m_maxAngle;
};

struct hkpAngMotorConstraintAtom : hkpConstraintAtom {
    hkBool m_isEnabled;
    hkUint8 m_motorAxis;
    hkInt16 m_initializedOffset;
    hkInt16 m_previousTargetAngleOffset;
    hkInt16 m_correspondingAngLimitSolverResultOffset;
    hkReal m_targetAngle;
    hkpConstraintMotor* m_motor;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    __forceinline hkpConstraintMotor* getMotor() const { return m_atoms.m_angMotor.m_motor; }

private:
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpSetupStabilizationAtom m_setupStabilization;
        hkpAngMotorConstraintAtom m_angMotor;
    };
    Atoms m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData {
public:
    hkpConstraintMotor* getPlaneMotor() const;
};

extern hkpConstraintMotor* hkpRagdollConstraintData_getConeMotor(const hkpRagdollConstraintData*); // Cone motor getter.
extern hkpConstraintMotor* hkpRagdollConstraintData_getPlaneMotor(const hkpRagdollConstraintData*); // Twist motor getter.
extern int hkError_messageWarning(int id, const char* message, const char* file, int line);

namespace hkpConstraintDataUtils {
// src: PC_PDB_2019 0x1417bfd10
hkResult getConstraintMotors(const hkpConstraintData* data, hkpConstraintMotor*& motor0,
                             hkpConstraintMotor*& motor1, hkpConstraintMotor*& motor2)
{
    switch (data->getType()) {
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
        motor0 = static_cast<const hkpLimitedHingeConstraintData*>(data)->getMotor();
        motor1 = 0;
        motor2 = 0;
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL: {
        const hkpRagdollConstraintData* ragdoll = static_cast<const hkpRagdollConstraintData*>(data);
        motor0 = ragdoll->getPlaneMotor();
        motor1 = hkpRagdollConstraintData_getConeMotor(ragdoll);
        motor2 = hkpRagdollConstraintData_getPlaneMotor(ragdoll);
        break;
    }
    default: {
        motor0 = motor1 = motor2 = 0;
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "This type of constraint does not have motors";
            hkError_messageWarning(static_cast<int>(0xabbae233u), assertBuf, "Data\\hkpConstraintDataUtils.cpp", 222);
        }
        return HK_FAILURE;
    }
    }
    return HK_SUCCESS;
}
}
}   // namespace ns_hkpConstraintDataUtils_getConstraintMotors

// @f4 0x1417c16a0  Havok/physics/constraint/data/hkpConstraintDataUtils.cpp:918
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpHingeLimitsData {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" void hkString_memCpy(void* dst, const void* src, int nbytes);


struct hkMemoryRouter {
    unsigned char pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkpHingeLimitsData {
public:
    unsigned char pad[0x20];
    unsigned char m_atoms[0x90];

    void* operator new(size_t nbytes) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->m_heap->blockAlloc(static_cast<int>(nbytes));
    }

    hkpHingeLimitsData();
};

template <typename T>
T* hkpConstraintDataUtils_copyAtoms(const T* data);

// src: PC_PDB_2019 0x1417c16a0
template <>
hkpHingeLimitsData* hkpConstraintDataUtils_copyAtoms<hkpHingeLimitsData>(const hkpHingeLimitsData* data) {
    hkpHingeLimitsData* newData = new hkpHingeLimitsData();
    hkString_memCpy(newData->m_atoms, data->m_atoms, sizeof(newData->m_atoms));
    return newData;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpHingeLimitsData
