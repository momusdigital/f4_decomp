#pragma once
#include "f4_common.h"

class IGCQueue
{
public:
    IGCQueue() {}
    virtual ~IGCQueue() {}

    virtual void ProcessQueue() = 0;
};
