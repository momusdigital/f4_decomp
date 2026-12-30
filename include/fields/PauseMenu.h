#pragma once
// The members of PauseMenu by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PauseMenu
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
    void *pMainPanel__Myptr;   // 0xe0
    void *pVersionText__Myptr;   // 0xe8
    void *pMainPanelBackground__Myptr;   // 0xf0
    void *pLoadPanelBackground__Myptr;   // 0xf8
    void *pLoadPanelBrackets__Myptr;   // 0x100
    void *pLoadPanelList__Myptr;   // 0x108
    void *pLoadPanelPlayerInfo__Myptr;   // 0x110
    void *pConfirmText__Myptr;   // 0x118
    void *pLevelText__Myptr;   // 0x120
    void *pPlaytimeText__Myptr;   // 0x128
    void *pLocationText__Myptr;   // 0x130
    void *pLevelMeter__Myptr;   // 0x138
    void *pModsLoadedText__Myptr;   // 0x140
    void *pSettingsCategoryList__Myptr;   // 0x148
    void *pSettingsList__Myptr;   // 0x150
    void *pDLCList__Myptr;   // 0x158
    void *pLoadingIcon__Myptr;   // 0x160
    void *pColorReference__Myptr;   // 0x168
    void *pSplashScreenText__Myptr;   // 0x170
    void *pControlsPanel__Myptr;   // 0x178
    void *pHelpPanelBackground__Myptr;   // 0x180
    void *pHelpListBackground__Myptr;   // 0x188
    void *pGamerTagPanel__Myptr;   // 0x190
    void *pGamerTagText__Myptr;   // 0x198
    void *pGamerTagIcon__Myptr;   // 0x1a0
    void *pBethesdaLogo__Myptr;   // 0x1a8
    void *pCharacterSelectList__Myptr;   // 0x1b0
    void *pRemapPrompt__Myptr;   // 0x1b8
    void *pSettingGuideText__Myptr;   // 0x1c0
    void *pBlackBackground__Myptr;   // 0x1c8
    void *pModManager__Myptr;   // 0x1d0
    void *pDLCImageSizer__Myptr;   // 0x1d8
    void *pDLCPanelBrackets__Myptr;   // 0x1e0
    void *pLoginObj__Myptr;   // 0x1e8
    void *pMotD__Myptr;   // 0x1f0
    char pad1f8[0x4];
    bool CurrentDisplayDifficultyLevel_hasValue;   // 0x1fc
    char pad1fd[0x3];
    void *SaveLoadPanelObj_pObjectInterface;   // 0x200
    int SaveLoadPanelObj_Type;   // 0x208
    char pad20c[0xc];
    unsigned __int64 SaveLoadPanelObj_DataAux;   // 0x218
    bool GameDataReady;   // 0x220
    bool bControlsChanged;   // 0x221
    char pad222[0x6];
    void *pHelpTopicList__Myptr;   // 0x228
    void *pHelpPanelBrackets__Myptr;   // 0x230
    void *pHelpListBrackets__Myptr;   // 0x238
    void *pHelpText__Myptr;   // 0x240
    void *pHelpTitleText__Myptr;   // 0x248
    void *pHelpScrollUp__Myptr;   // 0x250
    void *pHelpScrollDown__Myptr;   // 0x258
    char pad260[0x1];
    bool HideScreen3D;   // 0x261
    bool ModMenuShaderWasEnabled;   // 0x262
    bool VATSWasEnabled;   // 0x263
    bool VATSDepthTestMask;   // 0x264
    bool QuitToMainMenuQueued;   // 0x265
    bool QuitToDesktopQueued;   // 0x266
    bool NoProfileSelected;   // 0x267
};
}
