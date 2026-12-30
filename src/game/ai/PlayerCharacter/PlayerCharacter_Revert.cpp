// MATCH (f4check status match, 0 rows, no relocation errors; /O2 /GS- /MD /GR)
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include <float.h>
#include <new>
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "AITimeStamp.h"
#include "types/BGSSoundCategorySnapshot.h"
#include "BSSoundHandle.h"
#include "types/PlayerCamera.h"
#include "TESObjectREFR.h"
#include "types/TESQuestStageItem.h"
#include "types/TeleportPath.h"

class BGSLoadFormBuffer
{
public:
    unsigned char beforeFlags[0x40];
    unsigned int existingChangeFlags;
    unsigned int revertingChangeFlags;
    unsigned char loadFlags;
    unsigned char trailingBuffer[7];
};

static_assert(sizeof(BGSLoadFormBuffer) == 0x50, "load buffer extent");
class PlayerCharacter
{
public:
    virtual void Revert(BGSLoadFormBuffer* loadBuffer);
};
class PlayerCommandTypeEvent;

template <class Event>
class BSTValueEventSource
{
public:
    void BroadcastEvent();
    bool SetValueIfDifferent(const unsigned int&);

    bool Holds(const unsigned int& candidate) const
    {
        return hasValue && value == candidate;
    }

    void* eventSource;
    unsigned int value;
    bool hasValue;
    BSSpinLock lock;
};

class ViewCasterBase
{
public:
    void ResetViewCaster();
};

namespace PowerArmor
{
    BGSSoundCategorySnapshot* GetInteriorSoundCategorySnapshot();
}

namespace TESAudio
{
    void RemoveCategorySnapshot(const BGSSoundCategorySnapshot*);
    void StopPlayerHeartbeatSound();
}

namespace PerkUtilities
{
    void ClearHighlightedObjects();
    void RemoveGrenadeTrajectory();
}

extern float real_3f800000;
extern ViewCasterBase* BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern NiPoint3 NiPoint3_ZERO;
extern unsigned char ImageSpaceEffectModMenu_UsePowerArmorColor;

void Actor_Revert(Actor*, BGSLoadFormBuffer*);
void TESObjectREFR_SetScale(TESObjectREFR*, float);
void BSSoundHandle_Stop(BSSoundHandle*);

template <class Field, class Object>
static __forceinline Field& RevertField(Object& object, unsigned int offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<unsigned char*>(&object) + offset);
}

static __forceinline void ResetPlayerCommand(PlayerCharacter& player)
{
    BSSpinLock& lock = RevertField<BSSpinLock>(player, 0xb30);
    BSAutoLock<BSSpinLock> guard(lock);
    bool& hasCommand = RevertField<bool>(player, 0xb2c);
    if (hasCommand)
        hasCommand = false;
    RevertField<BSTValueEventSource<PlayerCommandTypeEvent> >(player, 0xb20).BroadcastEvent();
}

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern unsigned int PlayerCharacter_hPrisonContainer;
extern float fplayerDeathReloadTime;
extern float DialogueRotationInterp_fDuration;
extern float DialogueRotationInterp_fStartTime;
extern bool DialogueRotationInterp_bFinished;
extern unsigned __int64 appTimer_uiLastTime;
extern const float real_5f800000;

struct RevertHandle
{
    unsigned int iBits;
    RevertHandle& operator=(const RevertHandle& rhs)
    {
        iBits = rhs.iBits;
        return *this;
    }
};

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
void PlayerCharacter_DoShow1stPerson(PlayerCharacter*, bool);
void PlayerCharacter_StopRotation(PlayerCharacter*);
void PlayerCharacter_ShowPipboyLight(PlayerCharacter*, bool, bool);
void PlayerCharacter_DestroyMouseSprings(PlayerCharacter*);

struct PlayerActionReset
{
    float lastActionTime;
    RevertHandle referenceHandle;
    unsigned int action;
};

static __forceinline void ResetPlayerActions(PlayerCharacter& player)
{
    PlayerCharacter_hPrisonContainer = BSUntypedPointerHandle_21_5_hNull;
    RevertField<unsigned char>(player, 0xdfd) &= 0x3d;
    RevertField<unsigned char>(player, 0xdfd) |= 0x40;
    RevertField<unsigned char>(player, 0xe00) &= 0xfb;
    RevertField<unsigned char>(player, 0xdfe) &= 0xfc;
    fplayerDeathReloadTime = -1.0f;
    RevertField<void*>(player, 0xc78) = nullptr;
    RevertField<unsigned int>(player, 0xcb0) = 0;
    RevertField<float>(player, 0xcb4) = 0.0f;
    RevertField<float>(player, 0xcb8) = 0.0f;
    PlayerCharacter_DoShow1stPerson(&player, true);

    RevertField<unsigned char>(player, 0xdfe) &= 0xdf;
    RevertField<unsigned int>(player, 0xa60) = 0;
    if (!DialogueRotationInterp_bFinished)
    {
        PlayerCharacter_StopRotation(&player);
        if (!DialogueRotationInterp_bFinished)
        {
            const __int64 rawTicks = static_cast<__int64>(appTimer_uiLastTime);
            float ticks = static_cast<float>(rawTicks);
            if (rawTicks < 0)
                ticks += real_5f800000;
            const float expireTime = DialogueRotationInterp_fStartTime + DialogueRotationInterp_fDuration;
            DialogueRotationInterp_bFinished = ticks >= expireTime;
        }
    }

    RevertField<unsigned char>(player, 0xdfc) &= 0xbf;
    RevertField<unsigned char>(player, 0xdfd) &= 0xfd;
    const AITimeStamp warnToLeave = {-FLT_MAX};
    RevertField<unsigned char>(player, 0xcf2) = 0;
    RevertField<AITimeStamp>(player, 0xa18) = warnToLeave;
    RevertField<int>(player, 0xa08) = 0;
    RevertField<float>(player, 0xa0c) = 0.0f;
    RevertField<int>(player, 0xa10) = 0;
    RevertField<float>(player, 0xa14) = 0.0f;
    RevertField<unsigned int>(player, 0xb6c) = 0;
    RevertField<unsigned int>(player, 0xbb0) = 0;
    const AITimeStamp usingTeleportDoor = {-FLT_MAX};
    RevertField<AITimeStamp>(player, 0xa1c) = usingTeleportDoor;

    PlayerActionReset (&actions)[15] = RevertField<PlayerActionReset[15]>(player, 0xa64);
    for (unsigned int i = 0; i < 15; ++i)
    {
        actions[i].action = 16;
        actions[i].referenceHandle = reinterpret_cast<const RevertHandle&>(BSUntypedPointerHandle_21_5_hNull);
        actions[i].lastActionTime = -1.0f;
    }
    RevertField<unsigned int>(player, 0xb18) = 15;
    unsigned int (&crimeCounts)[7] = RevertField<unsigned int[7]>(player, 0xbe0);
    for (unsigned int i = 0; i < 7; ++i)
        crimeCounts[i] = 0;
    RevertField<int>(player, 0xa50) = 0;
    RevertField<unsigned __int64>(player, 0xc10) = 0;
    if ((RevertField<unsigned char>(player, 0xe02) & 0x20u) == 0)
        RevertField<unsigned __int64>(player, 0xc08) = GetTickCount64();

    PlayerCharacter_ShowPipboyLight(&player, false, false);
    PlayerCharacter_DestroyMouseSprings(&player);
}

static __forceinline void ClearRevertArray(PlayerCharacter&, unsigned int);


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RevertReferenceHandle;
static_assert(sizeof(RevertReferenceHandle) == sizeof(unsigned int), "reference handle size");

void BSSimpleList_RemoveAll(BSSimpleList<RevertReferenceHandle>*,
    void (*)(RevertReferenceHandle*, void*), void*);
void BSSimpleList_TESQuestStageItem_RemoveAll(BSSimpleList<TESQuestStageItem*>*,
    void (*)(TESQuestStageItem**, void*), void*);

template <class Item>
static __forceinline void ClearRevertListLinks(BSSimpleList<Item>& list,
    void (*removeItems)(BSSimpleList<Item>*, void (*)(Item*, void*), void*))
{
    while (list.m_pkNext)
    {
        BSSimpleList<Item>* next = list.m_pkNext->m_pkNext;
        list.m_pkNext->m_pkNext = nullptr;
        BSSimpleList<Item>* node = list.m_pkNext;
        if (node)
        {
            removeItems(node, nullptr, nullptr);
            MemoryManager::Instance().Deallocate(node, false);
        }
        list.m_pkNext = next;
    }
}

static __forceinline void ClearPlayerQuestListStorage(PlayerCharacter& player)
{
    BSSimpleList<RevertReferenceHandle>& dropped =
        RevertField<BSSimpleList<RevertReferenceHandle> >(player, 0x880);
    ClearRevertListLinks(dropped, BSSimpleList_RemoveAll);
    dropped.m_item.iBits = 0;

    ClearRevertArray(player, 0x7d8);

    BSSimpleList<TESQuestStageItem*>& questLog =
        RevertField<BSSimpleList<TESQuestStageItem*> >(player, 0x7c8);
    ClearRevertListLinks(questLog, BSSimpleList_TESQuestStageItem_RemoveAll);
    questLog.m_item = nullptr;
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class TESQuest;

class QuestTargetArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~QuestTargetArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct QuestTargetEntry
{
    TESQuest* key;
    QuestTargetArray* value;
    QuestTargetEntry* next;
};

static_assert(sizeof(QuestTargetEntry) == 0x18, "quest target entry stride");

void BSTScatterTableKernel_NoOpFunctor_QuestTargetArray(const void*, const void*);

static __forceinline void LockRevertSpinLock(BSSpinLock& lock)
{
    const unsigned long id = GetCurrentThreadId();
    if (lock.owningThread == id)
    {
        _InterlockedIncrement((long*)&lock.lockCount);
        return;
    }

    struct S1_yields { unsigned int v; } yields_s; yields_s.v = 0;
    while (_InterlockedCompareExchange((long*)&lock.lockCount, 1, 0) != 0)
    {
        if (yields_s.v < 10000)
        {
            ++yields_s.v;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    lock.owningThread = id;
    _mm_mfence();
}

struct QuestTargetIterator
{
    static bool IsEmptySlot(const QuestTargetEntry* entry, const QuestTargetEntry* end)
    {
        return entry < end && !entry->next;
    }
    QuestTargetEntry* first;
    QuestTargetEntry* last;

    __forceinline QuestTargetIterator(QuestTargetEntry* begin, QuestTargetEntry* end)
        : first(begin), last(end) {}

    enum StartPosition
    {
        FirstOccupied
    };

    __forceinline QuestTargetIterator(QuestTargetEntry* begin, QuestTargetEntry* end, StartPosition)
    {
        while (IsEmptySlot(begin, end))
            ++begin;
        first = begin;
        last = end;
    }

    __forceinline QuestTargetIterator& operator++()
    {
        do
        {
            ++first;
        } while (first < last && !first->next);
        return *this;
    }

    bool operator!=(const QuestTargetIterator& other) const { return first != other.first; }
    bool IsValid() const { return first != nullptr; }
    QuestTargetEntry* operator->() const { return first; }
};

template <class Entry>
struct RevertScatterTable
{
    unsigned char flags[0xc];
    unsigned int capacity;
    unsigned int freeEntries;
    unsigned int allocationCursor;
    Entry* sentinel;
    unsigned char allocator[8];
    Entry* entries;

    __forceinline void Clear(void (*visit)(const void*, const void*))
    {
        Entry* current = entries;
        if (current)
        {
            unsigned int remaining = capacity;
            while (remaining != 0)
            {
                --remaining;
                if (current->next)
                {
                    visit(&current->key, &current->value);
                    current->next = nullptr;
                }
                ++current;
            }
        }
        else
        {
            capacity = 0;
        }
        const unsigned int unused = capacity;
        freeEntries = unused;
        allocationCursor = unused;
    }
};

struct QuestTargetTable : public RevertScatterTable<QuestTargetEntry>
{

    __forceinline QuestTargetIterator Begin() const
    {
        QuestTargetEntry* first = nullptr;
        QuestTargetEntry* last = nullptr;
        QuestTargetEntry* const storage = entries;
        if (storage)
        {
            first = storage;
            last = storage + capacity;
            while (QuestTargetIterator::IsEmptySlot(first, last))
                ++first;
        }
        return QuestTargetIterator(first, last);
    }

    __forceinline QuestTargetIterator End() const
    {
        QuestTargetEntry* end = entries ? entries + capacity : nullptr;
        return QuestTargetIterator(end, end);
    }

};

static_assert(offsetof(QuestTargetTable, entries) == 0x28, "quest target table entries");

static __forceinline void ClearPlayerQuestTargetStorage(PlayerCharacter& player)
{
    BSSpinLock& lock = RevertField<BSSpinLock>(player, 0x630);
    LockRevertSpinLock(lock);

    QuestTargetTable& table = RevertField<QuestTargetTable>(player, 0x7f0);
    auto&& it = table.Begin();
    QuestTargetArray* pcurrQTA;
    for (;;)
    {
        auto&& end = table.End();
        const bool hasEntry = it != end;
        if (!hasEntry)
            break;

        if (it.IsValid())
            pcurrQTA = it->value;
        if (pcurrQTA)
        {
            pcurrQTA->~QuestTargetArray();
            MemoryManager::Instance().Deallocate(pcurrQTA, false);
        }
        ++it;
    }
    table.Clear(BSTScatterTableKernel_NoOpFunctor_QuestTargetArray);
    lock.Unlock();
}


class PlayerAutoAimActorEvent;

namespace CustomMarkerUpdate
{
    struct Event {};
}

typedef BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator> CustomMarkerEventSinks;
void BSTArray_DestructItems_CustomMarkerUpdate(CustomMarkerEventSinks*, unsigned int, unsigned int);

class RevertMarkerEventSinkArray : public CustomMarkerEventSinks
{
public:
    ~RevertMarkerEventSinkArray()
    {
        if (data)
        {
            BSTArray_DestructItems_CustomMarkerUpdate(this, 0, size);
            Deallocate();
            size = 0;
        }
    }
};

class RevertMarkerEventLock : public BSSpinLock
{
public:
    __forceinline RevertMarkerEventLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <>
class BSTEventSource<CustomMarkerUpdate::Event>
{
public:
    __forceinline BSTEventSource() : cNotifying(0) {}

    RevertMarkerEventLock mLock;
    RevertMarkerEventSinkArray pSinksA;
    RevertMarkerEventSinkArray pPendingRegistersA;
    RevertMarkerEventSinkArray pPendingUnregistersA;
    unsigned char cNotifying;
};

static_assert(sizeof(BSTEventSource<CustomMarkerUpdate::Event>) == 0x58, "marker event source size");

extern BSTEventSource<CustomMarkerUpdate::Event> evtSource_PlayerCharacter_6;
extern unsigned int S28_PlayerCharacter;
void atexit_CustomMarkerUpdate_anonymous_namespace_QEventSource_evtSource();

namespace CustomMarkerUpdate
{
    namespace
    {
        __forceinline BSTEventSource<Event>& QEventSource()
        {
            if ((S28_PlayerCharacter & 1) == 0)
            {
                S28_PlayerCharacter |= 1;
                ::new (&evtSource_PlayerCharacter_6) BSTEventSource<Event>;
                atexit(atexit_CustomMarkerUpdate_anonymous_namespace_QEventSource_evtSource);
            }
            return evtSource_PlayerCharacter_6;
        }
    }
}

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern BSSpinLock MapMarkerLock;
void PlayerCharacter_RemovePlayerMapMarker(PlayerCharacter*);
void BSTEventSource_CustomMarkerUpdate_Event_Notify(BSTEventSource<CustomMarkerUpdate::Event>*, const CustomMarkerUpdate::Event&);

struct RevertSimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    __forceinline void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

static_assert(sizeof(RevertSimpleArray) == 0x18, "array size");

static __forceinline void ClearRevertArray(PlayerCharacter& player, unsigned int offset)
{
    RevertField<RevertSimpleArray>(player, offset).Clear();
}

static __forceinline void ResetVelocityAndMarker(PlayerCharacter& player)
{
    const AITimeStamp resetTime = {0.0f};
    RevertField<NiPoint3>(player, 0x72c) = NiPoint3_ZERO;
    RevertField<AITimeStamp>(player, 0xcd0) = resetTime;
    ClearRevertArray(player, 0x750);
    RevertField<void*>(player, 0x9f8) = nullptr;
    RevertField<void*>(player, 0xa00) = nullptr;
    PlayerCharacter_RemovePlayerMapMarker(&player);
    RevertField<RevertHandle>(player, 0xd90) = reinterpret_cast<const RevertHandle&>(BSUntypedPointerHandle_21_5_hNull);
    RevertField<TeleportPath*>(player, 0xd98)->Clear();
}

template <class Event>
__forceinline bool BSTValueEventSource<Event>::SetValueIfDifferent(const unsigned int& nextValue)
{
    LockRevertSpinLock(lock);
    const bool hadValue = hasValue;
    struct S1_changed { bool v; } changed_s;
    changed_s.v = hadValue ? !Holds(nextValue) : !Holds(nextValue);
    if (changed_s.v)
    {
        value = nextValue;
        if (!hadValue)
            hasValue = true;
        BroadcastEvent();
    }
    lock.Unlock();
    return changed_s.v;
}

static __forceinline void ResetMapAndAutoAim(PlayerCharacter& player)
{
    LockRevertSpinLock(MapMarkerLock);
    ClearRevertArray(player, 0x738);
    MapMarkerLock.Unlock();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > invalidHandle;
    invalidHandle.iBits = BSUntypedPointerHandle_21_5_hNull;
    RevertField<BSTValueEventSource<PlayerAutoAimActorEvent> >(player, 0xc50)
        .SetValueIfDifferent(invalidHandle.iBits);
}

void BSTScatterTableKernel_NoOpFunctor_CrimeGoldStruct(const void*, const void*);
void BSTScatterTableKernel_NoOpFunctor_SayOnceTimeStampStruct(const void*, const void*);
void BSTScatterTableKernel_NoOpFunctor_StolenItemValueStruct(const void*, const void*);
void BSTScatterTableKernel_NoOpFunctor_FriendshipFactionsStruct(const void*, const void*);

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > RevertActorHandle;
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const RevertActorHandle&, Actor*&);
void Actor_ClearCachedFactionFightReaction_bool(Actor*, bool);

template <class Key, unsigned int ValueSize>
struct RevertScatterEntry
{
    Key key;
    unsigned char value[ValueSize];
    RevertScatterEntry* next;
};

typedef RevertScatterEntry<unsigned __int64, 16> LargeRevertScatterEntry;
typedef RevertScatterEntry<unsigned int, 12> RevertScatterEntry32;
typedef RevertScatterEntry<unsigned __int64, 8> RevertScatterEntry64;
static_assert(sizeof(LargeRevertScatterEntry) == 0x20, "large scatter entry stride");
static_assert(sizeof(RevertScatterEntry32) == 0x18, "scatter entry stride with 32-bit key");
static_assert(sizeof(RevertScatterEntry64) == 0x18, "scatter entry stride with 64-bit key");
static_assert(offsetof(RevertScatterTable<RevertScatterEntry64>, entries) == 0x28, "scatter table entries");

template <class Entry>
static __forceinline void ClearRevertScatterTable(PlayerCharacter& player, unsigned int offset,
    void (*visit)(const void*, const void*))
{
    RevertField<RevertScatterTable<Entry> >(player, offset).Clear(visit);
}

struct ResolvedRevertActor
{
    Actor* pointer;
};

static __forceinline void ResetPlayerFactionAndTargetState(PlayerCharacter& player)
{
    ClearRevertScatterTable<LargeRevertScatterEntry>(player, 0x638, BSTScatterTableKernel_NoOpFunctor_CrimeGoldStruct);
    ClearRevertScatterTable<RevertScatterEntry32>(player, 0x820, BSTScatterTableKernel_NoOpFunctor_SayOnceTimeStampStruct);

    RevertActorHandle& identity = RevertField<RevertActorHandle>(player, 0xcec);
    ResolvedRevertActor resolved = {nullptr};
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(identity, resolved.pointer);
    if (resolved.pointer)
    {
        resolved.pointer->BSHandleRefObject::DecRefCount();
        identity.iBits = BSUntypedPointerHandle_21_5_hNull;
        Actor_ClearCachedFactionFightReaction_bool(reinterpret_cast<Actor*>(&player), true);
    }

    ClearRevertScatterTable<RevertScatterEntry64>(player, 0x668, BSTScatterTableKernel_NoOpFunctor_StolenItemValueStruct);
    RevertField<unsigned char>(player, 0xdff) &= 0xfb;
    RevertField<void*>(player, 0xcf8) = nullptr;
    RevertField<unsigned int>(player, 0xa30) = 0;
    RevertField<void*>(player, 0xa28) = nullptr;
    ClearRevertScatterTable<RevertScatterEntry64>(player, 0x6c8, BSTScatterTableKernel_NoOpFunctor_FriendshipFactionsStruct);

    const unsigned char previousFlags = RevertField<unsigned char>(player, 0xdff);
    RevertField<unsigned char>(player, 0xdfc) &= 0x7f;
    RevertField<unsigned char>(player, 0xe00) &= 0xfe;
    const unsigned char newFlags = (previousFlags & 0x1f) | 0x20;
    RevertField<unsigned char>(player, 0xcf1) = 0;
    RevertField<unsigned char>(player, 0xdff) = newFlags;
    RevertField<unsigned int>(player, 0xbb8) = BSUntypedPointerHandle_21_5_hNull;
}

class TESImageSpaceModifier
{
public:
    static TESImageSpaceModifier* GetConcussion();
};

class ImageSpaceModifierInstanceForm
{
public:
    static void Stop(TESImageSpaceModifier*);
};

namespace RadioManager
{
    void EnablePlayerRadio(bool, bool);
    void TunePlayerRadio(float, bool);
}

namespace SendHUDMessage
{
    void HideStealthMeter();
}

extern float fAiControlTimer;
extern float fConcussionIModTimer;
extern bool bshouldPlayLowHealthIMod;
extern bool bShouldPlayConcussionIMod;
extern TESImageSpaceModifier* pLowHealthIMod;
void PlayerCharacter_ClearLastOneHandItems(PlayerCharacter*);

class Entry
{
public:
    virtual ~Entry();
};

struct PlayerLightEntry
{
    NiRefObject* object;
    bool enabled;
};

static_assert(sizeof(PlayerLightEntry) == 0x10, "player light entry stride");

struct RevertOwnedItemIterator
{
    explicit RevertOwnedItemIterator(Entry** list) : pointer(list) {}

    Entry** pointer;

    bool operator!=(const RevertOwnedItemIterator& other) const { return pointer != other.pointer; }
    Entry* operator*() const { return *pointer; }
    RevertOwnedItemIterator& operator++() { ++pointer; return *this; }
};

class RevertOwnedItems : public RevertSimpleArray
{
public:
    __forceinline RevertOwnedItemIterator Begin() const
    {
        if (!size)
            return RevertOwnedItemIterator(nullptr);
        return RevertOwnedItemIterator(static_cast<Entry**>(data));
    }

    __forceinline RevertOwnedItemIterator End() const
    {
        if (!size)
            return RevertOwnedItemIterator(nullptr);
        return RevertOwnedItemIterator(static_cast<Entry**>(data) + size);
    }
};

static __forceinline void ResetRevertEffects(PlayerCharacter& player)
{
    struct OwnedEffectState
    {
        RevertOwnedItems* items;
        unsigned char reserved[8];
        void* currentEffect;
    };
    static_assert(offsetof(OwnedEffectState, currentEffect) == 0x10, "owned effect state layout");
    OwnedEffectState& effects = RevertField<OwnedEffectState>(player, 0xd00);
    RevertOwnedItems& items = *effects.items;
    effects.currentEffect = nullptr;

    auto&& first = items.Begin();
    const RevertOwnedItemIterator last = items.End();
    for (; first != last; ++first)
        delete *first;
    items.Clear();

    ClearRevertArray(player, 0x768);
    RevertField<unsigned char>(player, 0xe00) &= 0xfd;
    RevertField<float>(player, 0xb9c) = 0.0f;
    RevertField<float>(player, 0xba0) = -1.0f;
    RevertField<float>(player, 0xba4) = 0.0f;
    fAiControlTimer = 0.0f;
    TESAudio::StopPlayerHeartbeatSound();
    TESImageSpaceModifier* lowHealth = pLowHealthIMod;
    bshouldPlayLowHealthIMod = false;
    ImageSpaceModifierInstanceForm::Stop(lowHealth);
    bShouldPlayConcussionIMod = false;
    fConcussionIModTimer = -1.0f;
    ImageSpaceModifierInstanceForm::Stop(TESImageSpaceModifier::GetConcussion());

    const unsigned char previousFlags = RevertField<unsigned char>(player, 0xe01);
    RevertField<unsigned char>(player, 0xe00) &= 0x1f;
    RevertField<unsigned int>(player, 0xd3c) = 4;
    RevertField<void*>(player, 0xd48) = nullptr;
    RevertField<unsigned int>(player, 0xd50) = 0;
    RevertField<unsigned char>(player, 0xe01) = (previousFlags & 0xf3) | 3;
    PlayerCharacter_ClearLastOneHandItems(&player);
}

static __forceinline void ResetPlayerCoverAndLights(PlayerCharacter& player, BGSLoadFormBuffer* loadBuffer)
{
    RevertField<unsigned char>(player, 0xe01) &= 0xef;
    RevertField<unsigned int>(player, 0x9f0) = 0;
    RevertField<void*>(player, 0xd28) = nullptr;
    RevertField<NiPoint3>(player, 0x698) = NiPoint3_ZERO;
    RevertField<NiPoint3>(player, 0x6a4) = NiPoint3_ZERO;
    RevertField<float>(player, 0x6b0) = -FLT_MAX;
    RevertField<unsigned int>(player, 0x6b4) = 0;
    RevertField<unsigned int>(player, 0x6b8) = 0;
    RevertField<unsigned int>(player, 0x6bc) = 0;
    RevertField<unsigned char>(player, 0x6c0) = 0;
    RadioManager::EnablePlayerRadio(false, false);
    RadioManager::TunePlayerRadio(0.0f, false);

    RevertField<unsigned int>(player, 0xd58) = BSUntypedPointerHandle_21_5_hNull;
    RevertField<NiPoint3>(player, 0xd5c) = NiPoint3_ZERO;
    TESForm* form = RevertField<TESForm*>(player, 0xd80);
    RevertField<void*>(player, 0xd70) = nullptr;
    form->Revert(loadBuffer);

    RevertField<unsigned char>(player, 0xe01) &= 0x7f;
    typedef BSTArray<PlayerLightEntry, BSTArrayHeapAllocator> LightArray;
    LightArray& lights = RevertField<LightArray>(player, 0x7b0);
    PlayerLightEntry* current = static_cast<PlayerLightEntry*>(lights.data);
    if (current)
    {
        const unsigned int count = lights.size;
        if (count)
        {
            size_t remaining = count;
            do
            {
                if (current->object)
                    current->object->DecRefCount();
                ++current;
            } while (--remaining);
        }
        lights.Deallocate();
        lights.size = 0;
    }

    RevertField<float>(player, 0xce0) = 0.0f;
    SendHUDMessage::HideStealthMeter();
    ClearRevertArray(player, 0xdb0);
    if (RevertField<void*>(player, 0x9d8))
        RevertField<unsigned int>(player, 0x9e8) = 0;
}

static __forceinline void RestoreNavmeshPositionAndAudio(PlayerCharacter& player)
{
    RevertField<NiPoint3>(player, 0x710) = NiPoint3_ZERO;
    RevertField<unsigned char>(player, 0xe02) &= 0xf3;
    RevertField<void*>(player, 0xda0) = nullptr;

    BGSSoundCategorySnapshot* snapshot = PowerArmor::GetInteriorSoundCategorySnapshot();
    if (snapshot)
        TESAudio::RemoveCategorySnapshot(snapshot);
    BSSoundHandle_Stop(&RevertField<BSSoundHandle>(player, 0xda8));
    PerkUtilities::ClearHighlightedObjects();
    PerkUtilities::RemoveGrenadeTrajectory();
    RevertField<unsigned char>(player, 0xe02) &= 0xfe;
    ImageSpaceEffectModMenu_UsePowerArmorColor = 0;
    RevertField<unsigned char>(player, 0xdf4) = 0;
}

struct RevertSmallArrayState
{
    unsigned int allocation;
    unsigned char storage[0x24];
    unsigned int size;
};

static_assert(offsetof(RevertSmallArrayState, size) == 0x28, "small-array count");

struct RevertPlayerCharacterEvent
{
    unsigned char value;
};

extern RevertSmallArrayState SpellExpiredFeedback_DataA;
extern void* BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent;
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_RevertPlayerCharacterEvent;
void BSTSmallArrayHeapAllocatorCore_Deallocate(RevertSmallArrayState*);
void* BSTGlobalEvent_EventSource_RevertPlayerCharacterEvent_ctor(void*, void*);
void BSTEventSource_RevertPlayerCharacterEvent_Notify(void*, const RevertPlayerCharacterEvent&);

static __forceinline void FinishPlayerRevert(PlayerCharacter& player)
{
    RevertSmallArrayState& array = SpellExpiredFeedback_DataA;
    if ((array.allocation & 0x80000000u) || RevertField<void*>(array, 8))
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&array);
        array.size = 0;
    }
    RevertField<unsigned char>(player, 0xdfc) &= 0xfc;
    RevertField<unsigned int>(player, 0xdf8) = 0;
    bool& pending = RevertField<bool>(player, 0xdf0);
    if (pending)
        pending = false;
    const RevertPlayerCharacterEvent event = {};
    RevertField<unsigned int>(player, 0xd88) = 0xffffffffu;

    void* source = BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent;
    if (!source)
    {
        source = BSTGlobalEvent_EventSource_RevertPlayerCharacterEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_RevertPlayerCharacterEvent, static_cast<unsigned char*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
        BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent = source;
    }
    BSTEventSource_RevertPlayerCharacterEvent_Notify(static_cast<unsigned char*>(source) + 0x10, event);
}

// src: PC_PDB_2019 0x140eabfe0
void PlayerCharacter::Revert(BGSLoadFormBuffer* loadBuffer)
{
    PlayerCharacter& player = *this;
    Actor_Revert(reinterpret_cast<Actor*>(&player), loadBuffer);
    if (static_cast<bool>((loadBuffer->revertingChangeFlags >> 4) & 1))
        TESObjectREFR_SetScale(reinterpret_cast<TESObjectREFR*>(&player), real_3f800000);
    BSTSingletonSDMBase_pinstanceS_ViewCaster->ResetViewCaster();
    ResetPlayerCommand(player);
    ResetPlayerActions(player);
    ClearPlayerQuestListStorage(player);
    ClearPlayerQuestTargetStorage(player);
    ResetVelocityAndMarker(player);
    BSTEventSource<CustomMarkerUpdate::Event>& markerSource = CustomMarkerUpdate::QEventSource();
    const CustomMarkerUpdate::Event markerChanged;
    BSTEventSource_CustomMarkerUpdate_Event_Notify(&markerSource, markerChanged);
    ResetMapAndAutoAim(player);
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->Revert(loadBuffer);
    ResetPlayerFactionAndTargetState(player);

    ResetRevertEffects(player);
    ResetPlayerCoverAndLights(player, loadBuffer);
    RestoreNavmeshPositionAndAudio(player);
    FinishPlayerRevert(player);
}
