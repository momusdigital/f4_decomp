#include "f4_common.h"
#include "fields/Actor.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "types/BGSDialogueBranch.h"
#include "types/UI.h"
typedef uint64_t vfunc_t(...);

class AIProcess;
enum DIALOGUE_SUBTYPE {};
enum DIALOGUE_TYPE {};
class PlayerCharacter;
bool HasOptionalByteAt10Offset576(unsigned char const *const *);
namespace InterfaceStrings { ::BSFixedString const & QTerminalMenu(); }
void Actor_SetCommandState(uint8_t *self,bool a1,bool a2);
class AIProcess {
public:
    bool StopCurrentIdle(::Actor &, bool, bool);
    void SetPickNewIdle(bool);
    bool ProcessGreet(::Actor *, ::DIALOGUE_TYPE, ::DIALOGUE_SUBTYPE, ::TESObjectREFR *, ::BGSDialogueBranch *, bool, bool, bool, bool);
    void SetCommandState(bool, bool, ::Actor *);
    void SetScriptHeadTrackTarget(::Actor *, ::TESObjectREFR *);
    void ClearScriptHeadTrackTarget(::Actor *);
};
class PlayerCharacter {
public:
    void ClearCommandType();
    ::Actor * GetActorDoingPlayerCommand();
    void SetActorDoingPlayerCommand(::Actor *);
    void SayCommand();
};

extern float fFavorRequestWaitTimer_uValue_str;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern uint8_t * pPlayer_2;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void Actor_SetCommandState(uint8_t *self,bool abFlag,bool abWorkShopCommandMode)
{
    uint8_t *this_00;
    bool v3;
    char v4;
    uint8_t *v5;
    uint8_t *v6;

    MemoryContextScope ctx0(0x6d);
    if (*(uint8_t ** *)&((fields::Actor *)self)->pCurrentProcess == (uint8_t **)0x0) {
        return;
    }
    v3 = ::HasOptionalByteAt10Offset576((unsigned char const *const *)(*(uint8_t ** *)&((fields::Actor *)self)->pCurrentProcess));
    ((::AIProcess *)(*(uint8_t * *)&((fields::Actor *)self)->pCurrentProcess))->SetCommandState(abFlag, abWorkShopCommandMode, (::Actor *)(self));
    if (abFlag) {
        ((::AIProcess *)(*(uint8_t * *)&((fields::Actor *)self)->pCurrentProcess))->StopCurrentIdle(*(::Actor *)(self), false, true);
        ((::AIProcess *)(*(uint8_t * *)&((fields::Actor *)self)->pCurrentProcess))->SetPickNewIdle(true);
        *(float *)(pPlayer_2 + 0xcd8) = fFavorRequestWaitTimer_uValue_str;
        v5 = ((uint8_t *)(((::PlayerCharacter *)(pPlayer_2))->GetActorDoingPlayerCommand()));
        if ((v5 != (uint8_t *)0x0) && (v5 != self)) {
            Actor_SetCommandState(v5,false,false);
        }
        ((::PlayerCharacter *)(pPlayer_2))->SetActorDoingPlayerCommand((::Actor *)(self));
        this_00 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        v6 = ((uint8_t *)&(::InterfaceStrings::QTerminalMenu()));
        v3 = ((::UI *)(this_00))->GetMenuOpen(*(::BSFixedString const *)(v6));
        if (!v3) {
            (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)pPlayer_2 + 0x308)))(pPlayer_2,0);
            ((::PlayerCharacter *)(pPlayer_2))->SayCommand();
            pPlayer_2[0xe02] = (uint8_t)((uint8_t)pPlayer_2[0xe02] | 8);
        }
        ((::AIProcess *)(*(uint8_t * *)&((fields::Actor *)self)->pCurrentProcess))->SetScriptHeadTrackTarget((::Actor *)(self), (::TESObjectREFR *)(pPlayer_2));
        ((::Actor *)(self))->StopMoving(1.0f);
        return;
    }
    v5 = ((uint8_t *)(((::PlayerCharacter *)(pPlayer_2))->GetActorDoingPlayerCommand()));
    if (v5 == self) {
        ((::AIProcess *)(*(uint8_t * *)&((fields::Actor *)self)->pCurrentProcess))->ClearScriptHeadTrackTarget((::Actor *)(self));
        ((::PlayerCharacter *)(pPlayer_2))->ClearCommandType();
        if (!v3) {
            v4 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)pPlayer_2 + 0x270)))(pPlayer_2));
            if (v4 != '\0') {
                pPlayer_2[0xe02] = (uint8_t)((uint8_t)pPlayer_2[0xe02] | 8);
                goto LAB;
            }
        }
        v4 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x7f0)))(self));
        if (v4 == '\0') {
            ((::AIProcess *)(*(uint8_t * *)&((fields::Actor *)self)->pCurrentProcess))->ProcessGreet((::Actor *)(self), (::DIALOGUE_TYPE)(4), (::DIALOGUE_SUBTYPE)(0x15), (::TESObjectREFR *)(pPlayer_2), (::BGSDialogueBranch *)((uint8_t *)0x0), false, false, true, false);
        }
        ((::PlayerCharacter *)(pPlayer_2))->SetActorDoingPlayerCommand((::Actor *)((uint8_t *)0x0));
        return;
    }
LAB:
    ;
    return;
}
