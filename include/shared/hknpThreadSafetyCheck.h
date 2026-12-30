#pragma once
#include "f4_common.h"

struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};
