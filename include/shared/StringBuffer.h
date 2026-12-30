#pragma once
#include "f4_common.h"

struct StringBuffer {
    union {
        char buf[16];
        char* ptr;
    };
    size_t size;
    size_t capacity;
};
