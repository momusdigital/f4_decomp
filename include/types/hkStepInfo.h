// hkStepInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkStepInfo
{
public:
    void set(float, float);

    __declspec(align(4)) uint8_t m_startTime[0x4];   // hkPadSpu<float>, 0x0
    __declspec(align(4)) uint8_t m_endTime[0x4];   // hkPadSpu<float>, 0x4
    __declspec(align(4)) uint8_t m_deltaTime[0x4];   // hkPadSpu<float>, 0x8
    __declspec(align(4)) uint8_t m_invDeltaTime[0x4];   // hkPadSpu<float>, 0xc
};   // 0x10
