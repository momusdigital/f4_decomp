#pragma once
#include "f4_common.h"
#include "shared/CountedRefObject.h"

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};
