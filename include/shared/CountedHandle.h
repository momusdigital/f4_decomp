#pragma once
#include "f4_common.h"
#include "shared/CountedObject.h"

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};
