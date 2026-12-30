#include "f4_common.h"
#include "types/NiFloatInterpolator.h"
#include "types/NiInterpolator.h"
typedef uint64_t vfunc_t(...);

class NiFloatInterpController;
class NiFloatInterpController {
public:
    virtual void SynchronizePoseInterpolator(::NiInterpolator * pkInterp, unsigned short usIndex);
};

extern uint8_t NiFloatInterpolator_ms_RTTI;

// src: PC_PDB_2019 0x141c564e0
void NiFloatInterpController::SynchronizePoseInterpolator(::NiInterpolator * pkInterp, unsigned short usIndex)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkInterp;
    bool v1;
    uint8_t *v2;
    uint8_t *this_00;
    float fValue [2];

    if (a1 == (uint8_t *)0x0) {
        this_00 = (uint8_t *)0x0;
    }
    else {
        for (v2 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a1 + 0x10)))(a1); v2 != (uint8_t *)0x0; v2 = *(uint8_t **)(v2 + 8)) {
            if (v2 == &NiFloatInterpolator_ms_RTTI) {
                v1 = true;
                goto LAB;
            }
        }
        v1 = false;
LAB:
        this_00 = (uint8_t *)0x0;
        if (v1) {
            this_00 = a1;
        }
    }
    (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x200)))(self,fValue);
    ((::NiFloatInterpolator *)(this_00))->SetPoseValue(fValue[0]);
    return;
}
