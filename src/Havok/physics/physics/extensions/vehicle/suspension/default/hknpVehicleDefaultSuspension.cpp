// Functions of Havok/physics/physics/extensions/vehicle/suspension/default/hknpVehicleDefaultSuspension in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"

// @f4 0x141f968d0  Havok/physics/physics/extensions/vehicle/suspension/default/hknpVehicleDefaultSuspension.cpp:14
namespace ns_hknpVehicleDefaultSuspension_calcSuspension {




// The motion of a body (0x80 bytes); only the members used here.
class hknpMotion
{
public:
    // The inverse mass is the fourth of the packed inverse inertia values.
    const hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        return invInertia.getComponent<3>();
    }

    hkVector4f       m_centerOfMass;      // 0x00
    hkQuaternionf    m_orientation;       // 0x10
    hkHalf           m_inverseInertia[4]; // 0x20
    unsigned char    unk28[0x18];
    hkVector4f       m_linearVelocity;    // 0x40
    hkVector4f       m_angularVelocity;   // 0x50
    hkVector4f       m_previousStepLinearVelocity;    // 0x60
    hkVector4f       m_previousStepAngularVelocity;   // 0x70
};

// Holds read access to a physics world for its scope (the same scope class as the verified BGSWaterUpdateI::Add
// 0x1407d7f90; with acquire/release written by hand the world pointer lands in rdi instead of the game's rsi).
class hknpReadAccessScope
{
public:
    explicit hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

// The physics world (layout from the 2019 PC symbols; only the members used here).
class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }
    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    unsigned char                  unk000[0x20];
    hkArray<hknpBody>              m_bodies;              // 0x20
    unsigned char                  unk030[0xb0];
    hkArray<hknpMotion>            m_motions;             // 0xe0
    unsigned char                  unk0f0[0x5a0];
    mutable hknpThreadSafetyCheck  m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 hknpVehicleData (only the wheel count is used here)
class hknpVehicleData
{
public:
    unsigned char    unk00[0x20];
    hkInt8           m_numWheels;            // 0x20
};

// src: PC_PDB_2019 hknpVehicleInstance (0x120; its action base holds the chassis body id at 0x18)
class hknpVehicleInstance : public hkReferencedObject
{
public:
    hkUlong          m_userData;             // 0x10 (hknpAction)
    hknpBodyId       m_body;                 // 0x18
    hknpWorld*       m_world;                // 0x20
    hknpVehicleData* m_data;                 // 0x28
};

struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

struct hknpVehicleWheelCollide
{
    struct CollisionDetectionWheelOutput
    {
        hkContactPoint m_contactPoint;          // 0x00
        hkReal m_contactFriction;               // 0x20
        hknpBodyId m_contactBodyId;             // 0x24
        hkUint32 m_contactShapeKey;             // 0x28
        hkReal m_currentSuspensionLength;       // 0x2c
        hkReal m_suspensionClosingSpeed;        // 0x30
        hkReal m_suspensionScalingFactor;       // 0x34
    };
};

class hknpVehicleSuspension : public hkReferencedObject
{
public:
    struct SuspensionWheelParameters
    {
        hkVector4f m_hardpointChassisSpace;
        hkVector4f m_directionChassisSpace;
        hkReal m_length;
    };

    virtual void calcSuspension(const hkReal deltaTime, const hknpVehicleInstance* vehicle,
        const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo, hkReal* suspensionForceOut) = 0;

    hkArray<SuspensionWheelParameters> m_wheelParams;
};

class hknpVehicleDefaultSuspension : public hknpVehicleSuspension
{
public:
    struct WheelSpringSuspensionParameters
    {
        hkReal m_strength;
        hkReal m_dampingCompression;
        hkReal m_dampingRelaxation;
    };

    virtual void calcSuspension(const hkReal deltaTime, const hknpVehicleInstance* vehicle,
        const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo, hkReal* suspensionForceOut);

    hkArray<WheelSpringSuspensionParameters> m_wheelSpringParams;
};

// src: PC_PDB_2019 0x141f968d0
void hknpVehicleDefaultSuspension::calcSuspension(const hkReal deltaTime, const hknpVehicleInstance* vehicle,
    const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo, hkReal* suspensionForceOut)
{
    // Q14: the body of hknpVehicleInstance::getChassisMotion written out, as in the verified sibling 0x141f957f0
    const hknpBody& chassis = vehicle->m_world->getBody(vehicle->m_body);
    const hknpMotion& motion = vehicle->m_world->getMotion(chassis.m_motionId);
    hkSimdFloat32 mass;
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(motion.getInverseMass());
    const hkReal chassisMass = mass.getReal();

    for (int w = 0; w < vehicle->m_data->m_numWheels; w++)
    {
        if (cdInfo[w].m_contactBodyId.isValid())
        {
            const hkReal lengthDiff = m_wheelParams[w].m_length - cdInfo[w].m_currentSuspensionLength;
            const hkReal springForce =
                lengthDiff * m_wheelSpringParams[w].m_strength * cdInfo[w].m_suspensionScalingFactor;

            const hkReal closingSpeed = cdInfo[w].m_suspensionClosingSpeed;
            const hkReal dampingCoefficient = !(closingSpeed >= 0.0f) ? m_wheelSpringParams[w].m_dampingCompression
                                                                    : m_wheelSpringParams[w].m_dampingRelaxation;
            const hkReal dampingForce = dampingCoefficient * closingSpeed;

            suspensionForceOut[w] = (springForce - dampingForce) * chassisMass;
        }
        else
        {
            suspensionForceOut[w] = 0.0f;
        }
    }
}
}   // namespace ns_hknpVehicleDefaultSuspension_calcSuspension
