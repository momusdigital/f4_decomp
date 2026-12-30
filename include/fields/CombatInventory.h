#pragma once
// The members of CombatInventory by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatInventory
{
    void *pCombatController;   // 0x00
    char pad08[0xa8];
    void *PrimaryItemArray_pBuffer;   // 0xb0
    unsigned int PrimaryItemArray_iAllocSize;   // 0xb8
    char padbc[0x4];
    unsigned int PrimaryItemArray_iSize;   // 0xc0
    char padc4[0x4];
    void *SecondaryItemArray_pBuffer;   // 0xc8
    unsigned int SecondaryItemArray_iAllocSize;   // 0xd0
    char padd4[0x4];
    unsigned int SecondaryItemArray_iSize;   // 0xd8
    char paddc[0x4];
    void *pEquipSlotArray;   // 0xe0
    char pade8[0xc];
    unsigned int ItemDataMap_Map_uiSize;   // 0xf4
    unsigned int ItemDataMap_Map_uiFree;   // 0xf8
    unsigned int ItemDataMap_Map_uiLastFree;   // 0xfc
    void *ItemDataMap_Map_pTerminator;   // 0x100
    char pad108[0x8];
    void *ItemDataMap_Map_pTable;   // 0x110
    void *DefaultEquipmentArray_pBuffer;   // 0x118
    unsigned int DefaultEquipmentArray_iAllocSize;   // 0x120
    char pad124[0x4];
    unsigned int DefaultEquipmentArray_iSize;   // 0x128
    char pad12c[0x4];
    void *DesiredEquipment_ItemArray_pBuffer;   // 0x130
    unsigned int DesiredEquipment_ItemArray_iAllocSize;   // 0x138
    char pad13c[0x4];
    unsigned int DesiredEquipment_ItemArray_iSize;   // 0x140
    char pad144[0x4];
    float DesiredEquipment_fEquipmentScore;   // 0x148
    float DesiredEquipment_fEquipmentMaxRange;   // 0x14c
    float DesiredEquipment_fEquipmentOptimalRange;   // 0x150
    float DesiredEquipment_fEquipmentMinimumRange;   // 0x154
    unsigned short DesiredEquipment_usUsedSlots;   // 0x158
    char pad15a[0x6];
    void *CurrentEquipment_ItemArray_pBuffer;   // 0x160
    unsigned int CurrentEquipment_ItemArray_iAllocSize;   // 0x168
    char pad16c[0x4];
    unsigned int CurrentEquipment_ItemArray_iSize;   // 0x170
    char pad174[0x4];
    float CurrentEquipment_fEquipmentScore;   // 0x178
    float CurrentEquipment_fEquipmentMaxRange;   // 0x17c
    float CurrentEquipment_fEquipmentOptimalRange;   // 0x180
    float CurrentEquipment_fEquipmentMinimumRange;   // 0x184
    unsigned short CurrentEquipment_usUsedSlots;   // 0x188
    char pad18a[0x6];
    void *EquippedItemArray_pBuffer;   // 0x190
    unsigned int EquippedItemArray_iAllocSize;   // 0x198
    char pad19c[0x4];
    unsigned int EquippedItemArray_iSize;   // 0x1a0
    char pad1a4[0x4];
    float UpdateTimer_fStartTime;   // 0x1a8
    float UpdateTimer_fTargetTime;   // 0x1ac
    float fMaxRange;   // 0x1b0
    float fOptimalMinRange;   // 0x1b4
    float fOptimalMaxRange;   // 0x1b8
    float fActorExtents;   // 0x1bc
    float fActorCollisionExtents;   // 0x1c0
    float fEffectiveDistanceMin;   // 0x1c4
    float fEffectiveDistanceMax;   // 0x1c8
    float fMaximumOffensiveRange;   // 0x1cc
    float fMaximumOptimalOffensiveRange;   // 0x1d0
    float fMinimumRange;   // 0x1d4
    float fOptimalRangeMult;   // 0x1d8
    float fDetectionRange;   // 0x1dc
    unsigned int uiItemRestrictions;   // 0x1e0
    unsigned short usAvailableEquipSlots;   // 0x1e4
    unsigned short usDefaultEquipmentSlots;   // 0x1e6
    short Flags_Flags;   // 0x1e8
    char pad1ea[0x2];
    unsigned int Lock_uiWriterThread;   // 0x1ec
    unsigned int Lock_uiLock;   // 0x1f0
    char pad1f4[0x4];
};
}
