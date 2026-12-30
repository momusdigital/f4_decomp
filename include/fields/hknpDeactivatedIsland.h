#pragma once
// The members of hknpDeactivatedIsland by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpDeactivatedIsland
{
    void *m_inactiveCaches_m_startBlock;   // 0x00
    unsigned short m_inactiveCaches_m_startByteLocation;   // 0x08
    unsigned short m_inactiveCaches_m_startBlockNumElements;   // 0x0a
    int m_inactiveCaches_m_numElements;   // 0x0c
    void *m_inactiveChildCaches_m_startBlock;   // 0x10
    unsigned short m_inactiveChildCaches_m_startByteLocation;   // 0x18
    unsigned short m_inactiveChildCaches_m_startBlockNumElements;   // 0x1a
    int m_inactiveChildCaches_m_numElements;   // 0x1c
    void *m_bodyIds_m_data;   // 0x20
    int m_bodyIds_m_size;   // 0x28
    int m_bodyIds_m_capacityAndFlags;   // 0x2c
    void *m_activationListeners_m_data;   // 0x30
    int m_activationListeners_m_size;   // 0x38
    int m_activationListeners_m_capacityAndFlags;   // 0x3c
    void *m_bodyPairsWithoutCache_m_data;   // 0x40
    int m_bodyPairsWithoutCache_m_size;   // 0x48
    int m_bodyPairsWithoutCache_m_capacityAndFlags;   // 0x4c
    unsigned short m_islandId_m_value;   // 0x50
    unsigned short m_nextConnectedIslandId_m_value;   // 0x52
    unsigned short m_headConnectedIslandId_m_value;   // 0x54
    unsigned short m_garbageIndex;   // 0x56
    char m_useExclusiveCacheRanges_m_bool;   // 0x58
    char m_isMarkedForActivation_m_bool;   // 0x59
    char pad5a[0x6];
};
}
