#pragma once
// The members of hkbGeneratorSyncInfo by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbGeneratorSyncInfo
{
    char pad00[0x80];
    float m_duration;   // 0x80
    float m_localTime;   // 0x84
    float m_playbackSpeed;   // 0x88
    signed char m_numSyncPoints;   // 0x8c
    char m_isCyclic_m_bool;   // 0x8d
    char m_isMirrored_m_bool;   // 0x8e
    char m_isAdditive_m_bool;   // 0x8f
    char pad90[0x10];
    float m_activeInterval_m_fraction;   // 0xa0
    float m_nativePlaybackSpeed;   // 0xa4
};
}
