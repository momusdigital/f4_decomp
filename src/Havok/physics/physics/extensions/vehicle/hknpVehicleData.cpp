// Functions of Havok/physics/physics/extensions/vehicle/hknpVehicleData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f95270  Havok/physics/physics/extensions/vehicle/hknpVehicleData.cpp:38
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hkUint32 m_firstAttachedBodyId;
    hkUint32 m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hkUint16 m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    const hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        return invInertia.getComponent<3>();
    }
};

class hknpVehicleSuspension
{
public:
    struct SuspensionWheelParameters
    {
        hkVector4f m_hardpointChassisSpace;
        hkVector4f m_directionChassisSpace;
        float m_length;
    };
};

// src: reasoned (layout used here; the map names the struct hkVehicleFrictionDescription)
struct hkVehicleFrictionDescription
{
    struct AxisDescription
    {
        float m_frictionCircleYtab[16];
        float m_xStep;
        float m_xStart;
        float m_wheelSurfaceInertia;
        float m_wheelSurfaceInertiaInv;
        float m_wheelChassisMassRatio;
        float m_wheelRadius;
        float m_wheelRadiusInv;
        float m_wheelDownForceFactor;
        float m_wheelDownForceSumFactor;
        float fUnknown64; // meaning unknown
        float fUnknown68; // meaning unknown
    };

    struct Cinfo
    {
        hkVector4f m_wheelPosition[2];
        hkVector4f m_chassisCenterOfMass;
        hkVector4f m_directionRight;
        hkVector4f m_directionFront;
        hkVector4f m_directionUp;
        hkMatrix3f m_chassisFrictionInertiaInv;
        float m_chassisMassInv;
        float m_wheelMassRadius[2];
        float m_wheelRadius[2];
        float m_frictionEqualizer;
    };

    float m_wheelDistance;
    float m_chassisMassInv;
    AxisDescription m_axleDescr[2];
};

void hkVehicleFrictionDescriptionInitValues(const hkVehicleFrictionDescription::Cinfo& ci, hkVehicleFrictionDescription& out);

class hknpVehicleData : public hkReferencedObject
{
public:
    struct WheelComponentParams
    {
        float m_radius;
        float m_mass;
        float m_width;
        float m_friction;
        float m_viscosityFriction;
        float m_maxFriction;
        float m_slipAngle;
        float m_forceFeedbackMultiplier;
        float m_maxContactBodyAcceleration;
        hkInt8 m_axle;
    };

    virtual void init(const hkArray<hknpVehicleSuspension::SuspensionWheelParameters, hkContainerHeapAllocator>& suspensionWheelParams,
                      const hkTransformf& chassisTransform, const hknpMotion& motion);

    hkVector4f m_gravity;
    hkInt8 m_numWheels;
    hkRotationf m_chassisOrientation;
    float m_torqueRollFactor;
    float m_torquePitchFactor;
    float m_torqueYawFactor;
    float m_extraTorqueFactor;
    float m_maxVelocityForPositionalFriction;
    float m_chassisUnitInertiaYaw;
    float m_chassisUnitInertiaRoll;
    float m_chassisUnitInertiaPitch;
    float m_frictionEqualizer;
    float m_normalClippingAngleCos;
    float m_maxFrictionSolverMassRatio;
    hkArray<WheelComponentParams, hkContainerHeapAllocator> m_wheelParams;
    hkArray<hkInt8, hkContainerHeapAllocator> m_numWheelsPerAxle;
    hkVehicleFrictionDescription m_frictionDescription;
    hkVector4f m_chassisFrictionInertiaInvDiag;
    hkBool m_alreadyInitialised;
};

// src: PC_PDB_2019 0x141f95270
void hknpVehicleData::init(const hkArray<hknpVehicleSuspension::SuspensionWheelParameters, hkContainerHeapAllocator>& suspensionWheelParams,
                           const hkTransformf& chassisTransform, const hknpMotion& motion)
{
    m_alreadyInitialised = true;

    int numAxles = 0;
    for (int i = 0; i < m_numWheels; i++)
    {
        numAxles = hkMath::max2(m_wheelParams[i].m_axle + 1, numAxles);
    }
    if (numAxles > m_numWheelsPerAxle.getSize())
    {
        m_numWheelsPerAxle.setSize(numAxles);
    }
    for (int i = 0; i < m_numWheelsPerAxle.getSize(); i++)
    {
        m_numWheelsPerAxle[i] = 0;
    }
    for (int i = 0; i < m_numWheels; i++)
    {
        m_numWheelsPerAxle[m_wheelParams[i].m_axle]++;
    }

    // inverse inertia of the chassis, scaled by the torque factors
    {
        hkVector4f yawAxis; yawAxis.setAbs(m_chassisOrientation.getColumn<0>());
        hkVector4f rollAxis; rollAxis.setAbs(m_chassisOrientation.getColumn<1>());
        hkVector4f pitchAxis; pitchAxis.setAbs(m_chassisOrientation.getColumn<2>());
        hkVector4f unitDiagonal;
        // Q14: the scalar-first setMul/addMul overloads give the game's yaw + roll + pitch sum order
        unitDiagonal.setMul(hkSimdFloat32::fromFloat(m_torqueYawFactor / m_chassisUnitInertiaYaw), yawAxis);
        unitDiagonal.addMul(hkSimdFloat32::fromFloat(m_torqueRollFactor / m_chassisUnitInertiaRoll), rollAxis);
        unitDiagonal.addMul(hkSimdFloat32::fromFloat(m_torquePitchFactor / m_chassisUnitInertiaPitch), pitchAxis);
        unitDiagonal(3) = 1.0f;
        m_chassisFrictionInertiaInvDiag.setMul(unitDiagonal, motion.getInverseMass());
    }

    hkVehicleFrictionDescription::Cinfo ci;
    ci.m_chassisCenterOfMass.setTransformedInversePos(chassisTransform, motion.m_centerOfMassAndMassFactor);
    {
        hkMatrix3f in;
        in.getColumn<0>().setMul(chassisTransform.getRotation().getColumn<0>(), m_chassisFrictionInertiaInvDiag.getComponent<0>());
        in.getColumn<1>().setMul(chassisTransform.getRotation().getColumn<1>(), m_chassisFrictionInertiaInvDiag.getComponent<1>());
        in.getColumn<2>().setMul(chassisTransform.getRotation().getColumn<2>(), m_chassisFrictionInertiaInvDiag.getComponent<2>());
        ci.m_chassisFrictionInertiaInv.setMulInverse(in, chassisTransform.getRotation());
    }
    ci.m_chassisMassInv = motion.getInverseMass().getReal();
    ci.m_directionUp.setAbs(m_chassisOrientation.getColumn<0>());
    ci.m_directionFront.setAbs(m_chassisOrientation.getColumn<1>());
    ci.m_directionRight.setAbs(m_chassisOrientation.getColumn<2>());
    ci.m_frictionEqualizer = m_frictionEqualizer;
    // Q14: zeroed in a loop over the two axles (one 8-byte store, no zero register held across the function)
    for (int i = 0; i < 2; i++)
        ci.m_wheelMassRadius[i] = 0.0f;

    for (int i = 0; i < m_numWheels; i++)
    {
        const int axle = m_wheelParams[i].m_axle;
        ci.m_wheelRadius[axle] = m_wheelParams[i].m_radius;
        ci.m_wheelPosition[axle].setAddMul(suspensionWheelParams[i].m_hardpointChassisSpace,
                                           suspensionWheelParams[i].m_directionChassisSpace,
                                           hkSimdFloat32::fromFloat(suspensionWheelParams[i].m_length));
        ci.m_wheelMassRadius[axle] += m_wheelParams[i].m_mass * m_wheelParams[i].m_radius;
    }

    hkVehicleFrictionDescriptionInitValues(ci, m_frictionDescription);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f95650  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_signed_char_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f95650
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_signed_char_reserve

// @f4 0x141f956a0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_signed_char_setSize {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f956a0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_signed_char_setSize

// @f4 0x141f95700  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_signed_char_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f95700
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_signed_char_hkContainerHeapAllocator_setSize
