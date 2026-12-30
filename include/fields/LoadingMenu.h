#pragma once
// The members of LoadingMenu by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct LoadingMenu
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
    char padd9[0x7];
    void *pLoadLocation;   // 0xe0
    void *pArtScreen;   // 0xe8
    void *Upgrader_pProcess;   // 0xf0
    bool Upgrader_bRunning;   // 0xf8
    char padf9[0x7];
    void *ValidScreensA_pBuffer;   // 0x100
    unsigned int ValidScreensA_iAllocSize;   // 0x108
    char pad10c[0x4];
    unsigned int ValidScreensA_iSize;   // 0x110
    char pad114[0x4];
    void *hForegroundModel_pEntry;   // 0x118
    void *pZoomTarget;   // 0x120
    char pad128[0x70];
    unsigned int uiNumNonDefaultScreens;   // 0x198
    float fModelAggregateRotation;   // 0x19c
    float fModelMinAggregateRotation;   // 0x1a0
    float fModelMaxAggregateRotation;   // 0x1a4
    float fFrameTimeDelta;   // 0x1a8
    float CurrentZoom;   // 0x1ac
    float MinZoom;   // 0x1b0
    float MaxZoom;   // 0x1b4
    float HorizontalBound;   // 0x1b8
    float VerticalBound;   // 0x1bc
    float VerticalBoundOffset;   // 0x1c0
    char pad1c4[0x3c];
    float CalcedPanMaxima_x;   // 0x200
    float CalcedPanMaxima_y;   // 0x204
    float CalcedPanMinima_x;   // 0x208
    float CalcedPanMinima_y;   // 0x20c
    unsigned __int64 LastAdvanceMovieTime;   // 0x210
    unsigned __int64 LastUserInteractTime;   // 0x218
    unsigned __int64 LastPanTime;   // 0x220
    unsigned __int64 LastRotationTime;   // 0x228
    unsigned __int64 LastZoomTime;   // 0x230
    unsigned int hRotationSoundLoop_iSoundID;   // 0x238
    bool hRotationSoundLoop_bAssumeSuccess;   // 0x23c
    unsigned char hRotationSoundLoop_eState;   // 0x23d
    char pad23e[0x2];
    unsigned int hZoomSoundLoop_iSoundID;   // 0x240
    bool hZoomSoundLoop_bAssumeSuccess;   // 0x244
    unsigned char hZoomSoundLoop_eState;   // 0x245
    char pad246[0x2];
    void *pModelMaterialSwap;   // 0x248
    float ModelInitialRotation_x;   // 0x250
    float ModelInitialRotation_y;   // 0x254
    float ModelInitialRotation_z;   // 0x258
    float ModelTranslationOffset_x;   // 0x25c
    float ModelTranslationOffset_y;   // 0x260
    float ModelTranslationOffset_z;   // 0x264
    float ModelScale;   // 0x268
    unsigned int NumFrames;   // 0x26c
    bool bLoadingIntoInterior;   // 0x270
    bool bMenuAdded;   // 0x271
    bool LeftButtonDown;   // 0x272
    bool RightButtonDown;   // 0x273
    bool AllowRotation;   // 0x274
    bool AutoRotate;   // 0x275
    bool AutoRotateInvert;   // 0x276
    bool HoloMode;   // 0x277
    bool bLoadScreenShown;   // 0x278
    bool LeftStickReady;   // 0x279
    bool RightStickReady;   // 0x27a
    bool LeftStickWasPreviouslyActive;   // 0x27b
    bool RightStickWasPreviouslyActive;   // 0x27c
    bool ModelRequested;   // 0x27d
    bool PCKeysDebounced;   // 0x27e
    char pad27f[0x1];
};
}
