// Functions of game/ai/combat/CombatBehaviorFlowControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410c4df0  game/ai/combat/CombatBehaviorFlowControl.cpp:714
extern "C" const volatile float real_ff7fffff;
extern "C" const volatile float AITimer_fTimer;

class CombatBehaviorThread
{
public:
    void Ascend();
    void Descend(unsigned int aFailed);
    void SetFailed(bool aFailed);

    char pad[0x148];
    int state;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct AITimer
{
    float startTime;
    float duration;
};

// src: PC_PDB_2019 0x1410c4df0
class CombatBehaviorRepeat
{
public:
    void Update();

    unsigned int Flags;
    float fRepeatTime;
    AITimer RepeatTimer;
};

void CombatBehaviorRepeat::Update()
{
    const float invalidTime = real_ff7fffff;
    if (invalidTime < RepeatTimer.duration)
    {
        const float elapsed = AITimer_fTimer - RepeatTimer.startTime;
        if (elapsed >= RepeatTimer.duration)
        {
            RepeatTimer.startTime = -3.402823466e38f;
            RepeatTimer.duration = -3.402823466e38f;
            CombatBehaviorController_pCurrentThread->Descend(false);
        }
        return;
    }

    CombatBehaviorThread* const thread = CombatBehaviorController_pCurrentThread;
    bool stateIsOne = (thread->state == 1);
    unsigned int shift = 1u;
    bool bitOne = (Flags >> shift) & 1u;
    bool failed = (stateIsOne && bitOne) || (!stateIsOne && (Flags & 1u));
    if (failed)
    {
        thread->SetFailed(false);
    }
    else
    {
        thread->Ascend();
        return;
    }

    const float repeatTime = fRepeatTime;
    if (repeatTime > 0.0f)
    {
        RepeatTimer.startTime = AITimer_fTimer;
        RepeatTimer.duration = repeatTime;
    }
    else
    {
        CombatBehaviorController_pCurrentThread->Descend(false);
    }
}
