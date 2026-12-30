#pragma once
#include "f4_common.h"

// A false-initialised flag byte.  src: reasoned
struct SinkFlag {
    bool value;
    SinkFlag() : value(false) {}
};
