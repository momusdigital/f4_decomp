#pragma once
// The members of TESWaterSystem by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESWaterSystem
{
    char pad00[0x8];
    void *pTag;   // 0x08
    int iAccumulationCount;   // 0x10
    int iGlobalGetWaterGeometryCount;   // 0x14
    void *WaterObjects_pBuffer;   // 0x18
    unsigned int WaterObjects_iAllocSize;   // 0x20
    char pad24[0x4];
    unsigned int WaterObjects_iSize;   // 0x28
    char pad2c[0x4];
    void *WaterReflections_pBuffer;   // 0x30
    unsigned int WaterReflections_iAllocSize;   // 0x38
    char pad3c[0x4];
    unsigned int WaterReflections_iSize;   // 0x40
    char pad44[0x4];
    void *WaterNormals_pBuffer;   // 0x48
    unsigned int WaterNormals_iAllocSize;   // 0x50
    char pad54[0x4];
    unsigned int WaterNormals_iSize;   // 0x58
    char pad5c[0x4];
    void *WaterDisplacements_pBuffer;   // 0x60
    unsigned int WaterDisplacements_iAllocSize;   // 0x68
    char pad6c[0x4];
    unsigned int WaterDisplacements_iSize;   // 0x70
    char pad74[0x4];
    float fBlendTimer;   // 0x78
    float fLastDisplaceOffset_x;   // 0x7c
    float fLastDisplaceOffset_y;   // 0x80
    char pad84[0x4];
    void *spWaterRoot_m_pObject;   // 0x88
    void *pCurrentWaterType;   // 0x90
    unsigned int uiNumExteriorReflectionsAllowed;   // 0x98
    unsigned int uiNumInteriorReflectionsAllowed;   // 0x9c
    void *pCustomWorldSpace;   // 0xa0
    bool bWaterEnabled;   // 0xa8
    char pada9[0x3];
    int iLODWaterObjects;   // 0xac
    bool bUnderWater;   // 0xb0
    bool bPartiallyUnderWater;   // 0xb1
    bool bWaterVisible;   // 0xb2
    char padb3[0x1];
    unsigned int iLastFrameCounter;   // 0xb4
    float fCameraWaterHeight;   // 0xb8
    bool bForceWaterUpdate;   // 0xbc
    bool bDisplayWaterSoundPlacement;   // 0xbd
    bool bForceWaterSettings;   // 0xbe
    bool bWaterRipplesEnabled;   // 0xbf
    bool bClearDisplacementSimulation;   // 0xc0
    char padc1[0x3];
    int iMaxActorDisplacement;   // 0xc4
    int iActiveWaterGroups;   // 0xc8
    float fTimeSinceLastRipplePlaced;   // 0xcc
    char padd0[0x8];
    unsigned int WadingWaterMap_m_uiHashSize;   // 0xd8
    char paddc[0x4];
    void *WadingWaterMap_m_ppkHashTable;   // 0xe0
    unsigned int WadingWaterMap_m_kAllocator_m_uiCount;   // 0xe8
    char padec[0x4];
    void *ActorsInWaterList_m_pkHead;   // 0xf0
    void *ActorsInWaterList_m_pkTail;   // 0xf8
    unsigned int ActorsInWaterList_m_kAllocator_m_uiCount;   // 0x100
    char pad104[0x4];
    bool bSkipNextUpdate;   // 0x108
    char pad109[0x7];
    void *pLastWaterCell;   // 0x110
    unsigned int WaterLock_OwningThread;   // 0x118
    unsigned int WaterLock_uiLockCount;   // 0x11c
    void *spDefaultDisplacementWaterObject_m_pObject;   // 0x120
};
}
