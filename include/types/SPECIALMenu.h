// SPECIALMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "types/GameMenuBase.h"

class BSFixedString;

class SPECIALMenu : public GameMenuBase
{
public:
    virtual ~SPECIALMenu();
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual bool OnButtonEventRelease(const BSFixedString &);
    virtual void MapCodeObjectFunctions();
    void SetPlayerName(const char *);
    static void VirtualKeyboardDone(void *, const char *);
    static void VirtualKeyboardUserCancelled(void *, const char *);
    void OnVirtualKeyboardCancel();
    void UpdateMenu();
    void PlayPerkSound(const char *);
    void ConfirmReset();
    void TryAccept();

    bool bVirtualKeyboardPendingEvt;   // 0xe0
    __declspec(align(8)) uint8_t DataArray[0x20];   // Scaleform::GFx::Value, 0xe8
    BSSoundHandle hPerkSound;   // 0x108
    __declspec(align(8)) uint8_t pBackgroundBrackets_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x110
};   // 0x118
