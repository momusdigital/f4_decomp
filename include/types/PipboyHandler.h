// PipboyHandler: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSInputEventUser.h"
#include "shared/BSTValueEventSink.h"
#include "shared/BlockPipboyOpeningEvent.h"

class BSFixedString;
class ButtonEvent;

struct PipboyHandler : public BSInputEventUser
{
public:
    virtual ~PipboyHandler();
    bool IsValidPipboyOpenEvent(const BSFixedString &);
    virtual void HandleEvent(const ButtonEvent *);
    bool GetPipboyBlocked() const;

    bool bButtonHoldDebounce;   // 0x10
    bool bPressRegistered;   // 0x11
    BSTValueEventSink<BlockPipboyOpeningEvent> BlockPipboyOpening;   // 0x18
};   // 0x30
