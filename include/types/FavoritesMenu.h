// FavoritesMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class ButtonEvent;
class UIMessage;

class FavoritesMenu : public GameMenuBase
{
public:
    virtual ~FavoritesMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void MapCodeObjectFunctions();
    virtual bool CanHandleWhenDisabled(const ButtonEvent *);
    void PopulateFavorites();

    __declspec(align(8)) uint8_t FavEntryClipTargets[0x60];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >[96], 0xe0
    bool PreviousMovementToDirectionalValue;   // 0x140
};   // 0x148
