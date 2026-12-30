#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_2
#include "hkPlanarPrelude.h"

class hknpShape;

// src: PC_PDB_2019 (class hknpBody, 144 bytes)
class hknpBody
{
public:
    void syncStaticMotionToBodyTransform();
    void setBodyToMotionTranslation(const hkVector4f& translation);

    hkTransformf m_transform;                                  // 00
    hkUint32 m_flags;                                          // 40
    hkUint32 m_collisionFilterInfo;                            // 44
    const hknpShape* m_shape;                                  // 48
    hkUint64 m_aabb[2];                                        // 50
    hkUint32 m_id;                                             // 60
    hkUint32 m_nextAttachedBodyId;                             // 64
    hkUint32 m_motionId;                                       // 68
    hkUint32 m_broadPhaseId;                                   // 6C
    hkUint16 m_materialId;                                     // 70
    hkUint8 m_qualityId;                                       // 72
    hkUint8 m_timAngle;                                        // 73
    hkUint16 m_maxTimDistance;                                 // 74
    hkUint16 m_maxContactDistance;                             // 76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;       // 78
    hkUint16 m_radiusOfComCenteredBoundingSphere;              // 7C
    hkUint8 m_spuFlags;                                        // 7E
    hkUint8 m_shapeSizeDiv16;                                  // 7F
    hkPackedUnitVector<4> m_motionToBodyRotation;              // 80
    hkUint64 m_userData;                                       // 88
};

// src: PC_PDB_2019 0x1414db0b0
void hknpBody::syncStaticMotionToBodyTransform()
{
    hkQTransformf m2b;
    {
        // Q14: tfm in its own scope gives the game's frame (m2b below tfm, tfm's dead translation store dropped)
        hkQTransformf tfm;
        tfm.set(m_transform);
        m2b._setInverse(tfm);
    }
    m_motionToBodyRotation.pack(m2b.m_rotation.m_vec);
    setBodyToMotionTranslation(m2b.m_translation);
}
