#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class NiControllerSequence;
class NiInterpController;
class NiTimeController;
class NiControllerSequence {
public:
    bool AddNameControllerPair(char const * pcObjectName, ::NiTimeController * pkController);
protected:
    bool ConvertOldNameControllerPair(char const *, ::NiInterpController *);
};

extern uint8_t NiInterpController_ms_RTTI;

// src: PC_PDB_2019 0x141c14780
bool NiControllerSequence::AddNameControllerPair(char const * pcObjectName, ::NiTimeController * pkController)
{
    uint8_t *self = (uint8_t *)this;
    char * a1 = (char *)pcObjectName;
    uint8_t * a2 = (uint8_t *)pkController;
    bool v1;
    uint8_t *v2;

    if ((a1 != (char *)0x0) && (a2 != (uint8_t *)0x0)) {
        for (v2 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a2 + 0x10)))(a2); v2 != (uint8_t *)0x0; v2 = *(uint8_t **)(v2 + 8)) {
            if (v2 == &NiInterpController_ms_RTTI) {
                *(uint16_t *)(a2 + 0x10) = *(short *)(self + 0x40) * 2 | *(uint16_t *)(a2 + 0x10) & 0xfff9;
                *(uint32_t *)(a2 + 0x14) = *(uint32_t *)(self + 0x44);
                *(uint16_t *)(a2 + 0x10) = *(uint16_t *)(a2 + 0x10) & 0xffef;
                v1 = ((::NiControllerSequence *)(self))->ConvertOldNameControllerPair((char const *)(a1), (::NiInterpController *)(a2));
                return v1;
            }
        }
    }
    return false;
}
