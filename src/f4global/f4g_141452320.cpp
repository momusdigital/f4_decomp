#include "f4_common.h"
#include "BSFixedString.h"
typedef uint64_t vfunc_t(...);

int BSsprintf(char *, unsigned __int64, char const *, ...);
void FUN_141452320(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, uint8_t *a5);

extern uint8_t DAT_142d8dfc8;
extern uint8_t * DAT_145b5be58;
extern uint8_t * DAT_145edb528;
void FUN_140024120();

void FUN_14010a0a0();
uint8_t * FUN_140516d70(uint8_t *, char *);
uint8_t FUN_141b41ca0(uint8_t *);
void FUN_141b41e60(uint8_t *);

uint8_t * FUN_141c91f50(uint8_t *, char *);
uint32_t FUN_141c92180(char *);
uint8_t FUN_14270a120(uint8_t *);
void FUN_14270a140(uint8_t *);

void FUN_141452320(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, uint8_t *a5)
{
    uint32_t SVar1;
    char *v2;
    uint8_t *self;
    char *v3;
    struct { uint8_t **f0; char *f1; } m_s428;
    uint8_t s418[16];
    char s408 [1024];

    v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
    FUN_140024120();
    self = FUN_140516d70((uint8_t *)DAT_145edb528,v2);
    if (self == (uint8_t *)0x0) {
        v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
        FUN_14010a0a0();
        self = FUN_140516d70((uint8_t *)DAT_145b5be58,v2);
        if (self == (uint8_t *)0x0) {
            v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
            v3 = "INI setting \"%s\" does not exist";
            goto LAB_1414523d5;
        }
    }
    SVar1 = FUN_141c92180(*(char **)(self + 0x10));
    if (SVar1 == 6) {
        v2 = ((char *)(((::BSFixedString *)(a5))->QString()));
        FUN_141c91f50(self,v2);
        return;
    }
    v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
    v3 = "INI setting \"%s\" is not a string";
LAB_1414523d5:
    ::BSsprintf(s408, 0x400, (char const *)(v3), v2);
    FUN_14270a120((uint8_t *)&m_s428.f0);
    m_s428.f0 = (uint8_t **)(&DAT_142d8dfc8);
    m_s428.f1 = s408;
    FUN_141b41ca0(s418);
    (*(vfunc_t *)(*(vfunc_t **)(*a1 + 0x1e0)))(a1,&m_s428.f0,a2,2);
    FUN_141b41e60(s418);
    FUN_14270a140((uint8_t *)&m_s428.f0);
    return;
}
