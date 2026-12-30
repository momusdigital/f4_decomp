// SleepWaitMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/GameMenuBase.h"

struct BGSAppPausedEvent;
class BSFixedString;
class UIMessage;

class SleepWaitMenu : public GameMenuBase, public BSTEventSink<BGSAppPausedEvent>
{
public:
    virtual ~SleepWaitMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual bool OnButtonEventRelease(const BSFixedString &);
    virtual void MapCodeObjectFunctions();
    virtual int ProcessEvent(const BGSAppPausedEvent &, BSTEventSource<BGSAppPausedEvent> *);
    void UpdateCurrentTime();
    void OnAccept();

    __declspec(align(4)) uint8_t hFurnitureRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xe8
    __declspec(align(8)) uint8_t spDisableGetUpLayer[0x8];   // BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>, 0xf0
    __declspec(align(8)) uint8_t pBGRect_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xf8
    float fElapsedRestingSecs;   // 0x100
    bool bSleeping;   // 0x104
    bool bResting;   // 0x105
    bool bPauseUpdate;   // 0x106
};   // 0x108
