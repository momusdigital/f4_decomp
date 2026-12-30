// CursorMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class IUIMessageData;
class UIMessage;

class CursorMenu : public GameMenuBase
{
public:
    virtual ~CursorMenu();
    virtual int ProcessMessage(UIMessage &);
    void RefreshInputContext();
    void UpdateCustomRenderer(IUIMessageData *);

    __declspec(align(8)) uint8_t pCursor_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xe0
};   // 0xe8
