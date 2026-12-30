// Functions of shared/radiant story/BGSStoryTeller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "types/BGSStoryEvent.h"
#include "types/BGSKeyword.h"
#include "types/BGSDialogueBranch.h"
#include "types/TESQuestStageItemDoneEvent.h"

// @f4 0x1407f8ab0  shared/radiant story/BGSStoryTeller.cpp:83
namespace ns_BGSStoryTeller_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void *BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

extern void MemoryManager_UpdateInitState(MemoryManager *instance, unsigned *fence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *mem, bool aligned);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self);
extern void TESObjectREFR_Events_UnregisterForQuestStageItemDone(void *apSink);
extern void BSTScatterTableBase_dtor_BSTArray_BSTTuple(void *table);

struct ArrayData : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template <class T> struct SArray : ArrayData {
    ~SArray() {
        this->Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct TupleArray : SArray<unsigned> {
    static void operator delete(void *mem) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, mem, false);
    }
};

struct WaitEntry { unsigned key; unsigned pad; TupleArray *value; WaitEntry *next; };

struct WaitBase {
    unsigned pad08, capacity, freeList, freeCount;
    void *sentinel, *allocator;
    WaitEntry *entries;
    ~WaitBase() { BSTScatterTableBase_dtor_BSTArray_BSTTuple(this); }
    __forceinline void Clear() {
        if (entries) {
            WaitEntry *entry = entries;
            unsigned n = capacity; if (n) do { --n; if (entry->next) { if (entry->value) delete entry->value; entry->next = 0; } ++entry; } while (n);
        } else {
            capacity = 0;
        }
        freeList = capacity;
        freeCount = capacity;
    }
};
struct WaitTable {
    void *pad00;
    WaitBase table;
};

class TESQuest;

template <class E> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};
typedef BSTEventSink<TESQuestStageItemDoneEvent> SinkBase;

template <class T> struct SingletonSDM {
    char pad;
    ~SingletonSDM() { BSTSingletonSDMBase_pinstanceS_BGSStoryTeller = 0; }
};

class BGSStoryTeller : public SingletonSDM<BGSStoryTeller>, public SinkBase {
public:
    virtual ~BGSStoryTeller();
    SArray<BGSStoryEvent> ImmediateEventsA;
    SArray<BGSStoryEvent> StoryEventQueueA;
    SArray<TESQuest *> QueuedStartQuestsA;
    SArray<TESQuest *> RunningQuestsA;
    SArray<TESQuest *> QueuedStopQuestsA;
    SArray<TESQuest *> InfoClearQuestsA;
    SArray<TESQuest *> HelloTopicQuestsA;
    SArray<TESQuest *> GreetingTopicQuestsA;
    bool bStartUpQuestsInitted;
    WaitTable QuestStageWaitMap;
};

// src: PC_PDB_2019 0x1407f8ab0
BGSStoryTeller::~BGSStoryTeller() {
    WaitBase &t = QuestStageWaitMap.table;
    if (t.entries) {
        WaitEntry *entry = t.entries;
        unsigned n = t.capacity; if (n) do { --n; if (entry->next) { if (entry->value) delete entry->value; entry->next = 0; } ++entry; } while (n);
    } else {
        t.capacity = 0;
    }
    t.freeList = t.capacity;
    t.freeCount = t.capacity;
    TESObjectREFR_Events_UnregisterForQuestStageItemDone(this);
}
}   // namespace ns_BGSStoryTeller_dtor

// @f4 0x1407f9480  shared/radiant story/BGSStoryTeller.cpp:311
namespace ns_BGSStoryTeller_BeginStartUpQuest {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern BSSpinLock QuestArrayLock;                     // QuestArrayLock

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
};

class TESQuest
{
public:
    void ResetQuest();
    void StartUp();
};

struct QuestArray : BSTArrayHeapAllocator
{
    BSTArrayBase base;      // 0x10
};

class BGSStoryTeller
{
public:
    void BeginStartUpQuest(TESQuest* apQuest);

    char pad00[0x40];
    QuestArray QueuedStartQuestsA;    // 0x40
};

// src: PC_PDB_2019 0x1407f9480
void BGSStoryTeller::BeginStartUpQuest(TESQuest* apQuest)
{
    ScopedMemoryContext scope(0x6c);
    if (apQuest)
    {
        BSAutoLock<BSSpinLock> guard(&QuestArrayLock);
        apQuest->ResetQuest();
        apQuest->StartUp();
        QuestArray& arr = QueuedStartQuestsA;
        uint32_t capacity = arr.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arr);
        uint32_t index = arr.base.AddUninitialized(functor, capacity, sizeof(TESQuest*));
        if (index != 0xffffffff)
            new (&((TESQuest**)arr.data)[index]) TESQuest*(apQuest);
    }
}
}   // namespace ns_BGSStoryTeller_BeginStartUpQuest

// @f4 0x1407fa8e0  shared/radiant story/BGSStoryTeller.cpp:461
namespace ns_BGSStoryTeller_GetRunningQuestTopicInfo {
enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_MISC = 7,
    DIALOGUE_TYPE_NONE = 8
};

enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_HELLO = 0x58,
    DIALOGUE_SUBTYPE_GOODBYE = 0x68,
    DIALOGUE_SUBTYPE_GREETING = 0x76,
    DIALOGUE_SUBTYPE_NONE = 0x7d
};

class TESTopic;
class TESTopicInfo;
class TESObjectREFR;
class TESQuest;

extern "C"
{
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
    extern BGSKeyword* HelloTopicSubtypeKeyword_DO_pForm;
    extern BGSKeyword* IdleSubtypeKeyword_DO_pForm;

    void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAlloc);
    void BSTArrayBase_ctor(BSTArrayBase* apBase);
    void BSTArrayBase_dtor(BSTArrayBase* apBase);
    void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAlloc);
    void BSTArray_ForEach_GetRunningQuestTopicInfoFunctor(void* apQuestArray, void* apFunctor);
    void GetRunningQuestTopicInfoFunctor_PickRandomTopic(void* apFunctor);
}

template <unsigned int BITS, unsigned int GEN>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    uint32_t m_uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
};

template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class TESTopic
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint8_t cTopicFlags;
};

class TESTopicInfo
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    TESTopic* pParentTopic;
    uint64_t unk28, unk30, unk38;
    uint32_t unk40;
    uint16_t usDataFlags;
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t unk00, unk08, unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESQuest
{
public:
    class GetAllMatchingInfosFunctor
    {
    public:
        GetAllMatchingInfosFunctor(
            BSTArray<TESTopicInfo*>* apMatchingInfos,
            BGSDialogueBranch* apBranch)
            : hActor()
            , hTarget()
        {
            pMatchingInfos = apMatchingInfos;
            bUnk10 = false;
            pPrevTopic = 0;
            pUnk20 = 0;
            bUnk28 = false;
            eType = DIALOGUE_TYPE_NONE;
            eSubtype = DIALOGUE_SUBTYPE_NONE;
            pBranch = apBranch;
            pKeyword = 0;
            bUnk48 = false;
        }

        BSTArray<TESTopicInfo*>* pMatchingInfos;
        BSPointerHandle<TESObjectREFR> hActor;
        BSPointerHandle<TESObjectREFR> hTarget;
        bool bUnk10;
        TESTopic* pPrevTopic;
        void* pUnk20;
        bool bUnk28;
        DIALOGUE_TYPE eType;
        DIALOGUE_SUBTYPE eSubtype;
        BGSDialogueBranch* pBranch;
        BGSKeyword* pKeyword;
        bool bUnk48;
    };

    bool GetAllMatchingInfos(GetAllMatchingInfosFunctor& arFunctor);
};

class AIProcess
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608;
    TESQuest* pExclusiveQuest;
};

class Actor : public TESObjectREFR
{
public:
    uint64_t unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410;
    AIProcess* pCurrentProcess;
};

class GetRunningQuestTopicInfoFunctor
{
public:
    explicit GetRunningQuestTopicInfoFunctor(BGSDialogueBranch* apBranch)
        : MatchingInfosA()
        , pSelectedInfo(0)
        , Functor(&MatchingInfosA, apBranch)
    {
    }

    BSTArray<TESTopicInfo*> MatchingInfosA;
    TESTopicInfo* pSelectedInfo;
    TESQuest::GetAllMatchingInfosFunctor Functor;
};

class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(
        DIALOGUE_TYPE aeType,
        DIALOGUE_SUBTYPE aeSubtype,
        TESObjectREFR* apActor,
        TESObjectREFR* apTarget,
        TESTopic* apPrevTopic,
        BGSDialogueBranch* apBranch,
        BGSKeyword* apKeyword);

    uint64_t unk00, unk08;
    uint64_t ImmediateEventsA[3];
    uint64_t StoryEventQueueA[3];
    uint64_t QueuedStartQuestsA[3];
    uint64_t RunningQuestsA[3];
    uint64_t QueuedStopQuestsA[3];
    uint64_t InfoClearQuestsA[3];
    uint64_t HelloTopicQuestsA[3];
    uint64_t GreetingTopicQuestsA[3];
};

// src: PC_PDB_2019 0x1407fa8e0
TESTopicInfo* BGSStoryTeller::GetRunningQuestTopicInfo(
    DIALOGUE_TYPE aeType,
    DIALOGUE_SUBTYPE aeSubtype,
    TESObjectREFR* apActor,
    TESObjectREFR* apTarget,
    TESTopic* apPrevTopic,
    BGSDialogueBranch* apBranch,
    BGSKeyword* apKeyword)
{
    BGSKeyword* pHelloKw = HelloTopicSubtypeKeyword_DO_pForm;
    BGSKeyword* pGoodbyeKw = IdleSubtypeKeyword_DO_pForm;

    GetRunningQuestTopicInfoFunctor dos(apBranch);
    dos.Functor.hActor = apActor->GetHandle();
    dos.Functor.hTarget = apTarget->GetHandle();
    dos.Functor.pPrevTopic = apPrevTopic;

    if (pHelloKw && apKeyword == pHelloKw)
    {
        dos.Functor.eSubtype = DIALOGUE_SUBTYPE_HELLO;
        dos.Functor.eType = DIALOGUE_TYPE_MISC;
        dos.Functor.pKeyword = 0;
    }
    else if (pGoodbyeKw && apKeyword == pGoodbyeKw)
    {
        dos.Functor.eSubtype = DIALOGUE_SUBTYPE_GOODBYE;
        dos.Functor.eType = DIALOGUE_TYPE_MISC;
        dos.Functor.pKeyword = 0;
    }
    else
    {
        dos.Functor.eSubtype = aeSubtype;
        dos.Functor.eType = aeType;
        dos.Functor.pKeyword = apKeyword;
    }

    Actor* pActor = (apActor->cFormType == 0x41) ? static_cast<Actor*>(apActor) : 0;
    if (pActor && pActor->pCurrentProcess->pExclusiveQuest)
    {
        pActor->pCurrentProcess->pExclusiveQuest->GetAllMatchingInfos(dos.Functor);
    }
    else
    {
        if (aeSubtype == DIALOGUE_SUBTYPE_HELLO)
        {
            BSTArray_ForEach_GetRunningQuestTopicInfoFunctor(HelloTopicQuestsA, &dos);
        }
        else if (aeSubtype == DIALOGUE_SUBTYPE_GREETING)
        {
            BSTArray_ForEach_GetRunningQuestTopicInfoFunctor(GreetingTopicQuestsA, &dos);
        }
        else
        {
            BSTArray_ForEach_GetRunningQuestTopicInfoFunctor(RunningQuestsA, &dos);
        }
    }

    GetRunningQuestTopicInfoFunctor_PickRandomTopic(&dos);

    if (dos.pSelectedInfo && (dos.pSelectedInfo->pParentTopic->cTopicFlags & 1))
    {
        dos.pSelectedInfo->usDataFlags |= 0x8000;
    }

    return dos.pSelectedInfo;
}
}   // namespace ns_BGSStoryTeller_GetRunningQuestTopicInfo
