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

class NiAVObject;
class PlayerCamera;
class PlayerCharacter;
class SubtitleManager;
class TESIdleForm;
class TESPackage;
class TESTopic;

class LipSynchAnim
{
  public:
    unsigned iNumFrames;
};
class DialogueItem
{
  public:
    char dialogueState[0x20];
    TESTopic *pTopic;
};
class DialogueResponse
{
  public:
    char responseState[0x18];
    BSFixedString strVoice;
    TESIdleForm *pSpeakerIdle;
};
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
class BSISoundOutputModel
{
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
extern void FUN_140011ed0(void *queue, void *entry);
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
        void enqueue(ResourceEntry *released, unsigned bucket) { FUN_140011ed0(&queues[bucket % 2], released); }
        void push(ResourceEntry *released) { enqueue(released, currentQueue + 1); }
    } releaseQueue;
};
extern ResourceDB *DAT_1458d0790;
class TopicManager
{
  public:
    char state[0x4c];
    bool menuOpen;
};
extern TopicManager *DAT_1458ceb30;
extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;
extern PlayerCamera *DAT_1458ceb28;
extern SubtitleManager *DAT_1458d0ae0;
extern unsigned DAT_1458dbba4;
extern float DAT_14371b1e0, DAT_14371b228;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext
{
    unsigned previous;
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x72; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
namespace BSResource
{
struct ID
{
    unsigned file, extension, uiDir;
    ID(const char *);
};
} // namespace BSResource
extern void FUN_1412b3220(SubtitleManager *self, class TESObjectREFR *apSpeaker);
extern class DialogueItem *FUN_140e3ab30(AIProcess *self);
extern class DialogueResponse *FUN_140ca0c20(DialogueItem const *self);
extern bool FUN_140e390b0(AIProcess const *self);
extern bool FUN_140e39130(AIProcess const *self);
extern bool FUN_140ca0e20(DialogueItem const *self);
extern void FUN_140e35fb0(AIProcess *self, unsigned short auiAmount);
extern bool FUN_140d93cd0(Actor *self, class TESIdleForm *apResponseSpeakerIdle, char const *arSoundFile);
extern void FUN_140e390d0(AIProcess *self, bool abPlaying);
extern void FUN_140db94f0(Actor *self);
extern bool FUN_140d728a0(Actor *self);
extern bool FUN_140e358c0(AIProcess *self, class Actor &arActor, bool abInstant, bool abKillFlavor);
// The limb index travels as a 32-bit enum.
extern bool FUN_1404099d0(TESObjectREFR *self, int aeLimb);
extern class TESPackage *FUN_140e2a710(AIProcess *self);
extern class BGSSoundOutput *FUN_140e3c480(AIProcess const *self);
extern class BGSDefaultObjectManager &FUN_14006b2a0();
extern class BSAudio &FUN_141ac9a70();
extern class NiPoint3 const &FUN_141acceb0(BSAudioManager const *self);
extern class LipSynchAnim const *FUN_140e3c200(AIProcess const *self);
extern bool FUN_140e3c120(AIProcess const *self);
extern bool FUN_140e3c1c0(AIProcess const *self);
extern void FUN_140d93b00(Actor *self, char const *apSoundFile, bool abQue);
extern void FUN_140e3c2b0(AIProcess *self, class Actor *apActor);
// The returned resource handle points to a single entry pointer.
extern void *FUN_140e3c250(AIProcess const *self);
extern char const *FUN_141b7cd40(char *apBuffer, unsigned int auiBufferSize, char const *apName,
                                 char const *apPrefix);
// The file ID is passed by address.
extern void FUN_141aca3d0(BSAudioManager *self, class BSSoundHandle &arHandle, void *arFile,
                          unsigned int auiUsageFlags, unsigned char aucPriority, char const *apDebugString);
extern void FUN_141ac8360(BSSoundHandle *self, class BSISoundOutputModel const *apOutputModel);
extern void FUN_140c8c190(class TESObjectREFR &arSpeaker, class BSSoundHandle &arVoiceHandle,
                          class BGSScene *apScene, class TESTopic *apTopic,
                          class BGSSoundOutput const *apOutputModel);
extern class NiAVObject *FUN_140eba3c0(PlayerCharacter *self);
extern class NiAVObject *FUN_140e78520(AIProcess *self);
extern void FUN_141ac8720(BSSoundHandle *self, class NiAVObject *apObj);
// Camera states use a 32-bit index.
extern bool FUN_14124e7f0(PlayerCamera const *self, unsigned int auiState);
extern void FUN_140d6e790(class Actor const &arActor, class BSSoundHandle &arVoice, bool aFirstPerson);
extern bool FUN_141ac8040(BSSoundHandle *self);
extern float FUN_140668770();
extern unsigned __int64 FUN_141ac8600(BSSoundHandle const *self);
// Replication and release use addresses of handles and entries.
extern void FUN_140ddd590(void *arDest, void *arSource);
extern void FUN_140e46100(AIProcess *self, class Actor &arActor, void *arhAnim, class BSSoundHandle ahSound);
extern bool FUN_141b6e100(void *apEntry);

extern bool FUN_141ac8080(BSSoundHandle *self, unsigned __int64 aiDelay);
// The handle kind and sex use 32-bit enum values.
extern void FUN_140e3cb40(AIProcess *self, int aeType, class BSSoundHandle const &aSound);
extern void FUN_140e45750(AIProcess *self, float afTime);
extern int FUN_1405a2560(TESActorBase const *self);
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);
extern bool FUN_140e78cc0(AIProcess *self, class Actor &arActor, class BSFixedString const &arExpression);
static __forceinline bool soundInRange(Actor *actor, BGSSoundOutput *output)
{
    __declspec(align(16)) NiPoint3A listener = FUN_141acceb0(&FUN_141ac9a70());
    float distance = output->pAttenuation ? output->pAttenuation->maxDistance() : FLT_MAX;
    __m128 difference = _mm_sub_ps(_mm_load_ps(&actor->data.Location.x), _mm_load_ps(&listener.x));
    __m128 magnitude = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), difference), difference);
    return (_mm_movemask_ps(_mm_cmple_ps(magnitude, _mm_set1_ps(distance))) & 7) == 7;
}
struct SoundPath
{
    char buffer[260];
    const char *name;
    explicit SoundPath(const char *file) : name(FUN_141b7cd40(buffer, sizeof(buffer), file, "sound\\")) {}
};
struct LipHandle
{
    ResourceEntry *entry;
    explicit LipHandle(void *source) : entry(0) { FUN_140ddd590(this, source); }
    ~LipHandle()
    {
        ResourceEntry *released = entry;
        if (released)
        {
            ResourceDB *db = DAT_1458d0790;
            if (FUN_141b6e100(released))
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
    FUN_1412b3220(DAT_1458d0ae0, actor);
    DialogueItem *greeting = FUN_140e3ab30(actor->pCurrentProcess);
    DialogueResponse *response = greeting ? FUN_140ca0c20(greeting) : 0;
    bool bflavoreplaying = false;
    IAnimationGraphManagerHolder *graph = actor;
    typedef bool (*GetGraphBool)(IAnimationGraphManagerHolder *, unsigned, bool &);
    reinterpret_cast<GetGraphBool>(virtualTable(graph)[17])(graph, 28, bflavoreplaying);
    actor->uiMoreFlags &= ~0x80u;
    if (!abPCapcall && response && FUN_140e390b0(actor->pCurrentProcess) &&
        !FUN_140e39130(actor->pCurrentProcess))
    {
        if (FUN_140ca0e20(greeting))
            FUN_140e35fb0(actor->pCurrentProcess, 0);
        if (FUN_140d93cd0(actor, response->pSpeakerIdle, response->strVoice.QString()))
        {
            FUN_140e390d0(actor->pCurrentProcess, false);
            return 0.f;
        }
    }

    MemoryContext context;
    float time = 0.f, lipDuration = 0.f;
    actor->uiMoreFlags &= ~2u;
    bool player = actor == DAT_1459d6fd0;
    bool forceVoice = (actor->uiMoreFlags >> 3) & 1;
    actor->fVoiceTimer = -1.f;
    actor->fVoiceLengthTotal = -1.f;
    // The aligned flag storage holds one word of NiTFlags.
    reinterpret_cast<ActorFlags *>(actor->m_uFlags)->SetBit(0x10000000);
    if (actor->pSpeakingAnimArchType != apArchTypeAnimation)
    {
        if (!apArchTypeAnimation)
            FUN_140db94f0(actor);
        actor->pSpeakingAnimArchType = apArchTypeAnimation;
    }

    bool failedInMenu = false;
    bool skip = false;
    if (FUN_140d728a0(actor))
        FUN_140e358c0(actor->pCurrentProcess, *actor, false, true);
    if (!apSoundFile || FUN_1404099d0(actor, 1))
    {
        skip = true;
        if (actor->pCurrentProcess)
            FUN_140e2a710(actor->pCurrentProcess);
    }
    if (!apOutputModel)
    {
        apOutputModel = FUN_140e3c480(actor->pCurrentProcess);
        if (!apOutputModel)
            apOutputModel = FUN_14006b2a0().voiceModel[player ? 1 : 0];
    }
    BGSScene *scene = reinterpret_cast<BGSScene *(*)(TESObjectREFR *)>(virtualTable(actor)[92])(actor);
    if (!FUN_141ac9a70().hasFlag(5) && (!scene || scene->hasFlag(4)))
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
    const LipSynchAnim *anim = FUN_140e3c200(actor->pCurrentProcess);
    if (!skip)
    {
        if (!FUN_140e3c120(actor->pCurrentProcess) && !actorBase(actor)->hasFlag(20))
        {
            bool pending;
            if (abLip && !FUN_140e3c1c0(actor->pCurrentProcess))
            {
                FUN_140d93b00(actor, apSoundFile, abQueue);
                if (abQueue && FUN_140e3c120(actor->pCurrentProcess))
                    pending = true;
                else
                {
                    anim = FUN_140e3c200(actor->pCurrentProcess);
                    pending = false;
                }
            }
            else
                pending = false;
            if (FUN_140e3c1c0(actor->pCurrentProcess))
            {
                if (DAT_1458ceb30->menuOpen)
                    failedInMenu = true;
                FUN_140e3c2b0(actor->pCurrentProcess, actor);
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
        ResourceEntry *entry = *static_cast<ResourceEntry **>(FUN_140e3c250(actor->pCurrentProcess));
        if (!entry || entry->type != DAT_1458dbba4)
            useLip = 0;
        SoundPath path(apSoundFile);
        BSResource::ID fileID(path.name);
        unsigned usage = 0x10 | (static_cast<unsigned char>(useLip) ? 0x4000 : 0) | (player ? 0 : 0x80);
        FUN_141aca3d0(&FUN_141ac9a70(), aSoundHand, &fileID, usage, static_cast<unsigned char>(priority),
                      apSoundFile);
        FUN_141ac8360(&aSoundHand, apOutputModel ? apOutputModel->getModel() : 0);
        FUN_140c8c190(*actor, aSoundHand, scene, greeting ? greeting->pTopic : 0, apOutputModel);
        NiAVObject *node = player                   ? FUN_140eba3c0(DAT_145aa4388)
                           : actor->pCurrentProcess ? FUN_140e78520(actor->pCurrentProcess)
                                                    : 0;
        FUN_141ac8720(&aSoundHand, node ? node : get3D(actor));
        FUN_140d6e790(*actor, aSoundHand, FUN_14124e7f0(DAT_1458ceb28, 0));

        if (anim)
        {
            FUN_141ac8040(&aSoundHand);
            time = FUN_140668770();
            actor->fVoiceLengthTotal = time;
            if (lipDuration > 0.f)
                time += lipDuration;
            else if (FUN_141ac8600(&aSoundHand))
                time += float(FUN_141ac8600(&aSoundHand)) * .001f;
            else
                time += float(aiStringLength) * DAT_14371b1e0;
            ResourceEntry **handle = static_cast<ResourceEntry **>(FUN_140e3c250(actor->pCurrentProcess));
            if (*handle)
            {
                unsigned state = (*handle)->state & 0x70000000;
                if (state == 0x30000000 || state == 0x40000000)
                {
                    LipHandle hanim(handle);
                    FUN_140e46100(actor->pCurrentProcess, *actor, &hanim, aSoundHand);
                }
            }
        }
        else
        {
            FUN_141ac8080(&aSoundHand, 1);
            time = float(aiStringLength) * DAT_14371b1e0;
        }

        if (isTalkingToPlayer(*actor))
            reinterpret_cast<void (*)(Actor *, bool)>(virtualTable(actor)[274])(actor, false);
        FUN_140e3cb40(actor->pCurrentProcess, 0, aSoundHand);
        FUN_140e45750(actor->pCurrentProcess, DAT_14371b228);
        actor->cSoundCallBackSet = 3;
        if (apArchTypeAnimation)
        {
            bool applied = false;
            if (FUN_1405a2560(actorBase(actor)) == 1)
            {
                char buffer[256];
                FUN_1400431d0(buffer, sizeof(buffer), "Female%s", apArchTypeAnimation->name());
                AIProcess *process = actor->pCurrentProcess;
                applied = FUN_140e78cc0(process, *actor, BSFixedString(buffer));
            }
            if (!applied)
            {
                AIProcess *process = actor->pCurrentProcess;
                FUN_140e78cc0(process, *actor, BSFixedString(apArchTypeAnimation->name()));
            }
        }
        if (failedInMenu)
            time = -1.f;
    }
    return time;
}
