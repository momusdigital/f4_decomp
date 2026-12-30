#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

// Clears the speech morphs when there is no blend time; the lock keeps the update thread off the channel data meanwhile.
// src: PC_PDB_2019 (the name and the parameter name, as the callers' copies tagged PC_PDB_2019 declare them); the body
// was matched from the code
void BSFaceGenAnimationData::ResetCurrentMorphs(float afTime)
{
    AnimLock.Lock();
    if (afTime == 0.0f)
        memset(CurrentSpeechMorphData, 0, sizeof(CurrentSpeechMorphData));
    AnimLock.Unlock();
}
