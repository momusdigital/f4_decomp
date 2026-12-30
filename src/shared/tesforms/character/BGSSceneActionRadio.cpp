// Functions of shared/tesforms/character/BGSSceneActionRadio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSPointerHandle.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSStoryTeller.h"
#include "types/TESTopic.h"
#include "types/ExtraDataList.h"
#include "enums/BSContainer.h"
#include "enums/DIALOGUE_TYPE.h"
#include "enums/SCENE_ACTION_TYPE.h"
#include "enums/TOPIC_INFO_RESULT_SCRIPT.h"

// @f4 0x1402c6f60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionRadio_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionRadio_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionRadio_lambda_3917b636_operator_call

// @f4 0x1402c6fb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionRadio_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionRadio_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSceneActionRadio_lambda_4b841932_operator_call

// @f4 0x1402c7000  shared/tesforms/character/BGSSceneActionRadio.cpp:38
namespace ns_BGSSceneActionRadio_Load {
// BGSSceneActionRadio::Load - chunk loader (virtual slot 1). src: PDB 1.10.155
struct TESFile;
class BGSSceneActionRadio;

extern "C" {
bool BGSSceneAction_Load(void* self, TESFile* file);
void TESFile_NextChunk(TESFile* file);
int TESFile_GetTESChunk(TESFile* file);
bool TESFile_GetChunkData_uint(TESFile* file, void* buffer, unsigned int size);
}

static bool hasMore(bool ok, BGSSceneActionRadio* self)
{
	return ok && (self == self);
}

class BGSSceneActionRadio
{
public:
	bool BGSSceneActionRadio_Load(TESFile* file);

	void* vtable;
	unsigned int iActorID;
	unsigned int unk0C;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long pTopic;
	unsigned long long pSound;
	unsigned long long pOutputModel;
	unsigned long long pSubtypeKeyword;
};

bool BGSSceneActionRadio::BGSSceneActionRadio_Load(TESFile* apFile)
{
	bool ok = BGSSceneAction_Load(this, apFile);
	unsigned int sharedValue;
	unsigned int soundValue;
	unsigned int outputValue;
	while (hasMore(ok, this))
	{
		TESFile_NextChunk(apFile);
		switch (TESFile_GetTESChunk(apFile))
		{
		case 'ATAD':
			sharedValue = 0;
			ok = TESFile_GetChunkData_uint(apFile, &sharedValue, 4);
			pTopic = sharedValue;
			break;
		case 'CNEV':
			sharedValue = 0;
			TESFile_GetChunkData_uint(apFile, &sharedValue, 4);
			pSubtypeKeyword = sharedValue;
			break;
		case 'DITH':
			ok = TESFile_GetChunkData_uint(apFile, &soundValue, 4);
			pSound = soundValue;
			break;
		case 'MANA':
			goto done;
		case 'XAMD':
			ok = TESFile_GetChunkData_uint(apFile, &outputValue, 4);
			pOutputModel = outputValue;
			break;
		default:
			break;
		}
	}
done:
	return ok;
}
}   // namespace ns_BGSSceneActionRadio_Load

// @f4 0x1402c7110  shared/tesforms/character/BGSSceneActionRadio.cpp:90
namespace ns_BGSSceneActionRadio_InitItem {
class TESFile;
class TESQuest;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x20 - 0x08];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                          // looks a form up by its form ID

class BGSScene : public TESForm
{
public:
    uint8_t pad20[0xa8 - 0x20];
    TESQuest* m_parentQuest;    // a8
};

class TESTopic : public TESForm
{
public:
    void TESTopic_SetSceneforTopic(BGSScene* scene);                          // registers the scene with the topic

    uint8_t pad20[0x40 - 0x20];
    TESQuest* m_ownerQuest;     // 40
};




template <class T>
__forceinline bool FixupForm(T*& form, BGSScene* scene, uint32_t& formID)
{
    formID = (uint32_t)(uintptr_t)form;
    if (formID && scene) {
        TESForm::AddCompileIndex(formID, scene->GetFile(-1));
        form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
        return form != 0;
    }
    return true;
}

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);                       // slot 2

    void BGSSceneAction_InitItem(BGSScene* scene);                          // BGSSceneAction::InitItem (slot 2), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionRadio)
class BGSSceneActionRadio : public BGSSceneAction
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    TESTopic* m_topic;                      // 20 DATA
    BGSSoundDescriptorForm* m_sound;        // 28 HTID
    BGSSoundOutput* m_soundOutput;          // 30 DMAX
    BGSKeyword* m_keyword;                  // 38 VENC
};

// src: RTTI (vtable slot 2 of BGSSceneActionRadio)
void BGSSceneActionRadio::InitItem(BGSScene* apParentScene)
{
    uint32_t topicID;
    uint32_t descriptorID;
    uint32_t uioutputModelID;
    uint32_t uisubtypeKeywordID;
    BGSSceneAction_InitItem(apParentScene);
    if (FixupForm(m_topic, apParentScene, topicID) && m_topic) {
        m_topic->m_ownerQuest = apParentScene->m_parentQuest;
        m_topic->TESTopic_SetSceneforTopic(apParentScene);
    }
    FixupForm(m_sound, apParentScene, descriptorID);
    FixupForm(m_soundOutput, apParentScene, uioutputModelID);
    FixupForm(m_keyword, apParentScene, uisubtypeKeywordID);
}
}   // namespace ns_BGSSceneActionRadio_InitItem

// @f4 0x1402c72a0  shared/tesforms/character/BGSSceneActionRadio.cpp:438
namespace ns_BGSSceneActionRadio_Copy {
class TESTopic;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class BGSKeyword;

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    void BGSSceneAction_Copy(const BGSSceneAction& source);

    uint32_t actorID;
    uint16_t startPhase;
    uint16_t endPhase;
    uint32_t flags;
    uint8_t status;
    uint32_t uniqueID;
};

class BGSSceneActionRadio : public BGSSceneAction {
public:
    void BGSSceneActionRadio_Copy(const BGSSceneActionRadio& source);

    TESTopic* topic;
    BGSSoundDescriptorForm* sound;
    BGSSoundOutput* outputModel;
    BGSKeyword* subtypeKeyword;
};

// RTTI: BGSSceneActionRadio, slot 5 (Copy).
void BGSSceneActionRadio::BGSSceneActionRadio_Copy(const BGSSceneActionRadio& apCopy)
{
    BGSSceneAction::BGSSceneAction_Copy(apCopy);
    topic = apCopy.topic;
    sound = apCopy.sound;
    outputModel = apCopy.outputModel;
    subtypeKeyword = apCopy.subtypeKeyword;
}
}   // namespace ns_BGSSceneActionRadio_Copy

// @f4 0x1402c72f0  shared/tesforms/character/BGSSceneActionRadio.cpp:432
namespace ns_BGSSceneActionRadio_GetActionType {
class BGSSceneActionRadio;

unsigned int BGSSceneActionRadio_GetActionType(const BGSSceneActionRadio*)
{
    return SAT_RADIO;
}
}   // namespace ns_BGSSceneActionRadio_GetActionType

// @f4 0x1402c7300  shared/tesforms/character/BGSSceneActionRadio.cpp:130
namespace ns_BGSSceneActionRadio_StartAction {
class Actor;
class BGSScene;
class PlayerCharacter;
class TESObjectREFR;
class TESQuest;
class TESTopic;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const throw();
};
class BSHandleRefObject : public NiRefObject {
public:
    void release() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 1023))
            DeleteThis();
    }
};
struct RefMethods {
    void* preceding[192];
    bool (*IsDead)(TESObjectREFR*, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  bool IsDead(bool check) { return (*reinterpret_cast<RefMethods **>(this))->IsDead(this, check); }
  bool TestFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class BGSScene : public TESForm {
public:
  char sceneData[0xa8 - 0x20];
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
};
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(ObjectHandle &h) throw();
  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &h, NiPointer<T> &out) throw() {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T> NiPointer<T>::NiPointer(ObjectHandle &h) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
class BGSSceneAction {
public:
  bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
  virtual ~BGSSceneAction();
  virtual bool Load(class TESFile *);
  virtual void InitItem(BGSScene *);
  virtual void OnDelete();
  virtual void ClearData();
  virtual void Copy(BGSSceneAction *);
  virtual bool QIsLooping() const;
  virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
  virtual int GetActionType() const;
  virtual bool QActionCanEnd() const;
  virtual bool IsPackageActive(BGSScene *, class TESPackage *, Actor *) const;
  virtual void LoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void Revert(class BGSLoadFormBuffer *);
  virtual void InitLoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void ResetActionData(BGSScene *);
  virtual void SetInput();
  virtual float GetActionPercentDone(const BGSScene *);
  virtual void StartAction(BGSScene *);
  virtual void EndAction(BGSScene *) throw();
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID : 30;
};

class BGSSceneActionRadio : public BGSSceneAction {
public:
  TESTopic *pTopic;
  BGSSoundDescriptorForm *pSound;
  BGSSoundOutput *pOutputModel;
  BGSKeyword *pSubtypeKeyword;
  BGSSoundDescriptorForm *pTopicSound;
  float fSoundDuration;
  unsigned uiSoundID;
  bool bSoundDone;
  TESTopic *pCurrentTopic;
  float fFailTimer;
  virtual void StartAction(BGSScene *) throw(); // Q14: nonthrowing radio action override
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
class TESTopicInfo : public TESForm { public: TESTopic* pParentTopic; };
class BSSoundHandle {
public:
    BSSoundHandle() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
    unsigned iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};
class DialogueItem {
public:
    struct Responses : BSTArrayHeapAllocator, BSTArrayBase {} lResponses;
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    TESQuest* pQuest;
    TESObjectREFR* pSpeaker;
    unsigned CurrentResponse;
    bool bEndResponse, bCanSkip, bSubtitle;
    DialogueItem();
    ~DialogueItem();
};
extern unsigned hPlayer_2;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern bool RadioManager_GetIsAnyoneListening(class TESObjectREFR & arTransmitterRef);
extern class TESTopicInfo * BGSStoryTeller_GetRunningQuestTopicInfo(BGSStoryTeller *self, int aeType, int aeSubtype, class TESObjectREFR * apActor, class TESObjectREFR * apTarget, class TESTopic * apPrevTopic, class BGSDialogueBranch * apBranch, class BGSKeyword * apKeyword);
extern bool TESTopic_InitDialogueItem(TESTopic *self, class DialogueItem & arOutItem, class TESObjectREFR * apSpeaker, class TESObjectREFR * apTarget, class TESTopicInfo * apInfo, class TESTopic * apPreviousTopic, void * apConversationList);
extern void DialogueItem_RunResult(DialogueItem *self, int aeScript, bool abMenuWaiting);
extern void DialogueItem_RunStartSceneOnEndResult(DialogueItem *self);
extern class BGSSoundOutput const * BGSAudio_QPipboyHolotapeOutputModel();
extern class BGSSoundCategory * BGSAudio_QHolotapeSoundCategory();
extern void TESObjectREFR_StopCurrentDialogue(TESObjectREFR *self, bool aForce);
extern bool TESObjectREFR_VoiceSoundFunction(TESObjectREFR *self, class BSSoundHandle & arOutHandle, class TESTopic * apTopic, class Actor * apTarget, class BGSSoundOutput const * apOutputModel, class BGSSoundCategory const * apCategory);
extern void PlayerCharacter_StartHolotapeSoundfile(PlayerCharacter *self, class BGSSoundDescriptorForm & apSound, class BGSSoundOutput const * apOutputModel, class BGSSoundCategory const * apCategory);
extern unsigned int RadioManager_RadioSound(unsigned int auiSceneID, class TESObjectREFR & arTransmitterRef, class BGSSoundDescriptorForm & arSound, float afDurationRemaining);
extern void ExtraDataList_SetExtraSayToTopicSoundID(ExtraDataList *self, unsigned int aSoundID);
// src: PC_PDB_2019 0x1402c7300
void BGSSceneActionRadio::StartAction(BGSScene* apParentScene) throw() {
    bActive = true;
    iFlags &= ~0x4000u;
    fFailTimer = 0.0f;
    ObjectHandle hquestRef = apParentScene->pParentQuest->GetAliasedRef(iActorID);
    NiPointer<TESObjectREFR> spref(hquestRef);
    TESObjectREFR* ref = spref.ptr;
    bool listening = hquestRef.value == hPlayer_2 || (ref && RadioManager_GetIsAnyoneListening(*ref));
    if (listening) apParentScene->uiFlags |= 128;
    else apParentScene->uiFlags &= ~128u;
    TESTopic* topic = pTopic;
    TESTopicInfo* info = 0;
    if (TestFlag(10)) {
        info = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_PLAYERDIALOGUE, pSubtypeKeyword ? 0 : 2, ref, pPlayer_2, 0, 0, pSubtypeKeyword);
        topic = info ? info->pParentTopic : 0;
        bSoundDone = true;
    }
    pCurrentTopic = topic;
    if (!listening) {
        if (topic && ref) {
            DialogueItem item;
            if (TESTopic_InitDialogueItem(topic, item, ref, pPlayer_2, info, 0, 0)) {
                DialogueItem_RunResult(&item, TIRS_BEGIN, false);
                DialogueItem_RunStartSceneOnEndResult(&item);
                DialogueItem_RunResult(&item, TIRS_END, false);
            }
        }
        bSoundDone = true;
        EndAction(apParentScene);
        return;
    }
    const BGSSoundOutput* output = pOutputModel ? pOutputModel : BGSAudio_QPipboyHolotapeOutputModel();
    BGSSoundCategory* category = BGSAudio_QHolotapeSoundCategory();
    if (ref) {
        if (!ref->IsDead(true) && !ref->TestFormFlag(11) && !ref->TestFormFlag(5)) {
            TESObjectREFR_StopCurrentDialogue(ref, false);
            if (topic) {
                bSoundDone = true;
                if (ref == TESObjectREFR_pPlayerRefr) {
                    BSSoundHandle handle;
                    if (TESObjectREFR_VoiceSoundFunction(pPlayer_2, handle, topic, pPlayer_2, output, category))
                        iFlags |= 0x4000;
                    else EndAction(apParentScene);
                } else if (RadioManager_GetIsAnyoneListening(*ref)) {
                    BSSoundHandle hunused;
                    if (!TESObjectREFR_VoiceSoundFunction(ref, hunused, topic, pPlayer_2, pOutputModel, 0))
                        EndAction(apParentScene);
                }
            }
            if (pSound) {
                bSoundDone = false;
                if (ref == TESObjectREFR_pPlayerRefr)
                    PlayerCharacter_StartHolotapeSoundfile(pPlayer_2, *pSound, output, category);
                else
                    uiSoundID = RadioManager_RadioSound(apParentScene->iFormID, *ref, *pSound, 0.0f);
                ExtraDataList_SetExtraSayToTopicSoundID(ref->spExtraList, uiSoundID);
            }
            if (!pSound && !pTopic) EndAction(apParentScene);
        } else {
            if (topic) {
                DialogueItem item;
                if (TESTopic_InitDialogueItem(topic, item, ref, pPlayer_2, info, 0, 0)) {
                    DialogueItem_RunResult(&item, TIRS_BEGIN, false);
                    DialogueItem_RunStartSceneOnEndResult(&item);
                    DialogueItem_RunResult(&item, TIRS_END, false);
                }
            }
            bSoundDone = true;
            EndAction(apParentScene);
        }
    } else {
        EndAction(apParentScene);
    }
}
}   // namespace ns_BGSSceneActionRadio_StartAction

// @f4 0x1402c7ad0  shared/tesforms/character/BGSSceneActionRadio.cpp:373
namespace ns_BGSSceneActionRadio_LoadGame {
class BGSScene;


struct BGSLoadFormBuffer
{
    bool BGSLoadGameBuffer_LoadFormID(uint32_t* value) throw();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId) throw();
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* file, void* data, uint32_t size, uint32_t count) throw();

static inline TESForm* ReadForm_1402c7ad0(BGSLoadFormBuffer* file)
{
    uint32_t formId = 0;
    file->BGSLoadGameBuffer_LoadFormID(&formId);
    return TESForm_GetFormByNumericID(formId);
}

class BGSSceneActionRadio
{
public:
    void BGSSceneActionRadio_LoadGame(BGSScene* arg, BGSLoadFormBuffer* file);
    void BGSSceneAction_LoadGame(void* arg, BGSLoadFormBuffer* file);

    char pad[0x40];
    BGSSoundDescriptorForm* pTopicSound;  // 0x40
    uint32_t fSoundDuration;               // 0x48
    uint32_t uiSoundID;               // 0x4c
    uint8_t bSoundDone;                // 0x50
    TESTopic* pCurrentTopic;                // 0x58
};

void BGSSceneActionRadio::BGSSceneActionRadio_LoadGame(BGSScene* apParentScene, BGSLoadFormBuffer* apLoadGameBuffer)
{
    pTopicSound = dynamic_cast<BGSSoundDescriptorForm*>(ReadForm_1402c7ad0(apLoadGameBuffer));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fSoundDuration, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bSoundDone, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiSoundID, 4, 4);
    pCurrentTopic = dynamic_cast<TESTopic*>(ReadForm_1402c7ad0(apLoadGameBuffer));
    BGSSceneAction_LoadGame(apParentScene, apLoadGameBuffer);
}
}   // namespace ns_BGSSceneActionRadio_LoadGame

// @f4 0x1402c7bd0  shared/tesforms/character/BGSSceneActionRadio.cpp:384
namespace ns_BGSSceneActionRadio_SaveGame {
class TESTopic;
class BGSSoundDescriptorForm;

// stand-in: BGSSaveFormBuffer (the save game write buffer)
class BGSSaveFormBuffer
{
public:
    virtual ~BGSSaveFormBuffer();

    void BGSSaveGameBuffer_SaveFormID_TESForm(const TESForm* form, uint32_t flags);      // writes a form ID
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);                            // grows the buffer to size bytes

    template <class T>
    void Write(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            BGSSaveGameBuffer_ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    void BGSSceneAction_SaveGame(BGSSaveFormBuffer* buffer);                // BGSSceneAction::SaveGame (slot 12), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionRadio)
class BGSSceneActionRadio : public BGSSceneAction
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer);             // slot 12

    uint8_t pad20[0x40 - 0x20];
    BGSSoundDescriptorForm* m_sound;    // 40
    float m_volume;                     // 48
    uint32_t m_soundID;                 // 4c
    bool m_playing;                     // 50
    TESTopic* m_currentTopic;           // 58
};

// src: reasoned name (vtable slot 12 of BGSSceneActionRadio: writes the running radio state to the save game)
void BGSSceneActionRadio::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->BGSSaveGameBuffer_SaveFormID_TESForm((const TESForm*)m_sound, 0);
    apSaveGameBuffer->Write(m_volume);
    apSaveGameBuffer->Write(m_playing);
    apSaveGameBuffer->Write(m_soundID);
    apSaveGameBuffer->BGSSaveGameBuffer_SaveFormID_TESForm((const TESForm*)m_currentTopic, 0);
    BGSSceneAction_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_BGSSceneActionRadio_SaveGame

// @f4 0x1402c7cb0  shared/tesforms/character/BGSSceneActionRadio.cpp:396
// src: reasoned name
struct Tracker {
    char unknown000[0x10];
    uint32_t flags;
    char unknown014[0x2c];
    void* target;
    float distance;
    int32_t index;
    bool active;
    char unknown051[7];
    void* other;
    uint32_t count;

    void BGSSceneActionRadio_Revert();
};

void BGSSceneAction_Revert(Tracker* tracker);

// Forgets the target, then finishes the reset.
void Tracker::BGSSceneActionRadio_Revert()
{
    flags &= ~0x4000u;
    active = false;
    target = 0;
    other = 0;
    count = 0;
    distance = -1.0f;
    index = -1;
    BGSSceneAction_Revert(this);
}

// @f4 0x1402c7d70  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSSceneActionRadio_lambda_cd7182c1_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1402c7da0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSSceneActionRadio_lambda_cd7182c1_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1402c7de0  game/ai/AIProcess.h:1380
namespace ns_BGSSceneActionRadio_lambda_600c10f8_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionRadio_lambda_600c10f8_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionRadio_lambda_600c10f8_operator_call

// @f4 0x1402c7e10  game/ai/AIProcess.h:1395
namespace ns_BGSSceneActionRadio_lambda_0609236e_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionRadio_lambda_0609236e_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionRadio_lambda_0609236e_operator_call

// @f4 0x1402c7e40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionRadio_lambda_6f150bf7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionRadio_lambda_6f150bf7_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionRadio_lambda_6f150bf7_operator_call

// @f4 0x1402c7ec0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionRadio_lambda_ff1885d8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionRadio_lambda_ff1885d8_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionRadio_lambda_ff1885d8_operator_call

// @f4 0x1402c7f50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionRadio_lambda_f43d2f02_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionRadio_lambda_f43d2f02_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSceneActionRadio_lambda_f43d2f02_operator_call

// @f4 0x1402c7fa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionRadio_lambda_f43d2f02_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionRadio_lambda_f43d2f02_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSceneActionRadio_lambda_f43d2f02_helper_func_cdecl

// @f4 0x1402c8020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionRadio_lambda_05d56d57_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSSceneActionRadio_lambda_05d56d57_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSceneActionRadio_lambda_05d56d57_operator_call

// @f4 0x1402c8040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionRadio_lambda_05d56d57_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSceneActionRadio_lambda_05d56d57_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSceneActionRadio_lambda_05d56d57_helper_func_cdecl

// @f4 0x1402c80b0  game/ai/AIProcess.h:1441
namespace ns_BGSSceneActionRadio_lambda_1b512eef_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry1402c80b0 {
    TESForm* form;
};

struct FormTypeCollector1402c80b0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry1402c80b0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1402c80b0(FormTypeCollector1402c80b0* collector, const FormEntry1402c80b0& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionRadio_lambda_1b512eef_operator_call

// @f4 0x1402c80f0  game/ai/AIProcess.h:1453
namespace ns_BGSSceneActionRadio_lambda_9caa8441_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSSceneActionRadio_lambda_9caa8441_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionRadio_lambda_9caa8441_operator_call

// @f4 0x1402c8130  game/ai/AIProcess.h:1441
namespace ns_BGSSceneActionRadio_lambda_f0e7c03e_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSSceneActionRadio_lambda_f0e7c03e_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionRadio_lambda_f0e7c03e_operator_call

// @f4 0x1402c8170  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED")
namespace ns_TESForm_InitItemTT_BGSSoundDescriptorForm {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED
#define F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSSoundDescriptorForm(FormReference<BGSSoundDescriptorForm>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSSoundDescriptorForm*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSSoundDescriptorForm
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED")

// @f4 0x1402c81f0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundDescriptorForm {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSSoundDescriptorForm; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSSoundDescriptorForm(Reader* reader, BGSSoundDescriptorForm** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSSoundDescriptorForm*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundDescriptorForm

// @f4 0x1402c8250  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSSoundDescriptorForm_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSSoundDescriptorForm.
BGSSoundDescriptorForm* TESForm_DefaultFormIDResolver_BGSSoundDescriptorForm_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSSoundDescriptorForm*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSSoundDescriptorForm_operator_call

// @f4 0x1429c0460  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionRadio {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionRadio();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionRadio() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionRadio);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionRadio

// @f4 0x1429c0490  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionRadio(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429c04a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionRadio {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionRadio;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionRadio(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionRadio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionRadio

// @f4 0x1429c04b0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionRadio;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionRadio(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionRadio);
}

// @f4 0x1429c04c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionRadio {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionRadio;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionRadio(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionRadio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionRadio

// @f4 0x1429c04d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionRadio {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionRadio;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionRadio(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionRadio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionRadio

// @f4 0x1429c04e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSceneActionRadio {
extern float DEG_1_BGSSceneActionRadio;
extern float real_41700000;
extern float DEG_15_BGSSceneActionRadio;

void init_DEG_15_BGSSceneActionRadio()
{
	DEG_15_BGSSceneActionRadio = real_41700000 * DEG_1_BGSSceneActionRadio;
}
}   // namespace ns_init_DEG_15_BGSSceneActionRadio

// @f4 0x1429c0500  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSSceneActionRadio {
extern float DEG_TO_RAD_BGSSceneActionRadio;
extern float DEG_1_BGSSceneActionRadio;

void init_DEG_1_BGSSceneActionRadio()
{
    DEG_1_BGSSceneActionRadio = DEG_TO_RAD_BGSSceneActionRadio;
}
}   // namespace ns_init_DEG_1_BGSSceneActionRadio

// @f4 0x1429c0520  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSceneActionRadio[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionRadio()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSceneActionRadio, 0);
}

// @f4 0x1429c0530  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionRadio {
extern float fHk2BSScaleSC_BGSSceneActionRadio;
extern float fBS2HkScaleSC_BGSSceneActionRadio;

float init_bhkConvert_fBS2HkScaleSC_BGSSceneActionRadio()
{
    fBS2HkScaleSC_BGSSceneActionRadio = 1.0f / fHk2BSScaleSC_BGSSceneActionRadio;
    return 1.0f / fHk2BSScaleSC_BGSSceneActionRadio;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionRadio

// @f4 0x1429c0550  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionRadio {
extern float DEG_15_BGSSceneActionRadio;
extern float fMaxAngleToConsiderForwardC_BGSSceneActionRadio;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionRadio()
{
    fMaxAngleToConsiderForwardC_BGSSceneActionRadio = DEG_15_BGSSceneActionRadio;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionRadio

// @f4 0x1429c0570  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_BGSSceneActionRadio;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionRadio;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionRadio()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionRadio = DEG_15_BGSSceneActionRadio;
}

// @f4 0x1429c0590  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionRadio {
extern float DEG_1_BGSSceneActionRadio;
extern float fSmallAngleS_BGSSceneActionRadio;

void init_Movement_Constants_fSmallAngleS_BGSSceneActionRadio()
{
    fSmallAngleS_BGSSceneActionRadio = DEG_1_BGSSceneActionRadio;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionRadio

// @f4 0x1429c05b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionRadio {
extern float DEG_1_BGSSceneActionRadio;
extern float fSmallAngleSpeedS_BGSSceneActionRadio;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionRadio()
{
    fSmallAngleSpeedS_BGSSceneActionRadio = DEG_1_BGSSceneActionRadio;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionRadio

// @f4 0x1429c05d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionRadio {
extern "C" float fBS2HkScaleSC_BGSSceneActionRadio;
extern "C" float vBS2HkScaleSC_BGSSceneActionRadio;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSSceneActionRadio;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSSceneActionRadio;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSSceneActionRadio()
{
    float v = fBS2HkScaleSC_BGSSceneActionRadio;
    vBS2HkScaleSC_BGSSceneActionRadio = v;
    vBS2HkScaleSC_m128_f32_1_BGSSceneActionRadio = v;
    vBS2HkScaleSC_m128_f32_2_BGSSceneActionRadio = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionRadio

// @f4 0x1429c0600  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionRadio {
extern "C" float fHk2BSScaleSC_BGSSceneActionRadio;
extern "C" float vHk2BSScaleSC_BGSSceneActionRadio;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSSceneActionRadio;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSSceneActionRadio;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSSceneActionRadio()
{
    float v = fHk2BSScaleSC_BGSSceneActionRadio;
    vHk2BSScaleSC_BGSSceneActionRadio = v;
    vHk2BSScaleSC_m128_f32_1_BGSSceneActionRadio = v;
    vHk2BSScaleSC_m128_f32_2_BGSSceneActionRadio = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionRadio

// @f4 0x142b622c0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b62320
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionRadio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionRadio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionRadio

// @f4 0x142b62330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionRadio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionRadio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionRadio

// @f4 0x142b62340
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionRadio()
{
}

// @f4 0x142b62350
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionRadio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionRadio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionRadio
