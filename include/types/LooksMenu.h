// LooksMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "types/GameMenuBase.h"
#include "types/LooksInputRepeatHandler.h"

class ButtonEvent;
struct ChargenCharacterUpdateEvent;
class InputEvent;
class MouseMoveEvent;
class NiPoint2;
class ThumbstickEvent;
class UIMessage;

class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent>
{
public:
    virtual ~LooksMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ThumbstickEvent *);
    virtual void HandleEvent(const MouseMoveEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    virtual int ProcessEvent(const ChargenCharacterUpdateEvent &, BSTEventSource<ChargenCharacterUpdateEvent> *);
    virtual void MapCodeObjectFunctions();
    void CommitCharacterPresetChange(unsigned int);
    static void ThrowPick();
    void InitializeControls();
    void InitializeBoneRegions();
    bool ChangeHeadPart(int, unsigned int);
    void ChangePresetIntensity(unsigned int, float);
    void UpdateLookTarget();
    void ComputeWeightPoint(const NiPoint2 &);
    void MoveAroundBody(float);
    void MoveHead(float, float);
    void MoveSculptCursor(float, float);

    __declspec(align(8)) uint8_t spInputLayer[0x8];   // BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>, 0xe8
    LooksInputRepeatHandler InputRepeatHandler;   // 0xf0
    __declspec(align(8)) uint8_t pBracketExtents[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x138
    __declspec(align(8)) uint8_t hFacePickMask[0x10];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B, 0x140
    unsigned int uiCurrentRegionID;   // 0x150
    unsigned int uiLastRegionID;   // 0x154
    __declspec(align(8)) uint8_t QueuedPresetIntensityChange[0x10];   // LooksMenu::QueuedPresetIntensityChangeData[16], 0x158
    __declspec(align(8)) uint8_t QueuedHeadPartChange[0x60];   // BSTHashMap<enum BGSHeadPart::HeadPartType,unsigned int,BSTDefaultScatterTable>[96], 0x168
    unsigned int QueuedEyeColorChange[2];   // 0x1c8
    unsigned int QueuedHairColorChange[2];   // 0x1d0
    unsigned int QueuedSkinColorChange[2];   // 0x1d8
    __declspec(align(8)) uint8_t QueuedSave[0x8];   // LooksMenu::QueuedSaveData, 0x1e0
    NiPointer<TESObjectREFR> spLookTarget;   // 0x1e8
    NiPointer<TESObjectREFR> spMirrorTarget;   // 0x1f0
    unsigned __int64 LastFaceUpdateTime;   // 0x1f8
    float fLookAtOnGain;   // 0x200
    bool DirtyA[2];   // 0x204
    bool ChangesCanceled;   // 0x206
    bool QueueHeadtracking;   // 0x207
    bool MotionBlurActive;   // 0x208
    bool LeftMouseDrag;   // 0x209
    bool RightMouseDrag;   // 0x20a
    NiPoint2 OldMousePosition;   // 0x20c
};   // 0x218
