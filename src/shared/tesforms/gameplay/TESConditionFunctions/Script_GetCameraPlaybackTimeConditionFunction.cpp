#include "f4_common.h"
#include <intrin.h>
#include "shared/ConditionCheckParams.h"
typedef uint64_t vfunc_t(...);

class ConsoleLog;
class Script;
bool Script_GetCameraPlaybackTimeConditionFunction(uint8_t *a1,uint8_t *a2,uint8_t *a3,float *a4);
class ConsoleLog {
public:
    void PrintLine(char const *, ...);
};

extern int64_t BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern int64_t BSTSingletonSDMBase_pinstanceS_VATS;
extern __declspec(thread) char Script_m_bSystemOutput;

bool Script_GetCameraPlaybackTimeConditionFunction(uint8_t *a1,uint8_t *a2,uint8_t *a3,float *afReturnValue)
{
    int *v1;
    uint64_t *v2;

    if (*(int *)(BSTSingletonSDMBase_pinstanceS_VATS + 0x40) != 0) {
        *afReturnValue = *(float *)(BSTSingletonSDMBase_pinstanceS_VATS + 0xc0);
    }
    else {
        v2 = *(uint64_t **)(BSTSingletonSDMBase_pinstanceS_PlayerCamera + 0x28);
        if (v2 != (uint64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 2));
            if (v2 > 0) {
                if (*(int *)(v2 + 4) == 0xc) {
                    *afReturnValue = *(float *)(v2 + 0x38);
                }
                v1 = (int *)(v2 + 2);
                if (_InterlockedDecrement((long *)&*v1) == 0) {
                    (*(vfunc_t *)(*(vfunc_t **)*v2))(v2,1);
                }
            }
        }
    }
    if (Script_m_bSystemOutput != '\0') {
        ((::ConsoleLog *)(BSTSingletonSDMBase_pinstanceS_ConsoleLog))->PrintLine((char const *)("GetCameraPlaybackTimeConditionFunction: %f"), (double)*afReturnValue);
    }
    return true;
}
