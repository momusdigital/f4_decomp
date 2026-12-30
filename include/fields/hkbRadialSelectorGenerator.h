#pragma once
// The members of hkbRadialSelectorGenerator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbRadialSelectorGenerator
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_variableBindingSet_m_pntr;   // 0x10
    void *m_cachedBindables_m_data;   // 0x18
    int m_cachedBindables_m_size;   // 0x20
    int m_cachedBindables_m_capacityAndFlags;   // 0x24
    char m_areBindablesCached_m_bool;   // 0x28
    char m_hasEnableChanged_m_bool;   // 0x29
    char pad2a[0x6];
    unsigned __int64 m_userData;   // 0x30
    void *m_name_m_stringAndFlag;   // 0x38
    unsigned short m_id;   // 0x40
    signed char m_cloneState_m_storage;   // 0x42
    unsigned char m_type_m_storage;   // 0x43
    char pad44[0x4];
    void *m_nodeInfo;   // 0x48
    char pad50[0x24];
    short m_partitionInfo_m_numBones;   // 0x74
    short m_partitionInfo_m_numMaxPartitions;   // 0x76
    void *m_syncInfo;   // 0x78
    char pad80[0x8];
    void *m_generatorPairs_m_data;   // 0x88
    int m_generatorPairs_m_size;   // 0x90
    int m_generatorPairs_m_capacityAndFlags;   // 0x94
    float m_angle;   // 0x98
    float m_radius;   // 0x9c
    int m_currentGeneratorPairIndex;   // 0xa0
    int m_currentEndpointIndex;   // 0xa4
    float m_currentFraction;   // 0xa8
    char m_hasSetLocalTime_m_bool;   // 0xac
    char padad[0xb];
};
}
