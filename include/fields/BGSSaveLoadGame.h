#pragma once
// The members of BGSSaveLoadGame by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSSaveLoadGame
{
    void *SavedFiles_FileA_pBuffer;   // 0x00
    unsigned int SavedFiles_FileA_iAllocSize;   // 0x08
    char pad0c[0x4];
    unsigned int SavedFiles_FileA_iSize;   // 0x10
    char pad14[0x4];
    void *SavedFiles_SmallFileA_pBuffer;   // 0x18
    unsigned int SavedFiles_SmallFileA_iAllocSize;   // 0x20
    char pad24[0x4];
    unsigned int SavedFiles_SmallFileA_iSize;   // 0x28
    char pad2c[0x10];
    unsigned int WorldspaceFormIDMap_FormIDToIndexMap_uiSize;   // 0x3c
    unsigned int WorldspaceFormIDMap_FormIDToIndexMap_uiFree;   // 0x40
    unsigned int WorldspaceFormIDMap_FormIDToIndexMap_uiLastFree;   // 0x44
    void *WorldspaceFormIDMap_FormIDToIndexMap_pTerminator;   // 0x48
    char pad50[0x8];
    void *WorldspaceFormIDMap_FormIDToIndexMap_pTable;   // 0x58
    char pad60[0xc];
    unsigned int WorldspaceFormIDMap_IndexToFormIDMap_uiSize;   // 0x6c
    unsigned int WorldspaceFormIDMap_IndexToFormIDMap_uiFree;   // 0x70
    unsigned int WorldspaceFormIDMap_IndexToFormIDMap_uiLastFree;   // 0x74
    void *WorldspaceFormIDMap_IndexToFormIDMap_pTerminator;   // 0x78
    char pad80[0x8];
    void *WorldspaceFormIDMap_IndexToFormIDMap_pTable;   // 0x88
    unsigned int WorldspaceFormIDMap_iCurrentIndex;   // 0x90
    char pad94[0x10];
    unsigned int QueuedInitPackageLocationsActorMap_uiSize;   // 0xa4
    unsigned int QueuedInitPackageLocationsActorMap_uiFree;   // 0xa8
    unsigned int QueuedInitPackageLocationsActorMap_uiLastFree;   // 0xac
    void *QueuedInitPackageLocationsActorMap_pTerminator;   // 0xb0
    char padb8[0x8];
    void *QueuedInitPackageLocationsActorMap_pTable;   // 0xc0
    void *QueuedMoveToEditorLocationArray_pBuffer;   // 0xc8
    unsigned int QueuedMoveToEditorLocationArray_iAllocSize;   // 0xd0
    char padd4[0x4];
    unsigned int QueuedMoveToEditorLocationArray_iSize;   // 0xd8
    char paddc[0x10];
    unsigned int ReferencesMap_MovedReferencesMap_uiSize;   // 0xec
    unsigned int ReferencesMap_MovedReferencesMap_uiFree;   // 0xf0
    unsigned int ReferencesMap_MovedReferencesMap_uiLastFree;   // 0xf4
    void *ReferencesMap_MovedReferencesMap_pTerminator;   // 0xf8
    char pad100[0x8];
    void *ReferencesMap_MovedReferencesMap_pTable;   // 0x108
    char pad110[0xc];
    unsigned int ReferencesMap_InteriorReferencesMap_uiSize;   // 0x11c
    unsigned int ReferencesMap_InteriorReferencesMap_uiFree;   // 0x120
    unsigned int ReferencesMap_InteriorReferencesMap_uiLastFree;   // 0x124
    void *ReferencesMap_InteriorReferencesMap_pTerminator;   // 0x128
    char pad130[0x8];
    void *ReferencesMap_InteriorReferencesMap_pTable;   // 0x138
    char pad140[0xc];
    unsigned int ReferencesMap_WorldspaceReferencesMap_uiSize;   // 0x14c
    unsigned int ReferencesMap_WorldspaceReferencesMap_uiFree;   // 0x150
    unsigned int ReferencesMap_WorldspaceReferencesMap_uiLastFree;   // 0x154
    void *ReferencesMap_WorldspaceReferencesMap_pTerminator;   // 0x158
    char pad160[0x8];
    void *ReferencesMap_WorldspaceReferencesMap_pTable;   // 0x168
    unsigned int ReferencesMap_Lock_OwningThread;   // 0x170
    unsigned int ReferencesMap_Lock_uiLockCount;   // 0x174
    char pad178[0xc];
    unsigned int ChangedFormIDMap_uiSize;   // 0x184
    unsigned int ChangedFormIDMap_uiFree;   // 0x188
    unsigned int ChangedFormIDMap_uiLastFree;   // 0x18c
    void *ChangedFormIDMap_pTerminator;   // 0x190
    char pad198[0x8];
    void *ChangedFormIDMap_pTable;   // 0x1a0
    char pad1a8[0xc];
    unsigned int ReconstructForms_uiSize;   // 0x1b4
    unsigned int ReconstructForms_uiFree;   // 0x1b8
    unsigned int ReconstructForms_uiLastFree;   // 0x1bc
    void *ReconstructForms_pTerminator;   // 0x1c0
    char pad1c8[0x8];
    void *ReconstructForms_pTable;   // 0x1d0
    char pad1d8[0x48];
    unsigned int ReconstructForms_iCount;   // 0x220
    char pad224[0xa0];
    unsigned int FormIDMap_FormIDToIndexMap_uiSize;   // 0x2c4
    unsigned int FormIDMap_FormIDToIndexMap_uiFree;   // 0x2c8
    unsigned int FormIDMap_FormIDToIndexMap_uiLastFree;   // 0x2cc
    void *FormIDMap_FormIDToIndexMap_pTerminator;   // 0x2d0
    char pad2d8[0x8];
    void *FormIDMap_FormIDToIndexMap_pTable;   // 0x2e0
    char pad2e8[0xc];
    unsigned int FormIDMap_IndexToFormIDMap_uiSize;   // 0x2f4
    unsigned int FormIDMap_IndexToFormIDMap_uiFree;   // 0x2f8
    unsigned int FormIDMap_IndexToFormIDMap_uiLastFree;   // 0x2fc
    void *FormIDMap_IndexToFormIDMap_pTerminator;   // 0x300
    char pad308[0x8];
    void *FormIDMap_IndexToFormIDMap_pTable;   // 0x310
    unsigned int FormIDMap_iCurrentIndex;   // 0x318
    char pad31c[0x4];
    void *History_Notes_pBuffer;   // 0x320
    unsigned int History_Notes_iAllocSize;   // 0x328
    char pad32c[0x4];
    unsigned int History_Notes_iSize;   // 0x330
    char pad334[0x4];
    void *FormDataArray_pBuffer;   // 0x338
    unsigned int FormDataArray_iAllocSize;   // 0x340
    char pad344[0x4];
    unsigned int FormDataArray_iSize;   // 0x348
    char pad34c[0x4];
    void *pChangesMap;   // 0x350
    void *pOldChangesMap;   // 0x358
    unsigned int iGlobalFlags;   // 0x360
    unsigned char cCurrentMinorVersion;   // 0x364
    char pad365[0x3];
    void *SavedGameVersion_pData;   // 0x368
};
}
