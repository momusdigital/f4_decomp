#pragma once
#include "f4_common.h"

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};
