#pragma once
#include "f4_common.h"

class FactoryCreator
{
public:
    virtual ~FactoryCreator();
    virtual void* Create();
};
