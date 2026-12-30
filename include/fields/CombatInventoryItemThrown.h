#pragma once
// The members of CombatInventoryItemThrown by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatInventoryItemThrown
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *Item_pObject;   // 0x10
    void *Item_spInstanceData_pPtr;   // 0x18
    float fScore;   // 0x20
    int Flags_Flags;   // 0x24
    void *Slot_pEquipSlot;   // 0x28
    unsigned short Slot_Slot_usUsedSlots;   // 0x30
    unsigned short Slot_Slot_usRequiredSlots;   // 0x32
    char pad34[0x4];
    void *pSecondaryItem;   // 0x38
    float Range_fMinRange;   // 0x40
    float Range_fMaxRange;   // 0x44
    float fOptimalRange;   // 0x48
    char pad4c[0x4];
};
}
