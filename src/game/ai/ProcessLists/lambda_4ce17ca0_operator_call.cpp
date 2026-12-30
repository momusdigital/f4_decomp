#include "f4_common.h"
#include <intrin.h>
#include "enums/BSContainer.h"
typedef uint64_t vfunc_t(...);

class ChunkedQueue;
uint64_t ProcessLists_lambda_4ce17ca0_operator_call(uint64_t *a1,int64_t *a2);
class ChunkedQueue {
public:
    unsigned int * AddEntry();
};

extern uint32_t hPlayer_2;

uint64_t ProcessLists_lambda_4ce17ca0_operator_call(uint64_t *self,int64_t *aspPassenger)
{
    int *v1;
    struct { uint32_t v; } w_v2;
    uint64_t *v3;
    uint32_t *v4;

    w_v2.v = *(uint32_t *)(*aspPassenger + 0x10);
    if (w_v2.v != hPlayer_2) {
        v4 = ((::ChunkedQueue *)((uint8_t *)*self))->AddEntry();
        if (v4 != (uint32_t *)0x0) {
            *v4 = w_v2.v;
        }
    }
    v3 = (uint64_t *)*aspPassenger;
    if (v3 != (uint64_t *)0x0) {
        v1 = (int *)(v3 + 1);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
        }
    }
    return BSContainer::Continue;
}
