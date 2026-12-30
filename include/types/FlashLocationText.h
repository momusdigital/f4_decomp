// FlashLocationText: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/HUDComponentBase.h"
#include "types/ManualCountdownTimer.h"

class FlashLocationText : public HUDComponentBase
{
public:
    virtual ~FlashLocationText();

    ManualCountdownTimer LocationTextDisplayTimer;   // 0xf8
    BSFixedString MostRecentLocationText;   // 0x108

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ShowLocationText(const char *);
};   // 0x110
