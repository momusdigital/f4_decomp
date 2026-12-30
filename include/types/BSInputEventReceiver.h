// BSInputEventReceiver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class InputEvent;

class BSInputEventReceiver
{
public:
    virtual void PerformInputProcessing(const InputEvent *);

    unsigned int uiCurrInputTimeCount;   // 0x8
};   // 0x10
