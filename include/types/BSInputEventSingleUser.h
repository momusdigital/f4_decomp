// BSInputEventSingleUser: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSInputEventUser.h"
#include "types/BSInputEventReceiver.h"

class InputEvent;

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser
{
public:
    virtual ~BSInputEventSingleUser();
    virtual void PerformInputProcessing(const InputEvent *);
};   // 0x20
