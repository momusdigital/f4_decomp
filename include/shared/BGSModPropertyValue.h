#pragma once
#include "f4_common.h"

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};
