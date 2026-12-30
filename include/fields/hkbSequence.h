#pragma once
// The members of hkbSequence by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbSequence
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
    char m_enable_m_bool;   // 0x50
    char pad51[0x7];
    void *m_eventSequencedData_m_data;   // 0x58
    int m_eventSequencedData_m_size;   // 0x60
    int m_eventSequencedData_m_capacityAndFlags;   // 0x64
    void *m_realVariableSequencedData_m_data;   // 0x68
    int m_realVariableSequencedData_m_size;   // 0x70
    int m_realVariableSequencedData_m_capacityAndFlags;   // 0x74
    void *m_boolVariableSequencedData_m_data;   // 0x78
    int m_boolVariableSequencedData_m_size;   // 0x80
    int m_boolVariableSequencedData_m_capacityAndFlags;   // 0x84
    void *m_intVariableSequencedData_m_data;   // 0x88
    int m_intVariableSequencedData_m_size;   // 0x90
    int m_intVariableSequencedData_m_capacityAndFlags;   // 0x94
    int m_enableEventId;   // 0x98
    int m_disableEventId;   // 0x9c
    void *m_stringData_m_pntr;   // 0xa0
    void *m_variableIdMap_m_pntr;   // 0xa8
    void *m_eventIdMap_m_pntr;   // 0xb0
    void *m_nextSampleEvents_m_data;   // 0xb8
    int m_nextSampleEvents_m_size;   // 0xc0
    int m_nextSampleEvents_m_capacityAndFlags;   // 0xc4
    void *m_nextSampleReals_m_data;   // 0xc8
    int m_nextSampleReals_m_size;   // 0xd0
    int m_nextSampleReals_m_capacityAndFlags;   // 0xd4
    void *m_nextSampleBools_m_data;   // 0xd8
    int m_nextSampleBools_m_size;   // 0xe0
    int m_nextSampleBools_m_capacityAndFlags;   // 0xe4
    void *m_nextSampleInts_m_data;   // 0xe8
    int m_nextSampleInts_m_size;   // 0xf0
    int m_nextSampleInts_m_capacityAndFlags;   // 0xf4
    float m_time;   // 0xf8
    char m_isEnabled_m_bool;   // 0xfc
    char padfd[0x3];
};
}
