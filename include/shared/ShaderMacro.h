#pragma once
#include "f4_common.h"

struct ShaderMacro {
    const char* name;
    const char* value;
    ShaderMacro(const char* name, const char* value)
        : name(name), value(value) {}
};
