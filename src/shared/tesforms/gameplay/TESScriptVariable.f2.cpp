// Functions of shared/tesforms/gameplay/TESScriptVariable in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1405581d0  shared/tesforms/gameplay/TESScriptVariable.cpp:41
// The sub-object comparator.  src: traced callee
extern "C" bool BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_TESScriptVariable(void* a1, void* a2);

// The compared object.  src: reasoned name
struct ScriptVariable {
    uint32_t data_uiID;        // +0x00
    float data_fValue;           // +0x04
    uint8_t data_bIsInteger;        // +0x08
    uint8_t m_pad009[7];
    uint8_t m_subField10[0x10]; // +0x10
    bool Compare(ScriptVariable* other);
};

// Reports whether the objects differ.  src: reasoned name
bool ScriptVariable::Compare(ScriptVariable* apCompare)
{
    if (!apCompare)
        return true;

    if (data_bIsInteger != apCompare->data_bIsInteger)
        return true;
    if (data_uiID != apCompare->data_uiID)
        return true;
    if (data_fValue != apCompare->data_fValue)
        return true;

    return BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_TESScriptVariable(m_subField10, apCompare->m_subField10) != 0;
}
