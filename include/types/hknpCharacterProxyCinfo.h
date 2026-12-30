// hknpCharacterProxyCinfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"

class hknpShape;
class hknpWorld;

struct hknpCharacterProxyCinfo : public hkReferencedObject
{
public:
    virtual ~hknpCharacterProxyCinfo();

    hkVector4f m_position;   // 0x10
    hkQuaternionf m_orientation;   // 0x20
    hkVector4f m_velocity;   // 0x30
    float m_dynamicFriction;   // 0x40
    float m_staticFriction;   // 0x44
    float m_keepContactTolerance;   // 0x48
    hkVector4f m_up;   // 0x50
    const hknpShape *m_shape;   // 0x60
    unsigned __int64 m_userData;   // 0x68
    hknpWorld *m_world;   // 0x70
    unsigned int m_collisionFilterInfo;   // 0x78
    float m_keepDistance;   // 0x7c
    float m_contactAngleSensitivity;   // 0x80
    unsigned int m_userPlanes;   // 0x84
    float m_maxCharacterSpeedForSolver;   // 0x88
    float m_characterStrength;   // 0x8c
    float m_characterMass;   // 0x90
    float m_maxSlope;   // 0x94
    float m_penetrationRecoverySpeed;   // 0x98
    int m_maxCastIterations;   // 0x9c
    hkBool m_refreshManifoldInCheckSupport;   // 0xa0
    hkBool m_presenceInWorld;   // 0xa1
};   // 0xb0
