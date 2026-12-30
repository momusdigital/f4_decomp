// src/f4staging/f4blk_140660000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSFixedString.h"
#include <math.h>

// @f4 0x140667e50
namespace f4m_140667e50 {
enum SEX { Male, Female };
class LipSynchAnim {
public:
  bool IsOldVersion() const throw();
};
struct LipResourceEntry {
  unsigned fileID[3];
  volatile unsigned Ctrl;
  void *pStream;
  LipResourceEntry *pNext;
  LipSynchAnim *Data;
};
struct LipResourceHandle {
  LipResourceEntry *entry;
  bool IsReady() const {
    if (!entry)
      return false;
    unsigned state = entry->Ctrl & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
  LipSynchAnim *operator->() const { return entry->Data; }
};
namespace FaceEmotionalIdles {
struct InstanceData {
  unsigned uiInstanceHandle;
};
enum TransitionRequestResult { TR_FAILED };
TransitionRequestResult TransitionToState(const BSFixedString &arState,
                                          const InstanceData &arData,
                                          float afTransitionTime) throw();
}
namespace BSFaceGenAnimationUtils {
struct UpdateChannelsFromLipFile {
  const LipResourceHandle &hLip;
  BSSoundHandle hSound;
  float *pSpeechChannelData;
  float *pEmotionalData;
  unsigned uiNumChannels;
  float fCurrentTime;
  const float fBlendInTime;
  const float fBlendOutTime;
  SEX eSex;
};
enum UpdateFromLipResult { Unavailable = -1, Playing, Finished };
UpdateFromLipResult UpdateChannelsFromLip(UpdateChannelsFromLipFile &arData,
                                          float afDeltaTime,
                                          const FaceEmotionalIdles::InstanceData &arEmotionalData) throw();
}
class BSAudio {
public:
  char pad[0x20c];
  unsigned uiFlags;
  bool QSoundIgnoresLip() const { return ((uiFlags >> 5) & 1) != 0; }
};
extern BSAudio &FUN_141ac9a70() throw();
extern float DAT_143733458, DAT_143733500, DAT_1437334e8, DAT_1437334b8;

class BSFaceGenAnimationData {
public:
  enum LIP_SYNC_STATE { LIP_SYNC_STATE_NONE = 0, LIP_SYNC_STATE_PLAYING = 1, LIP_SYNC_STATE_ENDING = 2, LIP_SYNC_STATE_NO_LIP = 3 };
  char NiExtraData[0x18];
  float CurrentMorphData[54];
  float CurrentSpeechMorphData[54];
  float CurrentEmotionalStateData[54];
  float fCurrentSpeechTime;
  FaceEmotionalIdles::InstanceData EmotionalIdleHandle;
  unsigned eBlinkState;
  float fBlinkTime;
  float fLidsFollowingEyes;
  char AnimLock[0xc];
  LipResourceHandle hLipSynchAnim;
  BSSoundHandle hCurrentSound;
  BSFixedString sExpression;
  bool bChangedLastUpdate;
  bool bMustUpdate;
  bool bDoNotUpdateNextTime;
  bool bDead;
  SEX eSex;
  LIP_SYNC_STATE ucLipSynchState;

protected:
  bool UpdateMorphsFromLip(float afDeltaTime);
};

// src: PC_PDB_2019 0x140667e50
bool BSFaceGenAnimationData::UpdateMorphsFromLip(float afDeltaTime) {
  float *pEmotionalData = 0;
  if (hLipSynchAnim.IsReady() && !hLipSynchAnim->IsOldVersion())
    pEmotionalData = CurrentEmotionalStateData;
  BSFaceGenAnimationUtils::UpdateChannelsFromLipFile data = {
      hLipSynchAnim,  hCurrentSound,       CurrentSpeechMorphData,
      pEmotionalData, 54,                  fCurrentSpeechTime,
      DAT_143733458,  DAT_143733500,       eSex};
  BSFaceGenAnimationUtils::UpdateFromLipResult eResult =
      BSFaceGenAnimationUtils::UpdateChannelsFromLip(data, afDeltaTime, EmotionalIdleHandle);
  bool bChanged;
  float *pSpeech = CurrentSpeechMorphData;
  if (eResult == BSFaceGenAnimationUtils::Playing || FUN_141ac9a70().QSoundIgnoresLip()) {
    fCurrentSpeechTime = data.fCurrentTime;
    bChanged = true;
  } else {
    bChanged = false;
  }
  if (eResult == BSFaceGenAnimationUtils::Unavailable) {
    if (ucLipSynchState == LIP_SYNC_STATE_ENDING) {
      float fDecay = DAT_1437334e8 * afDeltaTime;
      bool bAny = false;
      for (unsigned i = 0; i < 54; ++i) {
        float fValue = pSpeech[i];
        bAny = bAny || fValue != 0.0f;
        if (fabsf(fValue) < fDecay)
          pSpeech[i] = 0.0f;
        else
          pSpeech[i] = fValue > 0.0f ? fValue - fDecay : fValue + fDecay;
      }
      if (!bAny) {
        ucLipSynchState = LIP_SYNC_STATE_NO_LIP;
        FaceEmotionalIdles::TransitionToState(sExpression, EmotionalIdleHandle, DAT_1437334b8);
      }
      bChanged = bAny;
    } else {
      for (unsigned i = 0; i < 54; ++i) {
        bChanged = CurrentMorphData[i] != pSpeech[i];
        if (bChanged)
          i = 54;
      }
    }
  }
  return bChanged;
}
}   // namespace f4m_140667e50
