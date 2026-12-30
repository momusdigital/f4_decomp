#pragma once
#include "f4_common.h"

class IMovementQueryPathingState
{
public:
    // src: PC_PDB_2019
    enum REQUEST_STATE
    {
        REQUEST_STATE_INTERRUPTED = -1,
        REQUEST_STATE_FAILED,
        REQUEST_STATE_BUILDING,
        REQUEST_STATE_PROCESSING,
        REQUEST_STATE_COMPLETE,
        REQUEST_STATE_COUNT,
    };

    virtual ~IMovementQueryPathingState();
};
