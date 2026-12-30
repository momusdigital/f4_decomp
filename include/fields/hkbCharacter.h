#pragma once
// The members of hkbCharacter by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbCharacter
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_nearbyCharacters_m_data;   // 0x10
    int m_nearbyCharacters_m_size;   // 0x18
    int m_nearbyCharacters_m_capacityAndFlags;   // 0x1c
    unsigned __int64 m_userData;   // 0x20
    short m_currentLod;   // 0x28
    short m_numTracksInLod;   // 0x2a
    char pad2c[0x4];
    void *m_generatorOutput;   // 0x30
    void *m_name_m_stringAndFlag;   // 0x38
    void *m_ragdollDriver_m_pntr;   // 0x40
    void *m_ragdollInterface_m_pntr;   // 0x48
    void *m_characterControllerDriver_m_pntr;   // 0x50
    void *m_footIkDriver_m_pntr;   // 0x58
    void *m_handIkDriver_m_pntr;   // 0x60
    void *m_dockingDriver_m_pntr;   // 0x68
    void *m_aiControlDriver_m_pntr;   // 0x70
    void *m_setup_m_pntr;   // 0x78
    void *m_behaviorGraph_m_pntr;   // 0x80
    void *m_projectData_m_pntr;   // 0x88
    void *m_animationBindingSet_m_pntr;   // 0x90
    void *m_spatialQueryInterface;   // 0x98
    void *m_world;   // 0xa0
    void *m_boneAttachments_m_data;   // 0xa8
    int m_boneAttachments_m_size;   // 0xb0
    int m_boneAttachments_m_capacityAndFlags;   // 0xb4
    void *m_eventQueue;   // 0xb8
    void *m_characterLuaState;   // 0xc0
    void *m_assetManager;   // 0xc8
    int m_capabilities;   // 0xd0
    int m_effectiveCapabilities;   // 0xd4
};
}
