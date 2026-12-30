#pragma once
// The members of hknpSdfDetectorTimers by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpSdfDetectorTimers
{
    void *m_Sdf_m_timerCommand_m_commandAndMonitor;   // 0x00
    unsigned int m_Sdf_m_timerCommand_m_time0;   // 0x08
    unsigned int m_Sdf_m_timerCommand_m_time1;   // 0x0c
    unsigned int m_Sdf_m_callCount;   // 0x10
    char pad14[0x4];
    void *m_buildJac_m_timerCommand_m_commandAndMonitor;   // 0x18
    unsigned int m_buildJac_m_timerCommand_m_time0;   // 0x20
    unsigned int m_buildJac_m_timerCommand_m_time1;   // 0x24
    unsigned int m_buildJac_m_callCount;   // 0x28
    char pad2c[0x4];
};
}
