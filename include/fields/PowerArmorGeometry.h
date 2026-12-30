#pragma once
// The members of PowerArmorGeometry by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PowerArmorGeometry
{
    char pad00[0x8];
    void *spAnimationGraphManager_pPtr;   // 0x08
    void *spLoadingTask_m_pObject;   // 0x10
    char pad18[0x10];
    unsigned int uiRefCount;   // 0x28
    char pad2c[0xd];
    bool PipboySpotLightEvent_EventDataStruct_OptionalValue_hasValue;   // 0x39
    bool PipboySpotLightEvent_EventDataStruct_EventReceived;   // 0x3a
    char pad3b[0x1];
    unsigned int PipboySpotLightEvent_DataLock_OwningThread;   // 0x3c
    unsigned int PipboySpotLightEvent_DataLock_uiLockCount;   // 0x40
    char pad44[0x14];
    bool NextAmmoCount_EventDataStruct_OptionalValue_hasValue;   // 0x58
    char pad59[0x3];
    bool NextAmmoCount_EventDataStruct_EventReceived;   // 0x5c
    char pad5d[0x3];
    unsigned int NextAmmoCount_DataLock_OwningThread;   // 0x60
    unsigned int NextAmmoCount_DataLock_uiLockCount;   // 0x64
    char pad68[0x9];
    bool PlayerReloaded_EventDataStruct_OptionalValue_hasValue;   // 0x71
    bool PlayerReloaded_EventDataStruct_EventReceived;   // 0x72
    char pad73[0x1];
    unsigned int PlayerReloaded_DataLock_OwningThread;   // 0x74
    unsigned int PlayerReloaded_DataLock_uiLockCount;   // 0x78
    char pad7c[0x10];
    bool RadsCount_EventDataStruct_OptionalValue_hasValue;   // 0x8c
    char pad8d[0x3];
    bool RadsCount_EventDataStruct_EventReceived;   // 0x90
    char pad91[0x3];
    unsigned int RadsCount_DataLock_OwningThread;   // 0x94
    unsigned int RadsCount_DataLock_uiLockCount;   // 0x98
    char pad9c[0x10];
    bool RadsPercentOfLethal_EventDataStruct_OptionalValue_hasValue;   // 0xac
    char padad[0x3];
    bool RadsPercentOfLethal_EventDataStruct_EventReceived;   // 0xb0
    char padb1[0x3];
    unsigned int RadsPercentOfLethal_DataLock_OwningThread;   // 0xb4
    unsigned int RadsPercentOfLethal_DataLock_uiLockCount;   // 0xb8
    char padbc[0x10];
    bool RadiationSourceCount_EventDataStruct_OptionalValue_hasValue;   // 0xcc
    char padcd[0x3];
    bool RadiationSourceCount_EventDataStruct_EventReceived;   // 0xd0
    char padd1[0x3];
    unsigned int RadiationSourceCount_DataLock_OwningThread;   // 0xd4
    unsigned int RadiationSourceCount_DataLock_uiLockCount;   // 0xd8
    char paddc[0x4];
    void *pPAPipboyEffect;   // 0xe0
    void *spPADashDials_m_pObject;   // 0xe8
    void *spPipboyPAGlass_m_pObject;   // 0xf0
    void *pPADashLightSpot;   // 0xf8
    void *pPADashLightScope;   // 0x100
    void *pPADashLightAux;   // 0x108
    void *pPADash;   // 0x110
    void *pPlane;   // 0x118
    void *pCompass;   // 0x120
    void *Queued3D_pBuffer;   // 0x128
    unsigned int Queued3D_iAllocSize;   // 0x130
    char pad134[0x4];
    unsigned int Queued3D_iSize;   // 0x138
    char pad13c[0x4];
    void *ValidHUDModes_ValidHUDModesA_pBuffer;   // 0x140
    unsigned int ValidHUDModes_ValidHUDModesA_iAllocSize;   // 0x148
    char pad14c[0x4];
    unsigned int ValidHUDModes_ValidHUDModesA_iSize;   // 0x150
    char pad154[0x4];
    int ValidHUDModes_ePowerArmorHUDVisibilityRule;   // 0x158
    bool ValidHUDModes_bCanBeVisible;   // 0x15c
    char pad15d[0x3];
    float fRadiationSmoother;   // 0x160
    char pad164[0x4];
    void *spdbHUDRain_m_pObject;   // 0x168
    bool bHudRain;   // 0x170
    bool bPrevShouldBeVisible;   // 0x171
    bool bPowerArmorEmergencyLightOn;   // 0x172
    bool bQueueInit;   // 0x173
    bool bPrevIsFirstPerson;   // 0x174
    bool bAmmoDirty;   // 0x175
    bool bInitialized;   // 0x176
    char pad177[0x1];
};
}
