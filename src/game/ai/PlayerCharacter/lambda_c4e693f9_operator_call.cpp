#include "f4_common.h"
#include "NiPoint3.h"
#include "types/DoorTeleportData.h"
#include "types/TESObjectCELL.h"
#include "TESObjectREFR.h"
#include "enums/BSContainer.h"

class TES;
class TESWorldSpace;
uint64_t PlayerCharacter_lambda_c4e693f9_operator_call(uint64_t *a1,uint8_t *a2);
class TES {
public:
    bool ClearOldestBufferedCell();
    ::TESWorldSpace * GetWorldSpace() const;
    void PreloadWorld(::TESWorldSpace *, int, int, bool);
};

extern uint8_t * tes_2;

uint8_t PlayerCharacter_lambda_419f76bc_operator_call(uint64_t, uint8_t *);

uint64_t PlayerCharacter_lambda_c4e693f9_operator_call(uint64_t *self,uint8_t *apRef)
{
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *v5;
    float v6;
    float v7;

    if (*(char *)*self == '\0') {
        v1 = ((uint8_t *)(((::TESObjectREFR *)(apRef))->GetTeleport()));
        v2 = ((uint8_t *)(((::DoorTeleportData *)(v1))->GetTeleportWorldSpace()));
        if (v2 != (uint8_t *)0x0) {
            v3 = ((uint8_t *)(((::TES *)(tes_2))->GetWorldSpace()));
            if (!((v3 == (uint8_t *)0x0) || (v3 = ((uint8_t *)(((::TES *)(tes_2))->GetWorldSpace())), v3 == v2))) {
                ((::TES *)(tes_2))->ClearOldestBufferedCell();
            }
            else {
                v1 = ((uint8_t *)(((::TESObjectREFR *)(apRef))->GetTeleport()));
                v4 = ((uint8_t *)&(((::DoorTeleportData *)(v1))->GetTeleportPosition()));
                v7 = (float)(int)*(float *)(v4 + 4);
                if (!(0.0f <= *(float *)(v4 + 4) - v7)) {
                    v7 = v7 - 1.0f;
                }
                v6 = (float)(int)*(float *)v4;
                if (!(0.0f <= *(float *)v4 - v6)) {
                    v6 = v6 - 1.0f;
                }
                ((::TES *)(tes_2))->PreloadWorld((::TESWorldSpace *)(v2), (int)v6 >> 0xc, (int)v7 >> 0xc, false);
            }
            *(uint8_t *)*self = 1;
        }
    }
    v1 = ((uint8_t *)(((::TESObjectREFR *)(apRef))->GetTeleport()));
    v5 = ((uint8_t *)(((::DoorTeleportData *)(v1))->GetTeleportCell()));
    PlayerCharacter_lambda_419f76bc_operator_call(self[1],v5);
    return BSContainer::Continue;
}
