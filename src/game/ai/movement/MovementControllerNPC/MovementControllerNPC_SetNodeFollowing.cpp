#include "f4_common.h"

class MovementControllerAI;
struct MovementControllerActiveSetDescription;
class MovementControllerNPC;
class MovementControllerAI {
public:
    bool ActivateSet(::MovementControllerActiveSetDescription const &);
};
class MovementControllerNPC {
public:
    void SetNodeFollowing();
};

extern uint8_t * BSTSingletonExplicit_pInstanceS_ActiveSetForNodeFollowingActorDescription;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140f28db0
void MovementControllerNPC::SetNodeFollowing()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    bool v3;

    MemoryContextScope ctx0(0x4c);
    v2 = BSTSingletonExplicit_pInstanceS_ActiveSetForNodeFollowingActorDescription;
    v3 = ((::MovementControllerAI *)(self))->ActivateSet(*(::MovementControllerActiveSetDescription const *)(v2));
    if (v3) {
        *(uint32_t *)(self + 0x198) = 6;
    }
    return;
}
