#pragma once
#include "f4_common.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"

struct Walker
{
    void* dispatcher;                       // 0x00
    ChildListener* listener;      // 0x08
    ChildShape* childShape;       // 0x10
};
