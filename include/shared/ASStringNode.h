#pragma once
#include "f4_common.h"

struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};
