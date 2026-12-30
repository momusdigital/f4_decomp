#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class Actor;
class Actor {
public:
    float GetLooking() const;
    bool GetCurrentAimAngles(float & arfHeading, float & arfLooking) const;
};

extern uint8_t * TESObjectREFR_pPlayerRefr;
extern int64_t * pPlayer_2;

// src: PC_PDB_2019 0x140db6de0
bool Actor::GetCurrentAimAngles(float & arfHeading, float & arfLooking) const
{
    uint8_t *self = (uint8_t *)this;
    float * a1 = (float *)&arfHeading;
    float * a2 = (float *)&arfLooking;
    char v1;
    float v2;

    if (self == TESObjectREFR_pPlayerRefr) {
        v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*pPlayer_2 + 0x470)))(pPlayer_2));
        if (v1 == '\0') {
            *a1 = 0.0f;
            v2 = ((::Actor *)(self))->GetLooking();
            *a2 = v2;
            return true;
        }
    }
    v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x48) + 0x80)))(self + 0x48,0x16,a1));
    if (v1 != '\0') {
        v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x48) + 0x80)))(self + 0x48,0x17,a2));
        if (v1 != '\0') {
            *a1 = -*a1;
            *a2 = -*a2;
            return true;
        }
    }
    return false;
}
