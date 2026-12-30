#pragma once
#include "f4_common.h"
#include "shared/Resource.h"

struct ResourceSlot
{
    Resource* resource;
    uint64_t key;
};
