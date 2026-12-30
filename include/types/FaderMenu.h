// FaderMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

struct FaderData;
class UIMessage;

class FaderMenu : public GameMenuBase
{
public:
    virtual ~FaderMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void MapCodeObjectFunctions();
    void InitFade(const FaderData &, bool);

    __declspec(align(8)) uint8_t FadeRect_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xe0
    __declspec(align(8)) uint8_t LoadingIcon[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xe8
    __declspec(align(8)) uint8_t m_FadeCallback[0x8];   // FaderMenu::FadeCallbackAccessor, 0xf0
    __declspec(align(8)) uint8_t FaderDisplayState[0x28];   // BSTValueEventSource<FaderMenuDisplayState>, 0xf8
    bool bFadeIsVisible;   // 0x120
    bool bFadeIsBlack;   // 0x121
    bool bFadeIsActive;   // 0x122
    bool bRemainVisible;   // 0x123
    bool bBlockPlayerInput;   // 0x124
};   // 0x128
