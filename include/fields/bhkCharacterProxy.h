#pragma once
// The members of bhkCharacterProxy by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct bhkCharacterProxy
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *spProxyNP_m_pntr;   // 0x10
    char pad18[0x10];
    int m_ignoredCollisionStartCollector_m_hints;   // 0x28
    char pad2c[0x14];
    void *m_ignoredCollisionStartCollector_m_hits_m_data;   // 0x40
    int m_ignoredCollisionStartCollector_m_hits_m_size;   // 0x48
    int m_ignoredCollisionStartCollector_m_hits_m_capacityAndFlags;   // 0x4c
    char pad50[0x3c0];
    unsigned int m_ignoredCollisionStartCollector_CharBodyId_m_value;   // 0x410
    char pad414[0x4];
    void *m_ignoredCollisionStartCollector_pStartCollector;   // 0x418
    void *m_ignoredCollisionStartCollector_pWorld;   // 0x420
    void *m_ignoredCollisionStartCollector_CollisionA_pBuffer;   // 0x428
    unsigned int m_ignoredCollisionStartCollector_CollisionA_iAllocSize;   // 0x430
    char pad434[0x4];
    unsigned int m_ignoredCollisionStartCollector_CollisionA_iSize;   // 0x438
    char pad43c[0x4];
};
}
