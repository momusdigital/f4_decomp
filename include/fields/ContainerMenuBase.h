#pragma once
// The members of ContainerMenuBase by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ContainerMenuBase
{
    char pad00[0x8];
    int RefCount;   // 0x08
    char pad0c[0xc];
    bool InputEventHandlingEnabled;   // 0x18
    char pad19[0x7];
    void *MenuObj_pObjectInterface;   // 0x20
    int MenuObj_Type;   // 0x28
    char pad2c[0xc];
    unsigned __int64 MenuObj_DataAux;   // 0x38
    void *pUIMovie_pObject;   // 0x40
    void *CustomRendererName_pData;   // 0x48
    void *MenuName_pData;   // 0x50
    unsigned int uiMenuFlags;   // 0x58
    unsigned int AdvanceWithoutRenderCount_Value;   // 0x5c
    bool bPassesTopMenuTest;   // 0x60
    bool bMenuCanBeVisible;   // 0x61
    bool bHasQuadsForCumstomRenderer;   // 0x62
    bool bHasDoneFirstAdvanceMovie;   // 0x63
    unsigned char ucDepthPriority;   // 0x64
    char pad65[0x3];
    int eInputContext;   // 0x68
    char pad6c[0x4];
    void *ShaderFXObjectsA_pBuffer;   // 0x70
    unsigned int ShaderFXObjectsA_iAllocSize;   // 0x78
    char pad7c[0x4];
    unsigned int ShaderFXObjectsA_iSize;   // 0x80
    char pad84[0x4];
    void *pFilterHolder__Myptr;   // 0x88
    void *pButtonHintBar_mc__Myptr;   // 0x90
    void *CachedColorFXInfosA_pBuffer;   // 0x98
    unsigned int CachedColorFXInfosA_iAllocSize;   // 0xa0
    char pada4[0x4];
    unsigned int CachedColorFXInfosA_iSize;   // 0xa8
    char padac[0x4];
    void *CachedBackgroundFXInfosA_pBuffer;   // 0xb0
    unsigned int CachedBackgroundFXInfosA_iAllocSize;   // 0xb8
    char padbc[0x4];
    unsigned int CachedBackgroundFXInfosA_iSize;   // 0xc0
    char padc4[0x4];
    unsigned int CachedQuadsLock_uiWriterThread;   // 0xc8
    unsigned int CachedQuadsLock_uiLock;   // 0xcc
    char padd0[0x8];
    bool MenuHUDMode_hasValue;   // 0xd8
    char padd9[0x4f];
    unsigned int ContainerItemSorter_CurrentTab;   // 0x128
    char pad12c[0x38];
    unsigned int PlayerItemSorter_CurrentTab;   // 0x164
    void *pPlayerBracketBackground_mc__Myptr;   // 0x168
    void *pContainerBracketBackground_mc__Myptr;   // 0x170
    void *pContainerList_mc__Myptr;   // 0x178
    void *pPlayerInventory_mc__Myptr;   // 0x180
    void *pContainerInventory_mc__Myptr;   // 0x188
    void *pItemCard_mc__Myptr;   // 0x190
    void *pQuantityMenu_mc__Myptr;   // 0x198
    unsigned int PlayerInv_mLock_OwningThread;   // 0x1a0
    unsigned int PlayerInv_mLock_uiLockCount;   // 0x1a4
    void *PlayerInv_pSinksA_pBuffer;   // 0x1a8
    unsigned int PlayerInv_pSinksA_iAllocSize;   // 0x1b0
    char pad1b4[0x4];
    unsigned int PlayerInv_pSinksA_iSize;   // 0x1b8
    char pad1bc[0x4];
    void *PlayerInv_pPendingRegistersA_pBuffer;   // 0x1c0
    unsigned int PlayerInv_pPendingRegistersA_iAllocSize;   // 0x1c8
    char pad1cc[0x4];
    unsigned int PlayerInv_pPendingRegistersA_iSize;   // 0x1d0
    char pad1d4[0x4];
    void *PlayerInv_pPendingUnregistersA_pBuffer;   // 0x1d8
    unsigned int PlayerInv_pPendingUnregistersA_iAllocSize;   // 0x1e0
    char pad1e4[0x4];
    unsigned int PlayerInv_pPendingUnregistersA_iSize;   // 0x1e8
    char pad1ec[0x4];
    unsigned char PlayerInv_cNotifying;   // 0x1f0
    char pad1f1[0x7];
    unsigned int PlayerInv_hInventoryRef_iBits;   // 0x1f8
    char pad1fc[0x4];
    void *PlayerInv_StackedEntriesA_pBuffer;   // 0x200
    unsigned int PlayerInv_StackedEntriesA_iAllocSize;   // 0x208
    char pad20c[0x4];
    unsigned int PlayerInv_StackedEntriesA_iSize;   // 0x210
    char pad214[0x4];
    bool PlayerInv_bEntriesInvalid;   // 0x218
    char pad219[0x7];
    unsigned int ContainerInv_mLock_OwningThread;   // 0x220
    unsigned int ContainerInv_mLock_uiLockCount;   // 0x224
    void *ContainerInv_pSinksA_pBuffer;   // 0x228
    unsigned int ContainerInv_pSinksA_iAllocSize;   // 0x230
    char pad234[0x4];
    unsigned int ContainerInv_pSinksA_iSize;   // 0x238
    char pad23c[0x4];
    void *ContainerInv_pPendingRegistersA_pBuffer;   // 0x240
    unsigned int ContainerInv_pPendingRegistersA_iAllocSize;   // 0x248
    char pad24c[0x4];
    unsigned int ContainerInv_pPendingRegistersA_iSize;   // 0x250
    char pad254[0x4];
    void *ContainerInv_pPendingUnregistersA_pBuffer;   // 0x258
    unsigned int ContainerInv_pPendingUnregistersA_iAllocSize;   // 0x260
    char pad264[0x4];
    unsigned int ContainerInv_pPendingUnregistersA_iSize;   // 0x268
    char pad26c[0x4];
    unsigned char ContainerInv_cNotifying;   // 0x270
    char pad271[0x7];
    unsigned int ContainerInv_hInventoryRef_iBits;   // 0x278
    char pad27c[0x4];
    void *ContainerInv_StackedEntriesA_pBuffer;   // 0x280
    unsigned int ContainerInv_StackedEntriesA_iAllocSize;   // 0x288
    char pad28c[0x4];
    unsigned int ContainerInv_StackedEntriesA_iSize;   // 0x290
    char pad294[0x4];
    bool ContainerInv_bEntriesInvalid;   // 0x298
    char pad299[0xf];
    bool _3DModelManager_InputEventHandlingEnabled;   // 0x2a8
    char pad2a9[0xb];
    float _3DModelManager_ModelPosition_x;   // 0x2b4
    float _3DModelManager_ModelPosition_y;   // 0x2b8
    float _3DModelManager_ModelPosition_z;   // 0x2bc
    float _3DModelManager_ModelScale;   // 0x2c0
    char pad2c4[0xc];
    void *_3DModelManager_LoadedModelsA_pBuffer;   // 0x2d0
    unsigned int _3DModelManager_LoadedModelsA_iAllocSize;   // 0x2d8
    char pad2dc[0x4];
    unsigned int _3DModelManager_LoadedModelsA_iSize;   // 0x2e0
    char pad2e4[0x4];
    float _3DModelManager_InitialPosition_x;   // 0x2e8
    float _3DModelManager_InitialPosition_y;   // 0x2ec
    float _3DModelManager_InitialPosition_z;   // 0x2f0
    float _3DModelManager_StoredPostion_x;   // 0x2f4
    float _3DModelManager_StoredPostion_y;   // 0x2f8
    float _3DModelManager_StoredPostion_z;   // 0x2fc
    char pad300[0x30];
    float _3DModelManager_StoredRotation_m_fW;   // 0x330
    float _3DModelManager_StoredRotation_m_fX;   // 0x334
    float _3DModelManager_StoredRotation_m_fY;   // 0x338
    float _3DModelManager_StoredRotation_m_fZ;   // 0x33c
    float _3DModelManager_PreviousInput_x;   // 0x340
    float _3DModelManager_PreviousInput_y;   // 0x344
    void *_3DModelManager_spLoadTask_m_pObject;   // 0x348
    void *_3DModelManager_pTempRef;   // 0x350
    void *_3DModelManager_spOriginalExtra_pPtr;   // 0x358
    void *_3DModelManager_str3DRendererName_pData;   // 0x360
    void *_3DModelManager_QueuedDisplayItem_pObject;   // 0x368
    void *_3DModelManager_QueuedDisplayItem_spStackData_pPtr;   // 0x370
    unsigned int _3DModelManager_uiItemExtraIndex;   // 0x378
    char pad37c[0x4];
    void *_3DModelManager_pItemBase;   // 0x380
    unsigned char _3DModelManager_DisableInputUserCount;   // 0x388
    char pad389[0x13];
    unsigned int _3DModelManager_DisableRendererUsers_uiSize;   // 0x39c
    unsigned int _3DModelManager_DisableRendererUsers_uiFree;   // 0x3a0
    unsigned int _3DModelManager_DisableRendererUsers_uiLastFree;   // 0x3a4
    void *_3DModelManager_DisableRendererUsers_pTerminator;   // 0x3a8
    char pad3b0[0x8];
    void *_3DModelManager_DisableRendererUsers_pTable;   // 0x3b8
    float _3DModelManager_fStoredXRotation;   // 0x3c0
    float _3DModelManager_fZoomDirection;   // 0x3c4
    float _3DModelManager_fZoomProgress;   // 0x3c8
    float _3DModelManager_MinZoomModifier;   // 0x3cc
    float _3DModelManager_MaxZoomModifier;   // 0x3d0
    unsigned int _3DModelManager_uiHightlightedPart;   // 0x3d4
    bool _3DModelManager_bQueueShowItem;   // 0x3d8
    bool _3DModelManager_bMouseRotation;   // 0x3d9
    bool _3DModelManager_bPrevUsesCursorFlag;   // 0x3da
    bool _3DModelManager_bPrevUpdateUsesCursorFlag;   // 0x3db
    bool _3DModelManager_AddedLightsToScene;   // 0x3dc
    char pad3dd[0x3];
    void *PartialPlayerUpdateList_pBuffer;   // 0x3e0
    unsigned int PartialPlayerUpdateList_iAllocSize;   // 0x3e8
    char pad3ec[0x4];
    unsigned int PartialPlayerUpdateList_iSize;   // 0x3f0
    char pad3f4[0x4];
    void *PartialContainerUpdateList_pBuffer;   // 0x3f8
    unsigned int PartialContainerUpdateList_iAllocSize;   // 0x400
    char pad404[0x4];
    unsigned int PartialContainerUpdateList_iSize;   // 0x408
    char pad40c[0x4];
    int eMode;   // 0x410
    char pad414[0x4];
    float DisableHeavyFunc_fPlayerCurrEncumbrance;   // 0x418
    float DisableHeavyFunc_fPlayerMaxEncumbrance;   // 0x41c
    float DisableHeavyFunc_fContainerCurrEncumbrance;   // 0x420
    float DisableHeavyFunc_fContainerMaxEncumbrance;   // 0x424
    unsigned int hContainerRef_iBits;   // 0x428
    bool Suppressed;   // 0x42c
    bool bMenuOpening;   // 0x42d
    char pad42e[0x2];
};
}
