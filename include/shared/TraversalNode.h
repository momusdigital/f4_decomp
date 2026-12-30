#pragma once
#include "f4_common.h"
#include "shared/TraversalChildren.h"

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};
