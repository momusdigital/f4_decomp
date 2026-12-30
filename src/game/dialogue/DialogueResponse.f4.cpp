// Functions of game/dialogue/DialogueResponse in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSCameraShot.h"
#include "types/BGSCameraPath.h"
#include "types/TESTopic.h"
#include "types/TESConditionItem.h"
#include "TESObjectREFR.h"

// @f4 0x140ca1bf0  game/dialogue/DialogueResponse.cpp:35
class BSFixedStringCS {
public:
  BSFixedStringCS();
  BSStringPool::Entry *pData;
};
extern void BSFixedString_ctor(BSFixedString *);
extern BSFixedStringCS &BSFixedStringCS_operator_shl(BSFixedStringCS *, const char *);
extern BSFixedString &BSFixedString_operator_shl(BSFixedString *, const char *);
class BGSVoiceType;
class TESIdleForm;
class TESResponse {
public:
  struct RespData {
    unsigned short uiPercent;
    unsigned char responseNumber;
    bool bUseEmotion;
  };
  void *ResponseText;
  TESResponse *pNext;
  RespData Data;
  const char *GetResponseText() const;
  BGSKeyword *GetAnimFaceArchType() const;
  bool GetAudioFullPath(char *, BGSVoiceType *, TESTopic *,
                        class TESTopicInfo *);
  TESIdleForm *GetSpeakerIdle() const;
  TESIdleForm *GetListenerIdle() const;
  BGSSoundDescriptorForm *GetVoiceSound() const;
  BGSCameraPath *GetCameraPath() const;
  unsigned GetCameraLocationAlias() const;
  unsigned GetCameraTargetAlias() const;
  bool GetStopOnSceneEnd() const;
};
class TESNPC : public TESForm {
public:
  virtual void IsBoundAnimObject();
  virtual void GetWaterType();
  virtual void IsAutoCalc();
  virtual void SetAutoCalc();
  virtual void slot78();
  virtual void UnClone3D();
  virtual void IsMarker();
  virtual void IsOcclusionMarker();
  virtual void slot82();
  virtual void IncRef();
  virtual void DecRef();
  virtual void LoadGraphics();
  virtual void CreateInstanceData();
  virtual void GetBaseInstanceData();
  virtual void GetAttachedMarkersVisible();
  virtual void SetAttachedMarkersVisible();
  virtual void QSupportsCountPerInstance();
  virtual void SetObjectVoiceType();
  virtual BGSVoiceType *GetVoiceType() const;
};
class TESTopicInfo : public TESForm {
public:
  TESNPC *GetSpeaker() const;
  char infoState[0x24];
  unsigned short m_Data;
  bool TestFlag(unsigned bit) const { return ((m_Data >> bit) & 1) != 0; }
};
template <class T> class NiPointer {
public:
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  void Set(T *apObject) {
    T *pold = m_pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
  }
};


template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  NiPointer<T> get() const;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct BSHandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) {
    if (aHandle.uiHandle) {
      unsigned int uiindex = aHandle.uiHandle & 0x1fffff;
      unsigned int uiage = aHandle.uiHandle & 0x3e00000;
      BSHandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiindex];
      spSmartPointerOut.Set(static_cast<T *>(entry.pObject));
      if (!(entry.uiState & 0x4000000) ||
          (entry.uiState & 0x3e00000) != uiage ||
          (static_cast<unsigned int>(
               spSmartPointerOut.m_pObject->m_uiRefCount) >>
           11) != uiindex) {
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.m_pObject != 0;
  }
};

class TESQuest {
public:
  RefHandle GetAliasedRef(unsigned) const;
};

template <class T, class H>
inline NiPointer<T> BSPointerHandle<T, H>::get() const {
  NiPointer<T> result;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this,
                                                                     result);
  return result;
}
class PlayerCamera;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void PlayerCamera_PlayDialogueCameraEventCam_BSSimpleList(PlayerCamera *, BSSimpleList<BGSCameraShot *> &,
                          TESObjectREFR *, TESObjectREFR *);
class DialogueResponse {
public:
  BSFixedStringCS cText;
  BGSKeyword *pAnimFaceArchType;
  unsigned short uiPercent;
  BSFixedString strVoice;
  TESIdleForm *pSpeakerIdle;
  TESIdleForm *pListenIdle;
  BGSSoundDescriptorForm *pVoiceSound;
  bool bUseEmotion, bSoundLip, bEndonSceneEnd;
  DialogueResponse(TESTopic *, TESTopicInfo *, TESObjectREFR *, TESResponse *,
                   TESQuest *);
};
// src: PC_PDB_2019 0x140ca1bf0
DialogueResponse::DialogueResponse(TESTopic *apTopic, TESTopicInfo *apInfo,
                                   TESObjectREFR *apSpeaker,
                                   TESResponse *apResponse, TESQuest *apQuest) {
  BSFixedString_ctor(&strVoice);
  if (apResponse) {
    BSFixedStringCS_operator_shl(&cText, apResponse->GetResponseText());
    uiPercent = apResponse->Data.uiPercent;
    pAnimFaceArchType = apResponse->GetAnimFaceArchType();
    BGSVoiceType *voiceType = 0;
    if (apInfo && apInfo->GetSpeaker())
      voiceType = apInfo->GetSpeaker()->GetVoiceType();
    if (!voiceType && apSpeaker)
      voiceType = apSpeaker->GetVoiceType();
    char pvoiceFile[260] = {};
    apResponse->GetAudioFullPath(pvoiceFile, voiceType, apTopic, apInfo);
    if (*pvoiceFile)
      BSFixedString_operator_shl(&strVoice, pvoiceFile);
    pSpeakerIdle = apResponse->GetSpeakerIdle();
    pListenIdle = apResponse->GetListenerIdle();
    pVoiceSound = apResponse->GetVoiceSound();
    bool useLip;
    if (apInfo)
      useLip = !apInfo->TestFlag(11);
    else
      useLip = false;
    bSoundLip = useLip;
    bUseEmotion = apResponse->Data.bUseEmotion;
    BGSCameraPath *path = apResponse->GetCameraPath();
    if (path) {
      BSSimpleList<BGSCameraShot *> &shots = path->ShotList;
      if ((shots.m_pkNext || shots.m_item) && apQuest) {
        NiPointer<TESObjectREFR> splocationRef =
            apQuest->GetAliasedRef(apResponse->GetCameraLocationAlias()).get();
        NiPointer<TESObjectREFR> sptargetRef =
            apQuest->GetAliasedRef(apResponse->GetCameraTargetAlias()).get();
        PlayerCamera_PlayDialogueCameraEventCam_BSSimpleList(BSTSingletonSDMBase_pinstanceS_PlayerCamera, shots, splocationRef, sptargetRef);
      }
    }
    bEndonSceneEnd = apResponse->GetStopOnSceneEnd();
  } else {
    pSpeakerIdle = 0;
    pListenIdle = 0;
    pAnimFaceArchType = 0;
    pVoiceSound = 0;
    uiPercent = 0;
    bUseEmotion = true;
    bSoundLip = false;
    bEndonSceneEnd = false;
  }
}
