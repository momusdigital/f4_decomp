// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPoint2.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <string.h>
#include <xmmintrin.h>
#include <math.h>
#include "NiPoint3.h"
#include <functional>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <algorithm>
#include "shared/Vector3.h"
#include "BSTSingletonImplicit.h"
#include "BSHandleRefObject.h"
#include "NiAVObject.h"
#include "BSReadWriteLock.h"
#include "BSIntrusiveRefCounted.h"
#include "AIProcess.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "ActorValueStorage.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/NiColor.h"
#include "types/BSLight.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/TESWeightForm.h"
#include "types/BGSSoundCategory.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/NiObjectGroup.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"
#include "types/NiTextKeyExtraData.h"
#include "types/TESObjectCELL.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSLocation.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/TESObjectLAND.h"
#include "types/BGSSaveLoadGame.h"
#include "types/ScrapHeap.h"
#include "types/TESEffectShader.h"
#include "types/ShaderReferenceEffect.h"
#include "types/BaseExtraList.h"
#include "Modifiers.h"
#include "types/BGSSaveGameBuffer.h"
#include "shared/BSISoundDescriptor.h"
#include "BSSoundHandle.h"
#include "types/BGSKeyword.h"
#include "enums/TOPIC_INFO_RESULT_SCRIPT.h"

// @f4 0x1403eebb0  shared/tesforms/world/TESObjectREFR.cpp:14376
namespace ns_TESObjectREFR_UpdateSoundCallBack {
class Actor;
class ExtraDataList;
class DialogueResponse;
class TESTopic;
class BGSScene : public TESForm {
public:
  char parentForm[8];
  unsigned m_uFlags;
};
class TESTopicInfo : public TESForm {
public:
  char topicData[0x24];
  struct TOPIC_INFO_DATA {
    unsigned short usFlags;
    unsigned short usTimeUntilReset;
  } m_Data;
  bool TestFlag(unsigned bit) const { return (m_Data.usFlags >> bit) & 1; }
};
class DialogueItem {
public:
  char responses[0x18];
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
};
class BSSoundHandle {
public:
  BSSoundHandle() : soundID(~0u), assumeSuccess(false), state(0) {}
  unsigned soundID;
  bool assumeSuccess;
  char state;
};
class ExtraSayToTopicInfo {
public:
  char extraData[0x20];
  DialogueItem *pDialogueItem;
  char responseData[8];
  BSSoundHandle SoundHandle;
  const BGSSoundOutput *pSoundOutput;
  const BGSSoundCategory *pCategory;
  float fVoiceTimer, fVoiceTime;
  bool bPaused, bSoundFinished;
};
class TESObjectREFR : public TESForm {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void slot76();
  virtual void slot77();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack(bool);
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
  void *handleVtable;
  unsigned handleRefCount;
  char referenceData[0x100 - 0x2c];
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x108];
  AIProcess *pCurrentProcess;
};
class MenuTopicManager {
public:
  char eventInterfaces[0x14];
  unsigned hSpeaker;
  char dialogueData[0x4c - 0x18];
  bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown;
  void SpeakerShutMenu(TESObjectREFR *, BGSScene *, bool);
};
class RefHandle {
public:
  unsigned value;
  RefHandle() {}
  RefHandle(unsigned h) : value(h) {}
  RefHandle(const RefHandle &h) : value(h.value) {}
};
class SubtitleManager;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern Actor *pPlayer_2;
extern SubtitleManager *BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern float appTimer_fDelta;
extern SettingT<GameSettingCollection> fGameplayVoiceFilePadding;
extern RefHandle &BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(RefHandle &, TESObjectREFR *);
extern BGSScene *TESTopic_GetSceneforTopic(TESTopic *);
extern void AIProcess_SetTarget(AIProcess *, Actor *, RefHandle);
extern class ExtraSayToTopicInfo *ExtraDataList_GetSayToExtra(ExtraDataList const *self);
extern void TESObjectREFR_TalkingSequenceUpdate(TESObjectREFR *self);
extern void TESObjectREFR_TalkingSequenceStop(TESObjectREFR *self);
extern class DialogueItem *ExtraDataList_GetExtraSayToTopicDialogueItem(ExtraDataList *self);
extern class DialogueResponse *DialogueItem_GetCurrentResponse(DialogueItem const *self);
extern void SubtitleManager_HideSubtitle(SubtitleManager *self,
                          class TESObjectREFR *apSpeaker);
extern bool TESObjectREFR_VoiceSoundFunction(TESObjectREFR *self, class BSSoundHandle &arOutHandle,
                          class TESTopic *apTopic, class Actor *apTarget,
                          class BGSSoundOutput const *apOutputModel,
                          class BGSSoundCategory const *apCategory);
extern void TESObjectREFR_SetSceneDialogueActionsComplete(TESObjectREFR *self);
extern void DialogueItem_RunResult(DialogueItem *self, int aeScript, bool abMenuWaiting);
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *self, class TESTopic *apTopic);
extern void ExtraDataList_RemoveSayToInfoExtra(ExtraDataList *self);
extern void MenuTopicManager_SetSpeaker(MenuTopicManager *self, class TESObjectREFR *apRef);
extern void DialogueItem_RunStartSceneOnEndResult(DialogueItem *self);
extern class TESObjectREFR *MenuTopicManager_GetActorIsInDialogue(MenuTopicManager *self);
extern bool DialogueItem_QOnLastResponse(DialogueItem const *self);
extern void MenuTopicManager_SetCanSkip(MenuTopicManager *self, bool abSkip);
extern bool BSSoundHandle_IsReady(BSSoundHandle const *self);
extern bool BSSoundHandle_IsValid(BSSoundHandle const *self);
extern unsigned __int64 BSSoundHandle_GetDuration(BSSoundHandle const *self);

// src: PC_PDB_2019 0x1403eebb0
void TESObjectREFR::UpdateSoundCallBack(bool abEndSceneAction) {
  ExtraSayToTopicInfo *info = ExtraDataList_GetSayToExtra(spExtraList);
  if (info) {
    if (info->bPaused)
      return;
    TESObjectREFR_TalkingSequenceUpdate(this);
    if (info->bSoundFinished) {
      TESObjectREFR_TalkingSequenceStop(this);
      RefHandle hhandle;
      if (!(handleRefCount & 0x3ff)) {
        hhandle.value = BSUntypedPointerHandle_21_5_hNull;
      } else {
        RefHandle created;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(created, this);
        hhandle = created;
      }
      DialogueItem *item = ExtraDataList_GetExtraSayToTopicDialogueItem(spExtraList);
      if (item && DialogueItem_GetCurrentResponse(item)) {
        if (DialogueItem_GetCurrentResponse(item)) {
          info->bSoundFinished = false;
          SubtitleManager_HideSubtitle(BSTSingletonSDMBase_pinstanceS_SubtitleManager, this);
          BSSoundHandle handle;
          TESObjectREFR_VoiceSoundFunction(this, handle, 0, 0, info->pSoundOutput,
                        info->pCategory);
        }
      } else {
        if (abEndSceneAction)
          TESObjectREFR_SetSceneDialogueActionsComplete(this);
        if (item) {
          DialogueItem_RunResult(item, TIRS_END, false);
          if (item->pInfo && item->pInfo->TestFlag(6) && GetCurrentScene()) {
            TESTopic *topic = item->pTopic;
            BGSScene *scene = GetCurrentScene();
            if (scene == TESTopic_GetSceneforTopic(topic))
              GetCurrentScene()->m_uFlags |= 0x100000;
          }
        }
        TESObjectREFR_SetSayToTopic(this, 0);
        ExtraDataList_RemoveSayToInfoExtra(spExtraList);
        SubtitleManager_HideSubtitle(BSTSingletonSDMBase_pinstanceS_SubtitleManager, this);
        if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen &&
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker == hhandle.value)
          MenuTopicManager_SetSpeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, 0);
      }
    } else if (info->fVoiceTimer >= 0.0f) {
      info->fVoiceTimer -= appTimer_fDelta;
      if (info->fVoiceTimer < 0.0f) {
        info->bSoundFinished = true;
        SubtitleManager_HideSubtitle(BSTSingletonSDMBase_pinstanceS_SubtitleManager, this);
        DialogueItem_RunStartSceneOnEndResult(info->pDialogueItem);
        AIProcess_SetTarget(pPlayer_2->pCurrentProcess, pPlayer_2,
                      RefHandle(BSUntypedPointerHandle_21_5_hNull));
        if (this == MenuTopicManager_GetActorIsInDialogue(BSTSingletonSDMBase_pinstanceS_MenuTopicManager) &&
            (!info->pDialogueItem || DialogueItem_QOnLastResponse(info->pDialogueItem)))
          MenuTopicManager_SetCanSkip(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, true);
      }
    } else if ((BSSoundHandle_IsReady(&info->SoundHandle) &&
                info->fVoiceTimer == -1.0f) ||
               !BSSoundHandle_IsValid(&info->SoundHandle)) {
      float duration =
          static_cast<float>(BSSoundHandle_GetDuration(&info->SoundHandle)) * 0.001f;
      if (duration <= 0)
        info->fVoiceTimer = 4.0f;
      else {
        float total = fGameplayVoiceFilePadding.uValue.f + duration;
        info->fVoiceTimer = total > 4.0f ? total : 4.0f;
      }
      info->fVoiceTime = info->fVoiceTimer;
    }
  } else {
    MenuTopicManager *menu = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
    if (!menu->bShuttingDown && menu->bShutMenu)
      menu->SpeakerShutMenu(this, pPlayer_2->GetCurrentScene(), true);
  }
}
}   // namespace ns_TESObjectREFR_UpdateSoundCallBack

// @f4 0x1403f2c70  shared/tesforms/world/TESObjectREFR.cpp:4032
namespace ns_TESObjectREFR_SetSequencePosition {
// Moves a reference's animation sequence to a given time: activates the named sequence alone, clamps the time
// to its key range, resets the Havok simulation and updates the 3D once at that time.

class NiLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiControllerManager;


// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject {
public:
    // src: PC_PDB_2019 0x141d81150
    static void ResetSim(NiAVObject* apObject, bool __formal);
};

// src: PC_PDB_2019 (NiControllerSequence)
class NiControllerSequence : public NiObject {
public:
    enum AnimState {
        INACTIVE = 0
    };

    // src: PC_PDB_2019 0x141c157b0
    virtual bool Deactivate(float fEaseOutTime, bool bTransition);

    // src: PC_PDB_2019 0x141c15670
    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence* pkTimeSyncSeq,
        bool bTransition);

    const BSFixedString& GetName() const { return m_kName; }
    AnimState GetState() const { return m_eState; }

    BSFixedString m_kName;              // 0x10
    uint32_t m_uiArraySize;             // 0x18
    uint32_t m_uiArrayGrowBy;           // 0x1c
    void* m_pkInterpArray;              // 0x20
    void* m_pkIDTagArray;               // 0x28
    float m_fSeqWeight;                 // 0x30
    NiTextKeyExtraData* m_spTextKeys;                 // 0x38
    uint32_t m_eCycleType;              // 0x40
    float m_fFrequency;                 // 0x44
    float m_fBeginKeyTime;              // 0x48
    float m_fEndKeyTime;                // 0x4c
    float m_fLastTime;                  // 0x50
    float m_fWeightedLastTime;          // 0x54
    float m_fLastScaledTime;            // 0x58
    NiControllerManager* m_pkOwner;     // 0x60
    AnimState m_eState;                 // 0x68
    float m_fOffset;                    // 0x6c
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiControllerSequence> >); the element is the pointer the NiPointer holds
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                 // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// src: PC_PDB_2019 (NiTPrimitiveSet<NiControllerSequence *>)
template <class T>
class NiTPrimitiveSet {
public:
    unsigned int GetSize() const { return m_uiUsed; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                 // 0x00
    unsigned int m_uiAlloced;   // 0x08
    unsigned int m_uiUsed;      // 0x0c
};

// src: PC_PDB_2019 (NiTimeController)
class NiTimeController : public NiObject {
public:
    enum {
        ACTIVE_MASK = 0x0008
    };

    void SetActive(bool bActive)
    {
        if (bActive) {
            m_usFlags |= ACTIVE_MASK;
        } else {
            m_usFlags &= ~ACTIVE_MASK;
        }
    }

    unsigned short m_usFlags;   // 0x10
    uint16_t unk12;
    uint32_t m_fFrequency;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkTarget;
    uint64_t m_spNext_m_pObject;
};

// src: PC_PDB_2019 (NiControllerManager)
class NiControllerManager : public NiTimeController {
public:
    // src: PC_PDB_2019 0x14042a760
    void DeactivateAll(float fEaseOutTime)
    {
        for (unsigned int ui = 0; ui < m_kActiveSequences.GetSize(); ui++) {
            m_kActiveSequences.GetAt(ui)->Deactivate(fEaseOutTime, false);
        }
    }

    NiTObjectArray<NiControllerSequence*> m_kSequenceArray;     // 0x48
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;  // 0x60
};

// src: PC_PDB_2019 (LOADED_REF_DATA)
struct LOADED_REF_DATA {
    uint64_t HandleList_pHead;
    NiAVObject* data3D;   // 0x08  src: modding community
};


class TESObjectREFR;

// The reference whose 3D is being loaded on this thread, and that 3D (TESObjectREFR::pBackgroundLoadingRef and
// TESObjectREFR::pBackgroundLoading3D in the PDB, thread-local; the symbol map names neither).
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;

// src: RTTI (TESObjectREFR: TESForm, BSHandleRefObject, ...); only the first two bases are modelled
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 0x140405e50
    virtual NiAVObject* Get3D() const
    {
        NiAVObject* p3D = 0;
        if (this == TESObjectREFR_pBackgroundLoadingRef) {
            p3D = TESObjectREFR_pBackgroundLoading3D;
        } else if (pLoadedData) {
            p3D = pLoadedData->data3D;
        }
        return p3D;
    }

    bool SetSequencePosition(NiControllerManager* apManager, const char* apSequence, float afPosition);

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    TESObjectCELL* pParentCell;              // 0xb8
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    LOADED_REF_DATA* pLoadedData;   // 0xf0

};

// src: PC_PDB_2019 0x1403f2c70
bool TESObjectREFR::SetSequencePosition(NiControllerManager* apManager, const char* apSequence, float afPosition)
{
    // The game inlines the 3D lookup here, so the call names the class.
    NiAVObject* p3D = TESObjectREFR::Get3D();
    if (!apManager || !p3D) {
        return false;
    }

    unsigned int uiSize = apManager->m_kSequenceArray.GetSize();
    for (unsigned int ui = 0; ui < uiSize; ui++) {
        NiControllerSequence* pSequence = apManager->m_kSequenceArray.GetAt(ui);
        if (pSequence && !strcmp(pSequence->GetName().QString(), apSequence)) {
            apManager->DeactivateAll(0.0f);
            apManager->SetActive(true);
            if (pSequence->GetState() == NiControllerSequence::INACTIVE) {
                pSequence->Activate(0, false, 1.0f, 0.0f, 0, false);
            }

            // Clamp the time to the sequence's key range; before the start the offset is left unknown.
            float fOffset = afPosition;
            if (afPosition < pSequence->m_fBeginKeyTime) {
                fOffset = -FLT_MAX;
                afPosition = pSequence->m_fBeginKeyTime;
            } else if (afPosition > pSequence->m_fEndKeyTime) {
                fOffset = pSequence->m_fEndKeyTime;
                afPosition = pSequence->m_fEndKeyTime;
            }
            pSequence->m_fOffset = fOffset;

            bhkNPCollisionObject::ResetSim(p3D, true);
            NiUpdateData UpdateData = { afPosition, 0, 1, 0, 0 };
            p3D->Update(UpdateData);
            pSequence->Deactivate(0.0f, false);
            apManager->SetActive(false);
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESObjectREFR_SetSequencePosition

// @f4 0x1403f2e80  shared/tesforms/world/TESObjectREFR.cpp:4126

extern float fCellAppTime; // the default scale

// src: reasoned (an entry with a name at 0x10 and a count at 0x68)
struct NiControllerSequence
{
    uint8_t  unk00[0x10];
    uint8_t  name[0x58]; // 0x10
    uint32_t m_eState;      // 0x68
};

// src: reasoned
struct NiControllerManager
{
    bool HasEntries() const { uint8_t f = flags >> 3; return f & 1; }

    uint8_t           unk00[0x10];
    volatile uint8_t  flags;      // 0x10
    uint8_t           unk11[0x3F];
    NiControllerSequence** m_kSequenceArray_m_pBase;    // 0x50
    uint8_t           unk58[2];
    uint16_t          m_kSequenceArray_m_usSize; // 0x5A
};

const char* BSFixedString_QString(void* name);
uint32_t    BGSSaveGameBuffer_StartVariableSizedValue(void* writer);
void        BGSSaveGameBuffer_SaveString(void* writer, const char* name, void* unk);
void        SequenceSaveGame(NiControllerSequence* entry, void* writer, float scale);
void        BGSSaveGameBuffer_SaveVariableSizedValue_2(void* writer, uint32_t count, uint32_t start);

// Writes every used entry of the form (scaled; -1 means the default scale), then closes the list with the count.
void TESObjectREFR::SaveControllerManager(NiControllerManager* form, BGSSaveGameBuffer* writer, float scale)
{
    if (scale == -1.0f)
        scale = fCellAppTime;
    uint32_t written = 0;
    uint32_t start = BGSSaveGameBuffer_StartVariableSizedValue(writer);
    if (form && form->HasEntries())
    {
        for (uint32_t i = 0; i < form->m_kSequenceArray_m_usSize; ++i)
        {
            NiControllerSequence* entry = form->m_kSequenceArray_m_pBase[i];
            if (entry && entry->m_eState)
            {
                BGSSaveGameBuffer_SaveString(writer, BSFixedString_QString(entry->name), NULL);
                SequenceSaveGame(entry, writer, scale);
                ++written;
            }
        }
    }
    BGSSaveGameBuffer_SaveVariableSizedValue_2(writer, written, start);
}


// @f4 0x1403f7b20  shared/tesforms/world/TESObjectREFR.cpp:15871
namespace ns_TESObjectREFR_UpdateInDialogue {
class BGSScene;
class BSAudio;
class BSAudioManager;
class BSSoundHandle;
class DialogueItem;
class DialogueResponse;
class ExtraDataList;
class ExtraSayToTopicInfo;
class MenuTopicManager;
class PlayerCamera;
class PlayerCharacter;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;
extern class ExtraSayToTopicInfo *
ExtraDataList_GetSayToExtra(ExtraDataList const *self) throw();
extern class DialogueItem *ExtraDataList_GetExtraSayToTopicDialogueItem(ExtraDataList *self) throw();
extern class BSAudio &BSAudioManager_QInstance() throw();
extern float BSAudioManager_GetListenerDistance(BSAudioManager const *self,
                           class NiPoint3 const &arEmitterPosition) throw();
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *self, class BSSoundHandle &arHandle,
                          class BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags,
                          void *apData) throw();
extern void BSSoundHandle_SetObjectToFollow(BSSoundHandle *self, class NiAVObject *apObj) throw();
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self,
                          class NiPoint3 const &arPos) throw();
extern bool BSSoundHandle_Play(BSSoundHandle *self) throw();
extern class BGSSoundOutput *TESTopicInfo_GetSoundOutputModel(TESTopicInfo const *self) throw();
extern char const *BSFixedString_QString(BSFixedString const *self) throw();
extern void TESObjectREFR_SpeakSoundHelper(TESObjectREFR *self, char const *apSoundFile,
                          class BSSoundHandle &arSoundHand,
                          class BGSSoundOutput *apOutputType,
                          class TESTopic *apTopic) throw();
extern bool DialogueItem_NextResponse(DialogueItem *self) throw();
extern class DialogueResponse *DialogueItem_GetCurrentResponse(DialogueItem const *self) throw();
extern bool DialogueItem_QOnLastResponse(DialogueItem const *self) throw();
extern void MenuTopicManager_SetCanSkip(MenuTopicManager *self, bool abSkip) throw();
extern void PlayerCharacter_StartDialogueRotation(PlayerCharacter *self, class TESObjectREFR *apRef,
                          bool abForce) throw();
extern void MenuTopicManager_StartCamera(MenuTopicManager *self) throw();
extern bool TESObjectREFR_Util_ExistInSameSpace(class TESObjectREFR const *apRef1,
                          class TESObjectREFR const *apRef2,
                          bool abSameIfSameLandData) throw();
extern bool PlayerCamera_QCameraEquals(PlayerCamera const *self,
                          unsigned int auiState) throw();
extern void MenuTopicManager_UpdateOutofDialogueMenuTimer(MenuTopicManager *self) throw();
extern void BGSScene_SetPlayerWalkAway(BGSScene *self, bool abFlag) throw();
extern bool MenuTopicManager_Initialize(MenuTopicManager *self,
                          class TESObjectREFR *apSpeaker, bool abForceGreet,
                          class TESTopicInfo *apGreetingInfo,
                          bool abSkipSpeakGreeting) throw();
extern void DialogueMenuUtils_CloseMenu() throw();
extern void MenuTopicManager_SetOutofDialogueMenuTimer(MenuTopicManager *self, float afTime) throw();
extern void MenuTopicManager_SpeakerShutMenu(MenuTopicManager *self, class TESObjectREFR *apRef,
                          class BGSScene *apCurrentScene,
                          bool abShutMenu) throw();

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  float w;
};
static inline float SquaredLength(__m128 point) {
  __m128 sq = _mm_mul_ps(point, point);
  __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
  sq = _mm_add_ss(sq, yz);
  yz = _mm_shuffle_ps(yz, yz, 0x55);
  sq = _mm_add_ss(sq, yz);
  return _mm_cvtss_f32(_mm_shuffle_ps(sq, sq, 0));
}
class BSAudioManager {
public:
  char controls[0x20c];
  unsigned uiStateFlags;
  bool TestFlag(unsigned b) const { return (uiStateFlags >> b) & 1; }
};
class BSAudio : public BSAudioManager {};
struct SoundFormBase {
  char form[32];
};
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() : iSoundID(-1), bAssumeSuccess(false), eState(0) {}
};
class DialogueResponse {
public:
  void *cText, *pAnimFaceArchType;
  unsigned short uiPercent;
  BSFixedString strVoice;
  void *pSpeakerIdle, *pListenIdle;
  BGSSoundDescriptorForm *pVoiceSound;
};
struct TOPIC_INFO_DATA {
  unsigned short otherFlags : 6, disallowSkip : 1, spare : 9;
};
class TESTopicInfo {
public:
  char form[0x44];
  TOPIC_INFO_DATA m_Data;
  bool DisallowsSkipping() const { return m_Data.disallowSkip; }
};
class DialogueItem {
public:
  char lResponses[24];
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
  void *pQuest, *pSpeaker;
  unsigned CurrentResponse;
  bool bEndResponse, bCanSkip;
};
class ExtraSayToTopicInfo {
public:
  char header[24];
  TESTopic *pTopic;
  DialogueItem *pItem;
  BGSDialogueBranch* pExclusiveBranch;
  BSSoundHandle SoundHandle;
  void *pSoundOutput, *pCategory;
  float fVoiceTimer, fVoiceLengthTotal;
  bool bVoicePaused, bVoiceDone;
};
class BGSScene {
public:
  char form[0x28];
  unsigned m_uFlags;
  char scene[0x84];
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  bool OwnFlag(unsigned b) const { return (uiFlags >> b) & 1; }
  bool AllowWalkAway(unsigned b) const {
    return pTemplateScene ? pTemplateScene->OwnFlag(b) : OwnFlag(b);
  }
  bool TestFlag(unsigned b) const { return (m_uFlags >> b) & 1; }
};
class MenuTopicManager {
public:
  char state[0x2c];
  float fNotInMenuTimer;
  float timers[3];
  NiPoint3 CenterPoint;
  unsigned uiNumRefsInScene;
  bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV,
      bLeaveMenuOpen, bShowhelpbutton;
};
class TESObjectREFR;
struct LOADED_REF_DATA {
  void *HandleList;
  NiAVObject *m_spData3D;
};
// An 8-byte primary base keeps the aligned transform at its original offset.
struct ReferenceBase { virtual void ReservedSlot00(); };
class BGSInventoryList;
class TESObjectREFR : public ReferenceBase {
public:
  virtual void ReservedSlot00();
  virtual void ReservedSlot01();
  virtual void ReservedSlot02();
  virtual void ReservedSlot03();
  virtual void ReservedSlot04();
  virtual void ReservedSlot05();
  virtual void ReservedSlot06();
  virtual void ReservedSlot07();
  virtual void ReservedSlot08();
  virtual void ReservedSlot09();
  virtual void ReservedSlot0A();
  virtual void ReservedSlot0B();
  virtual void ReservedSlot0C();
  virtual void ReservedSlot0D();
  virtual void ReservedSlot0E();
  virtual void ReservedSlot0F();
  virtual void ReservedSlot10();
  virtual void ReservedSlot11();
  virtual void ReservedSlot12();
  virtual void ReservedSlot13();
  virtual void ReservedSlot14();
  virtual void ReservedSlot15();
  virtual void ReservedSlot16();
  virtual void ReservedSlot17();
  virtual void ReservedSlot18();
  virtual void ReservedSlot19();
  virtual void ReservedSlot1A();
  virtual void ReservedSlot1B();
  virtual void ReservedSlot1C();
  virtual void ReservedSlot1D();
  virtual void ReservedSlot1E();
  virtual void ReservedSlot1F();
  virtual void ReservedSlot20();
  virtual void ReservedSlot21();
  virtual void ReservedSlot22();
  virtual void ReservedSlot23();
  virtual void ReservedSlot24();
  virtual void ReservedSlot25();
  virtual void ReservedSlot26();
  virtual void ReservedSlot27();
  virtual void ReservedSlot28();
  virtual void ReservedSlot29();
  virtual void ReservedSlot2A();
  virtual void ReservedSlot2B();
  virtual void ReservedSlot2C();
  virtual void ReservedSlot2D();
  virtual void ReservedSlot2E();
  virtual void ReservedSlot2F();
  virtual void ReservedSlot30();
  virtual void ReservedSlot31();
  virtual void ReservedSlot32();
  virtual void ReservedSlot33();
  virtual void ReservedSlot34();
  virtual void ReservedSlot35();
  virtual void ReservedSlot36();
  virtual void ReservedSlot37();
  virtual void ReservedSlot38();
  virtual void ReservedSlot39();
  virtual void ReservedSlot3A();
  virtual void ReservedSlot3B();
  virtual void ReservedSlot3C();
  virtual void ReservedSlot3D();
  virtual void ReservedSlot3E();
  virtual void ReservedSlot3F();
  virtual void ReservedSlot40();
  virtual void ReservedSlot41();
  virtual void ReservedSlot42();
  virtual void ReservedSlot43();
  virtual void ReservedSlot44();
  virtual void ReservedSlot45();
  virtual void ReservedSlot46();
  virtual void ReservedSlot47();
  virtual void ReservedSlot48();
  virtual void ReservedSlot49();
  virtual void ReservedSlot4A();
  virtual void ReservedSlot4B();
  virtual void ReservedSlot4C();
  virtual void ReservedSlot4D();
  virtual bool IsTalking();
  virtual void ReservedSlot4F();
  virtual void ReservedSlot50();
  virtual void UpdateSoundCallBack(bool);
  virtual void ReservedSlot52();
  virtual void ReservedSlot53();
  virtual void ReservedSlot54();
  virtual void ReservedSlot55();
  virtual void ReservedSlot56();
  virtual void ReservedSlot57();
  virtual void ReservedSlot58();
  virtual void ReservedSlot59();
  virtual void ReservedSlot5A();
  virtual void ReservedSlot5B();
  virtual BGSScene *GetCurrentScene();
  virtual void ReservedSlot5D();
  virtual bool UpdateInDialogue(DialogueResponse *apResponse, bool) throw();
  virtual void ReservedSlot5F();
  virtual void ReservedSlot60();
  virtual void StopCurrentDialogue(bool);
  char form[8];
  unsigned flags;
  bool TestFlag(unsigned b) const { return (flags >> b) & 1; }
  char referenceState[0xbc];
  NiPoint3A location;
  char transform[16];
  LOADED_REF_DATA *pLoadedData;
  BGSInventoryList* pInventoryList;
  ExtraDataList *spExtraList;
};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter *pPlayer_2;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern float fAIInDialogueModeSlowDownPlayerDistance_uValue_str, fAIInDialogueCameraPlayerDistanceExit_uValue_str, fAIInDialogueModeWithPlayerDistance_uValue_str, fGameOutofDialogueCameraMenuTimer_uValue_str,
    fGameOutofDialogueMenuTimer_uValue_str;
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject *TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned value) : saved(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContext() { etMemContextS = saved; }
};
struct __declspec(align(16)) PackedPoint {
  float x, y, z, w;
  PackedPoint() {}
  __m128 packed() const { return _mm_load_ps(&x); }
};

static __forceinline float SqrDistance(PackedPoint &d, NiPoint3 a,
                                       const NiPoint3A &b) {
  d.x = a.x - b.x;
  d.y = a.y - b.y;
  d.z = a.z - b.z;
  return SquaredLength(d.packed());
}

// src: PC_PDB_2019 0x1403f7b20
bool TESObjectREFR::UpdateInDialogue(DialogueResponse *apResponse,
                                     bool) throw() {
  MemoryContext context(114);
  ExtraSayToTopicInfo *extra = ExtraDataList_GetSayToExtra(spExtraList);
  bool played = false;
  DialogueItem *item = ExtraDataList_GetExtraSayToTopicDialogueItem(spExtraList);
  if (apResponse) {
    if (apResponse->pVoiceSound) {
      NiAVObject *object = 0;
      if (this == TESObjectREFR_pBackgroundLoadingRef)
        object = TESObjectREFR_pBackgroundLoading3D;
      else if (pLoadedData)
        object = pLoadedData->m_spData3D;
      float dist = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), location);
      BSSoundHandle soundHand;
      BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), soundHand,
                    *apResponse->pVoiceSound,
                    dist, 16, 0);
      if (object)
        BSSoundHandle_SetObjectToFollow(&soundHand, object);
      else
        BSSoundHandle_SetPosition(&soundHand, location);
      BSSoundHandle_Play(&soundHand);
    }
    BSSoundHandle phan;
    StopCurrentDialogue(false);
    BGSSoundOutput *output = 0;
    TESTopic *topic;
    if (item) {
      if (item->pInfo)
        output = TESTopicInfo_GetSoundOutputModel(item->pInfo);
      topic = item->pTopic;
    } else
      topic = 0;
    TESObjectREFR_SpeakSoundHelper(this, BSFixedString_QString(&apResponse->strVoice), phan, output,
                  topic);
    extra = ExtraDataList_GetSayToExtra(spExtraList);
    played = true;
    if (extra) {
      DialogueItem_NextResponse(extra->pItem);
      extra->bVoiceDone = false;
      extra->fVoiceTimer = -1.0f;
      extra->SoundHandle = phan;
    }
  } else
    UpdateSoundCallBack(true);
  float fraction = 0.8f;
  bool defaultPercent = true;
  if (item && DialogueItem_GetCurrentResponse(item)) {
    unsigned short percent = DialogueItem_GetCurrentResponse(item)->uiPercent;
    if (percent) {
      fraction = percent * 0.01f;
      defaultPercent = false;
    }
  }
  if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen && !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bCanSkip &&
      (BSAudioManager_QInstance().TestFlag(5) ||
       ((!item || !item->pInfo->DisallowsSkipping()) &&
        ((item && item->bCanSkip) || !extra ||
         (extra->fVoiceTimer <= 0.0f &&
          (!IsTalking() || (extra->fVoiceTimer > 0.0f &&
                            extra->fVoiceTimer <
                                extra->fVoiceLengthTotal -
                                    extra->fVoiceLengthTotal * fraction)))))) &&
      (!item || !defaultPercent || item->bCanSkip || DialogueItem_QOnLastResponse(item))) {
    MenuTopicManager_SetCanSkip(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, true);
    if (item)
      item->bCanSkip = true;
    PlayerCharacter_StartDialogueRotation(pPlayer_2, 0, false);
    MenuTopicManager_StartCamera(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
  }
  PlayerCharacter *player = pPlayer_2;
  float square = FLT_MAX;
  if (player && !player->TestFlag(11) && !player->TestFlag(5) &&
      TESObjectREFR_Util_ExistInSameSpace(this, player, true))
    square = SquaredLength(
        _mm_sub_ps(_mm_load_ps(&player->location.x), _mm_load_ps(&location.x)));
  if (square < fAIInDialogueModeSlowDownPlayerDistance_uValue_str * fAIInDialogueModeSlowDownPlayerDistance_uValue_str &&
      !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12))
    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuSlow = true;
  else
    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuSlow = false;
  float limit =
      PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12) ? fAIInDialogueCameraPlayerDistanceExit_uValue_str : fAIInDialogueModeWithPlayerDistance_uValue_str;
  PackedPoint delta;
  if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fNotInMenuTimer > 0.0f && GetCurrentScene()) {
    if (!GetCurrentScene()->AllowWalkAway(6))
      MenuTopicManager_UpdateOutofDialogueMenuTimer(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fNotInMenuTimer <= 0.0f)
      BGSScene_SetPlayerWalkAway(GetCurrentScene(), true);
    else if (SqrDistance(delta, BSTSingletonSDMBase_pinstanceS_MenuTopicManager->CenterPoint,
                         pPlayer_2->location) <= limit * limit) {
      MenuTopicManager_Initialize(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, this, false, 0, false);
      BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bShowhelpbutton = true;
    }
  }
  if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bShutMenu && GetCurrentScene()) {
    if (!GetCurrentScene()->TestFlag(9) &&
        SqrDistance(delta, BSTSingletonSDMBase_pinstanceS_MenuTopicManager->CenterPoint,
                    pPlayer_2->location) > limit * limit) {
      if (!GetCurrentScene()->AllowWalkAway(6))
        BGSScene_SetPlayerWalkAway(GetCurrentScene(), true);
      else if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->fNotInMenuTimer <= 0.0f) {
        DialogueMenuUtils_CloseMenu();
        MenuTopicManager_SetOutofDialogueMenuTimer(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12)
                                         ? fGameOutofDialogueCameraMenuTimer_uValue_str
                                         : fGameOutofDialogueMenuTimer_uValue_str);
      }
    }
  } else {
    MenuTopicManager *manager = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
    MenuTopicManager_SpeakerShutMenu(manager, this, pPlayer_2->GetCurrentScene(), true);
  }
  return played;
}
}   // namespace ns_TESObjectREFR_UpdateInDialogue

// @f4 0x1403f8480  shared/tesforms/world/TESObjectREFR.cpp:14232
namespace ns_TESObjectREFR_PauseCurrentDialogue {

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);


bool BSSoundHandle_IsValid(BSSoundHandle* handle);
void BSSoundHandle_Pause(BSSoundHandle* handle);

// Extra data of a reference saying a topic.
struct ExtraSayToTopicInfo
{
    uint8_t pad00[0x30];
    BSSoundHandle sound;  // 0x30
    uint8_t pad38[0x10];
    float timer;        // 0x48
    uint8_t pad4c[4];
    bool stopped;       // 0x50
};

class TESObjectREFR
{
public:
    void PauseCurrentDialogue();

    uint8_t pad00[0x100];
    ExtraDataList* extraList;  // 0x100
};

// Stops the topic the reference is saying, if any: halts its sound when it is playing or its timer is running.
void TESObjectREFR::PauseCurrentDialogue()
{
    ExtraSayToTopicInfo* info = (ExtraSayToTopicInfo*)GetSayToTopicInfoExtraData(extraList);
    if (info)
    {
        BSSoundHandle handle = info->sound;
        if (BSSoundHandle_IsValid(&handle) || info->timer > 0.0f)
            BSSoundHandle_Pause(&handle);
        info->stopped = true;
    }
}
}   // namespace ns_TESObjectREFR_PauseCurrentDialogue

// @f4 0x1403f84e0  shared/tesforms/world/TESObjectREFR.cpp:14245
namespace ns_TESObjectREFR_ResumeCurrentDialogue {


BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);

// A handle to the topic's sound.
struct SoundHandle
{
    bool BSSoundHandle_IsValid(); // whether it is playing
    void BSSoundHandle_Play(); // stops it

    uint64_t value;
};

// src: RTTI
class ExtraSayToTopicInfo : public BSExtraData
{
public:
    uint8_t  unk18[0x18];
    uint64_t sound;    // 0x30
    uint8_t  unk38[0x10];
    float    duration; // 0x48
    uint32_t fVoiceLengthTotal;
    bool     active;   // 0x50
};

struct TESObjectREFR
{
    void TESObjectREFR_ResumeCurrentDialogue();

    uint8_t        unk000[0x100];
    ExtraDataList* spExtraList; // 0x100
};

// Stops the topic's sound when it is playing or has time left, and marks the topic inactive.
void TESObjectREFR::TESObjectREFR_ResumeCurrentDialogue()
{
    ExtraSayToTopicInfo* info = static_cast<ExtraSayToTopicInfo*>(GetSayToTopicInfoExtraData(spExtraList));
    if (info)
    {
        SoundHandle handle;
        handle.value = info->sound;
        if (handle.BSSoundHandle_IsValid() || info->duration > 0.0f)
        {
            handle.BSSoundHandle_Play();
        }
        info->active = false;
    }
}
}   // namespace ns_TESObjectREFR_ResumeCurrentDialogue

// @f4 0x1403f85b0  shared/tesforms/world/TESObjectREFR.cpp:6063
namespace ns_TESObjectREFR_SetScale {
class NiAVObject;
class TESObjectREFR;
class TESForm;

class NiUpdateData
{
public:
    NiUpdateData(float afTime = 0.0f, uint32_t auiFlags = 0) throw()
        : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    uint32_t uiFlags;
    uint32_t uiRenderObjects;
    uint32_t uiFadeNodeDepth;
};

extern float TESObjectREFR_GetScale(TESObjectREFR const* self) throw();                  // TESObjectREFR::GetScale
extern void NiAVObject_UpdateSelected(NiAVObject* self, NiUpdateData& arData) throw();     // NiAVObject::UpdateSelected
extern void NiAVObject_Update(NiAVObject* self, NiUpdateData& arData) throw();     // NiAVObject::Update

class NiAVObject
{
public:
    void* vfptr;
    char pad08[0x64];
    float fLocalScale;   // 0x6c
};

class TESForm
{
public:
    struct Methods
    {
        void* formMethods[80];
        bool (*IsBoundObject)(const TESForm*) throw();
    } *methods;
    char pad08[0x12];
    unsigned char cFormType;   // 0x1a
};

extern TESForm* pWaterCurrentMarker;
extern TESForm* pCellWaterCurrentMarker;
extern TESObjectREFR* pPlayer_2;   // player

class TESObjectREFR
{
public:
    struct Methods
    {
        void* refMethods[13];
        void (*AddChange)(TESObjectREFR*, uint32_t) throw();
        void* moreMethods[125];
        NiAVObject* (*GetCurrent3D)(TESObjectREFR*, bool) throw();   // 0x458
        NiAVObject* (*Get3D)(TESObjectREFR*) throw();                // 0x460
        void* actorMethods[148];
        void (*UpdateScale)(TESObjectREFR*) throw();                 // 0x908
    } *methods;
    char pad08[0x12];
    unsigned char cFormType;   // 0x1a
    char pad1b[0xe0 - 0x1b];
    TESForm* objectReference;  // 0xe0
    char pade8[0x108 - 0xe8];
    uint16_t usRefScale;       // 0x108

    void SetScale(float afNewscale);
};

// src: PC_PDB_2019 0x1403f85b0
void TESObjectREFR::SetScale(float afNewscale)
{
    if (!objectReference || !objectReference->methods->IsBoundObject(objectReference) || objectReference->cFormType == 9 ||
        objectReference == pWaterCurrentMarker || objectReference == pCellWaterCurrentMarker)
    {
        float fScale = afNewscale * 100.0f;
        int iScale = (int)fScale;
        uint16_t usScale = (uint16_t)iScale + (fScale - (float)iScale >= 0.5f);
        if (usScale > 1000)
            usScale = 1000;
        else if (usScale < 1)
            usScale = 1;
        bool bChanged = usScale != usRefScale;
        if (bChanged)
            methods->AddChange(this, 0x10);
        usRefScale = usScale;
        float fNewScale = TESObjectREFR_GetScale(this);
        NiAVObject* p3D;
        if (this == pPlayer_2)
        {
            NiAVObject* p1st3D = pPlayer_2->methods->GetCurrent3D(pPlayer_2, true);
            if (p1st3D)
            {
                p1st3D->fLocalScale = fabsf(fNewScale);
                NiUpdateData UpdateData(0.0f, 2);
                NiAVObject_UpdateSelected(p1st3D, UpdateData);
            }
            p3D = pPlayer_2->methods->GetCurrent3D(pPlayer_2, false);
        }
        else
            p3D = methods->Get3D(this);
        if (p3D)
        {
            p3D->fLocalScale = fabsf(fNewScale);
            if (bChanged)
            {
                TESObjectREFR* pActor = cFormType == 0x41 ? this : 0;
                if (pActor)
                    pActor->methods->UpdateScale(pActor);
                else
                {
                    NiUpdateData UpdateData1;
                    NiAVObject_Update(p3D, UpdateData1);
                }
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_SetScale

// @f4 0x1403f87c0  shared/tesforms/world/TESObjectREFR.cpp:10029
namespace ns_TESObjectREFR_SetStartingPosition {
struct PlayerCharacter;
struct TESBoundObject;
struct TESObjectCELL;
struct TESWorldSpace;

// Current extra-data type being authored on this thread (.tls + 0x9C0).
extern "C" __declspec(thread) int etMemContextS;

// Player character pointer.
extern PlayerCharacter* pPlayer_2;

// NiPoint3::ZERO, one float per component.
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;


// src: PDB 1.10.155
struct PlayerCharacter
{
    unsigned char pad_0000[0xCC8];
    BGSLocation* currentLocation;  // 0xCC8
};

// src: PDB 1.10.155
struct TESObjectCELL
{
    unsigned char pad_0000[0x40];
    unsigned short sCellFlags;         // 0x40
    unsigned char pad_0042[0x86];
    TESWorldSpace* pWorldSpace;        // 0xC8
};

// src: PDB 1.10.155: TESObjectREFR, with the vtable slots this file needs.
// An 8-byte primary base keeps the aligned transform at its original offset.
struct ReferenceBase { virtual void slot000(); };
class __declspec(novtable) TESObjectREFR : public ReferenceBase
{
public:
    virtual void slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void slot005();
    virtual void slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void slot050();
    virtual void slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void slot076();
    virtual void slot077();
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
    virtual void GetCurrentScene();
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
    virtual void SetStartingPosition(const NiPoint3& aposition);  // slot 107 (0x358)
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
    virtual void slot139();
    virtual void slot140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void slot161();
    virtual void slot162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void slot179();
    virtual void slot180();
    virtual void slot181();
    virtual void slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;  // slot 190 (0x5F0)

    unsigned char pad_0008[0xC];
    unsigned int iFormID;           // 0x14
    unsigned char pad_0018[0xA0];
    TESObjectCELL* pParentCell;     // 0xB8
    OBJ_REFR data;                  // 0xC0
    unsigned char pad_00F0[0x10];
    ExtraDataList* spExtraList;     // 0x100
};

// ExtraDataList::GetLocation  // src: PDB 1.10.155
BGSLocation* ExtraDataList_GetLocation(ExtraDataList* apList);
// ExtraDataList::SetStartingLocation  // src: PDB 1.10.155
const NiPoint3* ExtraDataList_SetStartingLocation(ExtraDataList* apList, TESObjectREFR* apObject, const NiPoint3* arNewLocation,
                              const NiPoint3* arNewAngle, BGSLocation* apLocation);
// TESObjectCELL::GetLocation  // src: PDB 1.10.155
BGSLocation* TESObjectCELL_GetLocation(TESObjectCELL* apCell);
// TESWorldSpace::GetLocationForWorldCoord  // src: PDB 1.10.155
BGSLocation* TESWorldSpace_GetLocationForWorldCoord(TESWorldSpace* apWorldSpace, const NiPoint3* aCoord);

// Saves the thread-local extra-data type on construction; the caller restores it when done.
struct StartLocationScope
{
    int saved;
    StartLocationScope() : saved(etMemContextS) { etMemContextS = 0x64; }
};

// TESObjectREFR::SetStartingPosition  // src: PC_PDB_2019 0x1403f87c0
void TESObjectREFR::SetStartingPosition(const NiPoint3& aposition)
{
    StartLocationScope scope;

    const NiPoint3* pLocation = &aposition;
    if (NiPoint3_ZERO == aposition.x && NiPoint3_ZERO_y == aposition.y && NiPoint3_ZERO_z == aposition.z)
    {
        pLocation = &data.Location;
    }

    BGSLocation* apLocation;
    if (iFormID == 0x14)
    {
        apLocation = pPlayer_2->currentLocation;
    }
    else if (pParentCell != nullptr)
    {
        apLocation = TESObjectCELL_GetLocation(pParentCell);
    }
    else
    {
        TESObjectCELL* pCell = GetSaveParentCell();
        if (pCell != nullptr && (pCell->sCellFlags & 1) == 0 && pCell->pWorldSpace != nullptr)
        {
            apLocation = TESWorldSpace_GetLocationForWorldCoord(pCell->pWorldSpace, &data.Location);
        }
        else
        {
            apLocation = ExtraDataList_GetLocation(spExtraList);
        }
    }

    ExtraDataList_SetStartingLocation(spExtraList, this, pLocation, &data.Angle, apLocation);

    etMemContextS = scope.saved;
}
}   // namespace ns_TESObjectREFR_SetStartingPosition

// @f4 0x140400470  shared/tesforms/world/TESObjectREFR.cpp:19779
namespace ns_TESObjectREFR_GetWeightInContainer {
// Stand-ins for the engine types this function touches.  src: PC_PDB_2019 0x140400470
class BGSInventoryList;

class BGSInventoryList {
public:
    class InventoryWeightFunctor {
    public:
        virtual void Visit(const void* item) = 0;
    };

    float GetWeight(InventoryWeightFunctor& functor) const;

    char pad[0x70];
    float cachedWeight;
};

class TESBoundObject;
class TESObjectREFR {
public:
    char pad0[0x1a];
    unsigned char formType;
    char pad1[0xc4];
    TESBoundObject* baseForm;
    char pad2[0x10];
    BGSInventoryList* pInventoryList;
    char pad3[0x10];

    float GetWeightInContainer();
    float GetCarryWeight();
};

class Actor : public TESObjectREFR {
public:
    static void InventoryWeightModified(Actor* actor, float first, float weight);
    char pad[0xd80 - 0x110];
    void* contained;
};

class TESContainer {
public:
    float GetContainerWeight() const;
};

struct CalcContainerWeight {
    void* vptr;
    char w0, w1, w2, w3;
    TESObjectREFR* pRef;
    TESBoundObject* pExtra;
    char tail[0x10];
};

extern "C" {
extern Actor* pPlayer_2;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern float BGSInventoryList_fPreviousPlayerInventoryWeight;
extern float BGSInventoryList_CACHED_WEIGHT_DIRTY;
extern char CalcContainerWeight_vftable;
void* TESForm_GetFormComponent_2(void* form, unsigned int code);
}

// src: PC_PDB_2019 0x140400470
float TESObjectREFR::GetWeightInContainer()
{
    if (pInventoryList)
    {
        bool needsUpdate = BGSInventoryList_CACHED_WEIGHT_DIRTY == pInventoryList->cachedWeight;
        CalcContainerWeight functor;
        functor.w0 = functor.w1 = functor.w2 = functor.w3 = 0;
        functor.pRef = this;
        functor.vptr = &CalcContainerWeight_vftable;
        functor.pExtra = nullptr;
        float calcContainerWeight = pInventoryList->GetWeight(*(BGSInventoryList::InventoryWeightFunctor*)&functor);
        Actor* actor = formType == 0x41 ? (Actor*)this : nullptr;
        if (actor)
        {
            if (actor == TESObjectREFR_pPlayerRefr)
            {
                TESObjectREFR* extra = (TESObjectREFR*)pPlayer_2->contained;
                if (extra)
                    calcContainerWeight += extra->GetWeightInContainer();
            }
            if (needsUpdate)
                Actor::InventoryWeightModified(actor, BGSInventoryList_fPreviousPlayerInventoryWeight, calcContainerWeight);
            if (actor != TESObjectREFR_pPlayerRefr)
            {
                float carry = actor->GetCarryWeight();
                if (calcContainerWeight > carry)
                    return carry;
            }
        }
        return calcContainerWeight;
    }
    else
    {
        void* form = baseForm;
        if (form)
        {
            TESContainer* container = (TESContainer*)TESForm_GetFormComponent_2(form, 0x544e4343);
            if (container)
                return container->GetContainerWeight();
        }
        return 0.0f;
    }
}
}   // namespace ns_TESObjectREFR_GetWeightInContainer

// @f4 0x140400830  shared/tesforms/world/TESObjectREFR.cpp:22697
namespace ns_TESObjectREFR_ModBaseActorValue {
struct ActorValueInfo;
struct ActorValueEventSource;

struct ActorValueChangeEvent
{
    const ActorValueInfo* value;
    TESObjectREFR* reference;
};

struct ReferenceDispatch
{
    void (*formCallbacks[13])();
    void (*addChange)(TESObjectREFR*, uint32_t);
};


struct ReferenceActorValueOwner
{
    TESObjectREFR* Reference()
    {
        return reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(this) - 0x58);
    }

    ActorValueEventSource* Events()
    {
        return reinterpret_cast<ActorValueEventSource*>(reinterpret_cast<uint8_t*>(this) + 8);
    }

    void TESObjectREFR_ModBaseActorValue(const ActorValueInfo& value, float delta);
};

ActorValueStorage* CreateActorValueStorage(TESObjectREFR* reference);
float ActorValueStorage_GetBaseActorValue(ActorValueStorage* storage, const ActorValueInfo* value);
void ActorValueStorage_SetBaseActorValue(ActorValueStorage* storage, const ActorValueInfo* value, float amount);
void TESObjectREFR_CheckActorValueStorage(TESObjectREFR* reference, const ActorValueInfo* value);
void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(ActorValueEventSource* source, const ActorValueChangeEvent* event);

void ReferenceActorValueOwner::TESObjectREFR_ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta)
{
    if (afDelta != 0.0f)
    {
        TESObjectREFR* reference = Reference();
        ActorValueStorage* storage = CreateActorValueStorage(reference);
        const float amount = ActorValueStorage_GetBaseActorValue(storage, &arInfo);
        ActorValueStorage_SetBaseActorValue(storage, &arInfo, amount + afDelta);
        TESObjectREFR_CheckActorValueStorage(reference, &arInfo);
        reference->AddChange(0x80000000u);

        const ActorValueChangeEvent event = { &arInfo, reference };
        BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(Events(), &event);
    }
}
}   // namespace ns_TESObjectREFR_ModBaseActorValue

// @f4 0x1404008e0  shared/tesforms/world/TESObjectREFR.cpp:22721
namespace ns_TESObjectREFR_ModActorValue {
struct TESObjectREFR;
struct ActorValueInfo;
struct ActorValueModifiers;
struct ActorValueEventSource;


struct ReferenceInterfaces
{
    const void* handleVtable;
    uint32_t handleReferences;
    const void* inactiveGraphEventVtable;
    const void* animationEventVtable;
    const void* inventoryEventVtable;
    const void* animationGraphManagerVtable;
    const void* keywordFormVtable;
};

struct ActorValueOwner
{
    const void* vtable;
    const void* eventSourceVtable;

    void TESObjectREFR_ModActorValue(int32_t modifier, ActorValueInfo* valueInfo, float delta);
};

struct TESObjectREFR
{
    TESForm form;
    ReferenceInterfaces interfaces;
    ActorValueOwner actorValueOwner;
};

struct ActorValueInfo : TESForm
{
    const void* fullNameVtable;
    const void* fullName;
    const void* descriptionVtable;
    uint64_t descriptionFileData;
    uint64_t descriptionTextData;
    std::function<void(Actor*, ActorValueInfo&, float, float, Actor*)> changeCallback;
    const char* editorName;
    uint64_t editorData;
    ActorValueInfo* dependentValues[15];
    std::function<float(ActorValueOwner*, ActorValueInfo&)> deriveValue;
    uint64_t reserved110;
    uint64_t reserved118;
    uint64_t reserved120;
    uint64_t reserved128;
    uint64_t reserved130;
    uint64_t reserved138;
    uint64_t reserved140;
    uint64_t reserved148;
    uint64_t reserved150;
    uint64_t reserved158;
    uint64_t strAbbreviation_StringData_pData;
    uint32_t iOldActorValue;
    uint32_t flags;
};

struct ActorValueChangedEvent
{
    ActorValueInfo* valueInfo;
    TESObjectREFR* reference;
};

ActorValueModifiers* CreateActorValueStorage(TESObjectREFR* reference);
float* ActorValueStorage_AddModifiers(ActorValueModifiers* modifiers, ActorValueInfo* valueInfo);
void TESObjectREFR_CheckActorValueStorage(TESObjectREFR* reference, ActorValueInfo* valueInfo);
void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(ActorValueEventSource* eventSource, const ActorValueChangedEvent* event);

inline float NormalizeModifier(int32_t modifier, const ActorValueInfo* valueInfo, float value)
{
    const int32_t damageModifier = 2;
    if (modifier == damageModifier)
    {
        const bool damageIsPositive =
            (static_cast<uint8_t>(valueInfo->flags >> 26) & uint8_t(1)) == uint8_t(1);
        if (damageIsPositive)
        {
            if (!(value >= 0.0f))
            {
                return 0.0f;
            }
        }
        else if (value > 0.0f)
        {
            return 0.0f;
        }
    }
    if (value != 0.0f && !(fabsf(value) > 0.0001f))
    {
        return 0.0f;
    }
    return value;
}

void ActorValueOwner::TESObjectREFR_ModActorValue(int32_t aeModifier, ActorValueInfo* arInfo, float afDelta)
{
    if (afDelta != 0.0f)
    {
        TESObjectREFR* reference = reinterpret_cast<TESObjectREFR*>(
            reinterpret_cast<char*>(this) - offsetof(TESObjectREFR, actorValueOwner));
        float* modifiers = ActorValueStorage_AddModifiers(CreateActorValueStorage(reference), arInfo);
        if (modifiers)
        {
            afDelta += modifiers[aeModifier];
            afDelta = NormalizeModifier(aeModifier, arInfo, afDelta);
            modifiers[aeModifier] = afDelta;
            TESObjectREFR_CheckActorValueStorage(reference, arInfo);
        }
        const uint32_t changeActorValues = 0x80000000u;
        reference->form.AddChange(changeActorValues);
        const ActorValueChangedEvent event = {arInfo, reference};
        BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(reinterpret_cast<ActorValueEventSource*>(&eventSourceVtable),
                      &event);
    }
}
}   // namespace ns_TESObjectREFR_ModActorValue

// @f4 0x140401df0  shared/tesforms/world/TESObjectREFR.cpp:12231
namespace ns_TESObjectREFR_GetLookingAtLocation {

// A NiPoint3 padded to 16 bytes for SIMD math.
__declspec(align(16)) class NiPoint3A
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3A(__m128 aVector) { _mm_store_ps(&x, aVector); }

    NiPoint3A operator+(const NiPoint3A& arPoint) const { return NiPoint3A(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x))); }
    operator NiPoint3() const { return NiPoint3(x, y, z); }

    float x;
    float y;
    float z;
    float w;
};

class NiAVObject
{
public:
    uint8_t ucObjectData[0xa0];
    NiPoint3 kWorldTranslate;
    float fWorldScale;
    NiPoint3 kPreviousWorldTranslate;
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryShapes, bool abDepthFirst);
};

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
};

extern BSFixedString FixedStrings_strLookAtNode;
extern const NiPoint3 NiPoint3_ZERO;

// An 8-byte primary base keeps the aligned transform at its original offset.
struct ReferenceBase { virtual void VirtualSlot000(); };
class TESObjectREFR : public ReferenceBase
{
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual NiPoint3 GetLookingAtLocation() const;

    uint8_t ucFormAndReferenceData[0xb8];
    OBJ_REFR data;
};

// src: PC_PDB_2019 0x140401df0
NiPoint3 TESObjectREFR::GetLookingAtLocation() const
{
    if (Get3D())
    {
        NiAVObject* pLookingAt = BSUtilities::GetObjectByName(Get3D(), FixedStrings_strLookAtNode, true, true);
        if (pLookingAt)
            return pLookingAt->kWorldTranslate;
    }
    if (Get3D() && Get3D()->kPreviousWorldTranslate != NiPoint3_ZERO)
        return Get3D()->kPreviousWorldTranslate;
    return data.Location + NiPoint3A((GetBoundMin() + GetBoundMax()) * 0.5f);
}
}   // namespace ns_TESObjectREFR_GetLookingAtLocation

// @f4 0x14040b230  shared/tesforms/world/TESObjectREFR.cpp:16559
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_GetSplineGenerationParams {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float fBendableSplineSagPct_uValue_str;


struct GenerationParams {
    NiPoint3 kStart;            // 0x00
    NiPoint3 kEnd;              // 0x0C
    float fThickness;           // 0x18
    uint8_t pad1C[0x08];        // 0x1C
    float fSlack;               // 0x24
    float fFlexibility;     // 0x28
    float fWindFlexibility;     // 0x2C
    bool bEndDetached;             // 0x30
    float fNumTiles;           // 0x34
    NiColor kColor;             // 0x38
    uint16_t usNumSlices;        // 0x44
};

class ExtraDataList {
public:
    bool GetBendableSplineInfo(float* apThickness, float* apSlack, NiPoint3* apHalfExtent, bool* apDetached) const;
};

class TESBoundObject {
public:
    uint8_t pad00[0x1A];
    uint8_t ucFormType;         // 0x1A
    uint8_t pad1B[0x68 - 0x1B];
    float fTilesPerLength;      // 0x68
    uint16_t usNumTiles;        // 0x6C
    uint8_t ucFlags;            // 0x6E
    uint8_t pad6F;              // 0x6F
    NiColor kDefaultColor;      // 0x70
    float fWindFlexibility;     // 0x7C
    float fWindSensibility;     // 0x80
};

class TESObjectREFR {
public:
    void GetSplineGenerationParams(GenerationParams& arParams) const;

    uint8_t pad00[0xE0];
    TESBoundObject* pObjectReference; // 0xE0
    uint8_t padE8[0x100 - 0xE8];
    ExtraDataList* pExtraList;        // 0x100
};

void TESObjectREFR::GetSplineGenerationParams(GenerationParams& arParams) const {
    if (!pObjectReference || pObjectReference->ucFormType != 0x35) {
        return;
    }
    TESBoundObject* pBase = pObjectReference;

    NiPoint3 halfExtents;
    float fLength = 0.0f;
    pExtraList->GetBendableSplineInfo(&arParams.fThickness, &arParams.fSlack, &halfExtents, &arParams.bEndDetached);

    if ((pBase->ucFlags & 1) > 0) {
        float fHalfLen = halfExtents.Length() * 2.0f;
        if (fHalfLen > 0.0f) {
            float fA = (fBendableSplineSagPct_uValue_str * fHalfLen * arParams.fSlack) / (fHalfLen * fHalfLen);
            for (float fX = 0.0f; fX <= fHalfLen; fX += 0.1f) {
                float fY0 = fA * fX * fX;
                float fNextX = fX + 0.1f;
                float fY1 = fA * fNextX * fNextX;
                float fDY = fY1 - fY0;
                fLength += sqrtf(fDY * fDY + 0.1f * 0.1f);
            }
        }
        fLength *= 2.0f;
    }

    arParams.kColor = pBase->kDefaultColor;
    arParams.fNumTiles = ((pBase->ucFlags & 1) != 0) ? (fLength * pBase->fTilesPerLength) : pBase->fTilesPerLength;
    arParams.usNumSlices = pBase->usNumTiles;
    arParams.fFlexibility = pBase->fWindSensibility;
    arParams.fWindFlexibility = pBase->fWindFlexibility;
    arParams.kStart = -halfExtents;
    arParams.kEnd = halfExtents;
}
}   // namespace ns_TESObjectREFR_GetSplineGenerationParams
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14040bd70  shared/tesforms/world/TESObjectREFR.cpp:11726
namespace ns_TESObjectREFR_SetAngleOnReference {
// src: PC_PDB_2019 0x14040bd70
// TESObjectREFR::SetAngleOnReference (Shared/TESForms/World/TESObjectREFR.cpp): sets the reference's rotation and
// marks the change for the save game.


// src: PC_PDB_2019 (OBJ_REFR: the reference's angle, then its location)
struct OBJ_REFR
{
    NiPoint3 angle;   // 00
};

// src: PC_PDB_2019 (LOADED_REF_DATA)
struct LOADED_REF_DATA
{
    char unk00[0x20];
    uint16_t usFlags;   // 20

    bool GetAngleChanged() const { return (usFlags & 0x10) != 0; }
    void SetAngleChanged() { usFlags |= 0x10; }
};

enum FormType
{
    kACHR = 0x41
};

extern float DEG_360_TESObjectREFR;   // 2 pi


// src: RTTI / CommonLibF4 (TESForm vtable: slot 13 AddChange)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual bool AddChange(uint32_t auiChangeFlags);

    char unk08[0x1a - 0x08];
    uint8_t formType;   // 1a
};

class TESObjectREFR : public TESForm
{
public:
    enum
    {
        kChange_Move = 2
    };

    void EnsureStartingPosition();
    void SetAngleOnReference(const NiPoint3& arPoint);

    char unk20[0xc0 - 0x20];
    OBJ_REFR data;                   // c0
    char unkcc[0xf0 - 0xcc];
    LOADED_REF_DATA* pLoadedData;    // f0
};

void TESObjectREFR::SetAngleOnReference(const NiPoint3& arPoint)
{
    if (data.angle != arPoint)
    {
        EnsureStartingPosition();
        data.angle = arPoint;
        Actor* pActor = formType == kACHR ? reinterpret_cast<Actor*>(this) : 0;
        if (pActor)
        {
            float fZ = fmodf(data.angle.z, DEG_360_TESObjectREFR);
            if (fZ < 0.0f)
                fZ += DEG_360_TESObjectREFR;
            data.angle.z = fZ;
        }
        if (!pLoadedData)
        {
            AddChange(kChange_Move);
        }
        else if (!pLoadedData->GetAngleChanged())
        {
            if (AddChange(kChange_Move))
                pLoadedData->SetAngleChanged();
        }
    }
}
}   // namespace ns_TESObjectREFR_SetAngleOnReference

// @f4 0x14040be70  shared/tesforms/world/TESObjectREFR.cpp:11742
namespace ns_TESObjectREFR_SetAngleOnReferenceX {
struct LOADED_REF_DATA {
    uint8_t pad00[0x20];
    uint16_t iFlags;
};

struct TESObjectREFR;

struct TESObjectREFRVtblAngle {
    uint8_t pad00[0x68];
    bool (*SetModelState)(TESObjectREFR* ref, int state);
};

struct TESObjectREFR {
    TESObjectREFRVtblAngle* vtbl;
    uint8_t pad08[0xb8];
    float angleX;
    uint8_t padc4[0x2c];
    LOADED_REF_DATA* pLoadedData;

    void SetAngleOnReferenceX(float afx);
};

void TESObjectREFR_EnsureStartingPosition(TESObjectREFR* ref);

// src: PC_PDB_2019 0x14040be70
void TESObjectREFR::SetAngleOnReferenceX(float afx)
{
    if (afx == angleX) {
        return;
    }

    TESObjectREFR_EnsureStartingPosition(this);

    LOADED_REF_DATA* loadedData = pLoadedData;
    angleX = afx;

    if (!loadedData) {
        vtbl->SetModelState(this, 2);
        return;
    }

    uint8_t flag = (uint8_t)(loadedData->iFlags >> 4);
    if ((flag & 1) != 0) {
        return;
    }

    if (!vtbl->SetModelState(this, 2)) {
        return;
    }

    pLoadedData->iFlags |= 0x10;
}
}   // namespace ns_TESObjectREFR_SetAngleOnReferenceX

// @f4 0x14040bf00  shared/tesforms/world/TESObjectREFR.cpp:11753
namespace ns_TESObjectREFR_SetAngleOnReferenceY {
// Sets a float property (+0xc4) when it changes: runs TESObjectREFR_EnsureStartingPosition first, then requests update 2 through virtual
// slot 13; with loaded data (+0xf0) the request is made only once, recorded in its flag bit 4. Real names unknown.

struct LOADED_REF_DATA
{
    bool IsUpdatePending() const { return updatePending; }

    char unk00[0x20];
    uint16_t unkFlags : 4;        // 20
    uint16_t updatePending : 1;
};

class TESObjectREFR
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual bool RequestUpdate(uint32_t kind);   // slot 13

    void TESObjectREFR_EnsureStartingPosition();
    void TESObjectREFR_SetAngleOnReferenceY(float value);

    char unk08[0xc4 - 0x08];
    float data_Angle_y;                 // c4
    char unkc8[0xf0 - 0xc8];
    LOADED_REF_DATA* loaded; // f0
};

void TESObjectREFR::TESObjectREFR_SetAngleOnReferenceY(float afy)
{
    if (afy != data_Angle_y) {
        TESObjectREFR_EnsureStartingPosition();
        data_Angle_y = afy;
        if (!loaded) {
            RequestUpdate(2);
        } else if (!loaded->IsUpdatePending()) {
            if (RequestUpdate(2))
                loaded->updatePending = 1;
        }
    }
}
}   // namespace ns_TESObjectREFR_SetAngleOnReferenceY

// @f4 0x14040bf90  shared/tesforms/world/TESObjectREFR.cpp:11764
namespace ns_TESObjectREFR_SetAngleOnReferenceZ {
// addr: 0x14040bf90
// src: public symbol name, PC_PDB_2019 0x14040bf90

extern const float DEG_360_TESObjectREFR;

struct LOADED_REF_DATA
{
    bool IsFlag4() const { return ((iFlags >> 4) & 1) != 0; }

    uint8_t pad00[0x20];
    uint16_t iFlags;
};

struct TESObjectREFR;
void TESObjectREFR_EnsureStartingPosition(TESObjectREFR* self);

struct TESObjectREFR
{
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual bool AddChange(int axis);

    uint8_t pad08[0x1a - 0x08];
    uint8_t formType;
    uint8_t pad1b[0xc8 - 0x1b];
    float angleZ;
    uint8_t padcc[0xf0 - 0xcc];
    LOADED_REF_DATA* pLoadedData;

    void TESObjectREFR_SetAngleOnReferenceZ(float afz);
};

void TESObjectREFR::TESObjectREFR_SetAngleOnReferenceZ(float afz)
{
    if (afz != angleZ)
    {
        TESObjectREFR_EnsureStartingPosition(this);
        TESObjectREFR* actor = formType == 0x41 ? this : 0;
        angleZ = afz;
        if (actor)
        {
            float value = fmodf(afz, DEG_360_TESObjectREFR);
            if (!(value >= 0.0f))
                value += DEG_360_TESObjectREFR;
            angleZ = value;
        }
        if (!pLoadedData)
        {
            AddChange(2);
            return;
        }
        if (!pLoadedData->IsFlag4() && AddChange(2))
        {
            pLoadedData->iFlags |= 0x10;
        }
    }
}
}   // namespace ns_TESObjectREFR_SetAngleOnReferenceZ

// @f4 0x14040c060  shared/tesforms/world/TESObjectREFR.cpp:11782
namespace ns_TESObjectREFR_SetLocationOnReference {
class TESObjectREFR;
class TESWorldSpace;
extern bool TESWorldSpace_IsFixedRef(TESObjectREFR *apRef);
extern void TESWorldSpace_RemoveFromPersistentRefData(TESWorldSpace *self, TESObjectREFR *apRef);
extern void TESObjectREFR_EnsureStartingPosition(TESObjectREFR *self);
extern void TESWorldSpace_AddToPersistentRefData(TESWorldSpace *self, TESObjectREFR *apRef);


struct TESObjectCELL {
    unsigned char components[0x40];
    unsigned char cellFlags;
    unsigned char cellData[0x87];
    TESWorldSpace* worldSpace;
};
struct LOADED_REF_DATA {
    unsigned char loadedObjects[0x20];
    unsigned short flags;
};
struct OBJ_REFR {
    unsigned char rotation[16];
    NiPoint3 location;
    unsigned char boundAndBase[20];
};
struct ReferenceMethods {
    void* formMethods[13];
    bool (*AddChange)(TESObjectREFR*, unsigned);
    void* referenceMethods[176];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR*);
};
class TESFileArray;
class TESObjectREFR {
    ReferenceMethods* methods;
    TESFileArray* sourceFiles;
    unsigned formFlags;
    unsigned char formAndEventData[164];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    TESWorldSpace* GetWorldSpace() {
        TESWorldSpace* world = 0;
        TESObjectCELL* cell = pParentCell;
        if (!cell) cell = methods->GetSaveParentCell(this);
        if (cell) world = (cell->cellFlags & 1) ? 0 : cell->worldSpace;
        return world;
    }
public:
    void SetLocationOnReference(const NiPoint3& arPoint);
};

// src: PC_PDB_2019 0x14040c060
void TESObjectREFR::SetLocationOnReference(const NiPoint3& arPoint)
{
    TESWorldSpace* pworld = 0;
    if ((static_cast<unsigned char>(formFlags >> 10) & 1) && TESWorldSpace_IsFixedRef(this) && (pworld = GetWorldSpace()) != 0) {
        TESWorldSpace_RemoveFromPersistentRefData(pworld, this);
    }
    if (data.location != arPoint) {
        TESObjectREFR_EnsureStartingPosition(this);
        data.location = arPoint;
        if (!pLoadedData) {
            methods->AddChange(this, 2);
        } else if (!(static_cast<unsigned char>(pLoadedData->flags >> 4) & 1)) {
            if (methods->AddChange(this, 2)) pLoadedData->flags |= 0x10;
        }
    }
    if (pworld) TESWorldSpace_AddToPersistentRefData(pworld, this);
}
}   // namespace ns_TESObjectREFR_SetLocationOnReference

// @f4 0x14040cf00  shared/tesforms/world/TESObjectREFR.cpp:10326
namespace ns_TESObjectREFR_CalculateWouldDoFavor {
class Actor;
class TESObjectREFR;
class TESNPC;
class ActorValueInfo;

enum COMMAND_REFUSAL_TYPE { AllowCommand, RefuseCommand };
class ActorValue {
public:
    char precedingValues[0x80];
    ActorValueInfo* pCARRY_WEIGHT;
    char attributes[0xd0];
    ActorValueInfo* pMORALITY;
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};
enum DIALOGUE_TYPE { CommandDialogue = 4 };
enum DIALOGUE_SUBTYPE { RefuseAction = 20 };
enum COMMAND_TYPE : int;
enum FIGHT_REACTION : int;
class AIProcess {
public:
    bool ProcessGreet(Actor*, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR*, BGSDialogueBranch*, bool, bool, bool, bool);
    void SetPCapLineFired(bool);
    COMMAND_TYPE QCommandType();
};
class TESBoundObject {
public:
    struct VTable {
        void* precedingMethods[97];
        COMMAND_REFUSAL_TYPE (*CalculateDoFavor)(TESBoundObject*, Actor*, bool, TESObjectREFR*, float);
    };
    const VTable* methods;
};
class TESObjectREFR : public TESForm {
public:
    char handleAndEventSinks[0x30];
    IKeywordFormBase keywords;
    ActorValueOwner actorValues;
    char referenceState[0x80];
    TESBoundObject* pObjectReference;
    char loadedState[0x18];
    ExtraDataList* spExtraList;
    bool IsAnOwner(const Actor*, bool, bool) const;
    bool HasQuestObject() const;
    float GetWeightInContainer();
    COMMAND_REFUSAL_TYPE CalculateWouldDoFavor(Actor*);
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x300 - 0x108];
    AIProcess* pCurrentProcess;
    char processState[0x43c - 0x308];
    unsigned uiFlags;
    bool TestFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
    bool IsInCombatWithActor(Actor*) const;
    bool GetShouldAttackActor(Actor*, char);
    FIGHT_REACTION GetFactionFightReaction(Actor*);
    TESNPC* GetNPC() const;
};
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL : int;
    static RELATIONSHIP_LEVEL GetRelationshipLevel(const TESNPC*, const TESNPC*);
};
extern Actor* pPlayer_2;
extern BGSKeyword* DogmeatKeyword_pForm;

// src: PC_PDB_2019 0x14040cf00
COMMAND_REFUSAL_TYPE TESObjectREFR::CalculateWouldDoFavor(Actor* apActor) {
    COMMAND_REFUSAL_TYPE result = AllowCommand;
    bool ownedByOther = !IsAnOwner(apActor, true, false);
    if (ownedByOther && IsAnOwner(pPlayer_2, true, false))
        ownedByOther = false;
    const ActorValueInfo& moralityValue = *BSTSingletonImplicit<ActorValue>::QInstance().pMORALITY;
    float morality = apActor->actorValues.GetActorValue(moralityValue);
    Actor* target = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
    if (target) {
        if (target->TestFlag(1) || target == apActor || apActor->IsInCombatWithActor(target) ||
            target->GetShouldAttackActor(pPlayer_2, -1))
            goto done;
        int reaction = apActor->GetFactionFightReaction(target);
        if (reaction > 1) {
            apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseAction, pPlayer_2, 0, false, false, true, false);
            result = RefuseCommand;
            apActor->pCurrentProcess->SetPCapLineFired(false);
            goto checkCarry;
        } else if (morality == 1.0f) {
            int relationship = BGSRelationship::GetRelationshipLevel(apActor->GetNPC(), target->GetNPC());
            if (reaction == 1 || relationship > 4)
                morality = 0.0f;
        }
    } else if (spExtraList->HasQuestObjectAlias() || HasQuestObject()) {
        result = RefuseCommand;
        goto done;
    }
    result = pObjectReference->methods->CalculateDoFavor(pObjectReference, apActor, ownedByOther, this, morality);
checkCarry:
    if (result && target && target->pCurrentProcess && target->pCurrentProcess->QCommandType() == 6) {
        BGSKeyword* keyword = DogmeatKeyword_pForm;
        if (!keyword) goto done;
        TBO_InstanceData* instance = spExtraList->GetInstanceData();
        if (keywords.HasKeyword(keyword, instance)) goto done;
        const ActorValueInfo& carryWeight = *BSTSingletonImplicit<ActorValue>::QInstance().pCARRY_WEIGHT;
        float capacity = target->actorValues.GetActorValue(carryWeight);
        result = target->GetWeightInContainer() >= capacity ? AllowCommand : result;
    }
done:
    return result;
}
}   // namespace ns_TESObjectREFR_CalculateWouldDoFavor

// @f4 0x14040e9e0  shared/tesforms/world/TESObjectREFR.cpp:11028
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_GetDistant3DDataFromFile {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class TESFile
{
  public:
    bool NextChunk();
};
class TESBoundObject : public TESForm
{
};
extern unsigned TESFile_GetTESForm(TESFile*);
// The chunk selector compares the full 32-bit chunk ID.
extern int TESFile_GetTESChunk(TESFile*);
extern bool TESFile_GetChunkData_uint(TESFile*, void*, unsigned);
extern TESForm* TESForm_GetFormByNumericID(unsigned);
struct ReferenceTransform
{
    NiPoint3 position;
    NiPoint3 rotation;
};
struct DISTANT_3D_REF_DATA
{
    TESBoundObject* pBaseObj;
    NiPoint3 PosNorm;
    float fScaleColor;
    NiPoint3 Rotation;
};
static inline float PackNormal(float component)
{
    float value = (component + 1.0f) * 0.5f;
    return value < 0.97f ? value : 0.97f;
}
// TESObjectREFR::GetDistant3DDataFromFile is static. Its two arguments arrive without an object pointer.
// src: PC_PDB_2019 0x14040e9e0
bool GetDistant3DDataFromFile(TESFile* apFile, DISTANT_3D_REF_DATA* apData)
{
    if (!apData || !apFile || TESFile_GetTESForm(apFile) != 64)
        return false;

    float fscale = 1.0f;
    NiPoint3 landnormal(0.0f, 0.0f, 0.97f);
    memset(apData, 0, sizeof(*apData));
    ReferenceTransform refposrot;
    memset(static_cast<void*>(&refposrot), 0, sizeof(refposrot));

    while (int chunk = TESFile_GetTESChunk(apFile))
    {
        if (chunk == 'ATAD')
        {
            TESFile_GetChunkData_uint(apFile, &refposrot, sizeof(refposrot));
            break;
        }
        switch (chunk)
        {
        case 'EMAN': {
            unsigned irefID = 0;
            TESFile_GetChunkData_uint(apFile, &irefID, sizeof(irefID));
            apData->pBaseObj = static_cast<TESBoundObject*>(TESForm_GetFormByNumericID(irefID));
            break;
        }
        case 'DOLX':
            TESFile_GetChunkData_uint(apFile, &landnormal, sizeof(landnormal));
            break;
        case 'LCSX':
            TESFile_GetChunkData_uint(apFile, &fscale, sizeof(fscale));
            break;
        }
        if (!apFile->NextChunk())
            break;
    }

    if (apData->pBaseObj)
    {
        landnormal.x = PackNormal(landnormal.x);
        landnormal.y = PackNormal(landnormal.y);
        landnormal.z = PackNormal(landnormal.z);
        apData->PosNorm = NiPoint3(static_cast<float>(static_cast<int>(refposrot.position.x)),
                                   static_cast<float>(static_cast<int>(refposrot.position.y)),
                                   static_cast<float>(static_cast<int>(refposrot.position.z))) +
                          landnormal;
        apData->fScaleColor = floorf(fscale * 100.0f) + 0.97f;
        apData->Rotation = refposrot.rotation;
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectREFR_GetDistant3DDataFromFile
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14040f560  shared/tesforms/world/TESObjectREFR.cpp:9679
namespace ns_TESObjectREFR_GetDistanceFromPoint {
extern "C" float sqrtf(float);

struct Object {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8;
    uint64_t unkC0; uint64_t unkC8;
    Vector3 position;   // +0xd0

    float Distance(const Vector3& p) const;
};

// src: reasoned name - distance from a point to this object's position
float Object::Distance(const Vector3& aPt) const {
    Vector3 diff = { aPt.x - position.x, aPt.y - position.y, aPt.z - position.z };
    return sqrtf(diff.y * diff.y + diff.x * diff.x + diff.z * diff.z);
}
}   // namespace ns_TESObjectREFR_GetDistanceFromPoint

// @f4 0x14040f620  shared/tesforms/world/TESObjectREFR.cpp:9749
namespace ns_TESObjectREFR_GetDistanceFromReference {
struct WorldPoint
{
    float x;
    float y;
    float z;
};

struct TESObjectREFR
{
    static const size_t formFlagsOffset = 0x10;
    static const size_t positionOffset = 0xd0;

    uint32_t FormFlags() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + formFlagsOffset);
    }

    const WorldPoint& Position() const
    {
        return *reinterpret_cast<const WorldPoint*>(reinterpret_cast<const char*>(this) + positionOffset);
    }

    float TESObjectREFR_GetDistanceFromReference(const TESObjectREFR* target, bool allowDisabled, bool ignoreSpace) const;
};

bool TESObjectREFR_Util_ExistInSameSpace(const TESObjectREFR* source, const TESObjectREFR* target, bool allowExterior);

float TESObjectREFR::TESObjectREFR_GetDistanceFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace) const
{
    float distance = FLT_MAX;
    if (apRef)
    {
        const uint32_t flags = apRef->FormFlags();
        const bool disabled = (static_cast<uint8_t>(flags >> 11) & 1) != 0;
        if ((!disabled || abDisabled) && !(static_cast<uint8_t>(flags >> 5) & 1) &&
            (abSameSpace || TESObjectREFR_Util_ExistInSameSpace(this, apRef, true)))
        {
            const WorldPoint displacement = {
                apRef->Position().x - Position().x,
                apRef->Position().y - Position().y,
                apRef->Position().z - Position().z
            };
            const float ySquared = displacement.y * displacement.y;
            const float zSquared = displacement.z * displacement.z;
            const float xSquared = displacement.x * displacement.x;
            distance = sqrtf(xSquared + ySquared + zSquared);
        }
    }
    return distance;
}
}   // namespace ns_TESObjectREFR_GetDistanceFromReference

// @f4 0x14040f9c0  shared/tesforms/world/TESObjectREFR.cpp:13111
#pragma push_macro("VPAD16")
#pragma push_macro("VPAD4")
namespace ns_TESObjectREFR_TransChangeCallback {


__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
};

struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};

class NiMatrix3 {
public:
    NiPoint4 row[3];
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            const NiPoint4& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
    bool ToEulerAnglesXYZ(float& rfXAngle, float& rfYAngle, float& rfZAngle) const throw();
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound {
    NiPoint3 center;
    union {
        float radius;
        int radiusAsInt;
    };
};

struct NiUpdateData {
    float fTime;
    NiCamera* pCamera;
    uint32_t uiFlags;
    uint32_t uiRenderObjects;
    uint32_t uiFadeNodeDepth;

    NiUpdateData(float afTime, uint32_t auiFlags)
        : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};


template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* apObject) throw() : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) throw() : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class NiAVObject : public NiRefObject {
public:
    const char* name;
    NiTimeController* controller;
    NiExtraDataContainer* extraData;
    NiAVObject* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;

    void Update(NiUpdateData& arData) throw();
};
class NiNode : public NiAVObject {};

class bhkNPCollisionObjectBase : public NiRefObject {
public:
    NiAVObject* pSceneObject;
};


class TESObjectCELL {
public:
    char pad00[0x40];
    uint16_t cellFlags;

    bool IsInterior() const { return (cellFlags & 1) != 0; }

    NiNode* GetChildNode(int aeIndex) const throw();
    TESObjectLAND* GetLand() throw();
    int GetHideLand(const NiPoint3A& arPos) const throw();
    void GetCOCPlacementInfo(NiPoint3& aOutPos, NiPoint3& aOutRot, bool abAllowCellLoad) throw();
    NiNode* DynamicNode() const throw();
};

class TESWorldSpace;

class TES {
public:
    char pad00[0x58];
    TESObjectCELL* pInteriorCell;

    TESWorldSpace* GetWorldSpace() const throw();
};

class TESDataHandler {
public:
    TESObjectCELL* GetCellFromWorldCoord(float afX, float afY, TESWorldSpace* apWorldSpace, bool abCreateCell) throw();
};


struct LOADED_REF_DATA {
    char pad00[0x20];
    uint16_t usFlags;

    bool TestFlag(uint32_t bit) const { return (usFlags >> bit) & 1; }
};

class TESBoundObject {
public:
    char pad00[0x1a];
    uint8_t cFormType;
};

#define VPAD4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
#define VPAD16(n) VPAD4(n##a) VPAD4(n##b) VPAD4(n##c) VPAD4(n##d)

class TESObjectREFR {
public:
    VPAD4(v00) VPAD4(v04) VPAD4(v08)
    virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t aiChange);                 // 068
    virtual void RemoveChange();
    virtual void FindInFileFast();
    VPAD16(v10) VPAD16(v20) VPAD16(v30) VPAD16(v40) VPAD16(v50)
    VPAD4(v60) VPAD4(v64)
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual NiPoint3 GetLookingAtLocation() const;             // 350
    virtual void SetPosition(const NiPoint3& arPos);           // 358
    VPAD16(v6c) VPAD16(v7c)
    virtual NiAVObject* Get3D() const;                         // 460

    uint32_t pad08[2];
    uint32_t iFormFlags;                                       // 10
    uint32_t iFormID;
    uint8_t pad18[2];
    uint8_t cFormType;                                         // 1a
    BSHandleRefObject handleRef;                               // 20
    char pad30[0x88];
    TESObjectCELL* pParentCell;                                // b8
    NiPoint3 angle;                                            // c0
    float padCC;
    NiPoint3 location;                                         // d0
    float padDC;
    TESBoundObject* pObjectReference;                          // e0
    void* padE8;
    LOADED_REF_DATA* pLoadedData;                              // f0

    bool TestFormFlag(uint32_t bit) const { return ((iFormFlags >> bit) & 1) != 0; }
    bool TestLoadedFlag(uint32_t bit) const { return pLoadedData ? pLoadedData->TestFlag(bit) : false; }


    static void TransChangeCallback(bhkNPCollisionObjectBase* apCollision, uint32_t aiChanged);
};

class Actor : public TESObjectREFR {
public:
    char padF8[0x2d0 - 0xf8];
    uint32_t uiActorFlags;
};

static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

extern TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apAVObjectIn) throw();
extern void bhkNPCollisionObject_ResetSim(NiAVObject* apObject, bool abValue) throw();
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR* self, const NiPoint3& arPoint) throw();
extern float TESObjectREFR_GetRelevantWaterHeight(const TESObjectREFR* self) throw();
extern void TESForm_SetFireOff(TESObjectREFR* self, bool abVal) throw();
extern bool TESObjectREFR_RemoveAddonNodes(NiNode* apNode) throw();
extern void TESObjectREFR_RemoveLight(TESObjectREFR* self, bool abMagic) throw();
extern bool Workshop_IsWorkshopItem(const TESObjectREFR& arRefr) throw();
extern void Workshop_UnstackItem(TESObjectREFR& arChild) throw();
extern void TESObjectREFR_MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apInterior, TESWorldSpace* apWorld) throw();
extern void TESObjectCELL_QueueAttachChild(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest) throw();
extern void TESObjectREFR_SetAngleOnReference(TESObjectREFR* self, const NiPoint3& arPoint) throw();

extern const NiPoint3 NiPoint3_ZERO;      // NiPoint3::ZERO
extern const NiMatrix3 NiMatrix3_IDENTITY;     // NiMatrix3::IDENTITY
extern TES* tes_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSSaveLoadGame* pSaveLoadGame;

extern uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiAllocSize,
                              uint32_t auiElemSize) throw();

// The scrap-heap array allocator: heap, block and capacity.
class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

struct TransChangeEntry {
    NiPointer<bhkNPCollisionObjectBase> spCollision;
    uint32_t uiChanged;

    TransChangeEntry(const NiPointer<bhkNPCollisionObjectBase>& aspCollision, uint32_t auiChanged) throw()
        : spCollision(aspCollision), uiChanged(auiChanged) {}
};

struct TransChangeQueue {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    __forceinline void Add(const TransChangeEntry& arEntry) throw()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t uiIndex = BSTArrayBase_AddUninitialized(&base, functor, allocator.uiCapacity, sizeof(TransChangeEntry));
        TransChangeEntry* pEntry = &static_cast<TransChangeEntry*>(allocator.pData)[uiIndex];
        if (pEntry) {
            new (pEntry) TransChangeEntry(arEntry);
            pEntry->spCollision.m_pObject = arEntry.spCollision.m_pObject;
            pEntry->uiChanged = arEntry.uiChanged;
        }
    }
};

extern __declspec(thread) TransChangeQueue* DeferTransChange_pCallbackCmdA;
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;

static inline bool SetThreadAllowChanges(bool abValue)
{
    bool bOld = !(BGSSaveLoadGame_iThreadSpecificFlags & 1);
    if (!abValue)
        BGSSaveLoadGame_iThreadSpecificFlags |= 1;
    else
        BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    return bOld;
}

// src: PC_PDB_2019 0x14040f9c0
void TESObjectREFR::TransChangeCallback(bhkNPCollisionObjectBase* apCollision, uint32_t aiChanged)
{
    if (DeferTransChange_pCallbackCmdA) {
        NiPointer<bhkNPCollisionObjectBase> spCollision(apCollision);
        DeferTransChange_pCallbackCmdA->Add(TransChangeEntry(spCollision, aiChanged));
        return;
    }

    NiAVObject* pObject = apCollision->pSceneObject;
    TESObjectREFR* pRef = TESObjectREFR_FindReferenceFor3D(pObject);
    if (!pRef)
        return;
    pRef->handleRef.IncRefCount();

    if (aiChanged & 1) {
        TESObjectCELL* pCell = pRef->pParentCell;
        if (pCell) {
            const NiPoint3 newPos(pObject->world.translate);
            bool bReset = true;
            if (_finite(newPos.x) && _finite(newPos.y) && _finite(newPos.z) && !_isnan(newPos.x) &&
                !_isnan(newPos.y) && !_isnan(newPos.z)) {
                bReset = false;
                bool bFell = false;
                if (pCell->IsInterior()) {
                    NiNode* pNode = pCell->GetChildNode(::TESObjectCELL::CN_STATIC);
                    if (pNode) {
                        NiBound bound = pNode->worldBound;
                        if (bound.center != NiPoint3_ZERO &&
                            bound.center.z - pObject->world.translate.z > bound.radius) {
                            bReset = true;
                            if (bound.center.z - pRef->GetLookingAtLocation().z > bound.radius)
                                bFell = true;
                        }
                    }
                } else if (pCell->GetLand() && pCell->GetHideLand(newPos) < 2) {
                    float fMinZ = pCell->GetLand()->GetMinMaxLandHeight().x - 4096.0f;
                    if (fMinZ > pObject->world.translate.z) {
                        bReset = true;
                        if (fMinZ > pRef->GetLookingAtLocation().z)
                            bFell = true;
                    }
                }
                if (bFell) {
                    NiPoint3 safepos(NiPoint3_ZERO);
                    NiPoint3 ignore;
                    pCell->GetCOCPlacementInfo(safepos, ignore, false);
                    pRef->SetPosition(safepos);
                }
            }
            if (bReset) {
                NiAVObject* p3D = pRef->Get3D();
                if (p3D) {
                    p3D->local.translate = pRef->GetLookingAtLocation();
                    p3D->local.rotate = NiMatrix3_IDENTITY;
                    bhkNPCollisionObject_ResetSim(p3D, true);
                    NiUpdateData UpdateData(0.0f, 1);
                    p3D->Update(UpdateData);
                }
            }
        }

        NiPoint3 oldloc(pRef->location);
        NiPoint3 prevloc;
        prevloc.z = oldloc.z;
        prevloc.x = oldloc.x;
        prevloc.y = oldloc.y;
        bool bAllow = SetThreadAllowChanges(false);
        TESObjectREFR_SetLocationOnReference(pRef, pObject->world.translate);
        SetThreadAllowChanges(bAllow);

        if (pRef->TestLoadedFlag(15))
            pRef->AddChange(6);
        else
            pRef->AddChange(4);

        if (pRef->pObjectReference->cFormType == 0x22 && !pRef->TestFormFlag(7)) {
            if (pRef->location.z < TESObjectREFR_GetRelevantWaterHeight(pRef)) {
                TESForm_SetFireOff(pRef, true);
                TESObjectREFR_RemoveAddonNodes(static_cast<NiNode*>(pRef->Get3D()));
                TESObjectREFR_RemoveLight(pRef, false);
            }
        }

        if (Workshop_IsWorkshopItem(*pRef)) {
            if (fabsf(prevloc.x - pRef->location.x) >= 1.0f || fabsf(prevloc.y - pRef->location.y) >= 1.0f ||
                fabsf(prevloc.z - pRef->location.z) >= 1.0f) {
                Workshop_UnstackItem(*pRef);
            }
        }

        if (!tes_2->pInteriorCell) {
            TESWorldSpace* pWorld = tes_2->GetWorldSpace();
            Actor* pActor = AsActor(pRef);
            if (pActor)
                pActor->uiActorFlags &= ~0x2000u;
            TESObjectCELL* pNewCell = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetCellFromWorldCoord(pRef->location.x, pRef->location.y, pWorld, false);
            if (pNewCell != pCell) {
                if (!pNewCell) {
                    bool bAllowChanges = SetThreadAllowChanges(false);
                    TESObjectREFR_SetLocationOnReference(pRef, oldloc);
                    pSaveLoadGame->SetThreadAllowChanges(bAllowChanges);
                    pObject->local.translate = prevloc;
                } else {
                    TESObjectREFR_MoveRefToNewSpace(pRef, 0, pWorld);
                    if (!AsActor(pRef) && pRef->Get3D() && !pRef->TestLoadedFlag(5) && !pRef->TestLoadedFlag(13)) {
                        NiNode* pDynamic = pNewCell->DynamicNode();
                        if (pDynamic)
                            TESObjectCELL_QueueAttachChild(pRef, pDynamic, true);
                    }
                }
            }
        }
    }

    if (aiChanged & 2) {
        NiPoint3 rot;
        pObject->world.rotate.ToEulerAnglesXYZ(rot.x, rot.y, rot.z);
        bool bAllow = SetThreadAllowChanges(false);
        TESObjectREFR_SetAngleOnReference(pRef, rot);
        SetThreadAllowChanges(bAllow);
    }

    pRef->handleRef.DecRefCount();
}
}   // namespace ns_TESObjectREFR_TransChangeCallback
#pragma pop_macro("VPAD16")
#pragma pop_macro("VPAD4")

// @f4 0x140410b80  shared/tesforms/world/TESObjectREFR.cpp:15263
namespace ns_TESObjectREFR_GetRelevantWaterHeight {
extern float real_ff7fffff;
class TESObjectCELL;
extern float TESObjectCELL_GetExteriorWaterHeight(TESObjectCELL* cell);
struct LoadedWaterData { unsigned __int64 prefix[3]; float waterHeight; };
class TESObjectREFR { public:
 unsigned __int64 prefix[23]; TESObjectCELL* pParentCell;
 unsigned __int64 fieldsC0[6]; LoadedWaterData* pLoadedData;
 float GetRelevantWaterHeight() const;
};
// src: PC_PDB_2019 0x140410b80
float TESObjectREFR::GetRelevantWaterHeight() const {
 float result;
 LoadedWaterData* data = pLoadedData;
 if(data) {
  result = data->waterHeight;
  if(result != real_ff7fffff) return result;
 } else {
  result = real_ff7fffff;
 }
 TESObjectCELL* cell = pParentCell;
 if(cell) return TESObjectCELL_GetExteriorWaterHeight(cell);
 return result;
}
}   // namespace ns_TESObjectREFR_GetRelevantWaterHeight

// @f4 0x140410fc0  shared/tesforms/world/TESObjectREFR.cpp:15514
namespace ns_TESObjectREFR_UpdateMultiboundShapeTransformsRecursive {

struct __declspec(align(16)) NiRow {
  float x, y, z, w;
  NiRow &operator=(const NiRow &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
};

class NiMatrix3 {
public:
  NiRow row[3];
  NiMatrix3 &operator=(const NiMatrix3 &other) {
    for (int i = 0; i < 3; ++i) {
      const NiRow &source = other.row[i];
      row[i] = source;
    }
    return *this;
  }
};

struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};

struct NiBound {
  NiPoint3 center;
  float radius;
};

struct NiRTTI {
  const char *name;
  const NiRTTI *base;
};
extern const NiRTTI BSMultiBoundNode_ms_RTTI;
extern const NiPoint3 NiPoint3_ZERO;
class NiNode;
class NiAVObject {
public:
  struct Methods {
    void *lifetime[2];
    const NiRTTI *(*getRTTI)(NiAVObject *);
    void *constNode;
    NiNode *(*isNode)(NiAVObject *);
    void *objectMethods[46];
    void (*updateWorldBound)(NiAVObject *);
  } *methods;
  char objectState[0x68];
  NiTransform world;
  NiBound worldBound;
  bool isMultiBoundNode() {
    for (const NiRTTI *type = methods->getRTTI(this); type; type = type->base)
      if (type == &BSMultiBoundNode_ms_RTTI)
        return true;
    return false;
  }
};
class NiNode : public NiAVObject {
public:
  char nodeState[0x128 - sizeof(NiAVObject)];
  NiAVObject **children;
  unsigned short capacity, freeIndex, numObjs;
  NiAVObject *GetAt(unsigned i) const { return children[i]; }
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
};
class BSMultiBoundShape : public NiRefObject {
public:
  char shapeState[0x10];
  void setCenter(const NiPoint3 &center) {
    typedef void (*Setter)(BSMultiBoundShape *, const NiPoint3 &);
    (*reinterpret_cast<Setter **>(this))[48](this, center);
  }
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
  NiRow center;
  NiPoint3 halfExtents;
};
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool) throw();
class BSMultiBoundOBB : public BSMultiBoundAABB {
public:
  NiMatrix3 rotation;
  BSMultiBoundOBB() throw();
  static __forceinline void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 16, true);
  }
  static void operator delete(void *) throw();
};
struct BSMultiBound : NiRefObject {
  char boundState[8];
  BSMultiBoundShape *shape;
  void setShape(BSMultiBoundShape *value) {
    if (shape != value) {
      BSMultiBoundShape *old = shape;
      if (value)
        _InterlockedIncrement(&value->refCount);
      shape = value;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        old->DeleteThis();
    }
  }
};
class BSMultiBoundNode : public NiNode {
public:
  BSMultiBound *multiBound;
};
extern void NiMatrix3_ExtractAngleAndAxis(const NiMatrix3 *, float &, float &, float &,
                          float &) throw();
class TESObjectREFR {
public:
  bool UpdateMultiboundShapeTransformsRecursive(NiAVObject *apObject);
};
// src: PC_PDB_2019 0x140410fc0
bool TESObjectREFR::UpdateMultiboundShapeTransformsRecursive(
    NiAVObject *apObject) {
  bool updated = false;
  if (!apObject)
    return false;
  if (apObject->isMultiBoundNode()) {
    BSMultiBoundNode *node = static_cast<BSMultiBoundNode *>(apObject);
    float ang, x, y, z;
    NiMatrix3_ExtractAngleAndAxis(&node->world.rotate, ang, x, y, z);
    bool rotated = fabsf(ang) > 0.00001;
    BSMultiBound *bound = node->multiBound;
    BSMultiBoundShape *shape = bound->shape;
    BSMultiBoundAABB *aabb = dynamic_cast<BSMultiBoundAABB *>(shape);
    BSMultiBoundOBB *obb = dynamic_cast<BSMultiBoundOBB *>(shape);
    NiPoint3 extents = aabb  ? aabb->halfExtents
                       : obb ? obb->halfExtents
                             : NiPoint3_ZERO;
    if (rotated) {
      if (ang < 0.0f)
        ang += 6.28318548f;
      if (fabsf(ang - 1.57079637f) < 0.00001 ||
          fabsf(ang - 4.71238899f) < 0.00001f) {
        std::swap(extents.x, extents.y);
        rotated = false;
      }
      if (fabsf(ang - 6.28318548f) < 0.0001)
        rotated = false;
      if (rotated) {
        aabb = 0;
        obb = new BSMultiBoundOBB;
        obb->rotation = node->world.rotate;
        bound->setShape(obb);
        shape = obb;
      }
    }
    NiPoint3 center = node->world.translate;
    if (node->numObjs == 1) {
      NiAVObject *child = node->GetAt(0);
      if (child)
        center = child->worldBound.center;
    }
    shape->setCenter(center);
    extents.x *= node->world.scale;
    extents.y *= node->world.scale;
    extents.z *= node->world.scale;
    if (aabb)
      aabb->halfExtents = extents;
    if (obb)
      obb->halfExtents = extents;
    node->methods->updateWorldBound(node);
    updated = true;
  }
  NiNode *node = apObject->methods->isNode(apObject);
  if (node)
    for (unsigned i = 0; i < node->freeIndex; ++i)
      if (UpdateMultiboundShapeTransformsRecursive(node->GetAt(i)))
        return true;
  return updated;
}
}   // namespace ns_TESObjectREFR_UpdateMultiboundShapeTransformsRecursive

// @f4 0x1404114c0  shared/tesforms/world/TESObjectREFR.cpp:8746
namespace ns_TESObjectREFR_AttachEnchantmentVisuals {


class EffectSetting;

class MagicItem {
public:
    virtual ~MagicItem();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk_4E();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk_52();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual int GetCastingType() const;
    EffectSetting* GetAVEffect();
};

class EnchantmentItem : public MagicItem {};

class TESEnchantableForm {
public:
    static EnchantmentItem* GetFormEnchanting(TESForm* apForm, const ExtraDataList* apExtra);
};

class BGSArtObject {
public:
    char pad00[0x28];
    TESEffectShader* pEffectShader;  // +0x28
};

class EffectSetting {
public:
    char pad00[0xb0];
    TESEffectShader* pEffectShader;  // +0xb0
    char padB8[0x140 - 0xb8];
    BGSArtObject* pHitEffectArt;  // +0x140
};

class TESObjectREFR;

class ReferenceEffect {
public:
    template <class FORM, class EFFECT>
    static EFFECT* InstantiateTransientHitEffect(TESObjectREFR* apTarget, FORM* apForm, float afDuration,
                                                 TESObjectREFR* apOrigin, bool abFlip, bool abAttach,
                                                 NiAVObject* apAttach, bool abInterfaceEffect);
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_4C();
    virtual void Unk_4D();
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
    virtual void GetCurrentScene();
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
    virtual void Unk_70();
    virtual void Unk_71();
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
    virtual void Unk_8B();
    virtual NiAVObject* Get3D() const;
    void AttachEnchantmentVisuals(NiAVObject* ap3D, TESForm* apItemOverride, ExtraDataList* apExtra);

    char pad08[0xe0 - 0x08];
    TESForm* pObjectReference;  // +0xe0
    char padE8[0x100 - 0xe8];
    ExtraDataList* spExtraList;  // +0x100
};

// src: PC_PDB_2019 0x1404114c0
void TESObjectREFR::AttachEnchantmentVisuals(NiAVObject* ap3D, TESForm* apItemOverride, ExtraDataList* apExtra) {
    if (!ap3D && !Get3D())
        return;
    if (!apExtra)
        apExtra = spExtraList;
    if (!apItemOverride)
        apItemOverride = pObjectReference;
    EnchantmentItem* pEnchantment = TESEnchantableForm::GetFormEnchanting(apItemOverride, apExtra);
    if (!pEnchantment)
        return;
    if (pEnchantment->GetCastingType() &&
        spExtraList->GetCurrentCharge() == 0.0f)
        return;
    EffectSetting* pEffect = pEnchantment->GetAVEffect();
    if (!pEffect)
        return;
    TESEffectShader* pShader = pEffect->pHitEffectArt ? pEffect->pHitEffectArt->pEffectShader : pEffect->pEffectShader;
    if (!pShader)
        return;
    ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(this, pShader, -1.0f, 0, false,
                                                                                          false, ap3D, ap3D != 0);
}
}   // namespace ns_TESObjectREFR_AttachEnchantmentVisuals

// @f4 0x140412400  shared/tesforms/world/TESObjectREFR.cpp:22653
namespace ns_TESObjectREFR_CheckActorValueStorage {
// src: PC_PDB_2019 0x140412400


class ActorValueInfo {
public:
    unsigned char reserved[0x184];
    float fDefaultValue;
    unsigned char tail[0x100];
};

class ActorValueStorage {
public:
    bool GetBaseValueAt(ActorValueInfo const& arInfo, float& value) const;
    void RemoveBaseActorValue(ActorValueInfo const& arInfo);
    Modifiers const* GetModifiers(ActorValueInfo const& arInfo) const;
    void DeleteModifiers(ActorValueInfo const& arInfo);
    bool IsEmpty() const;
};

class ExtraActorValueStorage {
public:
    unsigned char reserved[0x18];
    ActorValueStorage storage;
};

class ExtraDataList {
public:
    unsigned char reserved[8];
    BaseExtraList base;
    BSReadWriteLock lock;
};

struct LockRef { BSReadWriteLock* p; };

class TESObjectREFR {
    unsigned char reserved[0x100];
    ExtraDataList* pExtraList;

    void CheckActorValueStorage(ActorValueInfo const& arInfo);
};

void TESObjectREFR::CheckActorValueStorage(ActorValueInfo const& arInfo)
{
    ExtraDataList* pList = pExtraList;
    BSExtraData* pExtra;
    {
        LockRef guard = { &pList->lock };
        guard.p->LockForRead();
        pExtra = pList->base.GetExtraData(0xc2);
        if (guard.p)
            guard.p->UnlockRead();
    }
    if (!pExtra)
        return;

    ActorValueStorage* pStorage = &reinterpret_cast<ExtraActorValueStorage*>(pExtra)->storage;
    if (!pStorage)
        return;

    float fbaseValue = 0.0f;
    if (!pStorage->GetBaseValueAt(arInfo, fbaseValue) || fbaseValue == arInfo.fDefaultValue)
        pStorage->RemoveBaseActorValue(arInfo);

    Modifiers const* pMods = pStorage->GetModifiers(arInfo);
    if (pMods && pMods->GetAllZero())
        pStorage->DeleteModifiers(arInfo);

    if (pStorage->IsEmpty()) {
        ExtraDataList* pList2 = pExtraList;
        LockRef guard2 = { &pList2->lock };
        guard2.p->LockForWrite();
        pList2->base.RemoveExtra(0xc2);
        if (guard2.p)
            guard2.p->UnlockWrite();
    }
}
}   // namespace ns_TESObjectREFR_CheckActorValueStorage

// @f4 0x140416090  shared/tesforms/world/TESObjectREFR.cpp:9935
namespace ns_TESObjectREFR_lambda_4ae5afbd_operator_call {
// <lambda_588fdbb5bb064797202acd47243c5d9e>::operator()
// src: PC_PDB_2019 0x140416090
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI NiPointLight_ms_RTTI; // RTTI the light must derive from

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

class NiLight
{
public:
    virtual void Fn00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    char pad08[0x170];
    float fValue; // +0x178
};

class NiAVObject
{
public:
    virtual void Fn00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Fn03(); virtual void Fn04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual NiLight* IsLight(); // slot 20
};

class ShadowSceneNode
{
public:
    BSLight* GetLight(NiLight* apLight);
    BSLight* AddLight(NiLight* apLight, bool abFlag);
};

struct Lambda
{
    ShadowSceneNode*& rpNode;
    BSVisit::BSVisitControl operator()(NiAVObject* apObject) const;
};

BSVisit::BSVisitControl Lambda::operator()(NiAVObject* apObject) const
{
    if (apObject)
    {
        NiLight* light = apObject->IsLight();
        if (light && !rpNode->GetLight(light))
        {
            for (const NiRTTI* rtti = light->GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
            {
                if (rtti == &NiPointLight_ms_RTTI)
                {
                    if (light->fValue == 0.0f)
                        light->fValue = 2.0f;
                    break;
                }
            }
            rpNode->AddLight(light, true);
        }
    }
    return BSVisit::kContinue;
}
}   // namespace ns_TESObjectREFR_lambda_4ae5afbd_operator_call

// @f4 0x140416a70  shared/tesforms/world/TESObjectREFR.cpp:14615
namespace ns_GetSoundForBaseObj {
enum ENUM_FORM_ID
{
	FORM_SOUN = 0x12, // TESSound
	FORM_ACTI = 0x1b, // TESObjectACTI
	FORM_DOOR = 0x20, // TESObjectDOOR
	FORM_LIGH = 0x22, // TESObjectLIGH
	FORM_MSTT = 0x26, // BGSMovableStatic
	FORM_TERM = 0x37  // BGSTerminal
};


class TESForm
{
public:
	char pad00[0x1a];
	unsigned char formType;
};

class TESSound : public TESForm
{
public:
	char pad1b[0x68 - 0x1b];
	BGSSoundDescriptorForm* pDescriptor;
	float fRepeatMin;
	float fRepeatMax;
};

class TESObjectACTI : public TESForm
{
public:
	char pad1b[0x128 - 0x1b];
	BGSSoundDescriptorForm* pSoundLoop;
};

class TESObjectLIGH : public TESForm
{
public:
	char pad1b[0x188 - 0x1b];
	BGSSoundDescriptorForm* pSound;
};

class BGSMovableStatic : public TESForm
{
public:
	char pad1b[0x118 - 0x1b];
	BGSSoundDescriptorForm* pSoundLoop;
};

struct OBJ_REFR
{
	char pad00[0x20];
	TESForm* pObjectReference;
};

class TESObjectREFR
{
public:
	char pad00[0xc0];
	OBJ_REFR data;
};

const BGSSoundDescriptorForm* BGSAudio_QDefaultTerminalLoop(); // the default terminal sound

namespace
{
	// src: PC_PDB_2019 0x140416a70 (Shared/TESForms/World/TESObjectREFR.cpp)
	const BGSSoundDescriptorForm* GetSoundForBaseObj(const TESObjectREFR& arRef)
	{
		const BGSSoundDescriptorForm* pSound = 0;
		TESForm* pBase = arRef.data.pObjectReference;
		switch (pBase->formType)
		{
		case FORM_TERM:
			pSound = static_cast<TESObjectACTI*>(pBase)->pSoundLoop;
			if (!pSound)
				pSound = BGSAudio_QDefaultTerminalLoop();
			break;
		case FORM_MSTT:
			pSound = static_cast<BGSMovableStatic*>(pBase)->pSoundLoop;
			break;
		case FORM_ACTI:
		case FORM_DOOR:
			pSound = static_cast<TESObjectACTI*>(pBase)->pSoundLoop;
			break;
		case FORM_LIGH:
			pSound = static_cast<TESObjectLIGH*>(pBase)->pSound;
			break;
		case FORM_SOUN:
		{
			TESSound* pSoundForm = static_cast<TESSound*>(pBase);
			if (pSoundForm->fRepeatMin == 0.0f && pSoundForm->fRepeatMax == 0.0f)
				pSound = pSoundForm->pDescriptor;
			break;
		}
		}
		return pSound;
	}
}

const BGSSoundDescriptorForm* (*const keep_GetSoundForBaseObj)(const TESObjectREFR&) = &GetSoundForBaseObj;
}   // namespace ns_GetSoundForBaseObj

// @f4 0x140421760  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_CalcContainerWeight {
namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

class TESBoundObject : public TESForm {};


class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};


class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template<class F> BSContainer::ForEachResult ForEachStack(F& arFunctor) const;
};

class TESObjectREFR {
public:
    typedef float (*AdjustItemWeightFn)(TESObjectREFR*, TESBoundObject&,
        const BGSInventoryItem::Stack&, float, bool*);
    enum { AdjustItemWeightSlot = 121 };
    const AdjustItemWeightFn* vtable;
};

class BGSInventoryList {
public:
    class InventoryWeightFunctor {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSInventoryItem&);
        virtual float CalcItemWeight(const BGSInventoryItem&) = 0;
        float fWeight;
    };
};

class CalcContainerWeight : public BGSInventoryList::InventoryWeightFunctor {
public:
    float CalcItemWeight(const BGSInventoryItem&);
    BSContainer::ForEachResult operator()(const BGSInventoryItem&);
    TESObjectREFR& rRef;
    TESBoundObject* pCurrObj;
    float fItemWeight;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) {
        float stackWeight = 0.0f;
        if (!stack.spExtra.ptr->HasQuestObjectAlias()) {
            float weight = TESWeightForm::GetFormWeight(pCurrObj,
                stack.spExtra.ptr->GetInstanceData());
            if (weight < 0.0f)
                weight = 0.0f;

            unsigned adjustedCount = 0;
            float adjustedWeight = 0.0f;
            if (pCurrObj && stack.uiCount > 0) {
                bool wholeStack = false;
                TESObjectREFR& ref = rRef;
                adjustedWeight = ref.vtable[TESObjectREFR::AdjustItemWeightSlot](
                    &ref, *pCurrObj, stack, weight, &wholeStack);
                adjustedCount = wholeStack ? stack.uiCount : 1;
            }
            stackWeight = (stack.uiCount - adjustedCount) * weight + adjustedCount * adjustedWeight;
        }
        fItemWeight += stackWeight;
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140421760
template<>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<CalcContainerWeight>(
    CalcContainerWeight& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    Stack* stack = spStackData.ptr;
    while (result == BSContainer::Continue) {
        if (!stack)
            break;
        result = arFunctor(*stack);
        stack = stack->spNextStack.ptr;
    }
    return result;
}

}   // namespace ns_BGSInventoryItem_ForEachStack_CalcContainerWeight

// @f4 0x14042a5b0  gamebryo/corelibs/nimain/NiPoint3.h:714
struct NiPoint3_CloseEnough_Vector {
    float x;
    float y;
    float z;
};

// True when every component of the two vectors differs by less than the epsilon.
bool NiPoint3_CloseEnough(const NiPoint3_CloseEnough_Vector* first, const NiPoint3_CloseEnough_Vector* second, float epsilon)
{
    if (fabsf(first->x - second->x) < epsilon && fabsf(first->y - second->y) < epsilon && fabsf(first->z - second->z) < epsilon) {
        return true;
    }
    return false;
}

// @f4 0x14042b060  shared/misc/BGSInventoryList.h:198
extern "C" {
    extern float BGSInventoryList_CACHED_WEIGHT_DIRTY;
}

struct TargetStruct
{
    uint64_t unk00[14];
    float field_70;
};

extern "C" bool BGSInventoryList_GetCacheDirty(const TargetStruct* self)
{
    if (self->field_70 == BGSInventoryList_CACHED_WEIGHT_DIRTY)
    {
        return true;
    }
    return false;
}
