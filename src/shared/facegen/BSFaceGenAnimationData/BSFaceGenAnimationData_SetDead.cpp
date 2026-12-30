#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

// Marks the face dead or alive. A dead face closes its eyes (blink state 5, at once or over a second) after its speech
// morphs are reset; a face brought back to life goes back to waiting for its next blink.
// src: PC_PDB_2019 (the name and the parameter names, as the callers' copies tagged PC_PDB_2019 declare them); the body
// was matched from the code, with FNV bsfacegenanimationdata.cpp SetStateFlags as the reference
void BSFaceGenAnimationData::SetDead(bool abDead, bool abInstant)
{
    if (abDead && !bDead) {
        float fTime = abInstant ? 0.0f : 1.0f;
        ResetCurrentMorphs(fTime);
        fBlinkTime = fTime;
        eBlinkState = 5;
        bDead = abDead;
        bChangedLastUpdate = true;
    } else if (!abDead && bDead) {
        bDead = abDead;
        eBlinkState = 0;
        ResetCurrentMorphs(abInstant ? 0.0f : 1.0f);
        bChangedLastUpdate = true;
    }
}
