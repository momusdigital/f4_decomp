// GFxConvertHandler: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSInputEventUser.h"

class ButtonEvent;
class CharacterEvent;
class ThumbstickEvent;

struct GFxConvertHandler : public BSInputEventUser
{
public:
    virtual ~GFxConvertHandler();
    virtual void HandleEvent(const ButtonEvent *);
    virtual void HandleEvent(const ThumbstickEvent *);
    virtual void HandleEvent(const CharacterEvent *);
    void HandleDirectionalEvent(int, bool);
    void *GetGFxKeyboardEvent(unsigned int, const ButtonEvent *);
};   // 0x10
