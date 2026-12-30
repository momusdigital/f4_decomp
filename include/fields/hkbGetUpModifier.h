#pragma once
// The members of hkbGetUpModifier by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbGetUpModifier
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
    char pad51[0x1f];
    float m_duration;   // 0x70
    float m_alignWithGroundDuration;   // 0x74
    short m_rootBoneIndex;   // 0x78
    short m_otherBoneIndex;   // 0x7a
    short m_anotherBoneIndex;   // 0x7c
    char pad7e[0x2];
    float m_timeSinceBegin;   // 0x80
    float m_timeStep;   // 0x84
    char m_initNextModify_m_bool;   // 0x88
    char pad89[0x7];
};
}
