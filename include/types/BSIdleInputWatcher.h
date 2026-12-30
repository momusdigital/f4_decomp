// BSIdleInputWatcher: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "types/BSInputEventReceiver.h"

struct IdleInputEvent;
class InputEvent;
class MenuOpenCloseEvent;

class BSIdleInputWatcher : public BSTSingletonSDM<BSIdleInputWatcher,BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSource<IdleInputEvent>
{
public:
    virtual ~BSIdleInputWatcher();
    void ResetInputTime();
    virtual void PerformInputProcessing(const InputEvent *);

    unsigned __int64 uiLastInputTime;   // 0x78
    unsigned char byDisableCount;   // 0x80
    bool bIsInputIdle;   // 0x81

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool ShouldCheckForIdleness() const;
};   // 0x88
