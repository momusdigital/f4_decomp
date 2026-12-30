#pragma once
// The members of hknpManifold by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpManifold
{
    int m_numPoints;   // 0x00
    float m_minimumDistance;   // 0x04
    char pad08[0x88];
    unsigned char m_manifoldType_m_storage;   // 0x90
    unsigned char m_useIncreasedIterations;   // 0x91
    unsigned char m_isNewSurface;   // 0x92
    unsigned char m_isNewManifold;   // 0x93
    int m_numVerticesOfQuad;   // 0x94
    void *m_materialB;   // 0x98
    unsigned int m_shapeKeyA;   // 0xa0
    unsigned int m_shapeKeyB;   // 0xa4
    void *m_collisionCache;   // 0xa8
    void *m_collisionCacheInMainMemory;   // 0xb0
    char padb8[0x48];
};
}
