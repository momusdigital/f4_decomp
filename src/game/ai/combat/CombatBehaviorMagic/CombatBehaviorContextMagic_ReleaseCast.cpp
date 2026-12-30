#include "f4_common.h"
#include "types/MagicCaster.h"
typedef uint64_t vfunc_t(...);

class CombatBehaviorContextMagic;
class CombatProjectileAimController;
class CombatBehaviorContextMagic {
public:
    void ReleaseCast() const;
};
class CombatProjectileAimController {
public:
    void StartFiring();
};

extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x14115f0e0
void CombatBehaviorContextMagic::ReleaseCast() const
{
    uint8_t *self = (uint8_t *)this;
    ((::MagicCaster *)(*(uint8_t **)self))->StartCast();
    (**(vfunc_t **)(**(int64_t **)(self + 0x10) + 0x58)) (*(int64_t **)(self + 0x10), *(uint64_t *)(*(int64_t *)(CombatBehaviorController_pCurrentThread + 0x158) + 0x68));
    if (*(uint8_t **)(self + 0x18) != (uint8_t *)0x0) {
        ((::CombatProjectileAimController *)(*(uint8_t **)(self + 0x18)))->StartFiring();
        return;
    }
    return;
}
