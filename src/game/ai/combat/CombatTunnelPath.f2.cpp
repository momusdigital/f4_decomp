// Functions of game/ai/combat/CombatTunnelPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"

// @f4 0x1409b9dd0  game/ai/combat/CombatTunnelPath.cpp:178
namespace ns_CombatTunnelPathController_ProcessEvent_CombatPathStartedEvent {
struct MovementMessage {
    virtual void s0();
    virtual void s1();
    virtual int s2(__int64);
    ~MovementMessage() throw() {}
};

extern float real_ff7fffff;
extern float fCombatPathingTunnelControllerUpdateTime_uValue_str;
extern float AITimer_fTimer;
void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void*, void*);
unsigned int CombatPathMovementMessageEvent_CombatPathTeleportEvent_GetClassType();

void CombatTunnelPathController_ProcessEvent_CombatPathStartedEvent(__int64 a0, __int64 arEvent)
{
    __int64 self = a0;
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper((void*)(self + 0x20), (void*)(arEvent + 8));
    __int64 spPath = *(__int64*)(self + 0x20);
    unsigned int index = 0;
    unsigned char found = 0;
    if (*(unsigned int*)(spPath + 0xa0) > index) {
        for (;;) {
            if (found) goto L_77;
            __int64 array = *(__int64*)(spPath + 0x90);
            uint64_t offset = (uint64_t)index * 9;
            __int64 elem = *(__int64*)(array + offset * 8 + 0x30);
            if (elem != 0) {
                int r = ((MovementMessage*)elem)->s2(spPath);
                unsigned int c = CombatPathMovementMessageEvent_CombatPathTeleportEvent_GetClassType();
                if (r == c) {
                    found = 1;
                    goto advance;
                }
            }
            found = 0;
        advance:
            spPath = *(__int64*)(self + 0x20);
            index++;
            if (index < *(unsigned int*)(spPath + 0xa0)) continue;
            break;
        }
    }
    if (!found) goto L_a7;
L_77:
    {
        float f = real_ff7fffff;
        if (f < *(float*)(self + 0x3c)) goto end;
        if (f < *(float*)(self + 0x34)) goto end;
        float v1 = fCombatPathingTunnelControllerUpdateTime_uValue_str;
        float v0 = AITimer_fTimer;
        *(float*)(self + 0x38) = v0;
        *(float*)(self + 0x3c) = v1;
        goto end;
    }
L_a7:
    *(int*)(self + 0x38) = -8388609;
    *(int*)(self + 0x3c) = -8388609;
end:
    ;
}
}   // namespace ns_CombatTunnelPathController_ProcessEvent_CombatPathStartedEvent

// @f4 0x1409bbb90  game/ai/AITimer.h:49

extern float real_ff7fffff;  // the lower bound

// src: reasoned name. Whether the value lies between real_ff7fffff and 0.
bool AITimer::IsForced() const
{
    float value = fTargetTime;
    if (value > real_ff7fffff && value < 0.0f) {
        return true;
    }
    return false;
}
