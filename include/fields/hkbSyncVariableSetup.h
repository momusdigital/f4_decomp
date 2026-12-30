#pragma once
// The members of hkbSyncVariableSetup by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbSyncVariableSetup
{
    void *m_variableValues;   // 0x00
    void *m_characterPropertyValues;   // 0x08
    void *m_variableIdMap;   // 0x10
    void *m_characterPropertyIdMap;   // 0x18
    void *m_variableInfos;   // 0x20
    void *m_characterPropertyInfos;   // 0x28
    void *m_variableBounds;   // 0x30
    int m_numVariableInfos;   // 0x38
    int m_numCharacterPropertyInfos;   // 0x3c
    int m_numMinMaxVariableValues;   // 0x40
    bool m_hasEnableChanged;   // 0x44
    char pad45[0xb];
};
}
