#pragma once
// The members of hkbCharacterControllerModifier by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbCharacterControllerModifier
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
    float m_controlData_m_verticalGain;   // 0x58
    float m_controlData_m_horizontalCatchUpGain;   // 0x5c
    float m_controlData_m_maxVerticalSeparation;   // 0x60
    float m_controlData_m_maxHorizontalSeparation;   // 0x64
    char pad68[0x18];
    signed char m_initialVelocityCoordinates_m_storage;   // 0x80
    signed char m_motionMode_m_storage;   // 0x81
    char m_forceDownwardMomentum_m_bool;   // 0x82
    char m_applyGravity_m_bool;   // 0x83
    char m_setInitialVelocity_m_bool;   // 0x84
    char m_isTouchingGround_m_bool;   // 0x85
    char pad86[0x1a];
    char m_isInitialVelocityAdded_m_bool;   // 0xa0
    char pada1[0xf];
};
}
