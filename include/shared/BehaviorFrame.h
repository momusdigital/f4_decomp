#pragma once
#include "f4_common.h"

struct CombatBehaviorTreeNode;

struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
