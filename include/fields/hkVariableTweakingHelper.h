#pragma once
// The members of hkVariableTweakingHelper by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkVariableTweakingHelper
{
    void *m_boolVariableInfo_m_data;   // 0x00
    int m_boolVariableInfo_m_size;   // 0x08
    int m_boolVariableInfo_m_capacityAndFlags;   // 0x0c
    void *m_intVariableInfo_m_data;   // 0x10
    int m_intVariableInfo_m_size;   // 0x18
    int m_intVariableInfo_m_capacityAndFlags;   // 0x1c
    void *m_realVariableInfo_m_data;   // 0x20
    int m_realVariableInfo_m_size;   // 0x28
    int m_realVariableInfo_m_capacityAndFlags;   // 0x2c
    void *m_vector4VariableInfo_m_data;   // 0x30
    int m_vector4VariableInfo_m_size;   // 0x38
    int m_vector4VariableInfo_m_capacityAndFlags;   // 0x3c
    void *m_behavior;   // 0x40
    void *m_boolIndices_m_data;   // 0x48
    int m_boolIndices_m_size;   // 0x50
    int m_boolIndices_m_capacityAndFlags;   // 0x54
    void *m_intIndices_m_data;   // 0x58
    int m_intIndices_m_size;   // 0x60
    int m_intIndices_m_capacityAndFlags;   // 0x64
    void *m_realIndices_m_data;   // 0x68
    int m_realIndices_m_size;   // 0x70
    int m_realIndices_m_capacityAndFlags;   // 0x74
    void *m_vector4Indices_m_data;   // 0x78
    int m_vector4Indices_m_size;   // 0x80
    int m_vector4Indices_m_capacityAndFlags;   // 0x84
};
}
