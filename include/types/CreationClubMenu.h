// CreationClubMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/GameMenuBase.h"
#include "types/MenuOpenCloseEvent.h"

class MenuOpenCloseEvent;
class ThumbstickEvent;

class CreationClubMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual ~CreationClubMenu();
    virtual void MapCodeObjectFunctions();
    virtual void HandleEvent(const ThumbstickEvent *);
    virtual void AdvanceMovie(float, unsigned __int64);
    void UpdateCreationClub();
    void UpdateCreationClub_RenderLock();
    virtual void PreDisplay();
    void OnRightStickInput(float, float);
    int GetColorType() const;
    virtual int ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);

    __declspec(align(8)) uint8_t pHeaderPanel[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xe8
    __declspec(align(8)) uint8_t pWalletPanel[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xf0
    __declspec(align(8)) uint8_t pCategoryListPanel[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xf8
    __declspec(align(8)) uint8_t pDetailsPanel[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x100
    __declspec(align(8)) uint8_t pCCButtons[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x108
};   // 0x110
