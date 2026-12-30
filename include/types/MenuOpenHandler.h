// MenuOpenHandler: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSInputEventUser.h"

class ButtonEvent;
class InputEvent;

struct MenuOpenHandler : public BSInputEventUser
{
public:
    virtual ~MenuOpenHandler();
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *);
};   // 0x10
