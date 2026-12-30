#pragma once
#include "f4_common.h"
#include "shared/CallbackImpl.h"

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};
