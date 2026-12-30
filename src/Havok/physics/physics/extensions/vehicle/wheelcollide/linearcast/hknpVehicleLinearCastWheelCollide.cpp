// Functions of Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkcdRay.h"
#include <string.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "fields/hknpVehicleLinearCastWheelCollide.h"

// @f4 0x141f9be40  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:120
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpVehicleLinearCastWheelCollide_init {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpVehicleInstance;


struct hknpVehicleData
{
    struct WheelComponentParams
    {
        float m_radius;         // 0x00
        float m_mass;           // 0x04
        float m_width;          // 0x08
        float m_friction;       // 0x0c
        float m_viscosityFriction;
        float m_maxFriction;
        float m_slipAngle;
        float m_forceFeedbackMultiplier;
        float m_maxContactBodyAcceleration;
        hkInt8 m_axle;
    };

    char m_pad00[0x20];
    hkUint8 m_numWheels;                                                    // 0x20
    char m_pad21[0x90 - 0x21];
    hkArray<WheelComponentParams, hkContainerHeapAllocator> m_wheelParams;   // 0x90
};

class hknpUnaryAction
{
public:
    char m_pad00[0x18];
    hknpBodyId m_body;          // 0x18
};

class hknpVehicleInstance : public hknpUnaryAction
{
public:
    char m_pad1c[0x28 - 0x1c];
    hknpVehicleData* m_data;    // 0x28
};

class hknpVehicleLinearCastWheelCollide
{
public:
    struct WheelState
    {
        hkVector4f m_aabb[2];           // 0x00
        const hknpConvexShape* m_shape; // 0x20
        hkVector4f m_transform[4];      // 0x30
        hkVector4f m_to;                // 0x70
    };

    virtual ~hknpVehicleLinearCastWheelCollide();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void init(const hknpVehicleInstance* vehicle);

    hknpConvexShape* createWheelShape(float width, float radius);
    void updateWheelState(const hknpVehicleInstance* vehicle, hkUint8 wheelIndex);

    char m_pad08[0x18 - 8];
    hkArray<WheelState, hkContainerHeapAllocator> m_wheelStates;    // 0x18
    float m_maxExtraPenetration;                                    // 0x28
    float m_startPointTolerance;                                    // 0x2c
    hknpBodyId m_chassisBody;                                       // 0x30
};

// src: PC_PDB_2019 0x141f9be40
void hknpVehicleLinearCastWheelCollide::init(const hknpVehicleInstance* vehicle)
{
    const int numWheels = vehicle->m_data->m_numWheels;

    if (m_wheelStates.getSize() == 0)
    {
        m_wheelStates.setSize(numWheels);
        for (hkUint8 i = 0; i < numWheels; ++i)
        {
            const hknpVehicleData::WheelComponentParams& params = vehicle->m_data->m_wheelParams[i];
            m_wheelStates[i].m_shape = createWheelShape(params.m_width, params.m_radius);
        }
    }

    for (hkUint8 i = 0; i < numWheels; ++i)
    {
        updateWheelState(vehicle, i);
    }

    m_chassisBody = vehicle->m_body;
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_init
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f9bf40  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:103
namespace ns_hknpVehicleLinearCastWheelCollide_createWheelShape {


hknpConvexShape* createCylinderShape(float halfWidth, float radius, int numVertices, const hkVector4f& axis);

class hknpVehicleLinearCastWheelCollide {
public:
    hknpConvexShape* createWheelShape(float width, float radius);
};

// src: PC_PDB_2019 0x141f9bf40 (the cylinder helper lives in an anonymous namespace and keeps its placeholder)
hknpConvexShape* hknpVehicleLinearCastWheelCollide::createWheelShape(float width, float radius) {
    hkVector4f up;
    up.set(0.0f, 0.0f, 1.0f, 0.0f);
    return createCylinderShape(width * 0.5f, radius, 32, up);
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_createWheelShape

// @f4 0x141f9bf80  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:49
namespace ns_hknpVehicleLinearCastWheelCollide_setWheelShapes {
class hknpVehicleData {public:unsigned __int64 field00,field08,field10,field18;hkUint8 m_numWheels;};
class hknpVehicleInstance {public:unsigned __int64 field00,field08,field10,field18,field20;hknpVehicleData* m_data;};
class hknpVehicleLinearCastWheelCollide {public:struct WheelState {unsigned __int64 field00,field08,field10,field18;hknpShape* m_shape;unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78;};unsigned __int64 field00,field08,field10;hkArray<WheelState,hkContainerHeapAllocator> m_wheelStates;void setWheelShapes(hknpVehicleInstance const*,hkArray<hknpShape*,hkContainerHeapAllocator> const&);};
// src: PC_PDB_2019 0x141f9bf80
void hknpVehicleLinearCastWheelCollide::setWheelShapes(hknpVehicleInstance const* vehicle,hkArray<hknpShape*,hkContainerHeapAllocator> const& shapes){int numWheels=vehicle->m_data->m_numWheels;m_wheelStates.setSize(numWheels);for(hkUint8 i=0;i<numWheels;++i){m_wheelStates[i].m_shape=shapes[i];shapes[i]->addReference();}}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_setWheelShapes

// @f4 0x141f9c050  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:182
extern void hknpVehicleLinearCastWheelCollide_updateWheelState(uint64_t, uint64_t, uint64_t);

void hknpVehicleLinearCastWheelCollide_updateBeforeCollisionDetection(int64_t self,uint64_t vehicle)
{
  int wheelStates_m_size;
  uint8_t index;

  wheelStates_m_size = ((fields::hknpVehicleLinearCastWheelCollide *)self)->m_wheelStates_m_size;
  index = 0;
  if (0 < wheelStates_m_size) {
    do {
      hknpVehicleLinearCastWheelCollide_updateWheelState((uint64_t)(self), (uint64_t)(vehicle), (uint64_t)(index));
      index = index + 1;
    } while ((int)(uint32_t)index < wheelStates_m_size);
  }
  return;
}

// @f4 0x141f9c0c0  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:341
// Empty stub: returns immediately without touching any state.
void hknpVehicleLinearCastWheelCollide_addToWorld() {
}

// @f4 0x141f9c0d0  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:347
// Empty stub: returns immediately without touching any state.
void hknpVehicleLinearCastWheelCollide_removeFromWorld() {
}

// @f4 0x141f9c0e0  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:353
// Empty stub: returns immediately without touching any state.
void hknpVehicleLinearCastWheelCollide_setCollisionFilterInfo() {
}

// @f4 0x141f9c0f0  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:359
void hknpVehicleLinearCastWheelCollide_centerWheelContactPoint();

void hknpVehicleLinearCastWheelCollide_wheelCollideCallback(void)
{
    hknpVehicleLinearCastWheelCollide_centerWheelContactPoint();
    return;
}

// @f4 0x141f9c100  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:365
namespace ns_hknpVehicleLinearCastWheelCollide_centerWheelContactPoint {
// src: PC_PDB_2019 0x141f9c100



struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};


class hknpVehicleWheelCollide
{
public:
    struct CollisionDetectionWheelOutput
    {
        hkContactPoint m_contactPoint;
        hknpBodyId m_contactBodyId;
        float m_contactFriction;
        unsigned int m_contactShapeKey;
        float m_currentSuspensionLength;
        float m_suspensionClosingSpeed;
        float m_suspensionScalingFactor;
        char m_pad38[8];
    };
};





class hknpVehicleInstance;

class hknpVehicleLinearCastWheelCollide
{
public:
    struct WheelState
    {
        char m_pad00[0x30];
        hkTransformf m_transform;
        char m_pad70[0x10];
    };

    char m_pad00[0x18];
    hkArray<WheelState, hkContainerHeapAllocator> m_wheelStates;

    void centerWheelContactPoint(
        const hknpVehicleInstance* vehicle,
        unsigned char wheelIndex,
        hknpVehicleWheelCollide::CollisionDetectionWheelOutput& cdInfo) const;
};

void hknpVehicleLinearCastWheelCollide::centerWheelContactPoint(
    const hknpVehicleInstance* vehicle,
    unsigned char wheelIndex,
    hknpVehicleWheelCollide::CollisionDetectionWheelOutput& cdInfo) const
{
    const WheelState& wheelState = m_wheelStates[wheelIndex];

    hkVector4f positionWheelSpace;
    positionWheelSpace.setTransformedInversePos(wheelState.m_transform, cdInfo.m_contactPoint.m_position);

    positionWheelSpace.zeroComponent<2>();

    hkVector4f newPosition;
    newPosition.setTransformedPos(wheelState.m_transform, positionWheelSpace);

    cdInfo.m_contactPoint.m_position = newPosition;
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_centerWheelContactPoint

// @f4 0x141f9c170  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:159
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpVehicleLinearCastWheelCollide_collideWheels {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpWorld;

struct hknpCollisionResult {
    struct BodyInfo {
        hkUint32 m_bodyId;
        hkUint16 m_shapeTag;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    hknpCollisionResult() {
        m_position.setZero();
        m_normal.setZero();
        m_userData = 0;
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_queryBodyInfo.m_shapeTag = 0xffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hitBodyInfo.m_shapeTag = 0xffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_userData;
};

class hknpVehicleData : public hkReferencedObject {
public:
    uint8_t pad10[0x10];
    hkUint8 m_numWheels;
};

class hknpVehicleInstance {
public:
    uint8_t pad00[0x28];
    hknpVehicleData* m_data;
};

class hknpVehicleWheelCollide : public hkReferencedObject {
public:
    struct CollisionDetectionWheelOutput {
        uint8_t data[64];
    };

    virtual void init() {}
    virtual void collideWheels(float deltaTime, const hknpVehicleInstance* vehicle,
                               CollisionDetectionWheelOutput* cdInfoOut, hknpWorld* world) = 0;
};

class hknpVehicleLinearCastWheelCollide : public hknpVehicleWheelCollide {
public:
    virtual void collideWheels(float deltaTime, const hknpVehicleInstance* vehicle,
                               CollisionDetectionWheelOutput* cdInfoOut, hknpWorld* world);
    virtual void updateBeforeCollisionDetection() {}
    virtual void addToWorld() {}
    virtual void removeFromWorld() {}
    virtual void setCollisionFilterInfo() {}
    virtual void updateWheelState(const hknpVehicleInstance* vehicle, hkUint8 wheelNum,
                                  CollisionDetectionWheelOutput& cdInfoOut) {}
    virtual hkBool castSingleWheel(const hknpVehicleInstance* vehicle, hkUint8 wheelNum,
                                   hknpWorld* world, hknpCollisionResult& linearCastOutput) {
        return false;
    }
    virtual void calcSingleWheelGroundContact(const hknpVehicleInstance* vehicle, hkUint8 wheelNum,
                                              const hknpCollisionResult& linearCastOutput,
                                              hknpWorld* world,
                                              CollisionDetectionWheelOutput& cdInfoOut) {}
    virtual void updateWheelNotTouchingGround(const hknpVehicleInstance* vehicle, hkUint8 wheelNum,
                                              CollisionDetectionWheelOutput& cdInfoOut) {}
};

// src: PC_PDB_2019 0x141f9c170
void hknpVehicleLinearCastWheelCollide::collideWheels(
    float deltaTime,
    const hknpVehicleInstance* vehicle,
    hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfoOut,
    hknpWorld* world) {
    (void)deltaTime;
    int numWheels = vehicle->m_data->m_numWheels;
    for (hkUint8 wheelNum = 0; wheelNum < numWheels; ++wheelNum) {
        CollisionDetectionWheelOutput& currentWheelInfo = cdInfoOut[wheelNum];
        hknpCollisionResult linearCastOutput;
        if (castSingleWheel(vehicle, wheelNum, world, linearCastOutput)) {
            calcSingleWheelGroundContact(vehicle, wheelNum, linearCastOutput, world, currentWheelInfo);
        } else {
            updateWheelNotTouchingGround(vehicle, wheelNum, currentWheelInfo);
        }
        updateWheelState(vehicle, wheelNum, currentWheelInfo);
    }
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_collideWheels
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f9c2f0  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:321
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpVehicleLinearCastWheelCollide_updateWheelState {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f9c2f0

struct hknpBodyId {
    hkInt32 m_serialAndIndex;

    hkInt32 getIndex() const { return m_serialAndIndex; }
};

struct hknpMotionId {
    hkInt32 m_value;

    hkInt32 getIndex() const { return m_value; }
};

class hknpVehicleDriverInput;
class hknpVehicleSteering;
class hknpVehicleEngine;
class hknpVehicleTransmission;
class hknpVehicleBrake;
class hknpVehicleAerodynamics;
class hknpTyremarksInfo;
class hknpVehicleVelocityDamper;
class hknpVehicleDriverInputStatus;
class hknpVehicleWheelCollide;

struct hknpThreadSafetyCheck {
    hkUint64 m_state;
    hkUint32 m_enabled;
    hkUint32 m_flags;

    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess {
        hknpThreadSafetyCheck* m_check;
        ReadAccess(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
        ~ReadAccess() { m_check->releaseReadAccess(); }
    };
};

struct __declspec(align(16)) hknpBody {
    hkTransformf m_transform;
    hkUint16 m_aabbMinX;
    hkUint16 m_aabbMinY;
    hkUint16 m_aabbMinZ;
    hkUint16 m_aabbKey;
    hkUint16 m_aabbMaxX;
    hkUint16 m_aabbMaxY;
    hkUint16 m_aabbMaxZ;
    hkUint16 m_aabbPad;
    const hknpShape* m_shape;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint16 m_materialId;
    hkUint16 m_qualityId;
    hkUint64 m_userData;
    hkUint16 m_spuFlags;
    hkUint8 m_maxTimDistance;
    hkUint8 m_timAngle;
    hkUint32 m_activationPriority;
    hkVector4f m_reserved;

    hknpMotionId getMotionId() const { return m_motionId; }
};


struct hknpBodyManager {
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkTransformf m_storage0;
    hkTransformf m_storage1;
    hkVector4f m_storage2;
    hkVector4f m_storage3;
    hkVector4f m_storage4;
};

struct hknpMotionManager {
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
};

struct hknpWorldSubsystemBlock {
    hkTransformf m_block0;
    hkTransformf m_block1;
    hkTransformf m_block2;
    hkTransformf m_block3;
};

class hknpWorld : public hkReferencedObject {
public:
    hkUint64 m_userData;
    hkUint64 m_worldFlags;
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpWorldSubsystemBlock m_broadPhaseStorage;
    hknpWorldSubsystemBlock m_narrowPhaseStorage;
    hknpWorldSubsystemBlock m_solverStorage;
    hknpWorldSubsystemBlock m_simulationStorage;
    hknpWorldSubsystemBlock m_eventStorage;
    hkTransformf m_collisionDispatcherStorage;
    hkTransformf m_materialLibraryStorage;
    hkVector4f m_qualityLibraryStorage0;
    hkVector4f m_qualityLibraryStorage1;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    const hknpBody& getBody(hknpBodyId bodyId) const {
        hknpThreadSafetyCheck::ReadAccess guard(&m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.getIndex()];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const {
        hknpThreadSafetyCheck::ReadAccess guard(&m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.getIndex()];
    }
};

class hknpUnaryAction : public hkReferencedObject {
public:
    hkUlong m_userData;
    hknpBodyId m_bodyId;

    hknpBodyId getBodyId() const { return m_bodyId; }
};

class hknpVehicleData : public hkReferencedObject {
public:
    hkVector4f m_gravity;
    hkInt8 m_numWheels;
    hkBool m_alreadyInitialised;
    hkRotationf m_chassisOrientation;
};

class hknpVehicleSuspension : public hkReferencedObject {
public:
    struct SuspensionWheelParameters {
        hkVector4f m_hardpointChassisSpace;
        hkVector4f m_directionChassisSpace;
        hkReal m_length;
    };

    hkArray<SuspensionWheelParameters, hkContainerHeapAllocator> m_wheelParams;
};

class hknpVehicleInstance : public hknpUnaryAction {
public:
    struct __declspec(align(16)) WheelInfo {
        hkVector4f m_contactPosition;
        hkVector4f m_contactNormal;
        hkReal m_contactFriction;
        hknpBodyId m_contactBodyId;
        hkUint32 m_contactShapeKey;
        hkReal m_contactWeight;
        hkVector4f m_hardPointWs;
        hkVector4f m_rayEndPointWs;
        hkReal m_currentSuspensionLength;
        hkBool m_isInContact;
        hkReal m_spinVelocity;
        hkReal m_spinAngle;
        hkVector4f m_suspensionDirectionWs;
        hkVector4f m_spinAxisChassisSpace;
        hkVector4f m_spinAxisWs;
        hkQuaternionf m_steeringOrientationChassisSpace;
        hkReal m_skidEnergyDensity;
        hkReal m_sideForce;
        hkReal m_forwardSlipVelocity;
        hkReal m_sideSlipVelocity;
        hkVector4f m_extraInfo;
    };

    hknpWorld* m_world;
    hknpVehicleData* m_data;
    hknpVehicleDriverInput* m_driverInput;
    hknpVehicleSteering* m_steering;
    hknpVehicleEngine* m_engine;
    hknpVehicleTransmission* m_transmission;
    hknpVehicleBrake* m_brake;
    hknpVehicleSuspension* m_suspension;
    hknpVehicleAerodynamics* m_aerodynamics;
    hknpVehicleWheelCollide* m_wheelCollide;
    hknpTyremarksInfo* m_tyreMarks;
    hknpVehicleVelocityDamper* m_velocityDamper;
    hkArray<WheelInfo, hkContainerHeapAllocator> m_wheelsInfo;

    const hknpWorld* getWorld() const { return m_world; }
};

class hknpVehicleWheelCollide : public hkReferencedObject {
public:
    hkBool m_alreadyUsed;
    hkUint8 m_type;
};

class hknpVehicleLinearCastWheelCollide : public hknpVehicleWheelCollide {
public:
    struct __declspec(align(16)) WheelState {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const hknpShape* m_shape;
        hkTransformf m_transform;
        hkVector4f m_to;
    };

    hkArray<WheelState, hkContainerHeapAllocator> m_wheelStates;
    hkReal m_maxExtraPenetration;
    hkReal m_startPointTolerance;
    hknpBodyId m_chassisBody;

    void updateWheelState(const hknpVehicleInstance* vehicle, hkUint8 wheelNum);
};

void hknpVehicleLinearCastWheelCollide::updateWheelState(const hknpVehicleInstance* vehicle, hkUint8 wheelNum) {
    const hknpVehicleInstance::WheelInfo& wheelInfo = vehicle->m_wheelsInfo[wheelNum];
    WheelState& wheelState = m_wheelStates[wheelNum];

    const hknpBody& chassisBody = vehicle->getWorld()->getBody(vehicle->getBodyId());
    const hknpMotion& chassisMotion = vehicle->getWorld()->getMotion(chassisBody.getMotionId());

    hkQuaternionf rotation;
    rotation.setMul(chassisMotion.m_orientation, wheelInfo.m_steeringOrientationChassisSpace);

    hkRotationf rot;
    rot.setColumn<0>(vehicle->m_data->m_chassisOrientation.getColumn<1>());
    rot.setColumn<1>(vehicle->m_data->m_chassisOrientation.getColumn<0>());
    rot.setColumn<2>(vehicle->m_data->m_chassisOrientation.getColumn<2>());

    hkQuaternionf orient;
    orient.set(rot);
    rotation.setMul(rotation, orient);

    wheelState.m_transform.set(rotation, wheelInfo.m_hardPointWs);

    hkSimdFloat32 suspensionLength =
        hkSimdFloat32::fromFloat(vehicle->m_suspension->m_wheelParams[wheelNum].m_length);
    wheelState.m_to.setAddMul(wheelInfo.m_hardPointWs, wheelInfo.m_suspensionDirectionWs, suspensionLength);
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_updateWheelState
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f9c520  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:303
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpVehicleLinearCastWheelCollide_calcAabbOfWheel {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpVehicleData
{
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

	hkUint8 m_pad0[0x90];
	WheelComponentParams* m_wheelParams;
};

class hknpVehicleInstance
{
public:
	hkUint8 m_pad0[0x28];
	hknpVehicleData* m_data;
};

struct hkTransformLayout
{
	hkVector4f m_col0;
	hkVector4f m_col1;
	hkVector4f m_col2;
	hkVector4f m_translation;
};

class hknpVehicleLinearCastWheelCollide
{
public:
	struct WheelState
	{
		hkUint8 m_pad0[0x30];
		hkTransformLayout m_transform;
		hkVector4f m_to;
	};

	hkUint8 m_pad0[0x18];
	hkArray<WheelState> m_wheelStates;

	void calcAabbOfWheel(const hknpVehicleInstance* vehicle, hkUint8 wheelNum, hkAabb& aabbOut) const;
};

// src: PC_PDB_2019 0x141f9c520
void hknpVehicleLinearCastWheelCollide::calcAabbOfWheel(const hknpVehicleInstance* vehicle, hkUint8 wheelNum, hkAabb& aabbOut) const
{
	const hknpVehicleData::WheelComponentParams& wheelParams = vehicle->m_data->m_wheelParams[wheelNum];
	const hkReal radius = wheelParams.m_radius;
	const hkReal halfWidth = wheelParams.m_width * 0.5f;
	hkVector4f halfExtents;
	halfExtents.set(radius, radius, halfWidth, 0.0f);

	hkTransformLayout trans = m_wheelStates[wheelNum].m_transform;
	trans.m_translation = m_wheelStates[wheelNum].m_to;
	const hkVector4f center = trans.m_translation;

	hkVector4f he0; he0.setBroadcast<0>(halfExtents);
	hkVector4f he1; he1.setBroadcast<1>(halfExtents);
	hkVector4f he2; he2.setBroadcast<2>(halfExtents);
	he0.mul(trans.m_col0);
	he1.mul(trans.m_col1);
	he2.mul(trans.m_col2);
	he0.setAbs(he0);
	he1.setAbs(he1);
	he2.setAbs(he2);
	he2.add(hkVector4f::getConstant<HK_QUADREAL_0>());

	hkVector4f he; he.setAdd(he1, he0);
	he.add(he2);

	aabbOut.m_max.setAdd(center, he);
	hkVector4f negHe; negHe.setNeg<4>(he);
	aabbOut.m_min.setAdd(negHe, center);
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_calcAabbOfWheel
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f9c600  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:195
namespace ns_hknpVehicleLinearCastWheelCollide_castSingleWheel {
extern const unsigned char hknpClosestHitCollector_vftable[];

class hknpVehicleInstance;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;

// src: PC_PDB_2019 0x141f9c600
struct hknpBodyId
{
	int m_value;
};


// src: PC_PDB_2019 0x141f9c600
struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	unsigned long long m_shapeUserData;
};

// src: PC_PDB_2019 0x141f9c600
struct BodyInfo
{
	hknpBodyId m_bodyId;
	hknpMaterialId m_shapeMaterialId;
	unsigned int m_shapeKey;
	unsigned int m_shapeCollisionFilterInfo;
	unsigned long long m_shapeUserData;
};

// src: PC_PDB_2019 0x141f9c600
struct hknpCollisionResult
{
	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	int m_queryType;
	unsigned int m_hitResult;

	hknpCollisionResult()
	{
		m_queryType = 0;
		m_hitResult = 0;
		m_fraction = 3.40282e38f;
		m_position.setZero();
		m_normal.setZero();
		m_queryBodyInfo.m_bodyId.m_value = 0x7fffffff;
		m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId.m_value = 0x7fffffff;
		m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
	}
};

// src: PC_PDB_2019 0x141f9c600
struct hknpShapeCastQuery
{
	hknpCollisionFilter* m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
	const hknpShape* m_shape;
	hkcdRay m_ray;
	float m_accuracy;
	float m_startTolerance;
	float m_hitTolerance;
	const hknpBody* m_body;

	hknpShapeCastQuery();
	void setShapeAndEndPoints(const hknpShape& shape, const hkVector4f& from, const hkVector4f& to);
};

// src: PC_PDB_2019 0x141f9c600
struct hknpClosestHitCollector
{
	const void* m_vtable;
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
	hknpCollisionResult m_hit;
	hkBool m_hasHit;

	hknpClosestHitCollector()
	{
		m_vtable = hknpClosestHitCollector_vftable;
		m_hints = 0;
		reset();
	}

	void reset()
	{
		m_earlyOutThreshold.m_real = g_vectorfConstants[HK_QUADREAL_HIGH];
		m_hit.m_queryType = 0;
		m_hit.m_hitResult = 0;
		m_hit.m_fraction = 3.40282e38f;
		m_hit.m_position.setZero();
		m_hit.m_normal.setZero();
		m_hit.m_queryBodyInfo.m_bodyId.m_value = 0x7fffffff;
		m_hit.m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hit.m_queryBodyInfo.m_shapeUserData = 0;
		m_hit.m_hitBodyInfo.m_bodyId.m_value = 0x7fffffff;
		m_hit.m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
		m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hit.m_hitBodyInfo.m_shapeUserData = 0;
		m_hasHit = false;
	}
    hknpClosestHitCollector(const hknpClosestHitCollector& rhs_) : m_vtable(rhs_.m_vtable), m_hints(rhs_.m_hints), m_earlyOutThreshold(rhs_.m_earlyOutThreshold), m_hit(rhs_.m_hit), m_hasHit(rhs_.m_hasHit) {  }
};


enum hknpShapeTagCodecQueryType
{
	SHAPE_CAST = 2
};

// src: PC_PDB_2019 0x141f9c600
class hknpShapeTagCodec
{
	public:
		virtual ~hknpShapeTagCodec();
		virtual void reserved1();
		virtual void getClassType();
		virtual void deleteThisReferencedObject();
		virtual void overrideInitialFilterData(hknpShapeTagCodecQueryType queryType, const hknpBody* body, const hknpShape* shape, hknpQueryFilterData* filterData);
};

// Private stand-in: only the fields this function reads are known, so they are reached by offset.
class hknpWorld
{
public:
	void castShape(const hknpShapeCastQuery& query, const hkRotationf& rotation, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* altCollector) const;
};

// src: PC_PDB_2019 0x141f9c600
class hknpVehicleLinearCastWheelCollide : public hkReferencedObject
{
	public:
		virtual hkBool castSingleWheel(const hknpVehicleInstance* vehicle, unsigned char wheelNum, hknpWorld* world, hknpCollisionResult& linearCastOutput) const;

		struct WheelState
		{
			hkAabb m_aabb;
			const hknpShape* m_shape;
			hkTransformf m_transform;
			hkVector4f m_to;
		};

	private:
		hkBool m_alreadyUsed;
		hkUint8 m_type;
		unsigned int m_wheelCollisionFilterInfo;
		hkArray<WheelState, hkContainerHeapAllocator> m_wheelStates;
		float m_maxExtraPenetration;
		float m_startPointTolerance;
		hknpBodyId m_chassisBody;
};

inline void setReciprocalWrapper(hkVector4f& dst, hkVector4fParameter src, __m128 zero)
{
	hkQuadFloat32& self = dst.m_quad;
	hkVector4fParameter a = src;
	const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(a.m_quad, zero);
	hkVector4f aNonZero = a;
	hkQuadFloat32 e;
	hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(e, aNonZero);
	hkQuadFloat32 huge = _mm_set_ps1(3.40282e38f);
	const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_quad), 31), 31);
	huge = _mm_xor_ps(_mm_castsi128_ps(mask), huge);
	self = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e));
}

inline void setRayEndPoints(hkcdRay& ray, const hkVector4f& from, const hkVector4f& to)
{
	hkVector4f direction;
	direction.setSub(to, from);
	direction.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
	__m128 zero = _mm_setzero_ps();
	ray.m_direction.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(direction.m_quad, zero), direction.m_quad);
	hkVector4f invDirection;
	setReciprocalWrapper(invDirection, ray.m_direction, zero);
	invDirection.setInt24W(_mm_movemask_ps(_mm_cmple_ps(zero, ray.m_direction.m_quad)) & 7);
	ray.m_invDirection = invDirection;
	ray.m_origin = from;
}

hknpShapeCastQuery::hknpShapeCastQuery()
{
	m_accuracy = 0.001f;
	m_filterData.m_materialId.m_value = 0xffff;
}

inline void hknpShapeCastQuery::setShapeAndEndPoints(const hknpShape& shape, const hkVector4f& from, const hkVector4f& to)
{
	m_filterData.m_collisionFilterInfo = 0;
	m_filterData.m_shapeUserData = 0;
	m_filter = 0;
	m_levelOfDetail = 0;
	m_body = 0;
	m_startTolerance = 0.0f;
	m_hitTolerance = 0.0f;
	m_shape = &shape;
	setRayEndPoints(m_ray, from, to);
}

// src: PC_PDB_2019 0x141f9c600
hkBool hknpVehicleLinearCastWheelCollide::castSingleWheel(const hknpVehicleInstance* vehicle, unsigned char wheelNum, hknpWorld* world, hknpCollisionResult& linearCastOutput) const
{
	(void)vehicle;

	const WheelState& wheel = m_wheelStates[wheelNum];
	hknpClosestHitCollector target;
	{
	  hknpShapeCastQuery query;
  	hkVector4f from = wheel.m_transform.getTranslation();
  	hkVector4f to = wheel.m_to;
  	query.setShapeAndEndPoints(*wheel.m_shape, from, to);

  	char* worldBytes = (char*)world;
  	hknpThreadSafetyCheck& threadSafetyCheck = *(hknpThreadSafetyCheck*)(worldBytes + 0x690);

  	hknpCollisionFilter* collisionFilter;
  	threadSafetyCheck.acquireReadAccess();
  	collisionFilter = *(hknpCollisionFilter**)(*(char**)(worldBytes + 0x150) + 0x5e8);
  	threadSafetyCheck.releaseReadAccess();
  	query.m_filter = collisionFilter;
  	query.m_filterData.m_collisionFilterInfo = m_wheelCollisionFilterInfo;
  	const hknpBody* body;

  	hknpBodyId chassisBody = m_chassisBody;
  	threadSafetyCheck.acquireReadAccess();
  	body = (const hknpBody*)(*(char**)(worldBytes + 0x20) + (long long)chassisBody.m_value * 0x90);
  	threadSafetyCheck.releaseReadAccess();
  	query.m_body = body;

  	hknpShapeTagCodec* shapeTagCodec;
  	threadSafetyCheck.acquireReadAccess();
  	shapeTagCodec = *(hknpShapeTagCodec**)(worldBytes + 0x638);
  	threadSafetyCheck.releaseReadAccess();

  	shapeTagCodec->overrideInitialFilterData(SHAPE_CAST, query.m_body, wheel.m_shape, &query.m_filterData);

  	world->castShape(query, wheel.m_transform.getRotation(), (hknpCollisionQueryCollector*)&target, 0);
	}

	hkBool result;
	if (target.m_hasHit)
	{
		linearCastOutput.m_position = target.m_hit.m_position;
		linearCastOutput.m_normal = target.m_hit.m_normal;
		linearCastOutput.m_fraction = target.m_hit.m_fraction;
		linearCastOutput.m_queryBodyInfo.m_bodyId.m_value = target.m_hit.m_queryBodyInfo.m_bodyId.m_value;
		linearCastOutput.m_queryBodyInfo.m_shapeMaterialId.m_value = target.m_hit.m_queryBodyInfo.m_shapeMaterialId.m_value;
		result = (hkBool)(true);
		linearCastOutput.m_queryBodyInfo.m_shapeKey = target.m_hit.m_queryBodyInfo.m_shapeKey;
		linearCastOutput.m_queryBodyInfo.m_shapeCollisionFilterInfo = target.m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo;
		linearCastOutput.m_queryBodyInfo.m_shapeUserData = target.m_hit.m_queryBodyInfo.m_shapeUserData;
		linearCastOutput.m_hitBodyInfo.m_bodyId.m_value = target.m_hit.m_hitBodyInfo.m_bodyId.m_value;
		linearCastOutput.m_hitBodyInfo.m_shapeMaterialId.m_value = target.m_hit.m_hitBodyInfo.m_shapeMaterialId.m_value;
		linearCastOutput.m_hitBodyInfo.m_shapeKey = target.m_hit.m_hitBodyInfo.m_shapeKey;
		linearCastOutput.m_hitBodyInfo.m_shapeCollisionFilterInfo = target.m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo;
		linearCastOutput.m_hitBodyInfo.m_shapeUserData = target.m_hit.m_hitBodyInfo.m_shapeUserData;
		linearCastOutput.m_queryType = target.m_hit.m_queryType;
		linearCastOutput.m_hitResult = target.m_hit.m_hitResult;
	}
	else
	{
		result = false;
	}
	return result;
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_castSingleWheel

// @f4 0x141f9c8d0  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:224
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpVehicleLinearCastWheelCollide_getCollisionOutputFromCastResult {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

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
};
struct hknpMotion {
  void getPointVelocity(const hkVector4f &, hkVector4f &) const;
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkUint16 m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
  hkUint16 m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
struct hknpMaterialLibrary {
  char m_signals[40];
  hkArray<hknpMaterial> m_entries;
};
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
  hknpWorld* m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char m_state[168];
  const hknpBody &getBody(hknpBodyId id) const { return m_bodies[int(id.value())]; }
};
struct hknpMotionManager {
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  const hknpMotion &getMotion(hknpMotionId id) const { return m_motions[int(id.value())]; }
};
struct hknpWorld {
  char m_referenceObject[16];
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char m_simulationState[1240];
  hknpMaterialLibrary *m_materialLibrary;
  char m_worldSettings[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.getBody(id);
    return body;
  }
  __forceinline const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMotion &motion = m_motionManager.getMotion(id);
    return motion;
  }
  __forceinline const hknpMotion &getBodyMotion(hknpBodyId id) const {
    return getMotion(getBody(id).m_motionId);
  }
  __forceinline const hknpMaterialLibrary &getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMaterialLibrary &props = *m_materialLibrary;
    return props;
  }
};

struct hknpVehicleData : hkReferencedObject {
  struct WheelComponentParams {
    float m_radius, m_mass, m_width, m_friction, m_viscosityFriction, m_maxFriction;
    float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
    char m_axle;
  };
  hkVector4f m_gravity;
  char m_numWheels;
  hkRotationf m_chassisOrientation;
  float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor, m_extraTorqueFactor;
  float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw, m_chassisUnitInertiaRoll;
  float m_chassisUnitInertiaPitch, m_frictionEqualizer, m_normalClippingAngleCos,
      m_maxFrictionSolverMassRatio;
  hkArray<WheelComponentParams> m_wheelParams;
  hkArray<signed char> m_numWheelsPerAxle;
};
struct hkContactPoint {
  hkVector4f m_position, m_separatingNormal;
};

struct hknpVehicleSuspension : hkReferencedObject {
  struct SuspensionWheelParameters {
    hkVector4f m_hardpointChassisSpace, m_directionChassisSpace;
    float m_length;
  };
  hkArray<SuspensionWheelParameters> m_wheelParams;
};
class hknpAction : public hkReferencedObject {
  hkUlong m_userData;
};
class hknpUnaryAction : public hknpAction {
public:
  hknpBodyId m_bodyId;
};
class hknpVehicleInstance : public hknpUnaryAction {
public:
  struct WheelInfo {
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    unsigned m_contactBodyId, m_contactShapeKey;
    hkVector4f m_hardPointWs, m_rayEndPointWs;
    float m_currentSuspensionLength;
    hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
    hkQuaternionf m_steeringOrientationChassisSpace;
    float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle, m_skidEnergyDensity;
    float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
  };

  hknpWorld *m_world;
  hknpVehicleData *m_data;
  void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
  hknpVehicleSuspension *m_suspension;
  void *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
};

struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey, m_shapeCollisionFilterInfo;
    hkUlong m_shapeUserData;
  };
  hkVector4f m_position, m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
};
class hknpVehicleWheelCollide : public hkReferencedObject {
public:
  struct CollisionDetectionWheelOutput {
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    hknpBodyId m_contactBodyId;
    unsigned m_contactShapeKey;
    float m_currentSuspensionLength, m_suspensionClosingSpeed, m_suspensionScalingFactor;
  };
  virtual void init(const hknpVehicleInstance *);
  virtual void collideWheels(float, const hknpVehicleInstance *, CollisionDetectionWheelOutput *,
                             hknpWorld *);
  virtual void updateBeforeCollisionDetection(const hknpVehicleInstance *);
  virtual void addToWorld(hknpWorld *);
  virtual void removeFromWorld();
  virtual void setCollisionFilterInfo(unsigned);
  virtual void wheelCollideCallback(const hknpVehicleInstance *, unsigned char,
                                    CollisionDetectionWheelOutput &);
};
class hknpVehicleLinearCastWheelCollide : public hknpVehicleWheelCollide {
public:
  virtual hkBool castSingleWheel(const hknpVehicleInstance *, unsigned char, hknpWorld *,
                                 hknpCollisionResult &) const;
  virtual void getCollisionOutputFromCastResult(const hknpVehicleInstance *, unsigned char,
                                                const hknpCollisionResult &, hknpWorld *,
                                                CollisionDetectionWheelOutput &) const;
  virtual void getCollisionOutputWithoutHit(const hknpVehicleInstance *, unsigned char,
                                            CollisionDetectionWheelOutput &) const;
};
// src: PC_PDB_2019 0x141f9c8d0
void hknpVehicleLinearCastWheelCollide::getCollisionOutputFromCastResult(
    const hknpVehicleInstance *vehicle, unsigned char wheelNum,
    const hknpCollisionResult &linearCastOutput, hknpWorld *world,
    CollisionDetectionWheelOutput &output) const {

  float length = vehicle->m_suspension->m_wheelParams[wheelNum].m_length;

  const hknpVehicleInstance::WheelInfo &wheel = vehicle->m_wheelsInfo[wheelNum];
  const hknpBody &groundBody = world->getBody(linearCastOutput.m_hitBodyInfo.m_bodyId);
  const hknpMaterial &material = world->getMaterialLibrary().m_entries[groundBody.m_materialId];
  hkContactPoint &contact = output.m_contactPoint;
  contact.m_position = linearCastOutput.m_position;
  contact.m_separatingNormal = linearCastOutput.m_normal;
  contact.m_separatingNormal(3) = 0.0f;
  output.m_contactFriction = material.m_dynamicFriction.getReal();
  output.m_contactBodyId = linearCastOutput.m_hitBodyInfo.m_bodyId;
  output.m_contactShapeKey = linearCastOutput.m_hitBodyInfo.m_shapeKey;

  float radius = vehicle->m_data->m_wheelParams[wheelNum].m_radius;
  float hitDistance = linearCastOutput.m_fraction * (radius + length);
  output.m_currentSuspensionLength = hitDistance - radius;
  output.m_contactPoint.m_position.setAddMul(wheel.m_hardPointWs, wheel.m_suspensionDirectionWs,
                                             hkSimdFloat32::fromFloat(hitDistance));
  contact.m_separatingNormal(3) = output.m_currentSuspensionLength;

  hkSimdFloat32 cosAngle = wheel.m_suspensionDirectionWs.dot<3>(contact.m_separatingNormal);
  if (cosAngle < -hkSimdFloat32::fromFloat(vehicle->m_data->m_normalClippingAngleCos)) {
    hkVector4f chassis_velocity_at_contactPoint, groundVelocityAtContactPoint;
    const hknpBody &chassis = vehicle->m_world->getBody(vehicle->m_bodyId);
    vehicle->m_world->getMotion(chassis.m_motionId)
        .getPointVelocity(output.m_contactPoint.m_position, chassis_velocity_at_contactPoint);
    world->getBodyMotion(output.m_contactBodyId)
        .getPointVelocity(output.m_contactPoint.m_position, groundVelocityAtContactPoint);
    hkVector4f relativeVelocity;
    relativeVelocity.setSub(chassis_velocity_at_contactPoint, groundVelocityAtContactPoint);
    hkSimdFloat32 projected = relativeVelocity.dot<3>(contact.m_separatingNormal);
    hkSimdFloat32 inverse = -cosAngle.reciprocal();

    output.m_suspensionClosingSpeed = (projected * inverse).getReal();
    output.m_suspensionScalingFactor = inverse.getReal();
  } else if (cosAngle.isLessZero()) {
    getCollisionOutputWithoutHit(vehicle, wheelNum, output);
  } else {
    output.m_suspensionClosingSpeed = 0.0f;
    output.m_suspensionScalingFactor = 1.0f / vehicle->m_data->m_normalClippingAngleCos;
  }
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_getCollisionOutputFromCastResult
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f9cbf0  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:285
struct TableEntry
{
    __m128 unk00;
    __m128 unk10;
    float value20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

struct Table
{
    void* unk00;
    void* unk08;
    TableEntry* entries;
};

struct LargeEntry
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    __m128 unk60;
    __m128 unk70;
    __m128 unk80;
    __m128 unk90;
    __m128 unka0;
    __m128 unkb0;
};

struct VectorComponents10
{
    float value10;
    float value14;
    float value18;
    float value1c;
};

union VectorBlock10
{
    __m128 vector;
    VectorComponents10 values;
};

struct Output
{
    __m128 unk00;
    VectorBlock10 block10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    float unk2c;
    uint32_t unk30;
    float unk34;
};

struct Context
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Table* table;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    LargeEntry* elements;
};

void hknpVehicleLinearCastWheelCollide_getCollisionOutputWithoutHit(void* unused, Context* context, uint8_t index, Output* out)
{
    Table* table = context->table;
    __m128 mask = _mm_setzero_ps();
    float scale = table->entries[index].value20;
    mask = _mm_castsi128_ps(_mm_insert_epi16(_mm_castps_si128(mask), 0x8000, 1));
    LargeEntry* element = &context->elements[index];
    out->unk24 = 0x7fffffff;
    uint32_t zero = out->unk24 ^ 0x7fffffff;
    __m128 broadcast = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(mask), 0));
    out->unk2c = scale;
    out->unk30 = zero;
    out->unk00 = element->unk40;
    __m128 shifted = _mm_xor_ps(broadcast, element->unk60);
    __m128 unpacked = _mm_unpackhi_ps(shifted, (&out->block10.vector)[0]);
    __m128 result = _mm_shuffle_ps(shifted, unpacked, 0xc4);
    out->block10.vector = result;
    out->unk20 = zero;
    (&out->unk34)[0] = 1.0f;
    out->block10.values.value1c = scale;
}

// @f4 0x141f9d0f0  Havok/common/base/container/array/hkarray.inl:76
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141f9d140  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_setSize {
struct Elem {
    uint8_t unk00[128];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f9d140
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
}   // namespace ns_hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_setSize

// @f4 0x141f9d230  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hknpVehicleLinearCastWheelCollide {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[128];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f9d230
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
}   // namespace ns_hkArray_setSize_hknpVehicleLinearCastWheelCollide
