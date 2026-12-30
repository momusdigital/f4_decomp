// hkStatisticsProcess: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkProcess.h"

class hkStatisticsProcess : public hkReferencedObject, public hkProcess
{
public:
    virtual ~hkStatisticsProcess();
    virtual void step(float);

    __declspec(align(8)) uint8_t m_contexts[0x10];   // hkArray<hkProcessContext *,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_infoBuffer[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_strBuffer[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void registerProcess();
};   // 0x70
