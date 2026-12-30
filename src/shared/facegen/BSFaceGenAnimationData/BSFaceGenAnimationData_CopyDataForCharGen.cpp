#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

// Copies one FaceEmotionalIdles::InstanceData into another (0x1409c1070; its name is not in the symbol map).
FaceEmotionalIdles::InstanceData* FaceEmotionalIdles_InstanceData_operator_assign(FaceEmotionalIdles::InstanceData* apTo, const FaceEmotionalIdles::InstanceData* apFrom);

// Takes another face's state for character generation: its emotional idle, expression, blink state, lid position and
// the three sets of morph channels.
// src: PC_PDB_2019 (the name, as the caller's copy tagged PC_PDB_2019 declares it); the body was matched from the code
void BSFaceGenAnimationData::CopyDataForCharGen(BSFaceGenAnimationData* apOldData)
{
    if (!apOldData)
        return;
    FaceEmotionalIdles_InstanceData_operator_assign(&EmotionalIdleHandle, &apOldData->EmotionalIdleHandle);
    sExpression = apOldData->sExpression;
    eBlinkState = apOldData->eBlinkState;
    fBlinkTime = apOldData->fBlinkTime;
    fLidsFollowingEyes = apOldData->fLidsFollowingEyes;
    memcpy_s(CurrentSpeechMorphData, sizeof(CurrentSpeechMorphData), apOldData->CurrentSpeechMorphData, sizeof(apOldData->CurrentSpeechMorphData));
    memcpy_s(CurrentMorphData, sizeof(CurrentMorphData), apOldData->CurrentMorphData, sizeof(apOldData->CurrentMorphData));
    memcpy_s(CurrentEmotionalStateData, sizeof(CurrentEmotionalStateData), apOldData->CurrentEmotionalStateData, sizeof(apOldData->CurrentEmotionalStateData));
}
