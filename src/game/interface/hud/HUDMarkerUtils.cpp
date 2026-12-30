// Functions of game/interface/hud/HUDMarkerUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <utility>
#include <memory>
#include "BSFixedString.h"
#include <new>
#include "shared/CountedList.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "BSTSingletonImplicit.h"
#include "TESForm.h"
#include "types/BGSBaseAlias.h"

// @f4 0x140a3bcd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMarkerUtils_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMarkerUtils_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDMarkerUtils_lambda_3917b636_operator_call

// @f4 0x140a3bd20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMarkerUtils_lambda_4b841932_operator_call {
struct QueuedEntry {
    char pad0[0xc];
    volatile uint32_t flags;
};

struct PendingEntryQueue {
    void* head;
};

struct EntryQueueOwner {
    char pad0[0x100];
    PendingEntryQueue pendingQueue;
};

extern EntryQueueOwner* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(PendingEntryQueue* queue, QueuedEntry* entry);

struct PendingEntryCollector {
    bool HUDMarkerUtils_lambda_4b841932_operator_call(QueuedEntry** entryRef);
};

// Queues the entry when its state bits read 1 or 2
// src: reasoned name
bool PendingEntryCollector::HUDMarkerUtils_lambda_4b841932_operator_call(QueuedEntry** aHandle)
{
    EntryQueueOwner* owner = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    QueuedEntry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&owner->pendingQueue, entry);
        state = entry->flags;
    }
    return true;
}
}   // namespace ns_HUDMarkerUtils_lambda_4b841932_operator_call

// @f4 0x140a3bd70  game/interface/hud/HUDMarkerUtils.cpp:211
class ModeSource;

extern ModeSource* pPlayer_2;  // the object asked
extern float fSurvivalCompassLocationMaxDist_uValue_str;  // the value in mode 6
extern float fHUDCompassLocationMaxDist_uValue_str;  // the value otherwise

uint32_t PlayerCharacter_GetDifficultyLevel(ModeSource* source);  // the current mode

// src: reasoned name. Picks the setting for the current mode (6 or any other).
float HUDMarkerUtils_GetLocationMaxDistance()
{
    if (PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6) {
        return fSurvivalCompassLocationMaxDist_uValue_str;
    }
    return fHUDCompassLocationMaxDist_uValue_str;
}

// @f4 0x140a3bdb0  game/interface/hud/HUDMarkerUtils.cpp:218
namespace ns_HUDMarkerUtils_GetHostileEnemyMaxDistance {
// src: PC_PDB_2019 0x140a3bdb0 (HUDMarkerUtils::GetHostileEnemyMaxDistance, Game/Interface/HUD/HUDMarkerUtils.cpp)
// How far away hostile enemies show on the compass: the player's Perception scaled by the compass game settings
// (the Survival ones on Survival difficulty).

enum DifficultyLevel
{
    DIFFICULTY_SURVIVAL = 6
};

class ActorValueInfo;

// src: PC_PDB_2019 (reduced: only the value this function reads)
class ActorValue
{
public:
    char pad000[0x170];
    ActorValueInfo* pPerception;  // 170
};


// src: PC_PDB_2019 (vtable order)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class PlayerCharacter
{
public:
    DifficultyLevel GetDifficultyLevel() const;

    char pad000[0x58];
    ActorValueOwner avOwner;  // 58
};

extern PlayerCharacter* pPlayer_2;   // the player singleton

extern SettingT<GameSettingCollection> fPerceptionCompassMult;
extern SettingT<GameSettingCollection> fPerceptionCompassBase;
extern SettingT<GameSettingCollection> fSurvivalPerceptionCompassMult;
extern SettingT<GameSettingCollection> fSurvivalPerceptionCompassBase;

namespace HUDMarkerUtils
{
    float GetHostileEnemyMaxDistance();
}

float HUDMarkerUtils::GetHostileEnemyMaxDistance()
{
    DifficultyLevel eDifficulty = pPlayer_2->GetDifficultyLevel();
    PlayerCharacter* pPlayer = pPlayer_2;
    const ActorValueInfo* pPerception;
    float fMult;
    float fBase;
    if (eDifficulty == DIFFICULTY_SURVIVAL) {
        pPerception = BSTSingletonImplicit<ActorValue>::QInstance().pPerception;
        fMult = fSurvivalPerceptionCompassMult.uValue.f;
        fBase = fSurvivalPerceptionCompassBase.uValue.f;
    }
    else {
        pPerception = BSTSingletonImplicit<ActorValue>::QInstance().pPerception;
        fMult = fPerceptionCompassMult.uValue.f;
        fBase = fPerceptionCompassBase.uValue.f;
    }
    return pPlayer->avOwner.GetActorValue(*pPerception) * fMult + fBase;
}
}   // namespace ns_HUDMarkerUtils_GetHostileEnemyMaxDistance

// @f4 0x140a3bff0  game/interface/hud/HUDMarkerUtils.cpp:57
namespace ns_CalculateCompassMarkersFunctor_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

class Array : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_ {};

struct Node
{
	Node();

	void* head;			// 0x00
	void* self;			// 0x08
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	uint32_t f30;
	Array arr;
	uint32_t size;
};

Node::Node() : head(0), self(this), f10(0), f18(0), f20(0), f28(0), f30(0), size(0)
{
}
}   // namespace ns_CalculateCompassMarkersFunctor_ctor

// @f4 0x140a3c150  game/interface/hud/HUDMarkerUtils.cpp:76
namespace ns_CalculateCompassMarkersFunctor_operator_call {
// addr: 0x140a3c150
// src: PC_PDB_2019 0x140a3c150
// src: public symbol name, PC_PDB_2019 0x140a3c150

// BSContainer::ForEachResult
enum LocalForEachResult {
    kStop = 0,
    kContinue = 1
};

// TESQuest
class LocalTESQuest {
public:
    // GetActive
    bool TESQuest_GetActive() const;
};

// quest target record: flags and a list of target references
struct TESQuestTarget {
    uint8_t flags;
    char reserved0[0x1F];
    BSTArrayHeapAllocator targets;
    uint32_t uiTargetCount;
    char reserved1[4];

    void** begin() const { return uiTargetCount == 0 ? nullptr : reinterpret_cast<void**>(targets.data); }
    void** end() const { return uiTargetCount == 0 ? nullptr : reinterpret_cast<void**>(targets.data) + uiTargetCount; }
};

// array of quest targets
struct QuestTargetArray {
    BSTArrayHeapAllocator allocator;
    uint32_t uiCount;
    char reserved0[4];
    uint64_t uiNextRepath;

    TESQuestTarget** begin() const { return uiCount == 0 ? nullptr : reinterpret_cast<TESQuestTarget**>(allocator.data); }
    TESQuestTarget** end() const { return uiCount == 0 ? nullptr : reinterpret_cast<TESQuestTarget**>(allocator.data) + uiCount; }
};

// forward iterator over a pointer array
template <class T>
struct ArrayIterator {
    T* p;
    ArrayIterator(T* ap) : p(ap) {}
    T& operator*() const { return *p; }
    ArrayIterator& operator++() { ++p; return *this; }
    bool operator!=(const ArrayIterator& r) const { return p != r.p; }
};

// captured state handed to the per-target visitor
struct CompassTargetVisitor {
    CompassTargetVisitor(bool& arHostile, void* apFunctor) : pHostile(&arHostile), pFunctor(apFunctor) {}
    bool* pHostile;
    void* pFunctor;
};

extern bool bShowQuestMarkers_uValue_str;
// per-target visitor body
extern LocalForEachResult HUDMarkerUtils_lambda_a1f1457e_operator_call(CompassTargetVisitor* pVisitor, void* pTargetRef);

template <class F>
inline void ForEachRef(TESQuestTarget* apTarget, const F& afFunctor)
{
    for (ArrayIterator<void*> ref = apTarget->begin(), refEnd = apTarget->end(); ref != refEnd; ++ref) {
        if (HUDMarkerUtils_lambda_a1f1457e_operator_call(const_cast<F*>(&afFunctor), *ref) != kContinue)
            break;
    }
}

// CalculateCompassMarkersFunctor
class LocalCalculateCompassMarkersFunctor {
public:
    // operator()
    LocalForEachResult CalculateCompassMarkersFunctor_operator_call(LocalTESQuest* const& arQuest, QuestTargetArray* apTargetList);
private:
    char reserved0[0x30];
    uint32_t uiActiveMarkerCount;
    char reserved1[0x24];
};

LocalForEachResult LocalCalculateCompassMarkersFunctor::CalculateCompassMarkersFunctor_operator_call(LocalTESQuest* const& arQuest, QuestTargetArray* apTargetList)
{
    for (ArrayIterator<TESQuestTarget*> it = apTargetList->begin(), last = apTargetList->end(); it != last; ++it) {
        if (!bShowQuestMarkers_uValue_str || uiActiveMarkerCount >= 0x10)
            break;
        if (arQuest->TESQuest_GetActive()) {
            TESQuestTarget* pTarget = *it;
            bool hostile = (pTarget->flags & 2) > 0;
            ForEachRef(pTarget, CompassTargetVisitor(hostile, this));
        }
    }
    return kContinue;
}
}   // namespace ns_CalculateCompassMarkersFunctor_operator_call

// @f4 0x140a3c910  game/interface/hud/HUDMarkerUtils.cpp:258
struct Page
{
    char data[0xa80];
    Page* next;
};

struct Arena
{
    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    char* first;
    char* cursor;
    unsigned int count;

    void ReleaseHeadPage()
    {
        Page* next = head->next;
        if (head == tail)
        {
            first = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        }
        else
        {
            cursor = next->data;
        }
        head->next = freePages;
        freePages = head;
        head = next;
    }

    void PopFront()
    {
        cursor += 0x38;
        if (cursor >= reinterpret_cast<char*>(&head->next))
        {
            ReleaseHeadPage();
        }
        --count;
    }

};

// src: PC_PDB_2019 CalculateCompassMarkersFunctor
class CalculateCompassMarkersFunctor
{
public:
    Arena HUDMarkerDataA;

    void ClearParamList();
};

// src: PC_PDB_2019 0x140a3c910
void CalculateCompassMarkersFunctor::ClearParamList()
{
    while (HUDMarkerDataA.count)
    {
        HUDMarkerDataA.PopFront();
    }
    while (HUDMarkerDataA.head)
    {
        HUDMarkerDataA.ReleaseHeadPage();
    }
    HUDMarkerDataA.tailLink = &HUDMarkerDataA.head;
    HUDMarkerDataA.tail = 0;
    HUDMarkerDataA.first = 0;
    HUDMarkerDataA.cursor = 0;
}

// @f4 0x140a3c9d0  shared/tesforms/character/BGSBaseAlias.h:166
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t HUDMarkerUtils_lambda_ac010ba8_operator_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::HUDMarkerUtils_lambda_ac010ba8_operator_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}

// @f4 0x140a3ca00  shared/tesforms/character/BGSBaseAlias.h:166

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t HUDMarkerUtils_lambda_ac010ba8_helper_func_cdecl(BGSBaseAlias* object)
{
    if (object) {
        object->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x140a3cd00  game/interface/hud/HUDMarkerUtils.cpp:232
namespace ns_HUDMarkerUtils_lambda_67e68ebd_operator_call {

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.
struct ObjectRefHandle {
    ObjectRefHandle(const ObjectRefHandle& other) throw() : value(other.value) {}

    uint32_t value;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const ObjectRefHandle* handle, TESObjectREFR** reference) throw();

// The reference a handle stands for, with one count taken on it; null when it is gone.
inline TESObjectREFR* Resolve(const ObjectRefHandle& handle) throw()
{
    TESObjectREFR* reference = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &reference);
    return reference;
}

// Keeps the count taken on a resolved reference and gives it back at the end.
struct ResolvedReference {
    ResolvedReference(TESObjectREFR* reference) throw() : reference(reference) {}
    ~ResolvedReference() throw()
    {
        if (reference) {
            reference->DecRef();
        }
    }

    TESObjectREFR* reference;
};

bool ActorUtils_IsReconScopeTarget(TESObjectREFR* reference) throw();

// What the visited references are handed to.
struct Receiver {
    void CalculateCompassMarkersFunctor_CalculateCompassAngle(ObjectRefHandle handle, uint32_t kind, bool special, bool notify) throw();
};

// Hands up to sixteen references to a receiver, one per call.
struct CollectFunctor {
    uint32_t HUDMarkerUtils_lambda_67e68ebd_operator_call(const ObjectRefHandle& handle) throw();

    uint32_t* count;
    Receiver* receiver;
};

// Hands the reference behind the handle to the receiver while fewer than sixteen were collected; returns whether
// there is still room.
uint32_t CollectFunctor::HUDMarkerUtils_lambda_67e68ebd_operator_call(const ObjectRefHandle& ahActor) throw()
{
    ResolvedReference resolved(Resolve(ahActor));
    TESObjectREFR* reference = resolved.reference;
    if (reference && *count < 0x10) {
        bool special = ActorUtils_IsReconScopeTarget(reference);
        receiver->CalculateCompassMarkersFunctor_CalculateCompassAngle(ahActor, special ? 10 : 4, special, true);
    }
    return *count < 0x10;
}
}   // namespace ns_HUDMarkerUtils_lambda_67e68ebd_operator_call

// @f4 0x140a3cdd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMarkerUtils_lambda_5b45d9f5_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMarkerUtils_lambda_5b45d9f5_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDMarkerUtils_lambda_5b45d9f5_operator_call

// @f4 0x140a3ce50  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMarkerUtils_lambda_5c9cb2ab_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140a3cee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMarkerUtils_lambda_82d2024c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDMarkerUtils_lambda_82d2024c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDMarkerUtils_lambda_82d2024c_operator_call

// @f4 0x140a3cf00  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDMarkerUtils_lambda_82d2024c_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}

// @f4 0x140a3cf50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMarkerUtils_lambda_ad717e75_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDMarkerUtils_lambda_ad717e75_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_HUDMarkerUtils_lambda_ad717e75_operator_call

// @f4 0x140a3cfa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMarkerUtils_lambda_ad717e75_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDMarkerUtils_lambda_ad717e75_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDMarkerUtils_lambda_ad717e75_helper_func_cdecl

// @f4 0x140a3d000  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_CompassLocationComparator {
class CompassLocationComparator;
extern int CompassLocationComparator_operator_call(CompassLocationComparator const* self, unsigned int auiIndex1, unsigned int auiIndex2);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

// src: PC_PDB_2019 0x140a3d000
template <>
unsigned ArrayPartitionRecursive<unsigned, CompassLocationComparator, BSTArrayHeapAllocator>(
    BSTArray<unsigned,BSTArrayHeapAllocator>& arArray, const CompassLocationComparator& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const unsigned& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && CompassLocationComparator_operator_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && CompassLocationComparator_operator_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            unsigned* buffer = arArray.QBuffer();
            unsigned* lower = buffer + left;
            unsigned* upper = buffer + last;
            unsigned temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    unsigned& first = arArray[aiLowIndex];
    unsigned& end = arArray[last];
    unsigned temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_CompassLocationComparator

// @f4 0x140a3d0f0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_CompassLocationComparator {
// BSTArray<T, BSTArrayHeapAllocator> with 8-byte items.
struct SortableArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

uint32_t ArrayPartitionRecursive_CompassLocationComparator(SortableArray* array, void* compare, uint32_t first, uint32_t last);

// Quicksort of the items in [first, last]: partitions, then sorts each side.
void ArrayQuickSortRecursive_CompassLocationComparator(SortableArray* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        uint32_t pivot = ArrayPartitionRecursive_CompassLocationComparator(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot != 0)
            ArrayQuickSortRecursive_CompassLocationComparator(arArray, arFunctor, aiLowIndex, pivot - 1);
        if (pivot < arArray->size - 1)
            ArrayQuickSortRecursive_CompassLocationComparator(arArray, arFunctor, pivot + 1, aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_CompassLocationComparator

// @f4 0x140a3d180  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_e16ddf27 {
extern "C" int HUDMarkerUtils_lambda_e16ddf27_operator_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter {
    uint32_t* ptr;
    UInt32EndIter(const UInt32Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = HUDMarkerUtils_lambda_e16ddf27_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_e16ddf27

// @f4 0x140a3d2f0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_lambda_67e68ebd {
class Visitor
{
public:
    uint32_t HUDMarkerUtils_lambda_67e68ebd_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_lambda_67e68ebd(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_lambda_67e68ebd(Visitor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->HUDMarkerUtils_lambda_67e68ebd_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_67e68ebd

// @f4 0x140a3d370  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_a1f1457e {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker {
public:
    uint32_t HUDMarkerUtils_lambda_a1f1457e_operator_call(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_lambda_a1f1457e(WalkedElementArray* array, ElementWalker* functor)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = functor->HUDMarkerUtils_lambda_a1f1457e_operator_call(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a1f1457e

// @f4 0x140a3d3e0  game/ai/PlayerCharacter.h:728
namespace ns_PlayerCharacter_ForEachActorToDisplayOnTheHUD_lambda_67e68ebd {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a spin lock at +0x628 and the part worked on under it at +0xc80.
struct PlayerCharacter {
    char unk000[0x628];
    BSSpinLock lock;  // 628
    char unk630[0x650];
    char part[8];  // C80
    void ForEachActorToDisplayOnTheHUD(void* argument);
};

void BSTArray_ForEach_lambda_67e68ebd(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x140a3d2f0 on the part at +0xc80 with the argument while
// holding the object's lock.
void PlayerCharacter::ForEachActorToDisplayOnTheHUD(void* arFunc)
{
    BSAutoSpinLock locker(&lock);
    BSTArray_ForEach_lambda_67e68ebd(part, arFunc);
}
}   // namespace ns_PlayerCharacter_ForEachActorToDisplayOnTheHUD_lambda_67e68ebd

// @f4 0x140a3d470  bscore/bstarrayalg.inl:99
uint32_t ArrayPartitionRecursive_CompassLocationComparator(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_CompassLocationComparator(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_unsigned_int_CompassLocationComparator_BSTArrayHeapAllocator(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_CompassLocationComparator(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_CompassLocationComparator(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_CompassLocationComparator(list, key, found + 1, last);
            }
        }
    }
}

// @f4 0x140a3d540  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_dtor {
struct Slot {
    uint64_t f0, f1, f2, f3, f4, f5, f6;
};

struct Block {
    Slot slots[48];
    Block* next;
};

struct LocalBlockQueue {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_dtor();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_dtor() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_dtor

// @f4 0x140a3d640  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Add {
struct Block {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

struct HUDMarkerData {
    Block hMarkerTarget;
    uint64_t MovieCoords;
    uint32_t fHeading;
    uint32_t fDistanceToPlayerSqr;
    uint32_t fMarkerDisplayDistance;
    uint32_t eMarkerIconType;
    uint32_t eRelativeMarkerHeight;
    uint32_t eMapMarkerSubCategories;
    uint32_t eMapMarkerType;
    uint8_t bShowFloatingQuestMarker;
    uint8_t bHostile;
};

struct Container {
    uint8_t pad0[0x30];
    int32_t count;
};

extern "C" HUDMarkerData* BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Reserve(Container* c);

int BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Add(Container* self, HUDMarkerData* amValue)
{
    HUDMarkerData* dst = BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Reserve(self);
    if (dst) {
        dst->hMarkerTarget = amValue->hMarkerTarget;
        dst->MovieCoords = amValue->MovieCoords;
        dst->fHeading = amValue->fHeading;
        dst->fDistanceToPlayerSqr = amValue->fDistanceToPlayerSqr;
        dst->fMarkerDisplayDistance = amValue->fMarkerDisplayDistance;
        dst->eMarkerIconType = amValue->eMarkerIconType;
        dst->eRelativeMarkerHeight = amValue->eRelativeMarkerHeight;
        dst->eMapMarkerSubCategories = amValue->eMapMarkerSubCategories;
        dst->eMapMarkerType = amValue->eMapMarkerType;
        dst->bShowFloatingQuestMarker = amValue->bShowFloatingQuestMarker;
        dst->bHostile = amValue->bHostile;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Add

// @f4 0x140a3d6d0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Clear {
struct QueueElem {
    uint64_t payload[7];
};

struct QueuePage {
    QueueElem items[48];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 48) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Clear

// @f4 0x140a3d800  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_ClearFront {
struct QueueRecord
{
    void* recipient;
    void* callback;
    void* context;
    const void* data;
    size_t dataSize;
    uint64_t sequence;
    uint64_t flags;
};

struct QueuePage
{
    QueueRecord records[48];
    QueuePage* next;
};

struct PagedQueue
{
    QueuePage* firstPage;
    QueuePage** appendLink;
    QueuePage* lastPage;
    QueuePage* freePages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;
    uint32_t count;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

void BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_ClearFront(PagedQueue* queue, bool abFreeMemory)
{
    ++queue->readCursor;
    QueuePage*& head = queue->firstPage;
    QueuePage* page = head;
    if (queue->readCursor < page->records + 48)
    {
        --queue->count;
        return;
    }
    QueuePage* next = page->next;
    if (page == queue->lastPage)
    {
        queue->appendLink = &head;
        queue->writeCursor = 0;
        queue->readCursor = 0;
        queue->lastPage = 0;
    }
    else
    {
        queue->readCursor = next->records;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        --queue->count;
        queue->firstPage = next;
    }
    else
    {
        page->next = queue->freePages;
        std::swap(head, next);
        queue->freePages = next;
        --queue->count;
    }
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_ClearFront

// @f4 0x140a3d970  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_RemoveHeadPage {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0xa80];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_RemoveHeadPage(Queue* q, bool abFreeMemory) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_RemoveHeadPage

// @f4 0x140a3d9f0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Reserve {
struct Record
{
    uint64_t storage[7];
};

struct RecordBlock
{
    Record records[48];
    RecordBlock* next;
};

struct RecordPool
{
    void* allocatorState;
    RecordBlock** tailLink;
    RecordBlock* activeBlock;
    RecordBlock* spareBlocks;
    Record* cursor;
    RecordBlock* firstBlock;
    uint32_t count;

    RecordBlock* BSTObjectArenaHeapAlloc_Allocate(size_t size);
    Record* BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Reserve();
};

Record* RecordPool::BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Reserve()
{
    if (!activeBlock ||
        cursor == reinterpret_cast<Record*>(&activeBlock->next))
    {
        RecordBlock* block = spareBlocks;
        if (block)
            spareBlocks = block->next;
        else
            block = BSTObjectArenaHeapAlloc_Allocate(sizeof(RecordBlock));

        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }

        activeBlock = block;
        cursor = reinterpret_cast<Record*>(block);
        if (!firstBlock)
            firstBlock = block;
    }

    Record* record = cursor;
    ++count;
    ++cursor;
    return record;
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Reserve

// @f4 0x142a7a8f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMarkerUtils

// @f4 0x142a7a920  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDMarkerUtils()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a7a930  bscore/BSTScatterTable.h:163
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a7a980  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerUtils;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerUtils()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerUtils);
}

// @f4 0x142a7a990  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerUtils {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerUtils;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerUtils()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerUtils

// @f4 0x142a7a9a0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerUtils;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerUtils()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerUtils);
}

// @f4 0x142a7a9b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDMarkerUtils {
extern float DEG_1_HUDMarkerUtils;
extern float real_41700000;
extern float DEG_15_HUDMarkerUtils;

void init_DEG_15_HUDMarkerUtils()
{
	DEG_15_HUDMarkerUtils = real_41700000 * DEG_1_HUDMarkerUtils;
}
}   // namespace ns_init_DEG_15_HUDMarkerUtils

// @f4 0x142a7a9d0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_HUDMarkerUtils;
extern float DEG_1_HUDMarkerUtils;

void init_DEG_1_HUDMarkerUtils()
{
    DEG_1_HUDMarkerUtils = DEG_TO_RAD_HUDMarkerUtils;
}

// @f4 0x142a7a9f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDMarkerUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDMarkerUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDMarkerUtils, 0);
}

// @f4 0x142a7aa00  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_HUDMarkerUtils;
extern float fBS2HkScaleSC_HUDMarkerUtils;

float init_bhkConvert_fBS2HkScaleSC_HUDMarkerUtils()
{
    fBS2HkScaleSC_HUDMarkerUtils = 1.0f / fHk2BSScaleSC_HUDMarkerUtils;
    return 1.0f / fHk2BSScaleSC_HUDMarkerUtils;
}

// @f4 0x142a7aa20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMarkerUtils {
extern float DEG_15_HUDMarkerUtils;
extern float fMaxAngleToConsiderForwardC_HUDMarkerUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMarkerUtils()
{
    fMaxAngleToConsiderForwardC_HUDMarkerUtils = DEG_15_HUDMarkerUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMarkerUtils

// @f4 0x142a7aa40  bspathfinding/MovementDefines.h:205
extern float DEG_1_HUDMarkerUtils;
extern float fSmallAngleS_HUDMarkerUtils;

void init_Movement_Constants_fSmallAngleS_HUDMarkerUtils()
{
    fSmallAngleS_HUDMarkerUtils = DEG_1_HUDMarkerUtils;
}

// @f4 0x142a7aa60  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDMarkerUtils {
extern float DEG_1_HUDMarkerUtils;
extern float fSmallAngleSpeedS_HUDMarkerUtils;

void init_Movement_Constants_fSmallAngleSpeedS_HUDMarkerUtils()
{
    fSmallAngleSpeedS_HUDMarkerUtils = DEG_1_HUDMarkerUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDMarkerUtils

// @f4 0x142a7aa80  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_HUDMarkerUtils;
extern float vBS2HkScaleSC_HUDMarkerUtils;
extern float vBS2HkScaleSC_m128_f32_1_HUDMarkerUtils;
extern float vBS2HkScaleSC_m128_f32_2_HUDMarkerUtils;

void init_bhkConvert_vBS2HkScaleSC_HUDMarkerUtils()
{
	vBS2HkScaleSC_HUDMarkerUtils = fBS2HkScaleSC_HUDMarkerUtils;
	vBS2HkScaleSC_m128_f32_1_HUDMarkerUtils = fBS2HkScaleSC_HUDMarkerUtils;
	vBS2HkScaleSC_m128_f32_2_HUDMarkerUtils = fBS2HkScaleSC_HUDMarkerUtils;
}

// @f4 0x142a7aab0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDMarkerUtils {
extern float fHk2BSScaleSC_HUDMarkerUtils;
extern float vHk2BSScaleSC_HUDMarkerUtils;
extern float vHk2BSScaleSC_m128_f32_1_HUDMarkerUtils;
extern float vHk2BSScaleSC_m128_f32_2_HUDMarkerUtils;

void init_bhkConvert_vHk2BSScaleSC_HUDMarkerUtils()
{
	vHk2BSScaleSC_HUDMarkerUtils = fHk2BSScaleSC_HUDMarkerUtils;
	vHk2BSScaleSC_m128_f32_1_HUDMarkerUtils = fHk2BSScaleSC_HUDMarkerUtils;
	vHk2BSScaleSC_m128_f32_2_HUDMarkerUtils = fHk2BSScaleSC_HUDMarkerUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDMarkerUtils

// @f4 0x142bc9500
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

// @f4 0x142bc9560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMarkerUtils

// @f4 0x142bc9570
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMarkerUtils()
{
}

// @f4 0x142bc9580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMarkerUtils
