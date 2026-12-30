#include "f4_common.h"

class CombatEventSource;
class CombatPtr;
void CombatBehaviorEventSink_dtor_CombatBehaviorAttackFromCover_CombatActorHitEvent(uint8_t *self);
class CombatEventSource {
    friend void ::CombatBehaviorEventSink_dtor_CombatBehaviorAttackFromCover_CombatActorHitEvent(uint8_t *self);
protected:
    void Unregister(unsigned int, ::CombatPtr const &);
};

extern uint32_t CombatEventT_CombatActorHitEvent_uiEventID;
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatPtr_ctor_CombatBehaviorThread(uint8_t *, int64_t, uint8_t *);

void CombatBehaviorEventSink_dtor_CombatBehaviorAttackFromCover_CombatActorHitEvent(uint8_t *self)
{
    int64_t v1;
    uint8_t *this_00;
    uint8_t *combatBehaviorThread;
    uint8_t *v3;
    uint8_t s18 [16];

    v1 = CombatBehaviorController_pCurrentThread;
    if (self != (uint8_t *) 0x0) {
        v3 = self + -2;
    }
    else {
        v3 = (uint8_t *) 0x0;
    }
    this_00 = *(uint8_t **)(*(int64_t *)(v1 + 0x158) + 0x68);
    combatBehaviorThread = (uint8_t *)CombatPtr_ctor_CombatBehaviorThread(s18,v1,v3);
    ((::CombatEventSource *)(this_00))->Unregister(CombatEventT_CombatActorHitEvent_uiEventID, *(::CombatPtr const *)(combatBehaviorThread));
    return;
}
