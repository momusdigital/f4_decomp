#pragma once
#include "f4_common.h"
#include "shared/GameObject.h"

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};
