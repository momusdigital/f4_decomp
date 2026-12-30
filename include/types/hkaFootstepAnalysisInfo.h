// hkaFootstepAnalysisInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkaFootstepAnalysisInfo : public hkReferencedObject
{
public:
    virtual ~hkaFootstepAnalysisInfo();

    __declspec(align(8)) uint8_t m_name[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_nameStrike[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_nameLift[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_nameLock[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_nameUnlock[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_minPos[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x60
    __declspec(align(8)) uint8_t m_maxPos[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x70
    __declspec(align(8)) uint8_t m_minVel[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x80
    __declspec(align(8)) uint8_t m_maxVel[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x90
    __declspec(align(8)) uint8_t m_allBonesDown[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0xa0
    __declspec(align(8)) uint8_t m_anyBonesDown[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0xb0
    float m_posTol;   // 0xc0
    float m_velTol;   // 0xc4
    float m_duration;   // 0xc8
};   // 0xd0
