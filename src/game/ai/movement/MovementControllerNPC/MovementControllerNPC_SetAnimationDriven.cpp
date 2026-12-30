#include "f4_common.h"

class MovementControllerNPC;
class MovementControllerNPC {
public:
    virtual void SetAnimationDriven();
private:
    void DoSetAnimationDriven();
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140f28a30
void MovementControllerNPC::SetAnimationDriven()
{
    uint8_t *self = (uint8_t *)this;
    MemoryContextScope ctx0(0x4c);
    if (self[0x7d] != (uint8_t)0x0) {
        if (self[0x7f] != (uint8_t)0x0) {
            *(uint32_t *)(self + 0x74) = 2;
            return;
        }
        ((::MovementControllerNPC *)(self + -0x128))->DoSetAnimationDriven();
    }
    return;
}
