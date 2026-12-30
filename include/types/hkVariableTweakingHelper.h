// hkVariableTweakingHelper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbBehaviorGraph;

class hkClass;
class hkVariableTweakingHelper
{
public:
    void updateVariables();

    __declspec(align(8)) uint8_t m_boolVariableInfo[0x10];   // hkArray<hkVariableTweakingHelper::BoolVariableInfo,hkContainerHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t m_intVariableInfo[0x10];   // hkArray<hkVariableTweakingHelper::IntVariableInfo,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_realVariableInfo[0x10];   // hkArray<hkVariableTweakingHelper::RealVariableInfo,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_vector4VariableInfo[0x10];   // hkArray<hkVariableTweakingHelper::Vector4VariableInfo,hkContainerHeapAllocator>, 0x30
    hkbBehaviorGraph *m_behavior;   // 0x40
    __declspec(align(8)) uint8_t m_boolIndices[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x48
    __declspec(align(8)) uint8_t m_intIndices[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_realIndices[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_vector4Indices[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    int getBoolVariableIndex(const char *);
    int getIntVariableIndex(const char *);
    int getRealVariableIndex(const char *);
    int getVector4VariableIndex(const char *);
    void setTweakOn(const char *, bool);
};   // 0x88
