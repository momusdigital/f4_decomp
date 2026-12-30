// hkMonitorStreamAnalyzerPrintByTypeInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkMonitorStreamAnalyzerPrintByTypeInfo
{
public:
    __declspec(align(8)) uint8_t m_this[0x98];   // hkMonitorStreamAnalyzer::Node, 0x0
    __declspec(align(8)) uint8_t m_parents[0x10];   // hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>, 0x98
    __declspec(align(8)) uint8_t m_children[0x10];   // hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>, 0xa8
};   // 0xb8
