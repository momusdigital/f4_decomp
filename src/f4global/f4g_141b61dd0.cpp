#include "f4_common.h"
#include "BSFixedString.h"

int64_t FUN_141b61dd0(uint8_t *a1);

uint8_t FUN_141b46f50(uint8_t *, char *, uint32_t, uint32_t, bool, uint64_t, bool);
void FUN_141b46fa0(uint8_t *);
uint32_t FUN_141b47b00(uint8_t *, uint64_t *);

int64_t FUN_141b61dd0(uint8_t *a1)
{
    uint32_t v1;
    char *v2;
    uint32_t EVar3;
    int64_t v4;
    uint64_t home_8;
    uint32_t s18 [4];

    v1 = ((::BSFixedString *)(a1 + 8))->QLength();
    v4 = (uint64_t)v1 + 10;
    home_8 = 0;
    v2 = ((char *)(((::BSFixedString *)(a1))->QString()));
    FUN_141b46f50((uint8_t *)s18,v2,0,0,false,0,false);
    EVar3 = s18[0] & 0x3fffffff;
    if (EVar3 == 0) {
        EVar3 = FUN_141b47b00((uint8_t *)s18,&home_8);
        s18[0] = s18[0] & 0x80000000 | EVar3;
    }
    else {
        home_8 = 0;
    }
    FUN_141b46fa0((uint8_t *)s18);
    if (EVar3 == 0) {
        v4 = v4 + home_8;
    }
    return v4;
}
