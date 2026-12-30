// Functions of Havok/physics/physics/dynamics/world/hknpWorldBodyCommands in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hkSignal2.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x1414b42b0  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:951
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_computeHardKeyFrame {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape* m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
  hkVector4f getCenterOfMassLocal() const {
    hkVector4f center;
    const hkRotationf &rot = m_transform.getRotation();
    hkSimdFloat32 x = rot.getColumn<0>().getComponent<3>();
    hkSimdFloat32 y = rot.getColumn<1>().getComponent<3>();
    hkSimdFloat32 z = rot.getColumn<2>().getComponent<3>();
    center.set(x, y, z, z);
    return center;
  }
};
struct ReadAccess {
    hknpThreadSafetyCheck& m_owner;
    ReadAccess(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~ReadAccess() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    hknpWorld* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
};
class hknpMotionPropertiesLibrary;
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(const hknpBodyId& id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.m_bodies[int(id.value())];
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.m_motions[int(id.value())];
        return motion;
    }
    void computeHardKeyFrame(hknpBodyId id, const hkVector4f& position, const hkQuaternionf& orientation,
                             float deltaTime, hkVector4f& linearVelocity, hkVector4f& angularVelocity) const;
};

extern const float real_379268aa;
extern const float real_3e79db23;

// src: PC_PDB_2019 0x1414b42b0
void hknpWorld::computeHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation,
                                    float deltaTime, hkVector4f& linearVelocity, hkVector4f& angularVelocity) const {
    ReadAccess read(m_threadSafetyCheck);
    hkSimdFloat32 step, inverseStep;
    step.setFromFloat(deltaTime);
    inverseStep.setReciprocal(step);
    const hknpBody& body = getBody(bodyId);
    const hknpMotion& motion = getMotion(body.m_motionId);

    const hkVector4f local = body.getCenterOfMassLocal();
    const hkVector4f& imaginary = targetOrientation.getImag();
    const hkSimdFloat32 real = targetOrientation.getRealPart();
    hkVector4f cross, center;
    const hkSimdFloat32 weight = real * real - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    center.setMul(imaginary.dot<3>(local), imaginary);
    center.addMul(weight, local);
    cross.setCross(imaginary, local);
    center.addMul(real, cross);
    center.add(center);
    center.add(targetPosition);
    linearVelocity.setSub(center, motion.m_centerOfMassAndMassFactor);
    linearVelocity.mul(inverseStep);
    linearVelocity.setW(hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    const hkRotationf* rotation;
    {
        ReadAccess transformRead(m_threadSafetyCheck);
        rotation = &getBody(bodyId).m_transform.getRotation();
    }
    hkQuaternionf bodyOrient, quatDif;
    bodyOrient.set(*rotation);
    quatDif.setMulInverse(targetOrientation, bodyOrient);
    quatDif.normalize<HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    if (!quatDif.hasValidAxis()) {
        angularVelocity.setZero();
        return;
    }
    float thetaAngle = quatDif.getAngle();
    if (thetaAngle < real_3e79db23) {
        thetaAngle = 2.0f * hkMath::asin(quatDif.m_vec.length<3>().getReal());
        if (thetaAngle < real_379268aa)
            thetaAngle = 0.0f;
    }
    hkSimdFloat32 stepAngle;
    stepAngle.setFromFloat(thetaAngle);
    quatDif.getAxis(angularVelocity);
    angularVelocity.mul(stepAngle * inverseStep);
}
}   // namespace ns_hknpWorld_computeHardKeyFrame
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414b5250  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:87
namespace ns_hknpWorld_setBodyMass {
// hkString::memCmp is a static member of class hkString in the game (SAH); the prelude declares a namespace function.
extern int hkString_memCmp(const void *buf1, const void *buf2, int n);

struct hknpCollisionFlags : hkFlags<void,int> { enum { IS_KEYFRAMED=4 }; };

struct hkMassProperties
{
    float m_volume, m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
    hkMassProperties() : m_volume(0), m_mass(0)
    { m_centerOfMass.setZero(); m_inertiaTensor.setZero(); }
};
struct hkDiagonalizedMassProperties
{
    float m_volume, m_mass;
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass, m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
    void unpack(hkMassProperties*) const;
};
struct hkCompressedMassProperties
{
    hkPackedVector3 m_centerOfMass;
    hkPackedVector3 m_inertia;
    hkPackedUnitVector<4> m_majorAxisSpace;
    float m_mass, m_volume;
    void unpack(hkMassProperties&) const;
    void unpack(hkDiagonalizedMassProperties*) const;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct MassConfig
    {
        enum Quality { LOW, MEDIUM, HIGH };
        Quality m_quality;
        float m_inertiaFactor, m_massOrNegativeDensity;
        MassConfig() : m_quality(LOW) { m_massOrNegativeDensity=-1.0f; m_inertiaFactor=1.5f; }
    };
    virtual void getType(); virtual void calcSize(); virtual void calcAabb();
    virtual void getMutationSignals(); virtual void getNumberOfSupportVertices(); virtual void getSupportVertices();
    virtual void getSupportingVertex(); virtual void convertVertexIdsToVertices(); virtual void getNumberOfFaces();
    virtual void getFaceInfo(); virtual void getFaceVertices(); virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces(); virtual void getSignedDistances(); virtual void getSignedDistanceContacts();
    virtual void createShapeKeyMask(); virtual void getShapeKeys(); virtual void getLeafShapes();
    virtual void castRayImpl(); virtual void queryPointImpl(); virtual void slot18();
    virtual void slot19(); virtual void selectLevelOfDetail();
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const;
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    signed char m_dispatchType;
    float m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
};
struct hknpShapeMassProperties : hkReferencedObject
{
    hkCompressedMassProperties m_compressedMassProperties;
};
struct hknpBody
{
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    unsigned short m_aabb[8];
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUlong m_userData;
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3], m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity, m_previousStepAngularVelocity;
    bool hasInfiniteMass() const
    { hkUint64 zero=0; return hkString_memCmp(m_inverseInertia,&zero,8)==0; }
    void setInfiniteMass()
    { m_inverseInertia[0].setZero(); m_inverseInertia[1].setZero(); m_inverseInertia[2].setZero(); m_inverseInertia[3].setZero(); m_motionPropertiesId=hknpMotionPropertiesId(2); }
    void setFromMassProperties(const hkMassProperties&, const hkTransformf&);
    void setMassFactor(hkSimdFloat32Parameter f) { m_centerOfMassAndMassFactor.setComponent<3>(f); }
    void setInverseMass(hkSimdFloat32Parameter invMass)
    {
        hkVector4f invInertia; invInertia.load<4>(m_inverseInertia);
        hkSimdFloat32 factor; factor.setReciprocal(invInertia.getComponent<3>()); factor.mul(invMass);
        invInertia.mul(factor); invInertia.setComponent<3>(invMass);
        invInertia.store<4,HK_IO_NATIVE_ALIGNED,HK_ROUND_NEAREST>(m_inverseInertia);
    }
};
class hknpThreadSafetyCheck
{
public:
    struct State
    {
        unsigned int m_numReaders:5;
        unsigned int m_numWriters:3;
        unsigned int m_writerThreadId:24;
    } m_state;
    hkUlong m_criticalSection[5];
    unsigned char m_enabled;
    void acquireReadAccess(); void releaseReadAccess();
    void acquireWriteAccess(); void releaseWriteAccess();
    struct ScopedWriteAccess
    {
        hknpThreadSafetyCheck& m_check;
        ScopedWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
        ~ScopedWriteAccess() { m_check.releaseWriteAccess(); }
    };
    struct ScopedReadAccess
    {
        hknpThreadSafetyCheck& m_check;
        ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }
    };
};
class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    virtual void addBodies(); virtual void removeBodies();
    virtual void markBodiesDirty(const hknpBodyId*, int);
};
class hknpWorld;
struct hknpWorldSignals
{
    void* m_otherSignals[17];
    hkSignal2<hknpWorld*,hknpBodyId> m_bodyChanged;
    void* m_laterSignals[11];
};
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    unsigned char m_otherFields[168];
};
class hknpMotionManager
{
public:
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    unsigned char m_otherFields[48];
};
class __declspec(align(16)) hknpWorld : public hkReferencedObject
{
public:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    unsigned char m_otherManagers[88];
    hknpBroadPhase* m_broadPhase;
    unsigned char m_otherWorldState[816];
    hknpWorldSignals m_signals;
    unsigned char m_remainingWorldState[248];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    hknpMotion& accessMotion(hknpMotionId id)
    {
        hknpThreadSafetyCheck::ScopedWriteAccess access(m_threadSafetyCheck);
        hknpMotion& motion=m_motionManager.m_motions[id.value()];
        return motion;
    }
    void rebuildBodyCollisionCaches(hknpBodyId);
    void setBodyMass(hknpBodyId bodyId, float massOrNegativeDensity);
};

static_assert(sizeof(hkPackedVector3)==8,"packed vector");
static_assert(sizeof(hknpBodyId)==4,"body identifier");
static_assert(sizeof(hknpMotionPropertiesId)==2,"motion properties identifier");
static_assert(sizeof(hkMassProperties)==80,"mass properties");
static_assert(sizeof(hkDiagonalizedMassProperties)==64,"diagonalized properties");
static_assert(sizeof(hkCompressedMassProperties)==32,"compressed properties");
static_assert(sizeof(hknpShapeMassProperties)==48,"shape mass properties");
static_assert(sizeof(hknpShape)==48,"shape");
static_assert(sizeof(hknpBody)==144,"body");
static_assert(sizeof(hknpMotion)==128,"motion");
static_assert(sizeof(hknpBodyManager)==200,"body manager");
static_assert(sizeof(hknpMotionManager)==72,"motion manager");
static_assert(sizeof(hknpWorldSignals)==232,"world signals");
static_assert(sizeof(hknpThreadSafetyCheck)==56,"thread safety check");
static_assert(sizeof(hknpWorld)==1744,"world");

static_assert(offsetof(hkCompressedMassProperties,m_majorAxisSpace)==16,"compressed principal axes");
static_assert(offsetof(hkCompressedMassProperties,m_mass)==24,"compressed mass");
static_assert(offsetof(hkCompressedMassProperties,m_volume)==28,"compressed volume");
static_assert(offsetof(hknpBody,m_flags)==64,"body flags");
static_assert(offsetof(hknpBody,m_shape)==72,"body shape");
static_assert(offsetof(hknpBody,m_nextAttachedBodyId)==100,"attached body link");
static_assert(offsetof(hknpBody,m_motionId)==104,"body motion");
static_assert(offsetof(hknpBody,m_broadPhaseId)==108,"broadphase identifier");
static_assert(offsetof(hknpMotion,m_inverseInertia)==32,"packed inverse inertia");
static_assert(offsetof(hknpMotion,m_motionPropertiesId)==56,"motion properties");
static_assert(offsetof(hknpShape,m_properties)==32,"shape properties");
static_assert(offsetof(hknpShapeMassProperties,m_compressedMassProperties)==16,"compressed property member");
static_assert(offsetof(hknpWorld,m_bodyManager)==16,"world body manager");
static_assert(offsetof(hknpWorld,m_motionManager)==216,"world motion manager");
static_assert(offsetof(hknpWorld,m_broadPhase)==376,"world broadphase");
static_assert(offsetof(hknpWorld,m_signals)==1200,"world signals");
static_assert(offsetof(hknpWorld,m_threadSafetyCheck)==1680,"world access guard");

// src: PC_PDB_2019 0x1414b5250
void hknpWorld::setBodyMass(hknpBodyId bodyId, float massOrNegativeDensity)
{
    hknpThreadSafetyCheck::ScopedWriteAccess access(m_threadSafetyCheck);
    hknpBody& body=m_bodyManager.m_bodies[bodyId.value()];
    if(body.m_broadPhaseId+1u!=0u)
    { hknpThreadSafetyCheck::ScopedReadAccess access(m_threadSafetyCheck); }
    hknpMotion& motion=accessMotion(body.m_motionId);
    if(massOrNegativeDensity==0.0f)
    {
        if(!motion.hasInfiniteMass())
        {
            motion.setInfiniteMass();
            body.m_flags.orWith(hknpCollisionFlags::IS_KEYFRAMED);
            if(body.m_broadPhaseId+1u!=0u) m_broadPhase->markBodiesDirty(&bodyId,1);
            rebuildBodyCollisionCaches(bodyId);
            hknpBodyId nextAttachedBodyId=body.m_nextAttachedBodyId;
            while(nextAttachedBodyId.isValid() && nextAttachedBodyId!=bodyId)
            {
                hknpBody& attached=m_bodyManager.m_bodies[nextAttachedBodyId.value()];
                attached.m_flags.orWith(hknpCollisionFlags::IS_KEYFRAMED);
                if(attached.m_broadPhaseId+1u!=0u) m_broadPhase->markBodiesDirty(&nextAttachedBodyId,1);
                rebuildBodyCollisionCaches(nextAttachedBodyId);
                nextAttachedBodyId=attached.m_nextAttachedBodyId;
            }
        }
    }
    else
    {
        if(motion.hasInfiniteMass())
        {
            hkMassProperties massProperties;
            hkReferencedObject* property=body.m_shape->m_properties ? body.m_shape->m_properties->accessProperty(0xf100) : 0;
            if(property)
                static_cast<hknpShapeMassProperties*>(property)->m_compressedMassProperties.unpack(massProperties);
            else
            {
                hkDiagonalizedMassProperties dmp;
                hknpShape::MassConfig massConfig;
                body.m_shape->buildMassProperties(massConfig,dmp);
                dmp.unpack(&massProperties);
            }
            hkSimdFloat32 massFactor;
            if(massOrNegativeDensity>0.0f) massFactor.setFromFloat(massOrNegativeDensity/massProperties.m_mass);
            else
            {
                float mass=-(massProperties.m_volume*massOrNegativeDensity);
                massFactor.setFromFloat(mass/massProperties.m_mass);
            }
            massProperties.m_mass*=massFactor.getReal();
            massProperties.m_inertiaTensor.mul(massFactor);
            const hkSimdFloat32 px=body.m_transform.getColumn<0>().getComponent<3>();
            const hkSimdFloat32 py=body.m_transform.getColumn<1>().getComponent<3>();
            const hkSimdFloat32 pz=body.m_transform.getColumn<2>().getComponent<3>();
            massProperties.m_centerOfMass.set(px,py,pz,pz);
            motion.setFromMassProperties(massProperties,body.m_transform);
            motion.setMassFactor(massFactor);
            motion.m_motionPropertiesId=hknpMotionPropertiesId(1);
            rebuildBodyCollisionCaches(bodyId);
        }
        else
        {
            hkDiagonalizedMassProperties dmp;
            hkReferencedObject* property=body.m_shape->m_properties ? body.m_shape->m_properties->accessProperty(0xf100) : 0;
            if(property)
                static_cast<hknpShapeMassProperties*>(property)->m_compressedMassProperties.unpack(&dmp);
            else
            {
                hknpShape::MassConfig massConfig;
                body.m_shape->buildMassProperties(massConfig,dmp);
            }
            if(massOrNegativeDensity<=0.0f) massOrNegativeDensity=-(dmp.m_volume*massOrNegativeDensity);
            hkSimdFloat32 mass=hkSimdFloat32::fromFloat(massOrNegativeDensity);
            hkSimdFloat32 invMass; invMass.setReciprocal(mass);
            hkSimdFloat32 massFactor; massFactor.setReciprocal(hkSimdFloat32::fromFloat(dmp.m_mass)); massFactor.mul(mass);
            motion.setInverseMass(invMass);
            motion.setMassFactor(massFactor);
        }
        body.m_flags.andWith(~hknpCollisionFlags::IS_KEYFRAMED);
        if(body.m_broadPhaseId+1u!=0u) m_broadPhase->markBodiesDirty(&bodyId,1);
        hknpBodyId nextAttachedBodyId=body.m_nextAttachedBodyId;
        while(nextAttachedBodyId.isValid() && nextAttachedBodyId!=bodyId)
        {
            hknpBody& attached=m_bodyManager.m_bodies[nextAttachedBodyId.value()];
            attached.m_flags.andWith(~hknpCollisionFlags::IS_KEYFRAMED);
            if(attached.m_broadPhaseId+1u!=0u) m_broadPhase->markBodiesDirty(&nextAttachedBodyId,1);
            nextAttachedBodyId=attached.m_nextAttachedBodyId;
        }
    }
    m_signals.m_bodyChanged.fire(this,bodyId);
}
}   // namespace ns_hknpWorld_setBodyMass
