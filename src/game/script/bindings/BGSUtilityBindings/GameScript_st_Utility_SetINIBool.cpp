#include "f4_common.h"
#include "BSFixedString.h"
typedef uint64_t vfunc_t(...);

class Setting;
int BSsprintf(char *, unsigned __int64, char const *, ...);
namespace SettingHandlerMap { void SettingUpdated(::Setting const &); }
void GameScript_st_Utility_SetINIBool(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, uint8_t a5);

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
extern uint8_t * SettingT_INIPrefSettingCollection_pCollection;
extern uint8_t * SettingT_INISettingCollection_pCollection;
void SettingT_INISettingCollection_InitCollection();

void SettingT_INIPrefSettingCollection_InitCollection();
uint8_t * SettingCollectionList_Setting_GetPtr(uint8_t *, char *);
uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);

uint32_t Setting_DataType(char *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);

void GameScript_st_Utility_SetINIBool(int64_t *apVM,uint32_t auiStackID,uint64_t a3,uint8_t *arg1, uint8_t arg2)
{
    uint32_t SVar1;
    char *v2;
    uint8_t *ptr;
    char *v4;
    struct { uint8_t **f0; char *f1; } m_s428;
    uint8_t s418[16];
    char sbuffer [1024];

    v2 = ((char *)(((::BSFixedString *)(arg1))->QString()));
    SettingT_INISettingCollection_InitCollection();
    ptr = SettingCollectionList_Setting_GetPtr(SettingT_INISettingCollection_pCollection,v2);
    if (ptr == (uint8_t *)0x0) {
        v2 = ((char *)(((::BSFixedString *)(arg1))->QString()));
        SettingT_INIPrefSettingCollection_InitCollection();
        ptr = SettingCollectionList_Setting_GetPtr(SettingT_INIPrefSettingCollection_pCollection,v2);
        if (ptr == (uint8_t *)0x0) {
            v2 = ((char *)(((::BSFixedString *)(arg1))->QString()));
            v4 = "INI setting \"%s\" does not exist";
            goto LAB;
        }
    }
    SVar1 = Setting_DataType(*(char **)(ptr + 0x10));
    if (SVar1 == 0) {
        ptr[8] = arg2;
        ::SettingHandlerMap::SettingUpdated(*(::Setting const *)(ptr));
        return;
    }
    v2 = ((char *)(((::BSFixedString *)(arg1))->QString()));
    v4 = "INI setting \"%s\" is not a boolean";
LAB:
    ::BSsprintf(sbuffer, 0x400, (char const *)(v4), v2);
    BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s428.f0);
    m_s428.f0 = (uint8_t **)(&BSScript_Internal_CachedErrorMessageImpl_char_vftable_2);
    m_s428.f1 = sbuffer;
    BSFixedString_ctor(s418);
    (*(vfunc_t *)(*(vfunc_t **)(*apVM + 0x1e0)))(apVM,&m_s428.f0,auiStackID,2);
    BSFixedString_dtor(s418);
    BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s428.f0);
    return;
}
