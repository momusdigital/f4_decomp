#pragma once
#include "f4_common.h"

class SyncQueueObj
{
public:
    virtual ~SyncQueueObj();

    volatile long uiRefCount;   // +08
};
