#include "f4_common.h"
#include "TESForm.h"
#include "types/TESLeveledList.h"
typedef uint64_t vfunc_t(...);

namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity {};
}
}
namespace GameScript { void LogFormError(::TESForm const *, char const *, ::BSScript::IVirtualMachine *, unsigned int, ::BSScript::ErrorLogger::Severity); }
void GameScript_mem_LeveledItem_AddForm(uint8_t *a1,uint32_t a2,uint8_t *a3,uint8_t *a4, uint16_t a5,uint16_t a6);

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable;

uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);

void GameScript_mem_LeveledItem_AddForm(uint8_t *apVM,uint32_t auiStackID,uint8_t *apSelf,uint8_t *arg1, uint16_t arg2,uint16_t arg3)
{
    char v1;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    if (arg1 != (uint8_t *)0x0) {
        v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(apSelf + 0x68) + 0x58)))(apSelf + 0x68,arg1[0x1a]));
        if (v1 != '\0') {
            ((::TESLeveledList *)((uint8_t *)(apSelf + 0x68)))->AddScriptAddedLeveledObject((::TESForm *)(apSelf), arg2, arg3, (::TESForm *)(arg1));
        }
        else {
            ::GameScript::LogFormError((::TESForm const *)(arg1), (char const *)("Cannot add invalid form to leveled item"), (::BSScript::IVirtualMachine *)(apVM), auiStackID, (::BSScript::ErrorLogger::Severity)(2));
        }
    }
    else {
        BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s28.f0);
        m_s28.f0 = (uint8_t **)(&BSScript_Internal_CachedErrorMessageImpl_char_vftable);
        m_s28.f1 = "Cannot add form None to leveled list";
        BSFixedString_ctor(s18);
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)apVM + 0x1e0)))(apVM,&m_s28.f0,auiStackID,2);
        BSFixedString_dtor(s18);
        BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s28.f0);
    }
    return;
}
