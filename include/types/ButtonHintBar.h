// ButtonHintBar: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSGFxShaderFXTarget.h"

class ButtonHintBar : public BSGFxShaderFXTarget
{
public:
    virtual ~ButtonHintBar();

    __declspec(align(8)) uint8_t SourceButtons[0x20];   // Scaleform::GFx::Value, 0xb0
    bool bRedirectToButtonBarMenu;   // 0xd0
    bool bIsTopButtonBar;   // 0xd1

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetIsTopButtonBar(bool);
    bool QIsTopButtonBar() const;
};   // 0xd8
