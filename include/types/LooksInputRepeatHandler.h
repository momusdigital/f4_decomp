// LooksInputRepeatHandler: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSInputEventUser.h"

class BSFixedString;
class ButtonEvent;
class InputEvent;

struct LooksInputRepeatHandler : public BSInputEventUser
{
public:
    virtual ~LooksInputRepeatHandler();
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    void SetSculptMode(bool);
    void SetFeatureMode(bool);
    void SetBumpersRepeat(bool);

    float RepeatTimerA[3];   // 0x10
    const float fLongRepeatRate;   // 0x1c
    const float fShortRepeatRate;   // 0x20
    const BSFixedString *pLastEventA[3];   // 0x28
    bool ProcessInputEventA[3];   // 0x40
    bool SculptMode;   // 0x43
    bool FeatureMode;   // 0x44
    bool BumpersRepeat;   // 0x45
};   // 0x48
