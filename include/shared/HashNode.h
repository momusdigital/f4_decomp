#pragma once
#include "f4_common.h"

struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};
