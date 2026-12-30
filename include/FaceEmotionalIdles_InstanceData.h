// FaceEmotionalIdles_InstanceData.h: FaceEmotionalIdles::InstanceData, the handle an animated face keeps on its emotional idle,
// and the FaceEmotionalIdles functions the tree names (header of 23 Dec 2026; standards Q5: use it, do not redefine it).
// src: PC_PDB_2019 (the matched copy of BSFaceGenAnimationData::UpdateMorphsFromLip, 0x140667e50: struct InstanceData, 4 bytes,
// unsigned uiInstanceHandle; TransitionToState and its parameter names); the other function names are the tree's for these
// addresses (UpdateInstance 0x1409c15c0, TransitionForDialogue 0x1409c1400 are defined under them in src/game/ai/FaceEmotionalIdles.cpp).
// The constructor and destructor are opt-in, as in BSFixedString.h: #define FACEEMOTIONALIDLES_SPECIAL_MEMBERS before the
// first #include; both are out of line in the game.
// TransitionRequestResult is opaque: the enumerators are not in the PDB facts (the code compares the result with 0 and -1).
#pragma once
#include "f4_common.h"

class BSFixedString;

namespace FaceEmotionalIdles {
    struct InstanceData {
#if defined(FACEEMOTIONALIDLES_SPECIAL_MEMBERS)
        InstanceData();   // 0x1409c1030
        ~InstanceData();   // 0x1409c1040
#endif
        unsigned int uiInstanceHandle;   // 0x0
    };

    enum TransitionRequestResult {};

    TransitionRequestResult TransitionToState(const BSFixedString& arState, const InstanceData& arData, float afTransitionTime);   // 0x1409c10e0
    TransitionRequestResult TransitionForDialogue(const BSFixedString& arState, const InstanceData& arData, float afTransitionTime);   // 0x1409c1400
    void UpdateInstance(float* apChannelData, const InstanceData& arData, float afDeltaTime);   // 0x1409c15c0
    const BSFixedString& GetCurrentExpression(const InstanceData& arData);   // 0x1409c1690
}
