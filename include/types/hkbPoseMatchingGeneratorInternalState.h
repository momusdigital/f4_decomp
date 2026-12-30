// hkbPoseMatchingGeneratorInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbPoseMatchingGeneratorInternalState : public hkReferencedObject
{
public:
    virtual ~hkbPoseMatchingGeneratorInternalState();

    int m_currentMatch;   // 0x10
    int m_bestMatch;   // 0x14
    float m_timeSinceBetterMatch;   // 0x18
    float m_error;   // 0x1c
    hkBool m_resetCurrentMatchLocalTime;   // 0x20
};   // 0x28
