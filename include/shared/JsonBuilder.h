#pragma once
#include "f4_common.h"

struct JsonBuilder {
    ~JsonBuilder();

    char data[0x1070];
};
