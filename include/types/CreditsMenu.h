// CreditsMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class UIMessage;

class CreditsMenu : public GameMenuBase
{
public:
    virtual ~CreditsMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void MapCodeObjectFunctions();
    void SendCreditsText(const char *);

    __declspec(align(8)) uint8_t pCreditsContainer[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xe0
    __declspec(align(8)) uint8_t pBackground[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xe8
};   // 0xf0
