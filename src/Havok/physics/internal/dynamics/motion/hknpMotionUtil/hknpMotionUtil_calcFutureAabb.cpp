// src: PC_PDB_2019 0x141750ea0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_2
#define negateMask0 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0
#define negateMask1 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "types/hkRefCountedProperties.h"

class hknpShape : public hkReferencedObject
{
public:
    virtual void getType() const {}
    virtual void calcSize() const {}
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const {}

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
};

class hknpBody
{
public:
    hkTransformf m_transform;                                // 0x00
    hkUint32 m_flags;                                        // 0x40
    hkUint32 m_collisionFilterInfo;                          // 0x44
    const hknpShape* m_shape;                                // 0x48
    hkAabb16 m_aabb;                                         // 0x50
    hkUint32 m_id;                                           // 0x60
    hkUint32 m_nextAttachedBodyId;                           // 0x64
    hkUint32 m_motionId;                                     // 0x68
    hkUint32 m_broadPhaseId;                                 // 0x6c
    hkUint16 m_materialId;                                   // 0x70
    hkUint8 m_qualityId;                                     // 0x72
    hkUint8 m_timAngle;                                      // 0x73
    hkUint16 m_maxTimDistance;                               // 0x74
    hkUint16 m_maxContactDistance;                           // 0x76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;     // 0x78
    hkUint16 m_radiusOfComCenteredBoundingSphere;            // 0x7c
    hkUint8 m_spuFlags;                                      // 0x7e
    hkUint8 m_shapeSizeDiv16;                                // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;            // 0x80
    unsigned __int64 m_userData;                             // 0x88
    __forceinline void getMotionToBodyRotation(hkQuaternionf& rotOut) const
    {
        m_motionToBodyRotation.unpack(&rotOut.m_vec);
    }
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;                  // 0x00
    hkQuaternionf m_orientation;                             // 0x10
    hkUint16 m_inverseInertia[4];                            // 0x20
    hkUint32 m_firstAttachedBodyId;                          // 0x28
    hkUint32 m_solverId;                                     // 0x2c
    hkUint16 m_linearVelocityCage[3];                        // 0x30
    hkUint16 m_integrationFactor;                            // 0x36
    hkUint16 m_motionPropertiesId;                           // 0x38
    hkUint16 m_maxLinearAccelerationDistancePerStep;         // 0x3a
    hkUint16 m_maxRotationToPreventTunneling;                // 0x3c
    hkUint8 m_cellIndex;                                     // 0x3e
    hkUint8 m_spaceSplitterWeight;                           // 0x3f
    hkVector4f m_linearVelocity;                             // 0x40
    hkVector4f m_angularVelocity;                            // 0x50
    hkVector4f m_previousStepLinearVelocity;                 // 0x60
    hkVector4f m_previousStepAngularVelocity;                // 0x70
};

class hknpMotionUtil
{
public:
    static __forceinline void _predictMotionTransform(
        const hknpMotion& motion,
        hkSimdFloat32Parameter deltaTime,
        hkVector4f& posOut,
        hkQuaternionf& orientationOut)
    {
        const hkVector4f linVel = motion.m_linearVelocity;
        posOut.setAddMul(motion.m_centerOfMassAndMassFactor, linVel, deltaTime);
        hkVector4f halfAngle;
        halfAngle.setMul(motion.m_angularVelocity, deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

        hkQuaternionf dQ;
        dQ.m_vec.setXYZ_W(halfAngle, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        orientationOut.setMul(motion.m_orientation, dQ);
        orientationOut.normalize();
    }

    static __forceinline void _calculateBodyTransform(
        const hknpBody& body,
        hkVector4fParameter pos,
        hkQuaternionfParameter orientation,
        hkTransformf& bodyTransformOut)
    {
        hkQuaternionf motionToBody;
        body.getMotionToBodyRotation(motionToBody);

        hkVector4f localCom;
        localCom.set(
            body.m_transform.getRotation().getColumn<0>()(3),
            body.m_transform.getRotation().getColumn<1>()(3),
            body.m_transform.getRotation().getColumn<2>()(3),
            0.0f);

        motionToBody.normalize();

        hkQuaternionf bodyOrientation;
        bodyOrientation.setMulInverse(orientation, motionToBody);

        hkVector4fUtil::convertQuaternionToRotation(bodyOrientation, bodyTransformOut.getRotation());

        hkVector4f rotatedCom;
        rotatedCom._setRotatedDir(bodyTransformOut.getRotation(), localCom);
        bodyTransformOut.getTranslation().setSub(pos, rotatedCom);
    }

    // src: PC_PDB_2019 0x141750ea0
    static void calcFutureAabb(
        const hknpBody& body,
        const hknpShape* shape,
        const hknpMotion& motion,
        const hkSimdFloat32& deltaTime,
        hkAabb* aabbOut);
};

// src: PC_PDB_2019 0x141750ea0
void hknpMotionUtil::calcFutureAabb(
    const hknpBody& body,
    const hknpShape* shape,
    const hknpMotion& motion,
    const hkSimdFloat32& deltaTime,
    hkAabb* aabbOut)
{
    hkVector4f pos;
    hkQuaternionf orientation;
    _predictMotionTransform(motion, deltaTime, pos, orientation);

    hkTransformf bodyTransform;
    _calculateBodyTransform(body, pos, orientation, bodyTransform);

    shape->calcAabb(bodyTransform, *aabbOut);
}
