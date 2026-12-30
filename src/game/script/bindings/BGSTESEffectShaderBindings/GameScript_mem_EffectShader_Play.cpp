#include "f4_common.h"
#include "fields/TESObjectREFR.h"
typedef uint64_t vfunc_t(...);

class TES;
class TESForm;
class TESObjectCELL;
namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity {};
}
}
namespace GameScript { void LogFormError(::TESForm const *, char const *, ::BSScript::IVirtualMachine *, unsigned int, ::BSScript::ErrorLogger::Severity); }
void GameScript_mem_EffectShader_Play(uint8_t *a1,uint32_t a2,uint8_t *a3, uint8_t *a4,float a5);
class TES {
public:
    bool IsCellLoaded(::TESObjectCELL *, bool);
};

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern uint8_t * tes_2;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t * ReferenceEffect_InstantiateTransientHitEffect_TESEffectShader(uint8_t *, uint8_t *, float, uint8_t *, bool, bool, uint8_t *, bool);

uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void GameScript_mem_EffectShader_Play(uint8_t *apVM,uint32_t auiStackID,uint8_t *apSelf, uint8_t *arg1,float arg2)
{
    uint64_t v3 = 0;
    bool v2;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    if (arg1 != (uint8_t *)0x0) {
        v2 = ((::TES *)(tes_2))->IsCellLoaded((::TESObjectCELL *)(*(uint8_t * *)&((fields::TESObjectREFR *)arg1)->pParentCell), false);
        if (v2) {
            v3 = (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)arg1 + 0x460)))(arg1);
            if (v3 != 0) {
                MemoryContextScope ctx0(0x5c);
                ReferenceEffect_InstantiateTransientHitEffect_TESEffectShader (arg1,apSelf,arg2,(uint8_t *)0x0,false,false,(uint8_t *)0x0,false) ;
            }
            else {
                ::GameScript::LogFormError((::TESForm const *)(arg1), (char const *)("does not have 3d and cannot have an effect shader played on it"), (::BSScript::IVirtualMachine *)(apVM), auiStackID, (::BSScript::ErrorLogger::Severity)(2));
            }
        }
        else {
            ::GameScript::LogFormError((::TESForm const *)(arg1), (char const *)("is not in a loaded cell and cannot have an effect shader played on it"), (::BSScript::IVirtualMachine *)(apVM), auiStackID, (::BSScript::ErrorLogger::Severity)(2));
        }
    }
    else {
        BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s28.f0);
        m_s28.f0 = (uint8_t **)(&BSScript_Internal_CachedErrorMessageImpl_char_vftable);
        m_s28.f1 = "Cannot play an effect shader on a None object";
        BSFixedString_ctor(s18);
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)apVM + 0x1e0)))(apVM,&m_s28.f0,auiStackID,2);
        BSFixedString_dtor(s18);
        BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s28.f0);
    }
    return;
}
