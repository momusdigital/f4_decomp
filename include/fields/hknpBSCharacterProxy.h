#pragma once
// The members of hknpBSCharacterProxy by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpBSCharacterProxy
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_manifold_m_data;   // 0x10
    int m_manifold_m_size;   // 0x18
    int m_manifold_m_capacityAndFlags;   // 0x1c
    void *m_shape;   // 0x20
    unsigned __int64 m_userData;   // 0x28
    unsigned int m_bodyId_m_value;   // 0x30
    unsigned int m_collisionFilterInfo;   // 0x34
    void *m_world;   // 0x38
    char pad40[0x80];
    float m_dynamicFriction;   // 0xc0
    float m_staticFriction;   // 0xc4
    char padc8[0x18];
    float m_keepDistance;   // 0xe0
    float m_keepContactTolerance;   // 0xe4
    float m_contactAngleSensitivity;   // 0xe8
    int m_userPlanes;   // 0xec
    float m_maxCharacterSpeedForSolver;   // 0xf0
    float m_characterStrength;   // 0xf4
    float m_characterMass;   // 0xf8
    char padfc[0x4];
    void *m_listeners_m_data;   // 0x100
    int m_listeners_m_size;   // 0x108
    int m_listeners_m_capacityAndFlags;   // 0x10c
    void *m_overlappingTriggers_m_data;   // 0x110
    int m_overlappingTriggers_m_size;   // 0x118
    int m_overlappingTriggers_m_capacityAndFlags;   // 0x11c
    float m_maxSlopeCosine;   // 0x120
    float m_penetrationRecoverySpeed;   // 0x124
    int m_maxCastIterations;   // 0x128
    char m_refreshManifoldInCheckSupport_m_bool;   // 0x12c
    char pad12d[0x3];
    void *m_userData_130;   // 0x130
    bool m_subscribedToWorld;   // 0x138
    char pad139[0x7];
};
}
