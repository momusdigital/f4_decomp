#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

extern unsigned int uFGBlinkLeftEyeMorphIndex_uValue_str;   // the morph channel of the left eye's lid
extern unsigned int uFGBlinkRightEyeMorphIndex_uValue_str;   // the morph channel of the right eye's lid
extern float fFGBlinkClosedValue_uValue_str;   // fFGBlinkClosedValue (a game setting's value)

// The blink state machine (0x140668170; its name is not in the symbol map): advances eBlinkState and fBlinkTime and moves the lids.
void BSFaceGenAnimationData_UpdateBlinking(BSFaceGenAnimationData* apData, float afTime);

// One frame of the face: the blink, a dead face's closed eyes, the emotional idle, the lip sync, and the morphs made from
// them. Returns whether the morphs changed.
// src: PC_PDB_2019 (the name and the parameter names, as the caller's copy tagged PC_PDB_2019 declares them); the body
// was matched from the code
bool BSFaceGenAnimationData::Update(float afTime, bool abProceduralBlinking)
{
    AnimLock.Lock();
    bChangedLastUpdate = false;
    if (abProceduralBlinking)
        BSFaceGenAnimationData_UpdateBlinking(this, afTime);
    if (bDead && (CurrentMorphData[uFGBlinkLeftEyeMorphIndex_uValue_str] < fFGBlinkClosedValue_uValue_str || CurrentMorphData[uFGBlinkRightEyeMorphIndex_uValue_str] < fFGBlinkClosedValue_uValue_str) && eBlinkState != 4) {
        ResetCurrentMorphs(0.0f);
        float fLimit = fFGBlinkClosedValue_uValue_str;
        float fValue = fLidsFollowingEyes + (fLimit - fLidsFollowingEyes);
        float fCapped = fLimit < fValue ? fLimit : fValue;
        float fWeight = fCapped > 0 ? fCapped : 0;
        CurrentMorphData[uFGBlinkLeftEyeMorphIndex_uValue_str] = !(0.0f <= fWeight) ? 0.0f : fWeight;
        CurrentMorphData[uFGBlinkRightEyeMorphIndex_uValue_str] = !(0.0f <= fWeight) ? 0.0f : fWeight;
        bChangedLastUpdate = true;
        eBlinkState = 4;
        fBlinkTime = 0;
    }
    float fLeft = CurrentMorphData[uFGBlinkLeftEyeMorphIndex_uValue_str];
    float fRight = CurrentMorphData[uFGBlinkRightEyeMorphIndex_uValue_str];
    if (afTime > 0) {
        FaceEmotionalIdles::UpdateInstance(CurrentEmotionalStateData, EmotionalIdleHandle, afTime);
        if (!bDead) {
            bool bChanged = UpdateMorphsFromLip(afTime);
            if (bChanged) {
                for (unsigned int i = 0; i < 54; ++i) {
                    float fEmotional = CurrentEmotionalStateData[i], fSpeech = CurrentSpeechMorphData[i];
                    float fMorph = fSpeech > fEmotional ? fSpeech : fEmotional;
                    CurrentMorphData[i] = fMorph > 1 ? 1 : fMorph > 0 ? fMorph : 0;
                }
            } else {
                for (unsigned int i = 0; i < 54; ++i) {
                    if (CurrentMorphData[i] != CurrentEmotionalStateData[i]) {
                        bChanged = true;
                        i = 54;
                    }
                }
                if (bChanged)
                    memcpy_s(CurrentMorphData, sizeof(CurrentMorphData), CurrentEmotionalStateData, sizeof(CurrentEmotionalStateData));
            }
            fLeft += CurrentEmotionalStateData[uFGBlinkLeftEyeMorphIndex_uValue_str];
            CurrentMorphData[uFGBlinkLeftEyeMorphIndex_uValue_str] = fFGBlinkClosedValue_uValue_str < fLeft ? fFGBlinkClosedValue_uValue_str : fLeft;
            fRight += CurrentEmotionalStateData[uFGBlinkRightEyeMorphIndex_uValue_str];
            CurrentMorphData[uFGBlinkRightEyeMorphIndex_uValue_str] = fFGBlinkClosedValue_uValue_str < fRight ? fFGBlinkClosedValue_uValue_str : fRight;
            bChangedLastUpdate = bChangedLastUpdate || bChanged || eBlinkState != 0;
        }
        ReleaseLipHandleIfFinished();
    }
    AnimLock.Unlock();
    return bChangedLastUpdate;
}
