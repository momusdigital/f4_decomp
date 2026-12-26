#include "f4_common.h"
#include "BSFixedString.h"
typedef uint64_t vfunc_t(...);

class Setting;
int BSsprintf(char *, unsigned __int64, char const *, ...);
namespace SettingHandlerMap { void SettingUpdated(::Setting const &); }
void FUN_141451f60(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, uint8_t a5);

extern uint8_t DAT_142d8dfc8;
extern uint8_t * DAT_145b5be58;
extern uint8_t * DAT_145edb528;
void FUN_140024120();

void FUN_14010a0a0();
uint8_t * FUN_140516d70(uint8_t *, char *);
uint8_t FUN_141b41ca0(uint8_t *);
void FUN_141b41e60(uint8_t *);

uint32_t FUN_141c92180(char *);
uint8_t FUN_14270a120(uint8_t *);
void FUN_14270a140(uint8_t *);

void FUN_141451f60(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, uint8_t a5)
{
    uint32_t SVar1;
    char *v2;
    uint8_t *v3;
    char *v4;
    struct { uint8_t **f0; char *f1; } m_s428;
    uint8_t s418[16];
    char s408 [1024];

    v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
    FUN_140024120();
    v3 = FUN_140516d70((uint8_t *)DAT_145edb528,v2);
    if (v3 == (uint8_t *)0x0) {
        v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
        FUN_14010a0a0();
        v3 = FUN_140516d70((uint8_t *)DAT_145b5be58,v2);
        if (v3 == (uint8_t *)0x0) {
            v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
            v4 = "INI setting \"%s\" does not exist";
            goto LAB_14145200f;
        }
    }
    SVar1 = FUN_141c92180(*(char **)(v3 + 0x10));
    if (SVar1 == 0) {
        v3[8] = a5;
        ::SettingHandlerMap::SettingUpdated(*(::Setting const *)(v3));
        return;
    }
    v2 = ((char *)(((::BSFixedString *)(a4))->QString()));
    v4 = "INI setting \"%s\" is not a boolean";
LAB_14145200f:
    ::BSsprintf(s408, 0x400, (char const *)(v4), v2);
    FUN_14270a120((uint8_t *)&m_s428.f0);
    m_s428.f0 = (uint8_t **)(&DAT_142d8dfc8);
    m_s428.f1 = s408;
    FUN_141b41ca0(s418);
    (*(vfunc_t *)(*(vfunc_t **)(*a1 + 0x1e0)))(a1,&m_s428.f0,a2,2);
    FUN_141b41e60(s418);
    FUN_14270a140((uint8_t *)&m_s428.f0);
    return;
}
