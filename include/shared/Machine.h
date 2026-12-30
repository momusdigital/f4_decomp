#pragma once
#include "f4_common.h"

struct Log;

// The owner of the log at +0x10.  src: reasoned name
struct Machine {
    char unknown000[0x10];
    Log* log;
};
