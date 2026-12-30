#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_2
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {};
struct hknpCollisionFlags : hkFlags<void, int> {};


class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
};

class hknpBody
{
public:
    enum SpuFlagsEnum {};
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance, m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;

    void setBodyToMotionTranslation(const hkVector4f&);
    void updateMotionToBodyTransform(const hknpMotion& motion, const hkQuaternionf* cachedBodyOrientation);
};

// src: PC_PDB_2019 0x1414dae40
void hknpBody::updateMotionToBodyTransform(const hknpMotion& motion, const hkQuaternionf* cachedBodyOrientation)
{
    {
        hkVector4f centerOfMassLocal;
        hkVector4f delta;
        delta.setSub(motion.m_centerOfMassAndMassFactor, m_transform.getTranslation());
        centerOfMassLocal._setRotatedInverseDir(m_transform.getRotation(), delta);
        setBodyToMotionTranslation(centerOfMassLocal);
    }

    hkQuaternionf rotation;
    if (cachedBodyOrientation)
        rotation.setInverseMul(*cachedBodyOrientation, motion.m_orientation);
    else
    {
        hkQuaternionf bodyOrientation;
        bodyOrientation.set(m_transform.getRotation());
        rotation.setInverseMul(bodyOrientation, motion.m_orientation);
    }
    m_motionToBodyRotation.pack(rotation.m_vec);
}

