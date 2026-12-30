// hkCriticalSection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/_RTL_CRITICAL_SECTION.h"

class hkCriticalSection
{
public:
    void enter();
    void leave();
    static void setTimersEnabled();
    static void setTimersDisabled();
    static unsigned int atomicExchangeAdd(unsigned int *, int);
    static unsigned int waitForValueEqual(unsigned int *, unsigned int);
    static unsigned short waitForValueNotEqual(unsigned short *, unsigned short);
    static unsigned int waitForValueNotEqual(unsigned int *, unsigned int);

    _RTL_CRITICAL_SECTION m_section;   // 0x0
};   // 0x28
