#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

class NiString;
void NiFree(void *);
uint8_t * NiString_operator_assign_BSFixedString(uint8_t *self,uint8_t *a1);
class NiString {
    friend uint8_t * ::NiString_operator_assign_BSFixedString(uint8_t *self,uint8_t *a1);
protected:
    static char * AllocateAndCopy(char const *);
};

uint8_t * NiString_operator_assign_BSFixedString(uint8_t *self,uint8_t *kString)
{
    char *v1;
    int64_t v2;

    v2 = *(int64_t *)self;
    if (v2 != 0) {
        _InterlockedDecrement64((__int64 *)&*(int64_t *)(v2 + -0x10));
        if ((*(int64_t *)(v2 + -0x10) == 0) && (*(int64_t *)self != 0)) {
            ::NiFree((void *)((uint8_t *)(*(int64_t *)self + -0x18)));
            *(uint64_t *)self = 0;
        }
        *(uint64_t *)self = 0;
    }
    v1 = ((char *)(((::BSFixedString *)(kString))->QString()));
    v1 = ::NiString::AllocateAndCopy((char const *)(v1));
    *(char **)self = v1;
    if (v1 != (char *)0x0) {
        v2 = -1;
        do {
            v2 = v2 + 1;
        } while (v1[v2] != '\0');
        *(int64_t *)(v1 + -8) = v2;
    }
    return self;
}
