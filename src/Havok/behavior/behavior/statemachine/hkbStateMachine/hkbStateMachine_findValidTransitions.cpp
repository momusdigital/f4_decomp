#include "f4_common.h"
#include "types/hkbStateMachine.h"

void hkbStateMachine_findValidTransitions(uint8_t *self,uint8_t *a1,int a2,int a3,int a4, bool a5,bool a6,uint8_t *a7, uint8_t *a8);

void hkbStateMachine_findValidTransitions_short(uint8_t *, uint8_t *, short, int, int, bool, bool, bool, uint8_t *, uint8_t *);

void hkbStateMachine_findValidTransitions(uint8_t *self,uint8_t *currentNestedStateMachine,int eventId,int fromStateId,int toStateId, bool ignoreEvents,bool ignoreToState,uint8_t *context, uint8_t *transitionsOut)
{
    int v1;

    v1 = ((::hkbStateMachine *)(self))->getStateIndex(fromStateId);
    hkbStateMachine_findValidTransitions_short (self,currentNestedStateMachine,(short)v1,eventId,toStateId,ignoreEvents,ignoreToState,false,context,transitionsOut);
    hkbStateMachine_findValidTransitions_short(self,currentNestedStateMachine,-1,eventId,toStateId,ignoreEvents,ignoreToState,true,context,transitionsOut);
    return;
}
