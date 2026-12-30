// hkbDockingGeneratorInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbDockingGeneratorInternalState : public hkReferencedObject
{
public:
    virtual ~hkbDockingGeneratorInternalState();

    float m_localTime;   // 0x10
    float m_previousLocalTime;   // 0x14
    float m_intervalStartLocalTime;   // 0x18
    float m_intervalEndLocalTime;   // 0x1c
};   // 0x20
