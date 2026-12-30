#pragma once
// The members of TESQuestStageItem by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESQuestStageItem
{
    void *objConditions_pHead;   // 0x00
    void *m_pNextQuest;   // 0x08
    unsigned int LogEntry_uiID;   // 0x10
    unsigned char m_Data;   // 0x14
    unsigned char ucIndex;   // 0x15
    bool m_bHasLogEntry;   // 0x16
    char pad17[0x1];
    void *m_pOwner;   // 0x18
    void *pOwningStage;   // 0x20
};
}
