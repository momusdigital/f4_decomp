#pragma once
// The members of hkbBehaviorGraph by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbBehaviorGraph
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
    signed char m_variableMode_m_storage;   // 0x88
    char pad89[0x7];
    void *m_uniqueIdPool_m_data;   // 0x90
    int m_uniqueIdPool_m_size;   // 0x98
    int m_uniqueIdPool_m_capacityAndFlags;   // 0x9c
    void *m_idToStateMachineTemplateMap;   // 0xa0
    void *m_mirroredExternalIdMap_m_data;   // 0xa8
    int m_mirroredExternalIdMap_m_size;   // 0xb0
    int m_mirroredExternalIdMap_m_capacityAndFlags;   // 0xb4
    void *m_pseudoRandomGenerator;   // 0xb8
    void *m_rootGenerator_m_pntr;   // 0xc0
    void *m_data_m_pntr;   // 0xc8
    void *m_template_m_pntr;   // 0xd0
    void *m_rootGeneratorClone;   // 0xd8
    void *m_activeNodes;   // 0xe0
    void *m_globalTransitionData_m_pntr;   // 0xe8
    void *m_eventIdMap_m_pntr;   // 0xf0
    void *m_attributeIdMap_m_pntr;   // 0xf8
    void *m_variableIdMap_m_pntr;   // 0x100
    void *m_characterPropertyIdMap_m_pntr;   // 0x108
    void *m_variableValueSet;   // 0x110
    void *m_nodeTemplateToCloneMap;   // 0x118
    void *m_stateListenerTemplateToCloneMap;   // 0x120
    void *m_recentlyCreatedClones_m_data;   // 0x128
    int m_recentlyCreatedClones_m_size;   // 0x130
    int m_recentlyCreatedClones_m_capacityAndFlags;   // 0x134
    void *m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    char pad144[0x4];
    void *m_intermediateOutputSizes_m_data;   // 0x148
    int m_intermediateOutputSizes_m_size;   // 0x150
    int m_intermediateOutputSizes_m_capacityAndFlags;   // 0x154
    void *m_jobs_m_data;   // 0x158
    int m_jobs_m_size;   // 0x160
    int m_jobs_m_capacityAndFlags;   // 0x164
    void *m_allPartitionMemory_m_data;   // 0x168
    int m_allPartitionMemory_m_size;   // 0x170
    int m_allPartitionMemory_m_capacityAndFlags;   // 0x174
    void *m_internalToRootVariableIdMap_m_data;   // 0x178
    int m_internalToRootVariableIdMap_m_size;   // 0x180
    int m_internalToRootVariableIdMap_m_capacityAndFlags;   // 0x184
    void *m_internalToCharacterCharacterPropertyIdMap_m_data;   // 0x188
    int m_internalToCharacterCharacterPropertyIdMap_m_size;   // 0x190
    int m_internalToCharacterCharacterPropertyIdMap_m_capacityAndFlags;   // 0x194
    void *m_internalToRootAttributeIdMap_m_data;   // 0x198
    int m_internalToRootAttributeIdMap_m_size;   // 0x1a0
    int m_internalToRootAttributeIdMap_m_capacityAndFlags;   // 0x1a4
    unsigned short m_nextUniqueId;   // 0x1a8
    char m_isActive_m_bool;   // 0x1aa
    char m_isLinked_m_bool;   // 0x1ab
    char m_updateActiveNodes_m_bool;   // 0x1ac
    char m_updateActiveNodesForEnable_m_bool;   // 0x1ad
    char m_checkNodeValidity_m_bool;   // 0x1ae
    char m_stateOrTransitionChanged_m_bool;   // 0x1af
};
}
