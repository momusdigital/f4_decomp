#pragma once
// The members of TES by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TES
{
    char pad00[0x10];
    void *pGridDistantA;   // 0x10
    void *pGridCellA;   // 0x18
    void *pObjRoot;   // 0x20
    void *pLODLandRoot;   // 0x28
    void *pObjLODWaterRoot;   // 0x30
    void *pObjLight;   // 0x38
    void *pObjFog;   // 0x40
    int iCurrentGridX;   // 0x48
    int iCurrentGridY;   // 0x4c
    int iCurrentQueuedX;   // 0x50
    int iCurrentQueuedY;   // 0x54
    void *pInteriorCell;   // 0x58
    void *pInteriorBuffer;   // 0x60
    void *pExteriorBuffer;   // 0x68
    unsigned int iTempInteriorBufferSize;   // 0x70
    unsigned int iTempExteriorBufferSize;   // 0x74
    int iSaveGridX;   // 0x78
    int iSaveGridY;   // 0x7c
    void *pfnTACCallbackFunc;   // 0x80
    void *pTACCallbackData;   // 0x88
    void *pTACRegionFilter;   // 0x90
    void *pSky;   // 0x98
    void *listActiveImageSpaceModifiers_m_item_m_pObject;   // 0xa0
    void *listActiveImageSpaceModifiers_m_pkNext;   // 0xa8
    unsigned int iTotalToLoad;   // 0xb0
    unsigned int iLoaded;   // 0xb4
    unsigned __int64 CellCaptureStartTime;   // 0xb8
    bool bDisablePercentageUpdate;   // 0xc0
    bool bShowLANDborders;   // 0xc1
    bool bFadeWhenLoading;   // 0xc2
    bool bForceUpdateMultiBoundExterior;   // 0xc3
    bool bCollisionBoxes;   // 0xc4
    bool bRunningCellTests;   // 0xc5
    bool bRunningCellTests2;   // 0xc6
    bool bRunningGraphicsTests;   // 0xc7
    bool bRunningCellListGraphicsTests;   // 0xc8
    bool bRunningSubmergedObjectTest;   // 0xc9
    bool bAllowUnusedPurge;   // 0xca
    char padcb[0x1];
    float fCell_delta_x;   // 0xcc
    float fCell_delta_y;   // 0xd0
    char padd4[0x4];
    void *pWorldSpace;   // 0xd8
    void *DeadCount_pBuffer;   // 0xe0
    unsigned int DeadCount_iAllocSize;   // 0xe8
    char padec[0x4];
    unsigned int DeadCount_iSize;   // 0xf0
    char padf4[0x4];
    void *spPreloadedAddonNodes_m_pObject;   // 0xf8
    void *BloodDecalPreload1_m_pObject;   // 0x100
    void *spPreloadedForms_m_pObject;   // 0x108
    void *spPreloadedDefaultModels_m_pObject;   // 0x110
    void *pParticleCacheHead;   // 0x118
    unsigned int iPlaceableWaterCount;   // 0x120
    char pad124[0x4];
    void *pNavMeshInfoMap;   // 0x128
    void *spLoadedAreaBound_m_pObject;   // 0x130
};
}
