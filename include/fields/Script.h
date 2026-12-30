#pragma once
// The members of Script by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct Script
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0x5];
    unsigned int m_header_variableCount;   // 0x20
    unsigned int m_header_refObjectCount;   // 0x24
    unsigned int m_header_dataSize;   // 0x28
    unsigned int m_header_m_uiLastID;   // 0x2c
    bool m_header_bIsQuestScript;   // 0x30
    bool m_header_bIsMagicEffectScript;   // 0x31
    bool m_header_bIsCompiled;   // 0x32
    char pad33[0x5];
    void *m_text;   // 0x38
    void *m_data;   // 0x40
    float fProfilerTimer;   // 0x48
    float fQuestScriptDelay;   // 0x4c
    float fQuestScriptGetSecondsBuffer;   // 0x50
    char pad54[0x4];
    void *pParentQuest;   // 0x58
    void *listRefObjects_m_item;   // 0x60
    void *listRefObjects_m_pkNext;   // 0x68
    void *listVariables_m_item;   // 0x70
    void *listVariables_m_pkNext;   // 0x78
};
}
