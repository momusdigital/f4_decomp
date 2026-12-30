#pragma once
// The members of PipboyManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PipboyManager
{
    char pad00[0x10];
    bool InputEventHandlingEnabled;   // 0x10
    char pad11[0xb];
    unsigned int hPipboyHumSound_iSoundID;   // 0x1c
    bool hPipboyHumSound_bAssumeSuccess;   // 0x20
    unsigned char hPipboyHumSound_eState;   // 0x21
    char pad22[0x2];
    float InputVector_x;   // 0x24
    float InputVector_y;   // 0x28
    float NewInput_x;   // 0x2c
    float NewInput_y;   // 0x30
    char pad34[0x4];
    void *spDebugModeGeom_m_pObject;   // 0x38
    char pad40[0x8];
    bool _3DModelManager_InputEventHandlingEnabled;   // 0x48
    char pad49[0xb];
    float _3DModelManager_ModelPosition_x;   // 0x54
    float _3DModelManager_ModelPosition_y;   // 0x58
    float _3DModelManager_ModelPosition_z;   // 0x5c
    float _3DModelManager_ModelScale;   // 0x60
    char pad64[0xc];
    void *_3DModelManager_LoadedModelsA_pBuffer;   // 0x70
    unsigned int _3DModelManager_LoadedModelsA_iAllocSize;   // 0x78
    char pad7c[0x4];
    unsigned int _3DModelManager_LoadedModelsA_iSize;   // 0x80
    char pad84[0x4];
    float _3DModelManager_InitialPosition_x;   // 0x88
    float _3DModelManager_InitialPosition_y;   // 0x8c
    float _3DModelManager_InitialPosition_z;   // 0x90
    float _3DModelManager_StoredPostion_x;   // 0x94
    float _3DModelManager_StoredPostion_y;   // 0x98
    float _3DModelManager_StoredPostion_z;   // 0x9c
    char pada0[0x30];
    float _3DModelManager_StoredRotation_m_fW;   // 0xd0
    float _3DModelManager_StoredRotation_m_fX;   // 0xd4
    float _3DModelManager_StoredRotation_m_fY;   // 0xd8
    float _3DModelManager_StoredRotation_m_fZ;   // 0xdc
    float _3DModelManager_PreviousInput_x;   // 0xe0
    float _3DModelManager_PreviousInput_y;   // 0xe4
    void *_3DModelManager_spLoadTask_m_pObject;   // 0xe8
    void *_3DModelManager_pTempRef;   // 0xf0
    void *_3DModelManager_spOriginalExtra_pPtr;   // 0xf8
    void *_3DModelManager_str3DRendererName_pData;   // 0x100
    void *_3DModelManager_QueuedDisplayItem_pObject;   // 0x108
    void *_3DModelManager_QueuedDisplayItem_spStackData_pPtr;   // 0x110
    unsigned int _3DModelManager_uiItemExtraIndex;   // 0x118
    char pad11c[0x4];
    void *_3DModelManager_pItemBase;   // 0x120
    unsigned char _3DModelManager_DisableInputUserCount;   // 0x128
    char pad129[0x13];
    unsigned int _3DModelManager_DisableRendererUsers_uiSize;   // 0x13c
    unsigned int _3DModelManager_DisableRendererUsers_uiFree;   // 0x140
    unsigned int _3DModelManager_DisableRendererUsers_uiLastFree;   // 0x144
    void *_3DModelManager_DisableRendererUsers_pTerminator;   // 0x148
    char pad150[0x8];
    void *_3DModelManager_DisableRendererUsers_pTable;   // 0x158
    float _3DModelManager_fStoredXRotation;   // 0x160
    float _3DModelManager_fZoomDirection;   // 0x164
    float _3DModelManager_fZoomProgress;   // 0x168
    float _3DModelManager_MinZoomModifier;   // 0x16c
    float _3DModelManager_MaxZoomModifier;   // 0x170
    unsigned int _3DModelManager_uiHightlightedPart;   // 0x174
    bool _3DModelManager_bQueueShowItem;   // 0x178
    bool _3DModelManager_bMouseRotation;   // 0x179
    bool _3DModelManager_bPrevUsesCursorFlag;   // 0x17a
    bool _3DModelManager_bPrevUpdateUsesCursorFlag;   // 0x17b
    bool _3DModelManager_AddedLightsToScene;   // 0x17c
    char pad17d[0x3];
    void *pHolotapeToLoad;   // 0x180
    void *pTerminalToLoad;   // 0x188
    void *strMenuToOpen_pData;   // 0x190
    void *strOpenAnimEvent_pData;   // 0x198
    void *strCloseAnimEvent_pData;   // 0x1a0
    int eLoweringReason;   // 0x1a8
    float RadioController_fChaseStation;   // 0x1ac
    void *pItemAnimOnClose;   // 0x1b0
    unsigned int FastTravelLocation_iBits;   // 0x1b8
    unsigned int hInspectRequestItem_uiID;   // 0x1bc
    unsigned int InspectRequestStack;   // 0x1c0
    bool bPipboyExamineMode;   // 0x1c4
    bool bPipboyExamineDirtyFlag;   // 0x1c5
    bool bPipboyOpening;   // 0x1c6
    bool bPipboyClosing;   // 0x1c7
    char pad1c8[0x9];
    bool bPipboyActive_OptionalValue_hasValue;   // 0x1d1
    char pad1d2[0x2];
    unsigned int bPipboyActive_DataLock_OwningThread;   // 0x1d4
    unsigned int bPipboyActive_DataLock_uiLockCount;   // 0x1d8
    char pad1dc[0x4];
    bool bIgnoreOpeningFlag;   // 0x1e0
    bool bAutoSaveOnClose;   // 0x1e1
    bool _PipboyMenuCloseQueued;   // 0x1e2
    bool _PipboyRaising;   // 0x1e3
    bool _WasMotionBlurActive;   // 0x1e4
    bool _WasPipboyLightActive;   // 0x1e5
    char pad1e6[0xa];
};
}
