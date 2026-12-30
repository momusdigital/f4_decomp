// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSPointerHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/TBO_InstanceData.h"
#include "types/TESTopicInfo.h"
#include "types/TESTopic.h"
#include "TESForm.h"
#include "enums/ContainerMenuMode.h"
#include "enums/DIALOGUE_TYPE.h"

// @f4 0x1405b6050  shared/tesforms/character/TESNPC.cpp:3740
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_TESNPC_Activate {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

// TESNPC::Activate: activation of an actor whose base is this NPC.

template <class T> static inline T& At(const void* p, size_t offset) { return *(T*)((uint8_t*)p + offset); }
template <class F> static inline F& VFn(const void* obj, size_t slot) { return (*(F**)obj)[slot]; }

class TESBoundObject { public: virtual ~TESBoundObject(); };
class TESObjectREFR;
typedef TESObjectREFR Actor;
class PlayerCharacter;

class TESNPC : public TESBoundObject {
public:
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aicount);
};

static inline Actor* GetAsActor(TESObjectREFR* ref) {
    return At<uint8_t>(ref, 0x1a) == 0x41 ? ref : 0;
}
static inline bool Bit(uint32_t value, int bit) { return (bool)((value >> bit) & 1); }

struct ActorStateFlags {
    uint32_t nMoveMode : 14;
    uint32_t nFlyState : 3;
    uint32_t nLifeState : 4;
    uint32_t nKnockState : 4;
};

static inline uint32_t LifeState(const Actor* a) { return At<ActorStateFlags>(a, 0x130).nLifeState; }

template <uint32_t N> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[N];
    };
    BSTSmallArrayHeapAllocator() : capacity(0), local(1) {}
    void* GetData() { return local ? buffer : heap; }
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<16>* alloc);

struct RemoveItemData {
    BSTSmallArrayHeapAllocator<16> alloc;
    BSTArrayBase base;
    TESBoundObject* object;
    int32_t count;
    int32_t kind;
    Actor* actor;
    void* extra0;
    void* extra1;

    RemoveItemData(TESBoundObject* a_object, int32_t a_count, int32_t a_kind, Actor* a_actor)
    {
        BSTArrayBase_ctor(&base);
        object = a_object;
        count = a_count;
        kind = a_kind;
        actor = a_actor;
        extra0 = 0;
        extra1 = 0;
    }
    void PushZero() {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&alloc);
        uint32_t index = base.AddUninitialized(functor, alloc.capacity, 4);
        if (index != 0xffffffff) {
            uint32_t* slot = (uint32_t*)alloc.GetData() + index;
            if (slot) *slot = 0;
        }
    }
    ~RemoveItemData() {
        if (alloc.GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&alloc);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};


struct BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* p = spInstanceData;
        if (p && p->DecRef() == 0) {
            delete p;
        }
    }
};

class TESQuest;
class DialogueItem {
public:
    DialogueItem();
    ~DialogueItem();
    bool FirstResponse();

    void* lResponses_pBuffer;
    void* unk08;
    void* unk10;
    TESTopicInfo* pCurrentTopicInfo;
    TESTopic* pTopic;
    TESQuest* pQuest;
    TESObjectREFR* pSpeaker;
    void* unk38;
};

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) DeleteThis();
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR {
    friend class TESNPC;
    static TESObjectREFR* pPlayerRefr;
public:
    virtual void unkV00();
    virtual void unkV01();
    virtual void unkV02();
    virtual void unkV03();
    virtual void unkV04();
    virtual void unkV05();
    virtual void unkV06();
    virtual void unkV07();
    virtual void unkV08();
    virtual void unkV09();
    virtual void unkV0a();
    virtual void unkV0b();
    virtual void unkV0c();
    virtual void unkV0d();
    virtual void unkV0e();
    virtual void unkV0f();
    virtual void unkV10();
    virtual void unkV11();
    virtual void unkV12();
    virtual void unkV13();
    virtual void unkV14();
    virtual void unkV15();
    virtual void unkV16();
    virtual void unkV17();
    virtual void unkV18();
    virtual void unkV19();
    virtual void unkV1a();
    virtual void unkV1b();
    virtual void unkV1c();
    virtual void unkV1d();
    virtual void unkV1e();
    virtual void unkV1f();
    virtual void unkV20();
    virtual void unkV21();
    virtual void unkV22();
    virtual void unkV23();
    virtual void unkV24();
    virtual void unkV25();
    virtual void unkV26();
    virtual void unkV27();
    virtual void unkV28();
    virtual void unkV29();
    virtual void unkV2a();
    virtual void unkV2b();
    virtual void unkV2c();
    virtual void unkV2d();
    virtual void unkV2e();
    virtual void unkV2f();
    virtual void unkV30();
    virtual void unkV31();
    virtual void unkV32();
    virtual void unkV33();
    virtual void unkV34();
    virtual void unkV35();
    virtual void unkV36();
    virtual void unkV37();
    virtual void unkV38();
    virtual void unkV39();
    virtual void unkV3a();
    virtual void unkV3b();
    virtual void unkV3c();
    virtual void unkV3d();
    virtual void unkV3e();
    virtual void unkV3f();
    virtual void unkV40();
    virtual void unkV41();
    virtual void unkV42();
    virtual void unkV43();
    virtual void unkV44();
    virtual void unkV45();
    virtual void unkV46();
    virtual void unkV47();
    virtual void unkV48();
    virtual void unkV49();
    virtual void unkV4a();
    virtual void unkV4b();
    virtual void unkV4c();
    virtual void unkV4d();
    virtual void unkV4e();
    virtual void unkV4f();
    virtual void unkV50();
    virtual void unkV51();
    virtual void unkV52();
    virtual void unkV53();
    virtual void unkV54();
    virtual void unkV55();
    virtual void unkV56();
    virtual void unkV57();
    virtual void unkV58();
    virtual void unkV59();
    virtual void unkV5a();
    virtual void unkV5b();
    virtual void unkV5c();
    virtual void unkV5d();
    virtual void unkV5e();
    virtual void unkV5f();
    virtual void unkV60();
    virtual void unkV61();
    virtual void unkV62();
    virtual void unkV63();
    virtual void unkV64();
    virtual void unkV65();
    virtual void unkV66();
    virtual void unkV67();
    virtual void unkV68();
    virtual void unkV69();
    virtual void unkV6a();
    virtual void unkV6b();
    virtual void unkV6c();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);

    ObjectRefHandle Actor_GetActorHandle();
    void IncRefCount() { At<NiRefObject>(this, 0x20).IncRefCount(); }
    void DecRefCount() { At<NiRefObject>(this, 0x20).DecRefCount(); }
};

class PlayerCharacter : public TESObjectREFR {
};

struct HandleEntry {
    uint32_t uiFlags;
    uint32_t pad;
    NiRefObject* pObj;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut) {
        uint32_t bits = arHandle.iBits;
        if (!bits) {
            arOut = 0;
            return false;
        }
        uint32_t idx = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx];
        NiRefObject* hobj = entry.pObj;
        T* ptr = hobj ? (T*)(hobj - 0x20) : 0;
        arOut = ptr;
        if (!(entry.uiFlags & 0x4000000) || (entry.uiFlags & 0x3e00000) != age ||
            ((uint32_t)At<NiRefObject>(arOut, 0x20).uiRefCount >> 11) != idx) {
            arOut = 0;
        }
        return arOut != 0;
    }
};

class AIProcess {
public:
    ObjectRefHandle GetCommandingActor() const;
    ObjectRefHandle GetTarget() const;
    float GetGreetingTimer() const;
    bool ProcessGreet(Actor* speaker, int a, int b, TESObjectREFR* c, void* d, bool e, bool f, bool g, bool h);
};

struct PackageSchedule {
    void* data;
    uint32_t size;
};

struct TESPackage {
    uint8_t pad00[0x24];
    uint8_t type;
    uint8_t pad25[0x50 - 0x25];
    PackageSchedule idles;
    PackageSchedule* GetIdles() { return &idles; }
};

struct UILayout {
    uint8_t pad00[0x18];
    uint8_t menuEvents;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern UILayout* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern const char* sNoPickpocketAgain_uValue_str;
extern const char str_empty[];
extern const float real_3f800000;
extern const float real_bf800000;
extern const float real_3f600000;
extern float fPlayerGreetingSameActorTimer_uValue_str;

int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

bool Actor_IsSneaking(Actor* actor);
bool Actor_CanBeActivated(Actor* actor);
int AIProcess_GetFadeState(void* process);
TESPackage* AIProcess_GetPackageThatIsRunning_2(void* process);
void AIProcess_SetDefaultHeadTrackTarget(void* process, Actor* a, Actor* b);
void AIProcess_SetPlayerActivated(void* process, bool on);
bool Actor_IsAlarmed(Actor* actor);
float Calendar_GetHour(void* p);
void AIProcess_SetLastTimeProcessed(void* process, float time, bool flag);
bool Actor_IsFleeing(Actor* actor);
bool CombatController_IsActoraCombatTarget(void* p, Actor* player);
void* ExtraDataList_GetPackageExtra(void* p);
void* ExtraDataList_GetPackageExtraTarget(void* p, uint32_t* out);
void ExtraDataList_SetPackageExtra(void* a, void* b, int c, void* d, bool e, bool f, bool g);
bool TESPackage_GetOncePerDay(void* p);
bool Calendar_GetDay(void* p);
void Actor_SetRunOnceExtraPackage(Actor* actor, void* p, bool flag);
void AIProcess_PackageDone(void* process, Actor* a, void* p);
void AIProcess_SetTargetActivated(void* process, bool flag);
bool Actor_IsKnockedOut(Actor* actor);
void ContainerMenu_OpenContainerMenu(Actor* actor, int a, int b);
void BGSAudio_PlayOneShot_BGSSoundDescriptorForm(void* p, int a, void* b, int c);
void BSTEventSource_MenuOpenCloseEvent_RegisterSink(void* p, void* q);
void* Actor_GetCurrentPackage(Actor* actor);
bool Actor_GetShouldAttackActor(Actor* a, Actor* b, char c);
bool AIProcess_EnterCombat(void* process, Actor* a, Actor* b, int c);
bool TESPackage_IsInterruptPackage(void* p);
void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* inst, TESBoundObject* object, void* data);
void Actor_PickpocketAlarm(Actor* a, Actor* b, BGSObjectInstance* inst, int32_t count);
void AIProcess_AddToProcedureIndexRunning(void* process, Actor* actor, int kind);
bool Actor_GetGhost(Actor* actor);
bool Actor_GetAllowPickpocket(Actor* actor);
bool Actor_IsAngryWithPlayer(Actor* actor);
bool AIProcess_GetPickpocketed(void* process);
void* Actor_GetNPC(Actor* actor);
void SendHUDMessage_ShowHUDMessage(const char* text, void* a, bool b, bool c);
void* PlayerCharacter_GetActorDoingPlayerCommand(Actor* player);
bool Actor_CanTalk(Actor* actor);
void* BGSStoryTeller_GetRunningQuestTopicInfo(void* p, int a, int b, TESObjectREFR* c, TESObjectREFR* d, void* e, void* f, void* g);
void AIProcess_SetTalkingtoPC(void* process, bool flag);
float AIProcess_GetAwarePlayerTimer(void* process);
void* TESObjectREFR_GetTopicInfoForPlayerGreeting(Actor* actor);
bool BGSScene_QPlayerDialogueScene(void* p);
void* TESTopicInfo_GetScene(void* p);
void BGSScene_SetPlayerWalkAway(void* p, bool flag);
bool TESTopic_InitDialogueItem(void* a, DialogueItem* t, Actor* b, Actor* c, void* d, void* e, void* f);
bool DialogueItem_NextResponse(void* t);
void Actor_StartGreetingPlayer(Actor* actor, void* speaker, bool flag);
void Actor_ForceDetect(Actor* a, Actor* b, int c, float d);
bool Actor_IsPointSubmergedMoreThan(Actor* actor, void* pos, void* p, float d);
void Actor_InterruptAttack(Actor* actor);
void Actor_InterruptCast(Actor* actor, int a);
void AIProcess_SetGreetingTimer(void* process, float value);

static inline NiPointer<TESObjectREFR> ResolveHandle(const ObjectRefHandle& h) {
    NiPointer<TESObjectREFR> sp;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(h, sp);
    return sp;
}

static inline bool IsPlayerTarget(Actor* target) {
    uint32_t id = At<uint32_t>(pPlayer, 0xd78);
    return target->Actor_GetActorHandle().iBits == id;
}

static inline bool UsesFurniture(void* p) {
    void* inner = At<void*>(p, 0xb0);
    return inner ? BGSScene_QPlayerDialogueScene(inner) : (bool)Bit(At<uint32_t>(p, 0xb8), 5);
}

static inline PlayerCharacter* GetPlayerSingleton() {
    return pPlayer;
}

static inline float ActorGetTimer(Actor* a) {
    AIProcess* p = At<AIProcess*>(a, 0x300);
    return p->GetGreetingTimer();
}

static inline int SelectGreetingTopic(TESObjectREFR* apItemActivated, void*& toPlayer, void*& fromPlayer) {
    int topic = 0x76;
    toPlayer = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_MISCELLANEOUS, topic, pPlayer, apItemActivated, 0, 0, 0);
    fromPlayer = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_MISCELLANEOUS, topic, apItemActivated, pPlayer, 0, 0, 0);
    if (!toPlayer ||
        (fromPlayer &&
         At<uint8_t>(At<void*>(At<void*>(fromPlayer, 0x20), 0x40), 0xf6) >
             At<uint8_t>(At<void*>(At<void*>(toPlayer, 0x20), 0x40), 0xf6)))
        topic = 0x58;
    return topic;
}

// src: PC_PDB_2019 0x1405b6050
bool TESNPC::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet,
                      int aicount) {
    Actor* activator = apActionRef ? GetAsActor(apActionRef) : 0;
    Actor* target = apItemActivated ? GetAsActor(apItemActivated) : 0;
    if (target && activator && At<void*>(activator, 0x300) && (Actor_IsSneaking(activator) || Actor_CanBeActivated(target)) &&
        !Bit(At<uint32_t>(target, 0x440), 3)) {

    AIProcess* process = At<AIProcess*>(target, 0x300);
    if (!process) return false;
    if (process->GetCommandingActor().iBits != 0 && !VFn<bool (*)(Actor*, int)>(target, 0xc0)(target, 0)) return false;
    if (At<uint32_t>(target, 0x378) == 0 && AIProcess_GetFadeState(process) != 0) return false;
    TESPackage* activatorPackage = AIProcess_GetPackageThatIsRunning_2(At<void*>(activator, 0x300));
    TESPackage* targetPackage = AIProcess_GetPackageThatIsRunning_2(process);
    if (activator == TESObjectREFR::pPlayerRefr && !VFn<bool (*)(Actor*, int)>(target, 0xc0)(target, 0)) {
        AIProcess_SetDefaultHeadTrackTarget(At<void*>(activator, 0x300), activator, target);
        AIProcess_SetPlayerActivated(process, true);
    }
    if (target == pPlayer && (At<uint8_t>(pPlayer, 0xdfc) & 8)) {
        if (Bit(At<uint32_t>(target, 0x2d0), 30) && Actor_IsAlarmed(target)) {
            AIProcess_SetLastTimeProcessed(process, Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar) - real_3f800000, true);
        }
        return false;
    }
    if (!VFn<bool (*)(Actor*, int)>(target, 0xc0)(target, 0)) {
        if (LifeState(target) == 3) return false;
        if (Bit(At<uint32_t>(target, 0x2d0), 31)) return false;
        if (Actor_IsFleeing(target) && !Bit(At<uint32_t>(target, 0x43c), 1)) {
            void* owner = At<void*>(target, 0x328);
            if (!owner) return false;
            if (!CombatController_IsActoraCombatTarget(owner, pPlayer)) return false;
        }
    }

    void* furniture = ExtraDataList_GetPackageExtra(At<void*>(activator, 0x100));
    if (activator != pPlayer && furniture && At<uint8_t>(furniture, 0x24) == 0xf) {
        void* actExtra = At<void*>(activator, 0x100);
        uint32_t slot;
        ExtraDataList_SetPackageExtra(actExtra, furniture, 4, ExtraDataList_GetPackageExtraTarget(At<void*>(target, 0x100), &slot), true,
                      true, false);
        if (TESPackage_GetOncePerDay(furniture)) Actor_SetRunOnceExtraPackage(activator, furniture, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
        AIProcess_PackageDone(At<void*>(target, 0x300), activator, furniture);
        VFn<void (*)(Actor*, uint32_t)>(target, 0xd)(target, 0x80000000);
    }
    if (activator != pPlayer && At<void*>(activator, 0x300)) AIProcess_SetTargetActivated(At<void*>(activator, 0x300), true);

    if ((VFn<bool (*)(Actor*)>(target, 0xfe)(target) && LifeState(target) != 7 && !Actor_IsKnockedOut(target)) ||
        (LifeState(target) == 7 && !Bit(At<uint32_t>(target, 0x43c), 9))) {
        if (activator == TESObjectREFR::pPlayerRefr) AIProcess_SetPlayerActivated(process, false);
        return true;
    }

    void* sub = &At<uint8_t>(target, 0x128);
    uint32_t mood = VFn<uint32_t (*)(void*)>(sub, 0x24)(sub);
    if (activator == pPlayer && !(mood == 0 || mood == 3 || mood == 7)) return true;
    if (LifeState(target) == 4) return false;

    if (VFn<bool (*)(Actor*, int)>(target, 0xc0)(target, 0) &&
        !(LifeState(target) == 7 && Bit(At<uint32_t>(target, 0x43c), 9))) {
        if (activator == pPlayer) {
            void* race = At<void*>(this, 0x1b8);
            if (race && At<void*>(race, 0x3c8)) BGSAudio_PlayOneShot_BGSSoundDescriptorForm(At<void*>(race, 0x3c8), 0, &At<uint8_t>(apItemActivated, 0xd0), 0);
            ContainerMenu_OpenContainerMenu(target, LOOT, 0);
            BSTEventSource_MenuOpenCloseEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuEvents, &At<uint8_t>(this, 0x218));
        } else if (apObjecttoGet && !dynamic_cast<TESNPC*>(apObjecttoGet)) {
            RemoveItemData data(apObjecttoGet, aicount, 4, activator);
            data.PushZero();
            apItemActivated->RemoveItem(data);
        }
        return true;
    }

    void* base = Actor_GetCurrentPackage(activator);
    if (At<ActorStateFlags>(target, 0x130).nLifeState != 6 &&
        At<ActorStateFlags>(target, 0x130).nLifeState != 7 &&
        !Bit(At<uint32_t>(target, 0x2d0), 31)) {
        if (activator != pPlayer && Actor_GetShouldAttackActor(activator, target, (char)0xff)) {
            if (AIProcess_EnterCombat(At<void*>(activator, 0x300), activator, target, 0)) return true;
        } else if (!Bit(At<uint32_t>(target, 0x2d0), 30) && Actor_GetShouldAttackActor(target, activator, (char)0xff) &&
                   !Actor_IsSneaking(activator) && AIProcess_EnterCombat(At<void*>(target, 0x300), target, activator, 0)) {
            return true;
        }
    }

    if (activator != TESObjectREFR::pPlayerRefr &&
        !(target == TESObjectREFR::pPlayerRefr && base &&
          (TESPackage_IsInterruptPackage(base) || At<uint8_t>(base, 0x24) == 0 || At<uint8_t>(base, 0x24) == 9))) {
        if (apObjecttoGet && !dynamic_cast<TESNPC*>(apObjecttoGet)) {
            RemoveItemData data(apObjecttoGet, aicount, 1, activator);
            data.PushZero();
            target->RemoveItem(data);
            BGSObjectInstance objInstance;
            BGSObjectInstance_ctor_TESForm(&objInstance, apObjecttoGet, 0);
            Actor_PickpocketAlarm(activator, target, &objInstance, aicount);
        } else if (base && At<uint8_t>(base, 0x24) == 2) {
            AIProcess_AddToProcedureIndexRunning(At<void*>(activator, 0x300), activator, 2);
        }
        return true;
    }

    if (activator == pPlayer && Actor_IsSneaking(pPlayer) && !Bit(At<uint32_t>(target, 0x2d0), 26) &&
        !Actor_GetGhost(target) && !Bit(At<uint32_t>(target, 0x43c), 1)) {
        if (!Actor_GetAllowPickpocket(target)) return true;
        if (Actor_IsAngryWithPlayer(target) || (!Actor_IsKnockedOut(target) && AIProcess_GetPickpocketed(At<void*>(target, 0x300)))) {
            void* name = &At<uint8_t>(Actor_GetNPC(target), 0x120);
            const char* text = VFn<const char* (*)(void*)>(name, 8)(name);
            char strTemp[0x104];
            FormatTextBuffer(strTemp, 0x104, "%s%s", text ? text : str_empty, sNoPickpocketAgain_uValue_str);
            SendHUDMessage_ShowHUDMessage(strTemp, 0, true, true);
            return false;
        }
        ContainerMenu_OpenContainerMenu(target, PICKPOCKET, 0);
        return true;
    }

    if (Actor_IsKnockedOut(target)) return true;
    if (PlayerCharacter_GetActorDoingPlayerCommand(pPlayer) == target) return true;
    if (!Actor_CanTalk(target)) return true;

    void* toPlayer;
    void* fromPlayer;
    int topic = SelectGreetingTopic(apItemActivated, toPlayer, fromPlayer);

    bool bGreeted = false;
    if (!toPlayer) {
        if (apActionRef == TESObjectREFR::pPlayerRefr &&
            (!VFn<bool (*)(Actor*)>(target, 0x4e)(target) || VFn<void* (*)(Actor*)>(target, 0x5c)(target))) {
            if (!(ActorGetTimer(pPlayer) > 0.0f) || IsPlayerTarget(target)) {
                bGreeted = true;
            } else {
                PlayerCharacter* p = GetPlayerSingleton();
                AIProcess* proc = At<AIProcess*>(p, 0x300);
                if (proc->ProcessGreet(p, DT_MISCELLANEOUS, topic, target, 0, false, false, false, false))
                    bGreeted = true;
            }
        }
    } else {
        bGreeted = true;
    }

    if (!bGreeted) {
        if (activator == pPlayer) {
            AIProcess_SetTalkingtoPC(At<void*>(target, 0x300), true);
            if (!(AIProcess_GetAwarePlayerTimer(At<void*>(target, 0x300)) > 0.0f)) {
                toPlayer = TESObjectREFR_GetTopicInfoForPlayerGreeting(target);
                if (toPlayer && VFn<void* (*)(Actor*)>(pPlayer, 0x5c)(pPlayer) &&
                    UsesFurniture(VFn<void* (*)(Actor*)>(pPlayer, 0x5c)(pPlayer)) &&
                    TESTopicInfo_GetScene(toPlayer) &&
                    TESTopicInfo_GetScene(toPlayer) != VFn<void* (*)(Actor*)>(pPlayer, 0x5c)(pPlayer))
                    BGSScene_SetPlayerWalkAway(VFn<void* (*)(Actor*)>(pPlayer, 0x5c)(pPlayer), true);
            }
            DialogueItem greetDialogue;
            bool started = false;
            if (toPlayer && activator == pPlayer)
                started = TESTopic_InitDialogueItem(At<void*>(toPlayer, 0x20), &greetDialogue, target, pPlayer, toPlayer, 0, 0);
            AIProcess_SetTalkingtoPC(At<void*>(target, 0x300), false);
            if (started && greetDialogue.FirstResponse() && DialogueItem_NextResponse(&greetDialogue)) {
                if (target == pPlayer) {
                    Actor_StartGreetingPlayer(activator, greetDialogue.pCurrentTopicInfo, true);
                } else {
                    Actor_ForceDetect(target, pPlayer, 0, real_bf800000);
                    Actor_StartGreetingPlayer(target, greetDialogue.pCurrentTopicInfo, true);
                }
            } else if (activator == pPlayer) {
                if (!Actor_IsPointSubmergedMoreThan(target, &At<uint8_t>(target, 0xd0), At<void*>(target, 0xb8), real_3f600000)) {
                    Actor_InterruptAttack(activator);
                    Actor_InterruptAttack(target);
                    NiPointer<TESObjectREFR> sptarget = ResolveHandle(At<AIProcess*>(target, 0x300)->GetTarget());
                    if (sptarget == pPlayer && targetPackage && targetPackage->type == 0) {
                        if (targetPackage->GetIdles() && targetPackage->GetIdles()->size == 0)
                            AIProcess_AddToProcedureIndexRunning(process, activator, 2);
                        else
                            AIProcess_AddToProcedureIndexRunning(process, target, 1);
                    }
                    Actor_InterruptCast(target, 0);
                    Actor_StartGreetingPlayer(target, 0, true);
                }
            } else {
                Actor_InterruptAttack(activator);
                Actor_InterruptAttack(target);
                if (activatorPackage->GetIdles() && activatorPackage->GetIdles()->size == 0)
                    AIProcess_AddToProcedureIndexRunning(At<void*>(activator, 0x300), activator, 2);
                else
                    AIProcess_AddToProcedureIndexRunning(At<void*>(activator, 0x300), activator, 1);
                VFn<void (*)(Actor*, bool, bool, int)>(activator, 0x52)(activator, true, true, 0);
                Actor_InterruptCast(target, 0);
            }
        }
    } else {
        if (topic != 0x76 && IsPlayerTarget(target) && ActorGetTimer(pPlayer) > 0.0f) {
            Actor_ForceDetect(target, pPlayer, 0, real_bf800000);
            Actor_StartGreetingPlayer(target, fromPlayer, true);
        } else {
            VFn<void (*)(Actor*, int)>(target, 0x61)(target, 0);
            VFn<void (*)(Actor*, int)>(pPlayer, 0x61)(pPlayer, 0);
            PlayerCharacter* p = GetPlayerSingleton();
            AIProcess* proc = At<AIProcess*>(p, 0x300);
            if (!proc->ProcessGreet(p, DT_MISCELLANEOUS, topic, apItemActivated, 0, false, false, false, false)) {
                Actor_ForceDetect(target, pPlayer, 0, real_bf800000);
                Actor_StartGreetingPlayer(target, fromPlayer, true);
            } else {
                At<uint8_t>(pPlayer, 0xe00) |= 0x40;
                At<uint32_t>(pPlayer, 0xd78) = target->Actor_GetActorHandle().iBits;
            }
            AIProcess_SetGreetingTimer(At<void*>(pPlayer, 0x300), fPlayerGreetingSameActorTimer_uValue_str);
            At<uint8_t>(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, 0x56) = 1;
        }
    }
    return true;
    }
    return false;
}
}   // namespace ns_TESNPC_Activate
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
