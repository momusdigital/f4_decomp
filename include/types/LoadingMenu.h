// LoadingMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "types/GameMenuBase.h"
#include "types/ImageSpaceLUTData.h"
#include "types/ProcessObjectsCheck.h"
#include "types/TESLoadScreen.h"

class BGSLocation;
class BGSModelMaterialSwap;
class ButtonEvent;
class InputEvent;
class NiAVObject;
class NiPoint2;
class NiPoint3;
class TESLoadScreen;
class TESModel;
class ThumbstickEvent;
class UIMessage;

class LoadingMenu : public GameMenuBase
{
public:
    virtual ~LoadingMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ThumbstickEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    bool IsValidLoadScreen(TESLoadScreen *) const;
    static void StartTestingLoadingMenu();
    static void Render();
    void InitializeSounds();
    void UpdateSounds(unsigned __int64, bool);
    void ReleaseSounds();
    void SetForegroundModel(const TESModel *, float, NiPoint3, NiPoint3, const char *, float, float);
    void SendLoadingText();
    void PopulateLoadScreens();
    void RotateModel(float);
    void AdjustPan(const NiPoint2 &);
    void AdjustZoom(float);
    void InitModel();
    void ToggleHoloMode();

    BGSLocation *pLoadLocation;   // 0xe0
    TESLoadScreen *pArtScreen;   // 0xe8
    ProcessObjectsCheck Upgrader;   // 0xf0
    BSTArray<TESLoadScreen *,BSTArrayHeapAllocator> ValidScreensA;   // 0x100
    __declspec(align(8)) uint8_t hForegroundModel[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x118
    NiAVObject *pZoomTarget;   // 0x120
    ImageSpaceLUTData LUT;   // 0x128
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
    NiMatrix3 InitialRotation;   // 0x1d0
    NiPoint2 CalcedPanMaxima;   // 0x200
    NiPoint2 CalcedPanMinima;   // 0x208
    unsigned __int64 LastAdvanceMovieTime;   // 0x210
    unsigned __int64 LastUserInteractTime;   // 0x218
    unsigned __int64 LastPanTime;   // 0x220
    unsigned __int64 LastRotationTime;   // 0x228
    unsigned __int64 LastZoomTime;   // 0x230
    BSSoundHandle hRotationSoundLoop;   // 0x238
    BSSoundHandle hZoomSoundLoop;   // 0x240
    const BGSModelMaterialSwap *pModelMaterialSwap;   // 0x248
    NiPoint3 ModelInitialRotation;   // 0x250
    NiPoint3 ModelTranslationOffset;   // 0x25c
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
};   // 0x280
