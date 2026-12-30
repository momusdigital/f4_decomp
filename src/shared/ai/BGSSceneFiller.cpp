// Functions of shared/ai/BGSSceneFiller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTSingletonSDM.h"
#include "fields/BGSSceneFillerSingleton.h"
#include "types/BGSSceneFillerData.h"

// @f4 0x140029e50  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneFiller_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140029ea0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneFiller_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140029fb0  shared/ai/BGSSceneFiller.cpp:48
struct ActorRecordFields {
    uint32_t actorHandle;
    float angle;
    uint8_t flags;
};

bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void* reader, uint32_t* actorHandle);
void AITimeStamp_LoadGame(float* angle, void* reader);
void BGSLoadGameBuffer_LoadDataEndian(void* reader, void* destination, uint32_t size, uint32_t elementSize);

// src: REASONED reads an actor handle, an angle and a trailing byte.
void ReadActorRecordFields(ActorRecordFields* record, void* reader) {
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(reader, &record->actorHandle);
    AITimeStamp_LoadGame(&record->angle, reader);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->flags, 1, 1);
}

// @f4 0x14002a000  shared/ai/BGSSceneFiller.cpp:65
// Does nothing (an empty override or callback).
void BGSSceneFillerSingleton_RegisterSceneFiller()
{
}

// @f4 0x14002a010  shared/ai/BGSSceneFiller.cpp:88
namespace ns_BGSSceneFillerSingleton_UnRegisterSceneFiller {
struct ActorHandle
{
    uint32_t value;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return (T*)this->data; }
    uint32_t Find(const ActorHandle& h) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
            if (GetData()[i].hActor.value == h.value)
                index = i;
        return index;
    }
};

struct BGSSceneFillerData
{
    ActorHandle hActor;
    uint32_t LastOnScreenTime_fTimeStamp;
    bool bFlag;
};

struct BGSSceneFillerMatchFunctor
{
};


class BGSSceneFillerSingleton
{
public:
    void UnRegisterSceneFiller(Actor& arActor);

    uint64_t unk00;
    BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator> SceneFillers;
};

ActorHandle* Actor_GetActorHandle(Actor* actor, ActorHandle* result);
uint32_t RemoveAllEqual_BGSSceneFillerData(BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>* array,
    const ActorHandle* handle, const BGSSceneFillerMatchFunctor* functor);

// src: PC_PDB_2019 0x14002a010
void BGSSceneFillerSingleton::UnRegisterSceneFiller(Actor& arActor)
{
    ActorHandle hactor;
    Actor_GetActorHandle(&arActor, &hactor);
    uint32_t index = SceneFillers.Find(hactor);
    if (index != 0xffffffff && !SceneFillers.GetData()[index].bFlag)
    {
        BGSSceneFillerMatchFunctor functor;
        RemoveAllEqual_BGSSceneFillerData(&SceneFillers, &hactor, &functor);
    }
}
}   // namespace ns_BGSSceneFillerSingleton_UnRegisterSceneFiller

// @f4 0x14002a210  shared/ai/BGSSceneFiller.cpp:145
// rewrite: select (insights buffy-p48)

// src: PC_PDB_2019 0x14002a210 (declaration types; members are read and written at byte offsets)

void BGSSceneFillerData_SaveGame(uint8_t*, uint8_t*);
void BGSSaveGameBuffer_SaveVariableSizedValue(uint8_t*, uint32_t);

void BGSSceneFillerSingleton_SaveGame(uint8_t* self, uint8_t* apSaveGameBuffer)
{
    uint32_t v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    v0 = ((((uint64_t)(self + 0x8) != (uint64_t)0)) ? (((fields::BGSSceneFillerSingleton *)self)->SceneFillers_iSize) : (0));
    v1 = ((((uint64_t)(self + 0x8) != (uint64_t)0)) ? ((self + 0x8)) : (0));
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, v0);
    if ((v0 != 0)) {
        v2 = 0;
        v3 = (uint64_t)v0;
        do {
            BGSSceneFillerData_SaveGame((uint8_t*)(*(uint64_t*)(v1) + v2), apSaveGameBuffer);
            v2 = (v2 + (uint64_t)0xc);
            v3 = (v3 - (uint64_t)1);
        } while ((v3 != (uint64_t)0));
        v4 = v2;
        v5 = v3;
    } else {
        v4 = 0;
        v5 = 0;
    }
}

// @f4 0x14002a290  shared/ai/BGSSceneFiller.cpp:154
namespace ns_BGSSceneFillerSingleton_LoadGame {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};



// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    uint32_t LoadVariableSizedValue();

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A point in game time.  src: PC_PDB_2019 AITimeStamp
class AITimeStamp {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;
};

// An actor that fills a scene, and when it was last seen.  src: PC_PDB_2019 BGSSceneFillerData
class BGSSceneFillerData {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadFormID(hActor);
        LastOnScreenTime.LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&bSuspended, sizeof(bSuspended), sizeof(bSuspended));
    }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    AITimeStamp LastOnScreenTime;
    bool bSuspended;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (BSTArray::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};



template <class Traits, class Op>
struct BSTSingletonSDMBase : Traits, Op {
};


// The actors that fill scenes.  src: PC_PDB_2019 BGSSceneFillerSingleton
class BGSSceneFillerSingleton : public BSTSingletonSDM<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator> SceneFillers;
};

// Reads the scene fillers from a save game, then drops them again.  src: PC_PDB_2019 0x14002a290
void BGSSceneFillerSingleton::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    SceneFillers.SetSize(count);
    for (uint32_t i = 0; i < count; ++i) {
        SceneFillers[i].LoadGame(apLoadGameBuffer);
    }
    SceneFillers.Clear();
}
}   // namespace ns_BGSSceneFillerSingleton_LoadGame

// @f4 0x14002a350  shared/ai/BGSSceneFiller.cpp:165
extern "C" void BGSSceneFillerSingleton_Revert(void* self)
{
    BSTArrayHeapAllocator* allocator =
        reinterpret_cast<BSTArrayHeapAllocator*>(static_cast<char*>(self) + 8);

    if (allocator->data) {
        allocator->Deallocate();
        reinterpret_cast<BSTArrayBase*>(allocator + 1)->size = 0;
    }
}

// @f4 0x14002a390  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneFiller_lambda_5b6b5f48_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14002a410  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneFiller_lambda_213b2b6f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14002a4a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSSceneFiller_lambda_98a9c93d_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14002a4c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSceneFiller_lambda_98a9c93d_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14002a510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneFiller_lambda_d1be4906_operator_call {
struct ResourceStreamEntry {
    char pad00[0xc];
    volatile uint32_t stateFlags;

    uint32_t GetState() const { return stateFlags & 0x70000000; }
};

extern char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* queue, ResourceStreamEntry* entry);

struct ResourceStreamRequeueFunctor {
    bool operator()(ResourceStreamEntry** entryRef);
};

// src: reasoned name (requeues an entry whose state is 1 or 2)
bool ResourceStreamRequeueFunctor::operator()(ResourceStreamEntry** entryRef)
{
    ResourceStreamEntry* entry = *entryRef;
    char* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t state = entry->GetState();
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, entry);
        entry->GetState(); // the state is re-read after requeueing
    }
    return true;
}
}   // namespace ns_BGSSceneFiller_lambda_d1be4906_operator_call

// @f4 0x14002a560  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneFiller_lambda_d1be4906_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14002a5c0  bscore/bstarrayalg.h:197
// src: Fallout 4 1.10.163 disassembly
uint32_t FindArrayElementByFirstWord(const BSTArrayHeapAllocator* allocator,
                                    const uint32_t* key, uint32_t index)
{
    const uint32_t size = reinterpret_cast<const BSTArrayBase*>(allocator + 1)->size;
    uint32_t result = UINT32_MAX;

    for (; index < size && result == UINT32_MAX; ++index)
    {
        const uint32_t* words = static_cast<const uint32_t*>(allocator->data);
        if (words[static_cast<size_t>(index) * 3] == *key)
            result = index;
    }

    return result;
}

// @f4 0x14002a610  bscore/bstarrayalg.h:428
namespace ns_RemoveAllEqual_BGSSceneFillerData {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


class BGSSceneFillerData {
public:
    struct MatchFunctor {
        bool operator()(const BGSSceneFillerData& arData, const BSPointerHandle<Actor>& arHandle) const {
            return arData.hActor.uiHandle == arHandle.uiHandle;
        }
    };

    BSPointerHandle<Actor> hActor;   // name is a guess
    uint32_t uiUnknown04;            // meaning unknown
    uint32_t uiUnknown08;            // meaning unknown
};

template<class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(data); }

    BSTArrayIterator<T> begin() { return size == 0 ? 0 : GetData(); }
    BSTArrayIterator<T> end() { return size == 0 ? 0 : GetData() + size; }

    BSTArrayIterator<T> IteratorAt(unsigned int index) {
        return size == 0 ? 0 : GetData() + index;
    }

    unsigned int IndexOf(BSTArrayIterator<T> item) {
        return static_cast<unsigned int>(item.pEntry - GetData());
    }

    void Remove(unsigned int index, unsigned int count) {
        if (count == size) {
            if (GetData())
                size = 0;
        } else {
            unsigned int trailingCount = size - index - count;
            MoveItems(GetData(), index, index + count, trailingCount, sizeof(T));
            size -= count;
        }
    }
};

// src: PC_PDB_2019 0x14002a610
template<class T, class Functor, class Allocator, class Value>
unsigned int RemoveAllEqual(BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor)
{
    unsigned int originalSize = arArray.size;
    for (BSTArrayIterator<T> item = arArray.begin(); item != arArray.end();) {
        if (arFunctor(*item, arValue)) {
            unsigned int index = arArray.IndexOf(item);
            arArray.Remove(index, 1);
            item = arArray.IteratorAt(index);
        } else
            ++item;
    }
    return originalSize - arArray.size;
}

template unsigned int RemoveAllEqual<BGSSceneFillerData, BGSSceneFillerData::MatchFunctor, BSTArrayHeapAllocator,
    BSPointerHandle<Actor> >(BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>&, const BSPointerHandle<Actor>&,
    const BGSSceneFillerData::MatchFunctor&);
}   // namespace ns_RemoveAllEqual_BGSSceneFillerData

// @f4 0x14002a810  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_Clear {
struct BGSSceneFillerData;  // BGSSceneFillerData

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSSceneFillerDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_Clear

// @f4 0x14002a840  bscore/BSTArray.inl:1313
namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_ConstructDefaultItems {
struct ObjectHandle {
    unsigned int value;
    ObjectHandle(const ObjectHandle& other) : value(other.value) {}
};
extern ObjectHandle BSUntypedPointerHandle_21_5_hNull;

class BGSSceneFillerData {
    ObjectHandle handle;
    float value;
    bool active;

public:
    BGSSceneFillerData() : handle(BSUntypedPointerHandle_21_5_hNull), value(0.0f), active(false) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x14002a840
void BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BGSSceneFillerData* next = static_cast<BGSSceneFillerData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        new (next + i) BGSSceneFillerData;
}
}   // namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x14002a880  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x14002a890  game/ai/AITimer.h:78
struct Object;

struct Object
{
	float f0;
};

extern float AITimer_fTimer;

float AITimeStamp_ElapsedTime(Object* apThis)
{

	return AITimer_fTimer - apThis->f0;
}

// @f4 0x14002a8a0  bscore/BSTArray.inl:865
int64_t FUN_0(const int64_t* first, const int64_t* last)
{
    return (*last - *first) / 12;
}

// @f4 0x14002a8d0  game/ai/Actor.h:755
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned Actor_GetWasInFrustum(Obj* self) { return (self->m_value >> 21) & 1; }

// @f4 0x14002a8e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_MoveItems {
struct BGSSceneFillerData;  // BGSSceneFillerData

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSSceneFillerDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 12  /* sizeof(BGSSceneFillerData) */);
}
}   // namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_MoveItems

// @f4 0x14002a910  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_Remove {
struct Array12 : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_Remove(Array12* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->size) {
        if (array->data)
            array->size = 0;
    } else {
        array->MoveItems(array->data, aiIndex, aiIndex + aiHowMany,
                         array->size - aiIndex - aiHowMany, 12);
        array->size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_Remove

// @f4 0x14002a970  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_RemoveAt {

struct BSTArrayIterator
{
    explicit BSTArrayIterator(BGSSceneFillerData* p) : ptr(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    BGSSceneFillerData* ptr;
};

struct LocalBSTArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BSTArrayIterator BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_RemoveAt(BSTArrayIterator aWhere);
};

BSTArrayIterator LocalBSTArray::BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_RemoveAt(BSTArrayIterator aWhere)
{
    BSTArrayIterator where(aWhere);
    BGSSceneFillerData*& pos = where.ptr;
    BGSSceneFillerData* data = (BGSSceneFillerData*)allocator.data;
    uint32_t index = (uint32_t)(pos - data);
    if (base.size == 1) {
        if (allocator.data)
            base.size = 0;
    } else {
        base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, 12);
        base.size--;
    }
    if (base.size == 0)
        return BSTArrayIterator(0);
    return BSTArrayIterator((BGSSceneFillerData*)allocator.data + index);
}
}   // namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_RemoveAt

// @f4 0x14002aa30  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_SetSize {
struct BGSSceneFillerData;  // BGSSceneFillerData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BGSSceneFillerDataArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 12  /* sizeof(BGSSceneFillerData) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 12  /* sizeof(BGSSceneFillerData) */);
        }
        if (result) {
            BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_SetSize

// @f4 0x1429a20a0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];   // registration table base

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneFiller();
void atexit_atonexit(void* handler);

// Clears the pointer column of the registration table, then registers the
// table's handler with the companion block.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneFiller()
{
    int count = 0x1FFFFF;
    void** slot = reinterpret_cast<void**>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);

    for (; count >= 0; --count) {
        *slot = NULL;
        slot += 2;
    }

    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneFiller);
}

// @f4 0x1429a20d0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneFiller(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429a20e0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneFiller();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneFiller()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneFiller);
}

// @f4 0x1429a20f0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneFiller();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneFiller()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneFiller);
}

// @f4 0x1429a2100  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneFiller();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneFiller()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneFiller);
}

// @f4 0x1429a2110  bscore/bscoremath.h:47
extern float DEG_1_BGSSceneFiller;
extern float DEG_15_BGSSceneFiller;

// Derives one global setting from another at startup.
void init_DEG_15_BGSSceneFiller()
{
    DEG_15_BGSSceneFiller = DEG_1_BGSSceneFiller * 15.0f;
}

// @f4 0x1429a2130  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSSceneFiller;
extern float DEG_1_BGSSceneFiller;

void init_DEG_1_BGSSceneFiller()
{
    DEG_1_BGSSceneFiller = DEG_TO_RAD_BGSSceneFiller;
}

// @f4 0x1429a2150  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSceneFiller[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneFiller()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSceneFiller, 0);
}

// @f4 0x1429a2160  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSSceneFiller;
extern float fBS2HkScaleSC_BGSSceneFiller;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSSceneFiller()
{
    fBS2HkScaleSC_BGSSceneFiller = 1.0f / fHk2BSScaleSC_BGSSceneFiller;
}

// @f4 0x1429a2180  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSSceneFiller;
extern float fMaxAngleToConsiderForwardC_BGSSceneFiller;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneFiller()
{
    fMaxAngleToConsiderForwardC_BGSSceneFiller = DEG_15_BGSSceneFiller;
}

// @f4 0x1429a21a0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSSceneFiller;
extern float fSmallAngleS_BGSSceneFiller;

void init_Movement_Constants_fSmallAngleS_BGSSceneFiller()
{
    fSmallAngleS_BGSSceneFiller = DEG_1_BGSSceneFiller;
}

// @f4 0x1429a21c0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSSceneFiller;
extern float fSmallAngleSpeedS_BGSSceneFiller;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSceneFiller()
{
    fSmallAngleSpeedS_BGSSceneFiller = DEG_1_BGSSceneFiller;
}

// @f4 0x1429a21e0  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_BGSSceneFiller;
extern "C" float vBS2HkScaleSC_BGSSceneFiller;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSSceneFiller;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSSceneFiller;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSSceneFiller()
{
    float v = fBS2HkScaleSC_BGSSceneFiller;
    vBS2HkScaleSC_BGSSceneFiller = v;
    vBS2HkScaleSC_m128_f32_1_BGSSceneFiller = v;
    vBS2HkScaleSC_m128_f32_2_BGSSceneFiller = v;
}

// @f4 0x1429a2210  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_BGSSceneFiller;
extern "C" float vHk2BSScaleSC_BGSSceneFiller;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSSceneFiller;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSSceneFiller;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSSceneFiller()
{
    float v = fHk2BSScaleSC_BGSSceneFiller;
    vHk2BSScaleSC_BGSSceneFiller = v;
    vHk2BSScaleSC_m128_f32_1_BGSSceneFiller = v;
    vHk2BSScaleSC_m128_f32_2_BGSSceneFiller = v;
}

// @f4 0x142b52450
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneFiller {
struct ReferenceCount;
struct ReferenceMethods
{
    void (*Destroy)(ReferenceCount*);
    void (*DeleteThis)(ReferenceCount*);
};

struct ReferenceCount
{
    ReferenceMethods* methods;
    long packedCount;
};

struct HandleEntry
{
    ReferenceCount* object;
    uint32_t handle;
    uint32_t nextFree;
};

static const int32_t handleCapacity = 0x200000;
extern HandleEntry BSTSingletonSDMBase_pinstanceS_Pathing[];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneFiller()
{
    int32_t remaining = handleCapacity - 1;
    uintptr_t entry = reinterpret_cast<uintptr_t>(BSTSingletonSDMBase_pinstanceS_Pathing);
    do
    {
        entry -= sizeof(HandleEntry);
        ReferenceCount* object = reinterpret_cast<HandleEntry*>(entry)->object;
        if (object && !(_InterlockedDecrement(&object->packedCount) & 0x3ff))
            object->methods->DeleteThis(object);
    }
    while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneFiller

// @f4 0x142b524b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneFiller()
{
}

// @f4 0x142b524c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneFiller()
{
}

// @f4 0x142b524d0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneFiller()
{
}
