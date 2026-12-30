// Functions of Havok/physics/physics/extensions/vehicle/aerodynamics/default/hknpVehicleDefaultAerodynamics in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpVehicleAerodynamics.h"

// @f4 0x141f957f0  Havok/physics/physics/extensions/vehicle/aerodynamics/default/hknpVehicleDefaultAerodynamics.cpp:37
namespace ns_hknpVehicleDefaultAerodynamics_calcAerodynamics {



// One physics body (0x90 bytes); only the members used here.
struct hknpBody
{
    const hkTransformf& getTransform() const { return m_transform; }

    hkTransformf     m_transform;   // 0x00
    unsigned char    unk40[0x28];
    hknpMotionId     m_motionId;    // 0x68
    unsigned char    unk6c[0x24];
};

// The motion of a body (0x80 bytes); only the members used here.
class hknpMotion
{
public:
    const hkVector4f& getLinearVelocity() const { return m_linearVelocity; }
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

// src: PC_PDB_2019 hknpVehicleData (only the chassis orientation is used here)
class hknpVehicleData
{
public:
    unsigned char    unk00[0x30];
    hkRotationf      m_chassisOrientation;   // 0x30
};

// src: PC_PDB_2019 hknpVehicleInstance (0x120; its action base holds the chassis body id at 0x18)
class hknpVehicleInstance : public hkReferencedObject
{
public:

    // src: PC_PDB_2019 (kept copy 0x141f95060)
    const hkTransformf& getChassisTransform() const { return m_world->getBody(m_body).getTransform(); }

    hkUlong          m_userData;             // 0x10 (hknpAction)
    hknpBodyId       m_body;                 // 0x18
    hknpWorld*       m_world;                // 0x20
    hknpVehicleData* m_data;                 // 0x28
};

class hknpVehicleAerodynamics : public hkReferencedObject
{
public:
    struct AerodynamicsDragOutput
    {
        hkVector4f m_aerodynamicsForce;    // 0x00
        hkVector4f m_aerodynamicsTorque;   // 0x10
    };

    virtual void calcAerodynamics(const hkReal deltaTime, const hknpVehicleInstance* vehicle, AerodynamicsDragOutput& dragInfoOut) = 0;
};

// src: PC_PDB_2019 hknpVehicleDefaultAerodynamics (0x30)
class hknpVehicleDefaultAerodynamics : public hknpVehicleAerodynamics
{
public:
    virtual void calcAerodynamics(const hkReal deltaTime, const hknpVehicleInstance* vehicle, AerodynamicsDragOutput& dragInfoOut);
    virtual hkReal calcAerodynamicDrag(hkReal forwardVelocity) const;   // 0x141f959f0
    virtual hkReal calcAerodynamicLift(hkReal forwardVelocity) const;   // src: reasoned name (slot 6)

    hkReal     m_airDensity;        // 0x10
    hkReal     m_frontalArea;       // 0x14
    hkReal     m_dragCoefficient;   // 0x18
    hkReal     m_liftCoefficient;   // 0x1c
    hkVector4f m_extraGravityws;    // 0x20
};

// src: PC_PDB_2019 0x141f957f0
void hknpVehicleDefaultAerodynamics::calcAerodynamics(const hkReal deltaTime, const hknpVehicleInstance* vehicle, AerodynamicsDragOutput& dragInfoOut)
{
    const hkTransformf& chassisTransform = vehicle->getChassisTransform();

    hkVector4f forwardDir;
    forwardDir._setRotatedDir(chassisTransform.getRotation(), vehicle->m_data->m_chassisOrientation.getColumn<1>());
    hkVector4f upDir;
    upDir._setRotatedDir(chassisTransform.getRotation(), vehicle->m_data->m_chassisOrientation.getColumn<0>());

    // Q14: the body of hknpVehicleInstance::getChassisMotion (kept copy 0x141f94fd0) written out: the game inlines it
    // here, a one-file /Ob1 build keeps the call
    const hknpBody& chassis = vehicle->m_world->getBody(vehicle->m_body);
    const hknpMotion& motion = vehicle->m_world->getMotion(chassis.m_motionId);
    const hkSimdFloat32 forwardVelocity = forwardDir.dot<3>(motion.getLinearVelocity());

    const hkReal drag = calcAerodynamicDrag(forwardVelocity.getReal());
    const hkReal lift = calcAerodynamicLift(forwardVelocity.getReal());

    dragInfoOut.m_aerodynamicsForce.setMul(forwardDir, hkSimdFloat32::fromFloat(drag));
    dragInfoOut.m_aerodynamicsForce.addMul(upDir, hkSimdFloat32::fromFloat(lift));

    hkSimdFloat32 mass;
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(motion.getInverseMass());
    hkVector4f extraGravity;
    extraGravity.setMul(mass, m_extraGravityws);
    dragInfoOut.m_aerodynamicsForce.add(extraGravity);
    dragInfoOut.m_aerodynamicsTorque.setZero();
}
}   // namespace ns_hknpVehicleDefaultAerodynamics_calcAerodynamics

// @f4 0x141f959f0  Havok/physics/physics/extensions/vehicle/aerodynamics/default/hknpVehicleDefaultAerodynamics.cpp:24
class hknpVehicleInstance;


class hknpVehicleDefaultAerodynamics : public hknpVehicleAerodynamics
{
public:
    virtual float calcAerodynamicDrag(float forwardSpeed) const;

private:
    float m_airDensity;
    float m_frontalArea;
    float m_dragCoefficient;
    float m_liftCoefficient;
};

// src: PC_PDB_2019 0x141f959f0
float hknpVehicleDefaultAerodynamics::calcAerodynamicDrag(float forwardSpeed) const
{
    return (-0.5f * m_airDensity * m_dragCoefficient * m_frontalArea) * hkMath::fabs(forwardSpeed) * forwardSpeed;
}

// @f4 0x141f95a30  Havok/physics/physics/extensions/vehicle/aerodynamics/default/hknpVehicleDefaultAerodynamics.cpp:31
// src: PC_PDB_2019 0x141f95a30

struct RatioSource
{
    unsigned char m_state[0x10];
    float m_a;
    float m_b;
    unsigned char m_gap[4];
    float m_c;
};

float hknpVehicleDefaultAerodynamics_calcAerodynamicLift(const RatioSource* self, float x)
{
    return self->m_a * 0.5f * self->m_c * self->m_b * x * x;
}

// @f4 0x141f95a50  Havok/physics/physics/extensions/vehicle/aerodynamics/hknpVehicleAerodynamics.h:48
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hknpVehicleAerodynamics_vftable[];

Object* hknpVehicleAerodynamics_ctor_hknpVehicleDefaultAerodynamics(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hknpVehicleAerodynamics_vftable;
    return apArg1;
}
