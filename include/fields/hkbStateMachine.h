#pragma once
// The members of hkbStateMachine by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbStateMachine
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
    int m_eventToSendWhenStateOrTransitionChanges_m_id;   // 0x88
    char pad8c[0x4];
    void *m_eventToSendWhenStateOrTransitionChanges_m_payload;   // 0x90
    void *m_eventToSendWhenStateOrTransitionChanges_m_sender;   // 0x98
    void *m_startStateIdSelector_m_pntr;   // 0xa0
    int m_startStateId;   // 0xa8
    int m_returnToPreviousStateEventId;   // 0xac
    int m_randomTransitionEventId;   // 0xb0
    int m_transitionToNextHigherStateEventId;   // 0xb4
    int m_transitionToNextLowerStateEventId;   // 0xb8
    int m_syncVariableIndex;   // 0xbc
    int m_currentStateId;   // 0xc0
    char m_wrapAroundStateId_m_bool;   // 0xc4
    signed char m_maxSimultaneousTransitions;   // 0xc5
    signed char m_startStateMode_m_storage;   // 0xc6
    signed char m_selfTransitionMode_m_storage;   // 0xc7
    char m_isActive_m_bool;   // 0xc8
    char padc9[0x7];
    void *m_states_m_data;   // 0xd0
    int m_states_m_size;   // 0xd8
    int m_states_m_capacityAndFlags;   // 0xdc
    void *m_wildcardTransitions;   // 0xe0
    void *m_stateIdToIndexMap;   // 0xe8
    void *m_activeTransitions_m_data;   // 0xf0
    int m_activeTransitions_m_size;   // 0xf8
    int m_activeTransitions_m_capacityAndFlags;   // 0xfc
    void *m_transitionFlags_m_data;   // 0x100
    int m_transitionFlags_m_size;   // 0x108
    int m_transitionFlags_m_capacityAndFlags;   // 0x10c
    void *m_wildcardTransitionFlags_m_data;   // 0x110
    int m_wildcardTransitionFlags_m_size;   // 0x118
    int m_wildcardTransitionFlags_m_capacityAndFlags;   // 0x11c
    void *m_delayedTransitions_m_data;   // 0x120
    int m_delayedTransitions_m_size;   // 0x128
    int m_delayedTransitions_m_capacityAndFlags;   // 0x12c
    float m_timeInState;   // 0x130
    float m_lastLocalTime;   // 0x134
    int m_previousStateId;   // 0x138
    int m_nextStartStateIndexOverride;   // 0x13c
    char m_stateOrTransitionChanged_m_bool;   // 0x140
    char m_echoNextUpdate_m_bool;   // 0x141
    char m_hasEventlessWildcardTransitions_m_bool;   // 0x142
    char pad143[0x1];
    unsigned short m_sCurrentStateIndexAndEntered;   // 0x144
    char pad146[0x2];
};
}
