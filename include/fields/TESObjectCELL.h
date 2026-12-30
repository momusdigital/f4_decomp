#pragma once
// The members of TESObjectCELL by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESObjectCELL
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    void *strFullName_StringData_pData;   // 0x28
    unsigned int GrassCreateLock_OwningThread;   // 0x30
    unsigned int GrassCreateLock_uiLockCount;   // 0x34
    unsigned int GrassTaskLock_OwningThread;   // 0x38
    unsigned int GrassTaskLock_uiLockCount;   // 0x3c
    unsigned short sCellFlags;   // 0x40
    unsigned short sCellGameFlags;   // 0x42
    unsigned char cCellState;   // 0x44
    bool bAutoWaterLoaded;   // 0x45
    bool bCellDetached;   // 0x46
    char pad47[0x1];
    void *spExtraList_pPtr;   // 0x48
    void *pCellDataInterior;   // 0x50
    void *pCellLand;   // 0x58
    float fWaterHeight;   // 0x60
    char pad64[0x4];
    void *pNavMeshes;   // 0x68
    void *ReferencesA_pBuffer;   // 0x70
    unsigned int ReferencesA_iAllocSize;   // 0x78
    char pad7c[0x4];
    unsigned int ReferencesA_iSize;   // 0x80
    char pad84[0x4];
    void *spAutoWater_pPtr;   // 0x88
    char pad90[0xc];
    unsigned int WaterSet_uiSize;   // 0x9c
    unsigned int WaterSet_uiFree;   // 0xa0
    unsigned int WaterSet_uiLastFree;   // 0xa4
    void *WaterSet_pTerminator;   // 0xa8
    char padb0[0x8];
    void *WaterSet_pTable;   // 0xb8
    unsigned int kSpinLock_OwningThread;   // 0xc0
    unsigned int kSpinLock_uiLockCount;   // 0xc4
    unsigned int iTempDataOffset;   // 0xc8
    char padcc[0x4];
    void *pLoadedData;   // 0xd0
    void *pLightingTemplate;   // 0xd8
    void *hVisibilityData_pEntry;   // 0xe0
    unsigned int RootVisibilityCellID;   // 0xe8
    unsigned short usVisCalcDate;   // 0xec
    unsigned short usPreCombineDate;   // 0xee
};
}
