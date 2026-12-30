#pragma once
// The members of Inventory3DManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct Inventory3DManager
{
    char pad00[0x8];
    bool InputEventHandlingEnabled;   // 0x08
    char pad09[0xb];
    float ModelPosition_x;   // 0x14
    float ModelPosition_y;   // 0x18
    float ModelPosition_z;   // 0x1c
    float ModelScale;   // 0x20
    char pad24[0xc];
    void *LoadedModelsA_pBuffer;   // 0x30
    unsigned int LoadedModelsA_iAllocSize;   // 0x38
    char pad3c[0x4];
    unsigned int LoadedModelsA_iSize;   // 0x40
    char pad44[0x4];
    float InitialPosition_x;   // 0x48
    float InitialPosition_y;   // 0x4c
    float InitialPosition_z;   // 0x50
    float StoredPostion_x;   // 0x54
    float StoredPostion_y;   // 0x58
    float StoredPostion_z;   // 0x5c
    char pad60[0x30];
    float StoredRotation_m_fW;   // 0x90
    float StoredRotation_m_fX;   // 0x94
    float StoredRotation_m_fY;   // 0x98
    float StoredRotation_m_fZ;   // 0x9c
    float PreviousInput_x;   // 0xa0
    float PreviousInput_y;   // 0xa4
    void *spLoadTask_m_pObject;   // 0xa8
    void *pTempRef;   // 0xb0
    void *spOriginalExtra_pPtr;   // 0xb8
    void *str3DRendererName_pData;   // 0xc0
    void *QueuedDisplayItem_pObject;   // 0xc8
    void *QueuedDisplayItem_spStackData_pPtr;   // 0xd0
    unsigned int uiItemExtraIndex;   // 0xd8
    char paddc[0x4];
    void *pItemBase;   // 0xe0
    unsigned char DisableInputUserCount;   // 0xe8
    char pade9[0x13];
    unsigned int DisableRendererUsers_uiSize;   // 0xfc
    unsigned int DisableRendererUsers_uiFree;   // 0x100
    unsigned int DisableRendererUsers_uiLastFree;   // 0x104
    void *DisableRendererUsers_pTerminator;   // 0x108
    char pad110[0x8];
    void *DisableRendererUsers_pTable;   // 0x118
    float fStoredXRotation;   // 0x120
    float fZoomDirection;   // 0x124
    float fZoomProgress;   // 0x128
    float MinZoomModifier;   // 0x12c
    float MaxZoomModifier;   // 0x130
    unsigned int uiHightlightedPart;   // 0x134
    bool bQueueShowItem;   // 0x138
    bool bMouseRotation;   // 0x139
    bool bPrevUsesCursorFlag;   // 0x13a
    bool bPrevUpdateUsesCursorFlag;   // 0x13b
    bool AddedLightsToScene;   // 0x13c
    char pad13d[0x3];
};
}
