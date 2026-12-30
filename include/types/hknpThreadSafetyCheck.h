// hknpThreadSafetyCheck: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkCriticalSection.h"

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    void setEnabled(bool);
    static unsigned int getThreadId();

    __declspec(align(4)) uint8_t m_state[0x4];   // hknpThreadSafetyCheck::State, 0x0
    hkCriticalSection m_criticalSection;   // 0x8
    hkBool m_enabled;   // 0x30
};   // 0x38
