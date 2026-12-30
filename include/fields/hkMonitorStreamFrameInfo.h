#pragma once
// The members of hkMonitorStreamFrameInfo by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkMonitorStreamFrameInfo
{
    void *m_heading_m_stringAndFlag;   // 0x00
    int m_indexOfTimer0;   // 0x08
    int m_indexOfTimer1;   // 0x0c
    unsigned int m_absoluteTimeCounter_m_storage;   // 0x10
    float m_timerFactor0;   // 0x14
    float m_timerFactor1;   // 0x18
    int m_threadId;   // 0x1c
    int m_frameStreamStart;   // 0x20
    int m_frameStreamEnd;   // 0x24
};
}
