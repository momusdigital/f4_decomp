// Functions of bsshader/BSPSysLODModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1428c7dd0  bsshader/BSPSysLODModifier.cpp:146
extern "C" bool NiPSysModifier_IsEqual(void* self, void* other);

struct Cls {
    uint8_t unk00[0x30];
    float field30;
    float field34;
    float field38;
    float field3c;
};

extern "C" bool BSPSysLODModifier_IsEqual(Cls* self, Cls* pkObject)
{
    if (!NiPSysModifier_IsEqual(self, pkObject)) {
        return false;
    }
    if (pkObject->field30 != self->field30) {
        return false;
    }
    if (pkObject->field34 != self->field34) {
        return false;
    }
    if (pkObject->field38 != self->field38) {
        return false;
    }
    if (pkObject->field3c != self->field3c) {
        return false;
    }
    return true;
}
