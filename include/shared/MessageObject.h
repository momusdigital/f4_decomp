#pragma once
#include "f4_common.h"
#include "shared/StringHandle.h"

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};
