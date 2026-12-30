#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

// The name every BSFaceGenAnimationData carries as extra data, "FAD": a function-local static BSFixedString (its once flag
// at 0x1459de7f8, its exit-time destructor 0x142bb6e90), built here or by 0x140668690, whichever runs first.
extern unsigned int S2_BSFaceGenAnimationData;
extern BSFixedString tag_BSFaceGenAnimationData;
extern const char str_FAD[];   // "FAD"
void atexit_BSFaceGenAnimationData_Tag_tag();
// An empty BSFixedString kept the same way (0x1458d4170, once flag 0x1458d4178, exit-time destructor 0x142b57d10), shared
// with other units.
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];   // the empty string
void atexit_BSFixedString_QEmptyString_empty();
extern const void* BSFaceGenAnimationData_vftable[];   // the vftable, ??_7BSFaceGenAnimationData@@6B@
extern const char* sNeutralEmotionalState_uValue_str;   // the default expression: a game setting's string value (its name is not in the symbol map)
extern float fBlinkDelayMin_uValue_str;   // fBlinkDelayMin
extern float fBlinkDelayMax_uValue_str;   // fBlinkDelayMax
extern float fDefaultEmotionTransitionTime_uValue_str;   // the transition time into the first emotional idle

// The base's constructor and BSFixedString's, called by name: include/ has no NiExtraData yet, so the base cannot be
// named in an initialiser list and the members cannot be constructed in one either (they would run before the base).
void NiExtraData_ctor_BSFixedString(void* apThis, const BSFixedString& arName);   // NiExtraData::NiExtraData(const BSFixedString&)
FaceEmotionalIdles::InstanceData* FaceEmotionalIdles_InstanceData_ctor(FaceEmotionalIdles::InstanceData* apHandle);   // FaceEmotionalIdles::InstanceData::InstanceData()
int FaceEmotionalIdles_RequestInstanceHandle(FaceEmotionalIdles::InstanceData* apHandle);   // a FaceEmotionalIdles::InstanceData function whose name is not in the symbol map
void BSFixedString_ctor(BSFixedString* apThis);   // BSFixedString::BSFixedString()
BSFixedString* BSFixedString_ctor_char(BSFixedString* apThis, const char* apString);   // BSFixedString::BSFixedString(const char*)
BSFixedString& BSFixedString_operator_shl(BSFixedString* apThis, const char* apString);   // BSFixedString::operator=(const char*)
BSFixedString& BSFixedString_operator_assign(BSFixedString* apThis, const BSFixedString* apOther);   // BSFixedString::operator=(const BSFixedString&)
namespace BSRandom {
    float Float(float afMin, float afMax);   // 0x141b12e50
}

// A face at rest: no morphs, the first blink due after a random delay, no lip sync, and the default expression as its
// emotional idle (the empty expression when that idle cannot be entered).
// src: PC_PDB_2019 0x140668430
BSFaceGenAnimationData::BSFaceGenAnimationData()
{
    if (!(S2_BSFaceGenAnimationData & 1)) {
        S2_BSFaceGenAnimationData |= 1;
        BSFixedString_ctor_char(&tag_BSFaceGenAnimationData, str_FAD);
        atexit(atexit_BSFaceGenAnimationData_Tag_tag);
    }
    NiExtraData_ctor_BSFixedString(this, tag_BSFaceGenAnimationData);
    *reinterpret_cast<const void**>(NiExtraData_) = BSFaceGenAnimationData_vftable;
    fCurrentSpeechTime = 0.0f;
    FaceEmotionalIdles_InstanceData_ctor(&EmotionalIdleHandle);
    // eBlinkState, below, and hLipSynchAnim, further down, are the two stores this function cannot make through their
    // member: written as `eBlinkState = 0` the compiler knows the store cannot touch the members around it and schedules
    // it one instruction later than the game's build does, and the same for the handle. Through this they keep their
    // place. The subscript is part of it: `*(uint32_t*)((char*)this + 0x2a8) = 0` schedules like the member again.
    // With NiExtraData in include/ this whole body becomes an initialiser list, which has no such freedom.
    ((uint32_t*)((char*)this + 0x2a8))[0] = 0;   // eBlinkState
    fLidsFollowingEyes = 0.0f;
    AnimLock.owningThread = 0;
    AnimLock.lockCount = 0;
    (void)*&AnimLock;   // the game reads the lock back as one quadword here
    ((uint64_t*)((char*)this + 0x2c0))[0] = 0;   // hLipSynchAnim.pEntry
    hCurrentSound.iSoundID = 0xffffffff;
    hCurrentSound.bAssumeSuccess = false;
    hCurrentSound.eState = 0;
    BSFixedString_ctor(&sExpression);
    bChangedLastUpdate = false;
    bMustUpdate = false;
    bDoNotUpdateNextTime = false;
    bDead = false;
    eSex = SEX_MALE;
    ucLipSynchState = LIP_SYNC_STATE_NO_LIP;
    memset(CurrentSpeechMorphData, 0, sizeof(CurrentSpeechMorphData));
    memset(CurrentMorphData, 0, sizeof(CurrentMorphData));
    memset(CurrentEmotionalStateData, 0, sizeof(CurrentEmotionalStateData));
    fBlinkTime = BSRandom::Float(fBlinkDelayMin_uValue_str, fBlinkDelayMax_uValue_str);
    FaceEmotionalIdles_RequestInstanceHandle(&EmotionalIdleHandle);
    BSFixedString_operator_shl(&sExpression, sNeutralEmotionalState_uValue_str);
    if (FaceEmotionalIdles::TransitionToState(sExpression, EmotionalIdleHandle, fDefaultEmotionTransitionTime_uValue_str) != 0) {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_operator_assign(&sExpression, &BSFixedString_QEmptyString_empty);
    }
}
