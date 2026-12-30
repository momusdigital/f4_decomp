// hkbClipGeneratorInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkQsTransformf.h"

class hkbClipGeneratorInternalState : public hkReferencedObject
{
public:
    virtual ~hkbClipGeneratorInternalState();

    hkQsTransformf m_extractedMotion;   // 0x10
    __declspec(align(8)) uint8_t m_echos[0x10];   // hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>, 0x40
    float m_localTime;   // 0x50
    float m_time;   // 0x54
    float m_previousUserControlledTimeFraction;   // 0x58
    int m_bufferSize;   // 0x5c
    hkBool m_atEnd;   // 0x60
    hkBool m_ignoreStartTime;   // 0x61
    hkBool m_pingPongBackward;   // 0x62
};   // 0x70
