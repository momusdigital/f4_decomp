#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "Actor.h"
#include "AIProcess.h"
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <intrin.h>
#include <float.h>
#include "NiPoint3.h"
#include "NiAVObject.h"
#include "shared/BSISoundOutputModel.h"
#include "types/PlayerCamera.h"
#include "types/SubtitleManager.h"
#include "types/TESPackage.h"
#include "types/TESTopic.h"
#include "types/LipSynchAnim.h"
#include "types/DialogueItem.h"
#include "types/DialogueResponse.h"
#include "enums/BGSBodyPartDefs.h"

class PlayerCharacter;
class TESIdleForm;

class TESActorBase
{
  public:
    char formData[0x70];
    unsigned flags;
    bool hasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class BGSScene
{
  public:
    char sceneState[0xb8];
    unsigned uiFlags;
    bool hasFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class BGSKeyword
{
  public:
    void **vtable;
    const char *name()
    {
        typedef const char *(*Get)(BGSKeyword *);
        return reinterpret_cast<Get>(vtable[58])(this);
    }
};
class BGSSoundOutput
{
  public:
    char formData[0x20];
    BSISoundOutputModel model;
    struct Attenuation
    {
        virtual ~Attenuation();
        virtual float maxDistance() const;
    } *pAttenuation;
    BSISoundOutputModel *getModel() { return &model; }
};
class BGSDefaultObjectManager
{
  public:
    char defaultObjects[0x620];
    BGSSoundOutput *voiceModel[2];
};
class BSAudioManager
{
  public:
    char audioState[0x20c];
    unsigned flags;
    bool hasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class BSAudio : public BSAudioManager
{
};
template <class T> static inline void **virtualTable(T *object)
{
    return *reinterpret_cast<void ***>(object);
}
static inline NiAVObject *get3D(Actor *actor)
{
    typedef NiAVObject *(*Get)(TESObjectREFR *);
    return reinterpret_cast<Get>(virtualTable(actor)[140])(actor);
}
static inline bool isTalkingToPlayer(const ActorState &state)
{
    return state.bTalkingToPlayer != 0;
}
static inline TESActorBase *actorBase(Actor *actor)
{
    return reinterpret_cast<TESActorBase *>(actor->data.pObjectReference);
}
class ResourceEntry
{
  public:
    unsigned id, type, extension, state;
};
// The queue receives its own address and the released entry, both by pointer.
extern void BSResource_EntryQueue_Push_LipSynchAnim(void *queue, void *entry);
struct ResourceDB
{
    char database[0x2700];
    struct EntryBucketQueue
    {
        struct EntryQueue
        {
            size_t lock;
            ResourceEntry *head, **tail;
        } queues[2];
        volatile unsigned currentQueue;
        void enqueue(ResourceEntry *released, unsigned bucket) { BSResource_EntryQueue_Push_LipSynchAnim(&queues[bucket % 2], released); }
        void push(ResourceEntry *released) { enqueue(released, currentQueue + 1); }
    } releaseQueue;
};
extern ResourceDB *BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
class TopicManager
{
  public:
    char state[0x4c];
    bool menuOpen;
};
extern TopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern SubtitleManager *BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern unsigned LipSynchAnimDB_LipVoiceID_uiExt;
extern float fAIDefaultSpeechMult_uValue_str, fAIHeadTrackResetPositionTimer_uValue_str;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext
{
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 0x72; }
    ~MemoryContext() { etMemContextS = previous; }
};
namespace BSResource
{
struct ID
{
    unsigned file, extension, uiDir;
    ID(const char *);
};
} // namespace BSResource
extern void SubtitleManager_HideSubtitle(SubtitleManager *self, class TESObjectREFR *apSpeaker);
extern class DialogueItem *AIProcess_GetGreetingInfo(AIProcess *self);
extern class DialogueResponse *DialogueItem_GetCurrentResponse(DialogueItem const *self);
extern bool AIProcess_IsPCapLineFired(AIProcess const *self);
extern bool AIProcess_IsPCapLineFailed(AIProcess const *self);
extern bool DialogueItem_QSpeakingFirstResponse(DialogueItem const *self);
extern void AIProcess_SetTryTalkAmount(AIProcess *self, unsigned short auiAmount);
extern bool Actor_PlayTalkIdle(Actor *self, class TESIdleForm *apResponseSpeakerIdle, char const *arSoundFile);
extern void AIProcess_SetPCapLineFired(AIProcess *self, bool abPlaying);
extern void Actor_SetFaceToArchetypeExpression(Actor *self);
extern bool Actor_IsEating(Actor *self);
extern bool AIProcess_StopCurrentIdle(AIProcess *self, class Actor &arActor, bool abInstant, bool abKillFlavor);
// The limb index travels as a 32-bit enum.
extern bool TESObjectREFR_GetDismembered(TESObjectREFR *self, int aeLimb);
extern class TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern class BGSSoundOutput *AIProcess_GetSoundOutPutModel(AIProcess const *self);
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern class BSAudio &BSAudioManager_QInstance();
extern class NiPoint3 const &BSAudioManager_GetListenerPosition(BSAudioManager const *self);
extern class LipSynchAnim const *AIProcess_GetLipAnim(AIProcess const *self);
extern bool AIProcess_GetWaitingforLipFile(AIProcess const *self);
extern bool AIProcess_GetLipFileFailed(AIProcess const *self);
extern void Actor_LoadLipFile(Actor *self, char const *apSoundFile, bool abQue);
extern void AIProcess_ClearLipAnim(AIProcess *self, class Actor *apActor);
// The returned resource handle points to a single entry pointer.
extern void *AIProcess_GetLipAnimHandle(AIProcess const *self);
extern char const *BSResource_PrepareName(char *apBuffer, unsigned int auiBufferSize, char const *apName,
                                 char const *apPrefix);
// The file ID is passed by address.
extern void BSAudioManager_GetSoundHandleByFile(BSAudioManager *self, class BSSoundHandle &arHandle, void *arFile,
                          unsigned int auiUsageFlags, unsigned char aucPriority, char const *apDebugString);
extern void BSSoundHandle_SetOutputModel(BSSoundHandle *self, class BSISoundOutputModel const *apOutputModel);
extern void TESAudio_CategorizeVoice(class TESObjectREFR &arSpeaker, class BSSoundHandle &arVoiceHandle,
                          class BGSScene *apScene, class TESTopic *apTopic,
                          class BGSSoundOutput const *apOutputModel);
extern class NiAVObject *PlayerCharacter_GetVoiceFollowNode(PlayerCharacter *self);
extern class NiAVObject *AIProcess_GetHeadNode(AIProcess *self);
extern void BSSoundHandle_SetObjectToFollow(BSSoundHandle *self, class NiAVObject *apObj);
// Camera states use a 32-bit index.
extern bool PlayerCamera_QCameraEquals(PlayerCamera const *self, unsigned int auiState);
extern void ActorSounds_ApplyVoiceEffects(class Actor const &arActor, class BSSoundHandle &arVoice, bool aFirstPerson);
extern bool BSSoundHandle_Play(BSSoundHandle *self);
extern float BSFaceGenAnimationData_GetSpeechDelay();
extern unsigned __int64 BSSoundHandle_GetDuration(BSSoundHandle const *self);
// Replication and release use addresses of handles and entries.
extern void BSResource_Replicate_LipSynchAnim(void *arDest, void *arSource);
extern void AIProcess_SetFacesLipSynchResourceAndSoundHandle(AIProcess *self, class Actor &arActor, void *arhAnim, class BSSoundHandle ahSound);
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *apEntry);

extern bool BSSoundHandle_PlayAfter(BSSoundHandle *self, unsigned __int64 aiDelay);
// The handle kind and sex use 32-bit enum values.
extern void AIProcess_SetSoundHandle(AIProcess *self, int aeType, class BSSoundHandle const &aSound);
extern void AIProcess_SetHeadTrackOffsetTimer(AIProcess *self, float afTime);
extern int TESActorBase_GetSex(TESActorBase const *self);
extern int BSsprintf_char_uint64(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);
extern bool AIProcess_TransitionToExpression(AIProcess *self, class Actor &arActor, class BSFixedString const &arExpression);
static __forceinline bool soundInRange(Actor *actor, BGSSoundOutput *output)
{
    __declspec(align(16)) NiPoint3A listener = BSAudioManager_GetListenerPosition(&BSAudioManager_QInstance());
    float distance = output->pAttenuation ? output->pAttenuation->maxDistance() : FLT_MAX;
    __m128 difference = _mm_sub_ps(_mm_load_ps(&actor->data.Location.x), _mm_load_ps(&listener.x));
    __m128 magnitude = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), difference), difference);
    return (_mm_movemask_ps(_mm_cmple_ps(magnitude, _mm_set1_ps(distance))) & 7) == 7;
}
struct SoundPath
{
    char buffer[260];
    const char *name;
    explicit SoundPath(const char *file) : name(BSResource_PrepareName(buffer, sizeof(buffer), file, "sound\\")) {}
};
struct LipHandle
{
    ResourceEntry *entry;
    explicit LipHandle(void *source) : entry(0) { BSResource_Replicate_LipSynchAnim(this, source); }
    ~LipHandle()
    {
        ResourceEntry *released = entry;
        if (released)
        {
            ResourceDB *db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                db->releaseQueue.push(released);
        }
    }
};

template <class T, class Owner> struct NiTFlags
{
    T flags;
    void SetBit(T mask) { flags |= mask; }
};
typedef NiTFlags<unsigned, Actor> ActorFlags;
// Actor::SpeakSoundFunction takes the actor in the first argument register.
// The shared class has no declaration for this member, so the receiver is explicit.
// src: PC_PDB_2019 0x140d92090
float SpeakSoundFunction(Actor *actor, const char *apSoundFile, BSSoundHandle &aSoundHand,
                         BGSKeyword *apArchTypeAnimation, int aiStringLength, bool abSetEmotion,
                         BGSSoundOutput *apOutputModel, bool abQueue, bool abLip, bool abPCapcall)
{
    SubtitleManager_HideSubtitle(BSTSingletonSDMBase_pinstanceS_SubtitleManager, actor);
    DialogueItem *greeting = AIProcess_GetGreetingInfo(actor->pCurrentProcess);
    DialogueResponse *response = greeting ? DialogueItem_GetCurrentResponse(greeting) : 0;
    bool bflavoreplaying = false;
    IAnimationGraphManagerHolder *graph = actor;
    typedef bool (*GetGraphBool)(IAnimationGraphManagerHolder *, unsigned, bool &);
    reinterpret_cast<GetGraphBool>(virtualTable(graph)[17])(graph, 28, bflavoreplaying);
    actor->uiMoreFlags &= ~0x80u;
    if (!abPCapcall && response && AIProcess_IsPCapLineFired(actor->pCurrentProcess) &&
        !AIProcess_IsPCapLineFailed(actor->pCurrentProcess))
    {
        if (DialogueItem_QSpeakingFirstResponse(greeting))
            AIProcess_SetTryTalkAmount(actor->pCurrentProcess, 0);
        if (Actor_PlayTalkIdle(actor, response->pSpeakerIdle, response->strVoice.QString()))
        {
            AIProcess_SetPCapLineFired(actor->pCurrentProcess, false);
            return 0.f;
        }
    }

    MemoryContext context;
    float time = 0.f, lipDuration = 0.f;
    actor->uiMoreFlags &= ~2u;
    bool player = actor == TESObjectREFR_pPlayerRefr;
    bool forceVoice = (actor->uiMoreFlags >> 3) & 1;
    actor->fVoiceTimer = -1.f;
    actor->fVoiceLengthTotal = -1.f;
    // The aligned flag storage holds one word of NiTFlags.
    reinterpret_cast<ActorFlags *>(actor->m_uFlags)->SetBit(0x10000000);
    if (actor->pSpeakingAnimArchType != apArchTypeAnimation)
    {
        if (!apArchTypeAnimation)
            Actor_SetFaceToArchetypeExpression(actor);
        actor->pSpeakingAnimArchType = apArchTypeAnimation;
    }

    bool failedInMenu = false;
    bool skip = false;
    if (Actor_IsEating(actor))
        AIProcess_StopCurrentIdle(actor->pCurrentProcess, *actor, false, true);
    if (!apSoundFile || TESObjectREFR_GetDismembered(actor, BGSBodyPartDefs::LIMB_HEAD_1))
    {
        skip = true;
        if (actor->pCurrentProcess)
            AIProcess_GetPackageThatIsRunning_2(actor->pCurrentProcess);
    }
    if (!apOutputModel)
    {
        apOutputModel = AIProcess_GetSoundOutPutModel(actor->pCurrentProcess);
        if (!apOutputModel)
            apOutputModel = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().voiceModel[player ? 1 : 0];
    }
    BGSScene *scene = reinterpret_cast<BGSScene *(*)(TESObjectREFR *)>(virtualTable(actor)[92])(actor);
    if (!BSAudioManager_QInstance().hasFlag(5) && (!scene || scene->hasFlag(4)))
    {
        if (skip || (!forceVoice && !soundInRange(actor, apOutputModel)))
        {
            skip = true;
            actor->fVoiceTimer = 1.f;
            reinterpret_cast<void (*)(TESObjectREFR *, bool)>(virtualTable(actor)[97])(actor, false);
            time = -1.f;
        }
        else
            skip = false;
    }

    if (!get3D(actor))
        return 0.f;
    const LipSynchAnim *anim = AIProcess_GetLipAnim(actor->pCurrentProcess);
    if (!skip)
    {
        if (!AIProcess_GetWaitingforLipFile(actor->pCurrentProcess) && !actorBase(actor)->hasFlag(20))
        {
            bool pending;
            if (abLip && !AIProcess_GetLipFileFailed(actor->pCurrentProcess))
            {
                Actor_LoadLipFile(actor, apSoundFile, abQueue);
                if (abQueue && AIProcess_GetWaitingforLipFile(actor->pCurrentProcess))
                    pending = true;
                else
                {
                    anim = AIProcess_GetLipAnim(actor->pCurrentProcess);
                    pending = false;
                }
            }
            else
                pending = false;
            if (AIProcess_GetLipFileFailed(actor->pCurrentProcess))
            {
                if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->menuOpen)
                    failedInMenu = true;
                AIProcess_ClearLipAnim(actor->pCurrentProcess, actor);
            }
            else if (pending)
                return time;
        }

        unsigned useLip = 1;
        if (anim)
            lipDuration = anim->iNumFrames * (1.f / 30.f);
        unsigned priority = 0x80;
        if (player)
            priority = 0x40;
        ResourceEntry *entry = *static_cast<ResourceEntry **>(AIProcess_GetLipAnimHandle(actor->pCurrentProcess));
        if (!entry || entry->type != LipSynchAnimDB_LipVoiceID_uiExt)
            useLip = 0;
        SoundPath path(apSoundFile);
        BSResource::ID fileID(path.name);
        unsigned usage = 0x10 | (static_cast<unsigned char>(useLip) ? 0x4000 : 0) | (player ? 0 : 0x80);
        BSAudioManager_GetSoundHandleByFile(&BSAudioManager_QInstance(), aSoundHand, &fileID, usage, static_cast<unsigned char>(priority),
                      apSoundFile);
        BSSoundHandle_SetOutputModel(&aSoundHand, apOutputModel ? apOutputModel->getModel() : 0);
        TESAudio_CategorizeVoice(*actor, aSoundHand, scene, greeting ? greeting->pTopic : 0, apOutputModel);
        NiAVObject *node = player                   ? PlayerCharacter_GetVoiceFollowNode(pPlayer_2)
                           : actor->pCurrentProcess ? AIProcess_GetHeadNode(actor->pCurrentProcess)
                                                    : 0;
        BSSoundHandle_SetObjectToFollow(&aSoundHand, node ? node : get3D(actor));
        ActorSounds_ApplyVoiceEffects(*actor, aSoundHand, PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0));

        if (anim)
        {
            BSSoundHandle_Play(&aSoundHand);
            time = BSFaceGenAnimationData_GetSpeechDelay();
            actor->fVoiceLengthTotal = time;
            if (lipDuration > 0.f)
                time += lipDuration;
            else if (BSSoundHandle_GetDuration(&aSoundHand))
                time += float(BSSoundHandle_GetDuration(&aSoundHand)) * .001f;
            else
                time += float(aiStringLength) * fAIDefaultSpeechMult_uValue_str;
            ResourceEntry **handle = static_cast<ResourceEntry **>(AIProcess_GetLipAnimHandle(actor->pCurrentProcess));
            if (*handle)
            {
                unsigned state = (*handle)->state & 0x70000000;
                if (state == 0x30000000 || state == 0x40000000)
                {
                    LipHandle hanim(handle);
                    AIProcess_SetFacesLipSynchResourceAndSoundHandle(actor->pCurrentProcess, *actor, &hanim, aSoundHand);
                }
            }
        }
        else
        {
            BSSoundHandle_PlayAfter(&aSoundHand, 1);
            time = float(aiStringLength) * fAIDefaultSpeechMult_uValue_str;
        }

        if (isTalkingToPlayer(*actor))
            reinterpret_cast<void (*)(Actor *, bool)>(virtualTable(actor)[274])(actor, false);
        AIProcess_SetSoundHandle(actor->pCurrentProcess, 0, aSoundHand);
        AIProcess_SetHeadTrackOffsetTimer(actor->pCurrentProcess, fAIHeadTrackResetPositionTimer_uValue_str);
        actor->cSoundCallBackSet = 3;
        if (apArchTypeAnimation)
        {
            bool applied = false;
            if (TESActorBase_GetSex(actorBase(actor)) == 1)
            {
                char buffer[256];
                BSsprintf_char_uint64(buffer, sizeof(buffer), "Female%s", apArchTypeAnimation->name());
                AIProcess *process = actor->pCurrentProcess;
                applied = AIProcess_TransitionToExpression(process, *actor, BSFixedString(buffer));
            }
            if (!applied)
            {
                AIProcess *process = actor->pCurrentProcess;
                AIProcess_TransitionToExpression(process, *actor, BSFixedString(apArchTypeAnimation->name()));
            }
        }
        if (failedInMenu)
            time = -1.f;
    }
    return time;
}
