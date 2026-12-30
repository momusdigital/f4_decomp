// ScreenshotHandler: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSInputEventUser.h"

class ButtonEvent;
class InputEvent;

struct ScreenshotHandler : public BSInputEventUser
{
public:
    virtual ~ScreenshotHandler();
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *);

    bool bScreenshotQueued;   // 0x10
    bool bMultiScreenshotQueued;   // 0x11
};   // 0x18
