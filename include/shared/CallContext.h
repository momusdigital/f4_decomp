#pragma once
#include "f4_common.h"
#include "shared/CallState.h"
#include "shared/ResultSlot.h"

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};
