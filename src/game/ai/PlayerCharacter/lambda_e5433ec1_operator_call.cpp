#include "f4_common.h"
#include <intrin.h>
#include "enums/BSContainer.h"
typedef uint64_t vfunc_t(...);

class Actor;
class MovementControllerNPC;
uint64_t PlayerCharacter_lambda_e5433ec1_operator_call(uint64_t a1,uint8_t *a2);
class Actor {
public:
    bool MoveToSafePoint(bool);
};
class MovementControllerNPC {
public:
    bool GetControlsDriven() const;
};

uint8_t * Actor_QMovementControllerNPC(uint8_t *);

uint64_t PlayerCharacter_lambda_e5433ec1_operator_call(uint64_t a1,uint8_t *arActor)
{
    uint8_t *v1;
    uint8_t *self;
    bool v2;
    uint8_t *movementControllerNPC;

    movementControllerNPC = Actor_QMovementControllerNPC(arActor);
    self = *(uint8_t **)movementControllerNPC;
    if (self != (uint8_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(self + 8));
        if (self > 0) {
            v2 = ((::MovementControllerNPC *)(self))->GetControlsDriven();
            if (v2) goto LAB;
        }
    }
    ((::Actor *)(arActor))->MoveToSafePoint(false);
LAB:
    if (self != (uint8_t *)0x0) {
        v1 = self + 8;
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)**(uint64_t **)self)(self,1);
        }
    }
    return BSContainer::Continue;
}
