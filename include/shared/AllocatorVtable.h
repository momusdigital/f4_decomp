#pragma once
#include "f4_common.h"

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};
