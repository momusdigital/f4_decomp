#pragma once
#include "f4_common.h"
#include "shared/CbSlot.h"

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};
