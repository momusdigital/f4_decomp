#pragma once
// The members of ScriptCompileData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ScriptCompileData
{
    void *input;   // 0x00
    unsigned int uiInputOffset;   // 0x08
    int eCompilerIndex;   // 0x0c
    void *cScriptName_pString;   // 0x10
    unsigned short cScriptName_sLen;   // 0x18
    unsigned short cScriptName_sMaxLen;   // 0x1a
    char pad1c[0x4];
    int eLastError;   // 0x20
    bool bIsPartialScript;   // 0x24
    char pad25[0x3];
    unsigned int uiLastLineNumber;   // 0x28
    char pad2c[0x4];
    void *pOutput;   // 0x30
    unsigned int uiOutputOffset;   // 0x38
    unsigned int header_variableCount;   // 0x3c
    unsigned int header_refObjectCount;   // 0x40
    unsigned int header_dataSize;   // 0x44
    unsigned int header_m_uiLastID;   // 0x48
    bool header_bIsQuestScript;   // 0x4c
    bool header_bIsMagicEffectScript;   // 0x4d
    bool header_bIsCompiled;   // 0x4e
    char pad4f[0x1];
    void *listVariables_m_item;   // 0x50
    void *listVariables_m_pkNext;   // 0x58
    void *listRefObjects_m_item;   // 0x60
    void *listRefObjects_m_pkNext;   // 0x68
    void *pCurrentScript;   // 0x70
    void *listLines_m_item;   // 0x78
    void *listLines_m_pkNext;   // 0x80
};
}
