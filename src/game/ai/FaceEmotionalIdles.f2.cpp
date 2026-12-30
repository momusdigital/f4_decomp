// Functions of game/ai/FaceEmotionalIdles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x1409c1820  game/ai/FaceEmotionalIdles.cpp:103
// src: PC_PDB_2019 0x1409c1820
extern float* state_pStateDataA;
namespace
{
enum StateTransitionResult { NotDone = 0, Done = 1 };
struct InternalInstanceData { unsigned int uiCurrentState; };
StateTransitionResult BlendInHelper(float* apCurrentValues, InternalInstanceData& arData, const float afCurrentTime, const float afTotalTimeInv, const unsigned int auiTargetState, const float afUpdateTime)
{
    StateTransitionResult eResult = NotDone;
    float* pTargetValues = state_pStateDataA + auiTargetState * 54;
    float fCurrentTimeScaled = afCurrentTime * afTotalTimeInv;
    float fTotalTime = (afCurrentTime + afUpdateTime) * afTotalTimeInv;
    if (fTotalTime >= 1.0f)
    {
        arData.uiCurrentState = auiTargetState;
        memcpy_s(apCurrentValues, 54 * sizeof(float), pTargetValues, 54 * sizeof(float));
        eResult = Done;
    }
    else
    {
        float fNewWeightNumerator = fTotalTime * fTotalTime;
        float fTotalTime3 = fNewWeightNumerator * fTotalTime;
        fNewWeightNumerator *= fTotalTime3;
        float fTotalTimeComplement = 1.0f - fTotalTime;
        float fTotalTimeComplement2 = fTotalTimeComplement * fTotalTimeComplement;
        float fTotalTimeComplement3 = fTotalTimeComplement2 * fTotalTimeComplement;
        float fTotalTimeComplement5 = fTotalTimeComplement2 * fTotalTimeComplement3;
        float fNewWeight = fNewWeightNumerator / (fTotalTimeComplement5 + fNewWeightNumerator);
        float fNewWeightInv = 1.0f - fNewWeight;
        float newvalues[54];
        if (fCurrentTimeScaled > 0.0f)
        {
            float fOldWeightNumerator = fCurrentTimeScaled * fCurrentTimeScaled;
            float fCurrentTime3 = fOldWeightNumerator * fCurrentTimeScaled;
            fOldWeightNumerator *= fCurrentTime3;
            float fCurrentTimeComplement2 = (1.0f - fCurrentTimeScaled) * (1.0f - fCurrentTimeScaled);
            float fCurrentTimeComplement3 = fCurrentTimeComplement2 * (1.0f - fCurrentTimeScaled);
            float fCurrentTimeComplement5 = fCurrentTimeComplement2 * fCurrentTimeComplement3;
            float fOldWeight = fOldWeightNumerator / (fCurrentTimeComplement5 + fOldWeightNumerator);
            float fOldWeightInv = 1.0f - fOldWeight;
            if (fOldWeightInv > 0.0f)
            {
                unsigned int i = 0;
                float* pNewValue = newvalues;
                while (pNewValue != newvalues + 54)
                {
                    *pNewValue = (apCurrentValues[i] - pTargetValues[i] * fOldWeight) / fOldWeightInv * fNewWeightInv + pTargetValues[i] * fNewWeight;
                    ++pNewValue;
                    ++i;
                }
                memcpy_s(apCurrentValues, sizeof(newvalues), newvalues, sizeof(newvalues));
            }
            else
            {
                memcpy_s(apCurrentValues, 54 * sizeof(float), pTargetValues, 54 * sizeof(float));
            }
        }
        else
        {
            unsigned int i = 0;
            float* pNewValue = newvalues;
            while (pNewValue != newvalues + 54)
            {
                *pNewValue = pTargetValues[i] * fNewWeight + apCurrentValues[i] * fNewWeightInv;
                ++pNewValue;
                ++i;
            }
            memcpy_s(apCurrentValues, sizeof(newvalues), newvalues, sizeof(newvalues));
        }
    }
    return eResult;
}
}
