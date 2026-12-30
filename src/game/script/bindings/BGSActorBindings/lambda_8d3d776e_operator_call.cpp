#include "f4_common.h"
#include "types/ExtraDataList.h"

int BGSActorBindings_lambda_8d3d776e_operator_call(uint64_t *a1,int64_t a2);

int BGSActorBindings_lambda_8d3d776e_operator_call(uint64_t *self,int64_t arItem)
{
    struct { char *v; } w_v1;
    char v2;
    int64_t v3;

    w_v1.v = (char *)*self;
    v3 = *(int64_t *)(arItem + 8);
    do {
        if (v3 == 0) break;
        v2 = ((::ExtraDataList *)(*(uint8_t **)(v3 + 0x18)))->GetQuickkeyIndex();
        if (v2 == *w_v1.v) {
            *w_v1.v = -1;
        }
        v3 = *(int64_t *)(v3 + 0x10);
    } while (*w_v1.v != -1);
    return *(char *)*self != -1;
}
