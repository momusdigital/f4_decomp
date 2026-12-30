#include "BSReadWriteLock.h"
#include "shared/BSAudio.h"
#include "shared/BSAudioManager.h"
#include "shared/BSISoundCategory.h"
#include "shared/BSISoundDescriptor.h"
#include "shared/BSISoundOutputModel.h"
#include "NiAVObject.h"
#include "types/BGSScene.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundDescriptorForm.h"
#include "enums/TOPIC_INFO_RESULT_SCRIPT.h"
extern const char str_sound[];
#include "Setting.h"
extern SettingT<GameSettingCollection> fSubtitleSpeechDelay;
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
class Actor;
class BGSSoundCategory;
class BGSDefaultObjectManager;
class BGSSoundOutput;
class BSFixedStringCS;
class BSSoundHandle;
class BaseExtraList;
class DialogueItem;
class DialogueResponse;
class ExtraDataList;
class ExtraSayToTopicInfo;
class SubtitleManager;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;
extern class DialogueItem *
TESTopic_CreateDialogueItem(TESTopic *self, class TESObjectREFR *apSpeaker,
              class TESObjectREFR *apTarget, class TESTopicInfo *apInfo,
              class TESTopic *apPreviousTopic, void *apConversationList);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern bool BaseExtraList_HasExtra(BaseExtraList const *self, unsigned char acType);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern unsigned int RadioManager_RadioSound(unsigned int auiSceneID,
                                  class TESObjectREFR &arTransmitterRef,
                                  class BGSSoundDescriptorForm &arSound,
                                  float afDurationRemaining);
extern void BGSScene_SetSoundForRadioAction(BGSScene *self, class TESObjectREFR *apRef,
                          class BGSSoundDescriptorForm *apSound,
                          unsigned int aiID);
extern class BSAudio &BSAudioManager_QInstance();
extern float BSAudioManager_GetListenerDistance(BSAudioManager const *self,
                           class NiPoint3 const &arEmitterPosition);
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *self, class BSSoundHandle &arHandle,
                          class BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags,
                          void *apData);
extern class BGSSoundOutput *TESTopicInfo_GetSoundOutputModel(TESTopicInfo const *self);
extern char const *BSFixedString_QString(BSFixedString const *self);
extern int LipSynchAnimDB_Request_char(char const *apNameText, void *arResult);
extern char const *BSResource_PrepareName(char *apBuffer, unsigned int auiBufferSize,
                                 char const *apName, char const *apPrefix);
extern void RadioManager_RadioFile(unsigned int auiSceneID,
                          class TESObjectREFR &arTransmitterRef,
                          class BSSoundHandle &ahOutHandle, void *arFile,
                          char const *apDebugName);
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern void BSAudioManager_GetSoundHandleByFile(BSAudioManager *self, class BSSoundHandle &arHandle,
                          void *arFile, unsigned int auiUsageFlags,
                          unsigned char aucPriority, char const *apDebugString);
extern void TESAudio_CategorizeVoice(class TESObjectREFR &arSpeaker,
                          class BSSoundHandle &arVoiceHandle,
                          class BGSScene *apScene, class TESTopic *apTopic,
                          class BGSSoundOutput const *apOutputModel);
extern void *BSResource_RHandleType_operator_assign_TESObjectREFR(void *self, void *arRhs);
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *apEntry);
extern class TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern void SubtitleManager_ShowSubtitle(SubtitleManager *self, class TESObjectREFR *apSpeaker,
                          class BSFixedStringCS const &arSubtitleText,
                          class TESTopicInfo *apTopicInfo,
                          bool aSpokenToPlayer);
class BSFixedStringCS : public BSFixedString {};
class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
  void *pAttenuation, *pSpeakerOutputArrays, *pEffectChain;
  unsigned uiFlags;
};
class BGSSoundCategory : public TESForm {
public:
  char menuData[16];
  BSISoundCategory category;
};
struct BSReadLockGuard {
  BSReadWriteLock *lock;
  BSReadLockGuard(BSReadWriteLock *p) : lock(p) { BSReadWriteLock_LockForRead(lock); }
  ~BSReadLockGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
class BaseExtraList {
  char extraListData[24];
};
class ExtraDataList {
public:
  DialogueItem *GetExtraSayToTopicDialogueItem();
  ExtraSayToTopicInfo *GetSayToExtra() const;
  long refCount;
  unsigned alignment;
  BaseExtraList extraList;
  mutable BSReadWriteLock lock;
  bool HasExtra(unsigned char type) const {

    BSReadLockGuard read(&lock);
    bool found = BaseExtraList_HasExtra(&extraList, type);

    return found;
  }
};
class BSSoundHandle {
public:
  bool SetPosition(const NiPoint3 &);
  void SetObjectToFollow(NiAVObject *);
  void SetOutputModel(const BSISoundOutputModel *);
  void SetSoundCategory(const BSISoundCategory *, unsigned short);
  bool Play();
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
};
class DialogueItem {
public:
  bool FirstResponse();
  bool NextResponse();
  DialogueResponse *GetCurrentResponse() const;
  char lResponses[0x18];
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
};
class DialogueResponse {
public:
  BSFixedStringCS cText;
  BGSKeyword* pAnimFaceArchType;
  unsigned uiPercent;
  BSFixedString strVoice;
  void *pSpeakerIdle, *pListenIdle;
  BGSSoundDescriptorForm *pVoiceSound;
};
class TESConditionItem;
class TESTopicInfo : public TESForm {
public:
  void *pParentTopic, *pResetGlobal;
  TESTopicInfo *pDataInfo;
  TESConditionItem* objConditions;
  int infoIndexAndPriority;
  unsigned short m_Data;
  bool UsesOutput() const { return ((m_Data >> 13) & 1) != 0; }
};
class BGSDefaultObjectManager {
public:
  char defaults[0x620];
  BGSSoundOutput *dialogueOutput;
};
class TESObjectREFR : public TESForm {
public:
  void SetSayToTopic(TESTopic *);
  void SetSayToTopicInfo(DialogueItem *, const BGSSoundOutput *,
                     const BGSSoundCategory *);
  void TalkingSequenceStart();
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void slot76();
  virtual void slot77();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack();
  virtual void SetDialoguewithPlayer();
  virtual void AddDynamicIdleCRC();
  virtual void GetPreviousDynamicIdleCRCS();
  virtual void GetFullLODRef();
  virtual void SetFullLODRef();
  virtual void GetSequencer();
  virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent();
  virtual void DoesFloat();
  virtual void CheckForCurrentAliasPackage();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene();
  virtual void UpdateInDialogue();
  virtual void GetExclusiveBranch();
  virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue();
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause();
  virtual void GetActorCause();
  virtual void GetActorWidthOrRefDiameter();
  virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle();
  virtual void GetStartingLocation();
  virtual void SetStartingPosition();
  virtual void UpdateRefLight();
  virtual void RemoveItem();
  virtual void AddWornOutfitImpl();
  virtual void AddWornItem();
  virtual void slot112();
  virtual void slot113();
  virtual void SetEquipStateLocked();
  virtual void SendContainerChangedEvent();
  virtual void UnequipArmorFromSlot();
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject();
  virtual void Set3DUpdateFlag();
  virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight();
  virtual void AddObjecttoContainer();
  virtual void GetLookingAtLocation();
  virtual void GetMagicCaster();
  virtual void GetMagicTarget();
  virtual void IsChild();
  virtual void GetTemplateActorBase();
  virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned();
  virtual void GetFaceNode();
  virtual void ClampToGround();
  virtual void DetachHavok();
  virtual void InitHavok();
  virtual void Load3D();
  virtual void Release3DRelatedData();
  virtual void Set3D();
  virtual void ShouldBackgroundClone();
  virtual void IsReadyForAttach();
  virtual NiAVObject *Get3D() const;
  virtual NiAVObject *Get3D(bool firstPerson) const;

  void *handleVtable;
  unsigned handleRefCount;
  char referenceState[0xd0 - 0x2c];
  NiPoint3 Location;
  char modelAndParent[0x100 - 0xdc];
  ExtraDataList *spExtraList;
  bool VoiceSoundFunction(BSSoundHandle &, TESTopic *, Actor *,
                          const BGSSoundOutput *, const BGSSoundCategory *);
};
class Actor : public TESObjectREFR {};
struct RefHandle {
  unsigned value;
  RefHandle() {}
  RefHandle(const RefHandle &h) : value(h.value) {}
};
extern RefHandle &BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(RefHandle &, TESObjectREFR *) throw();
extern BGSScene *TESTopicInfo_RunResult(TESTopicInfo *, int, RefHandle, bool);
extern const RefHandle BSUntypedPointerHandle_21_5_hNull;
inline RefHandle HandleFor(TESObjectREFR *ref) {
  RefHandle h;
  if (!(ref->handleRefCount & 0x3ff))
    h = BSUntypedPointerHandle_21_5_hNull;
  else
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(h, ref);
  return h;
}
extern SubtitleManager *BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern Actor *pPlayer_2;

struct LipEntry;
struct LipQueue {
  void *lock, *head, **tail;
  void BSResource_EntryQueue_Push_LipSynchAnim(LipEntry *entry) throw();
};
struct LipDatabase {
  char cache[0x2700];
  struct ReleaseQueue {
    LipQueue buckets[2];
    volatile unsigned uiStep;
    void Push(LipEntry *entry, unsigned delay) {
      delay += uiStep;
      delay &= 1;
      buckets[delay].BSResource_EntryQueue_Push_LipSynchAnim(entry);
    }
  } releaseQueue;
};
extern LipDatabase *BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
class LipHandle {
public:
  LipEntry *entry;
  LipHandle() : entry(0) {}
  ~LipHandle() {
    if (entry) {
      LipEntry *released = entry;
      LipDatabase *db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
        db->releaseQueue.Push(released, 1);
    }
  }
};
class ExtraSayToTopicInfo {
public:
  char topicData[0x30];
  BSSoundHandle SoundHandle;
  const BGSSoundOutput *pSoundOutput;
  const BGSSoundCategory *pCategory;
  float fVoiceTimer;
  char sequenceData[0x60 - 0x4c];
  LipHandle hLipFile;
};
namespace BSResource {
struct ID {
  unsigned name, extension, directory;
  ID(const char *);
};
} // namespace BSResource
struct VoiceFile {
  BSResource::ID id;
  unsigned reserved;
  char path[260];
  const char *name;
  explicit VoiceFile(const char *voice)
      : id(name = BSResource_PrepareName(path, sizeof(path), voice, str_sound)) {}
};
// src: PC_PDB_2019 0x1403ee470
bool TESObjectREFR::VoiceSoundFunction(BSSoundHandle &arOutHandle,
                                       TESTopic *apTopic, Actor *apTarget,
                                       const BGSSoundOutput *apOutputModel,
                                       const BGSSoundCategory *apCategory) {
  DialogueItem *item = spExtraList->GetExtraSayToTopicDialogueItem();
  bool result = false;
  if (!item && apTopic) {
    item = TESTopic_CreateDialogueItem(apTopic, this, apTarget, 0, 0, 0);
    SetSayToTopic(apTopic);
    SetSayToTopicInfo(item, apOutputModel, apCategory);
    if (item)
      item->FirstResponse();
  }
  if (item) {
    bool radio = spExtraList->HasExtra(100);
    DialogueResponse *response = item->GetCurrentResponse();
    if (BGSSoundDescriptorForm *sound = response ? response->pVoiceSound : 0) {
      if (radio) {
        if (GetCurrentScene()) {
          unsigned id =
              RadioManager_RadioSound(GetCurrentScene()->iFormID, *this, *sound, 0.0f);
          BGSScene_SetSoundForRadioAction(GetCurrentScene(), this, sound, id);
        }
      } else {
        NiAVObject *model = Get3D(false);
        float distance =
            model ? BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), Location) : 0.0f;
        BSSoundHandle soundHand;
        soundHand.iSoundID = ~0u;
        soundHand.bAssumeSuccess = false;
        soundHand.eState = 0;
        BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), soundHand,
                      *sound, distance, 16,
                      0);
        if (model) {
          soundHand.SetPosition(Location);
          soundHand.SetObjectToFollow(Get3D());
        }
        soundHand.SetOutputModel(apOutputModel);
        soundHand.SetSoundCategory(apCategory ? &apCategory->category : 0,
                                   1000);
        soundHand.Play();
      }
    }
    TESTopicInfo *info = item->pInfo;
    if (info) {
      result = true;
      if (!apOutputModel &&
          (info->UsesOutput() ||
           (info->pDataInfo && info->pDataInfo->UsesOutput())))
        apOutputModel = TESTopicInfo_GetSoundOutputModel(info);
      TESTopicInfo_RunResult(info, TIRS_BEGIN, HandleFor(this), false);
      if (response) {
        const char *voice = BSFixedString_QString(&response->strVoice);
        if (voice && *voice) {
          LipHandle hlipFile;
          LipSynchAnimDB_Request_char(voice, &hlipFile);
          VoiceFile tmpID(voice);
          if (radio && GetCurrentScene())
            RadioManager_RadioFile(GetCurrentScene()->iFormID, *this, arOutHandle,
                          &tmpID.id, voice);
          else {
            if (!apOutputModel)
              apOutputModel = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().dialogueOutput;
            BSAudioManager_GetSoundHandleByFile(&BSAudioManager_QInstance(), arOutHandle, &tmpID.id, 0x90, 0x80,
                          voice);
            if (apOutputModel && (apOutputModel->uiFlags & 1)) {
              if (NiAVObject *model = Get3D())
                arOutHandle.SetObjectToFollow(model);
              else
                arOutHandle.SetPosition(Location);
            }
            if (apCategory)
              arOutHandle.SetSoundCategory(&apCategory->category, 1000);
            else {
              TESTopic *topic = item->pTopic;
              TESAudio_CategorizeVoice(*this, arOutHandle, GetCurrentScene(), topic,
                            apOutputModel);
            }
            arOutHandle.SetOutputModel(apOutputModel);
            arOutHandle.Play();
          }
          if (ExtraSayToTopicInfo *extra =
                  spExtraList->GetSayToExtra()) {
            extra->fVoiceTimer = -1.0f;
            extra->SoundHandle = arOutHandle;
            BSResource_RHandleType_operator_assign_TESObjectREFR(&extra->hLipFile, &hlipFile);
          }
        } else {
          const TESForm *form = TESForm_GetFormByNumericID(iFormID);
          const TESObjectREFR *ref = form ? const_cast<TESForm*>(form)->IsReference() : 0;
          ExtraSayToTopicInfo *extra =
              ref ? ref->spExtraList->GetSayToExtra() : 0;
          if (extra)
            extra->fVoiceTimer = fSubtitleSpeechDelay.uValue.f;
        }
        bool spokenToPlayer = apTarget == pPlayer_2 ||
                              (apOutputModel && !(apOutputModel->uiFlags & 1));
        if (!radio || !GetCurrentScene())
          SubtitleManager_ShowSubtitle(BSTSingletonSDMBase_pinstanceS_SubtitleManager, this, response->cText, info,
                        spokenToPlayer);
      }
    }
    item->NextResponse();
  }
  if (result)
    TalkingSequenceStart();
  return result;
}
