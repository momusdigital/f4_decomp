#include "f4_common.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "enums/BSContainer.h"
typedef uint64_t vfunc_t(...);

int BSsprintf(char *, unsigned __int64, char const *, ...);
char * BSstristr(char *, char const *);
uint64_t Main_lambda_18b5f3b7_operator_call(uint64_t a1,uint8_t *a2);

extern uint8_t * SettingT_INISettingCollection_pCollection;
extern __declspec(thread) uint32_t etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint64_t Main_lambda_18b5f3b7_operator_call(uint64_t self,uint8_t *arFilename)
{
    uint8_t *_Dst;
    uint8_t *v2;
    char v3;
    char *v4;
    char ppluginname [272];
    uint8_t piniPath[272];

    v4 = ((char *)(((::BSFixedString *)(arFilename))->QString()));
    strcpy_s(ppluginname,0x104,v4);
    v4 = ::BSstristr(ppluginname, (char const *)(".ESP"));
    if (((v4 == (char *)0x0) && (v4 = ::BSstristr(ppluginname, (char const *)(".ESL")), v4 == (char *)0x0)) && (v4 = ::BSstristr(ppluginname, (char const *)(".ESM")), v4 == (char *)0x0)) {
        return BSContainer::Continue;
    }
    *v4 = '\0';
    ::BSsprintf((char *)piniPath, 0x104, (char const *)("data\\%s.ini"), ppluginname);
    SettingT_INISettingCollection_InitCollection();
    v2 = SettingT_INISettingCollection_pCollection;
    MemoryContextScope ctx0(99);
    _Dst = SettingT_INISettingCollection_pCollection + 8;
    if (piniPath != _Dst) {
        strcpy_s((char *)_Dst,0x104,(char *)piniPath);
    }
    v3 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v2 + 0x28)))(v2,0));
    if (v3 != '\0') {
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v2 + 0x48)))(v2);
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v2 + 0x30)))(v2);
    }
    return BSContainer::Continue;
}
