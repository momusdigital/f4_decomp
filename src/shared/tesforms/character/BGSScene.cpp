// Functions of shared/tesforms/character/BGSScene in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include <intrin.h>
#include "TESForm.h"
#include <string.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BucketNode.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/BSTArrayIterator.h"
#include "Actor.h"
#include "ENUM_FORM_ID.h"
#include "TESObjectREFR.h"
#include "shared/TESCondition.h"
#include "shared/BGSSceneAction.h"
#include "BSPointerHandle.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSTSingletonImplicit.h"
#include "NiRefObject.h"
#include "types/BGSKeywordForm.h"
#include "types/SCENE_QUESTSTAGEDATA.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSBaseAlias.h"
#include "types/TESConditionItem.h"
#include "types/BGSScenePhase.h"
#include "types/TESPackage.h"
#include "types/BGSSceneActionPlayerDialogue.h"
#include "types/BGSScene.h"
#include "types/TESTopic.h"
#include "enums/BSContainer.h"
#include "enums/SCENE_ACTOR_FLAG.h"
#include "enums/SCENE_PROGRESSION_TYPE.h"

// @f4 0x14058a4a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSScene_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSScene_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSScene_lambda_3917b636_operator_call

// @f4 0x14058a4f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScene_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSScene_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSScene_lambda_4b841932_operator_call

// @f4 0x14058a540  shared/tesforms/character/BGSScene.cpp:184
namespace ns_SCENE_QUESTSTAGEDATA_ctor {


extern unsigned short TESQuestStage_usInvalidStageIndexC;

SCENE_QUESTSTAGEDATA* SCENE_QUESTSTAGEDATA_ctor(SCENE_QUESTSTAGEDATA* apThis)
{
	apThis->usBeginStageID = (unsigned short)TESQuestStage_usInvalidStageIndexC;
	apThis->usEndStageID = (unsigned short)TESQuestStage_usInvalidStageIndexC;
	return apThis;
}
}   // namespace ns_SCENE_QUESTSTAGEDATA_ctor

// @f4 0x14058a690  shared/tesforms/character/BGSScene.cpp:227
namespace ns_BGSScene_dtor {
extern uint8_t BGSScene_vftable_TESForm[];
extern uint8_t BGSScene_vftable_IKeywordFormBase[];
extern void IKeywordFormBase_dtor(uint64_t);
extern void TESForm_dtor(uint64_t);
extern void BGSScene_ClearData(uint64_t);
extern void TESQuest_RemoveScene(uint64_t, uint64_t);
extern void TESCondition_dtor(uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void BGSScene_dtor(uint64_t *self)
{
  *self = reinterpret_cast<uint64_t>(BGSScene_vftable_TESForm);
  self[4] = reinterpret_cast<uint64_t>(BGSScene_vftable_IKeywordFormBase);
  if (self[0x15] != 0) {
    TESQuest_RemoveScene((uint64_t)(self[0x15]), (uint64_t)(self));
  }
  BGSScene_ClearData((uint64_t)(self));
  TESCondition_dtor((uint64_t)(self + 0x18));
  if (self[0x12] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 0x12));
    *(uint32_t *)(self + 0x14) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x14));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 0x12));
  if (self[0xf] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 0xf));
    *(uint32_t *)(self + 0x11) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x11));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 0xf));
  if (self[0xc] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 0xc));
    *(uint32_t *)(self + 0xe) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0xe));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 0xc));
  if (self[9] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 9));
    *(uint32_t *)(self + 0xb) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0xb));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 9));
  if (self[6] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 6));
    *(uint32_t *)(self + 8) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 8));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 6));
  IKeywordFormBase_dtor((uint64_t)(self + 4));
  TESForm_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BGSScene_dtor

// @f4 0x14058a7e0  shared/tesforms/character/BGSScene.cpp:241
namespace ns_BGSScene_KillSDM {
class BGSScene;


template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apEntries) const { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    // kept out of line in the game (called through a function reference)
    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    void Clear(bool abFreeMemory = true) { KillTable(BSTScatterTableKernel<Traits>::NoOpFunctor, abFreeMemory); }

private:
    // src: PC_PDB_2019 private template KillTable<F>(F&, bool) (kept copies e.g. 0x14016e430)
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        typename Traits::entry_type* pEntry = pTable;
        if (pEntry) {
            unsigned int uiCount = this->uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    aFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
            if (abFreeMemory) {
                Traits::allocator_type::Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        } else {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

protected:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

// BSTScatterTableKernel<...SCENE_QUESTSTAGEDATA...>::NoOpFunctor (0x140595bd0): its decorated name is not in the shared
// symbol map, so the quest-stage tables' Clear passes it under its address name
void BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableHeapAllocator(const BGSScene* const& arKey, const SCENE_QUESTSTAGEDATA& arValue);

typedef BSTScatterTableTraits<const BGSScene*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BGSScene*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSScene*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> >, 8>
    SceneQuestStageTraits;

template <>
inline void BSTScatterTableBase<SceneQuestStageTraits>::Clear(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableHeapAllocator, abFreeMemory);
}

// the scene tables (static data of BGSScene.cpp; their names are not in the symbol map)
extern BSTHashMap<const BGSScene*, SCENE_QUESTSTAGEDATA> BGSScene_DialogueCameraDistanceOverrideMap;
extern BSTHashMap<const BGSScene*, SCENE_QUESTSTAGEDATA> BGSScene_PlayerDialogueDistanceOverrideMap;
extern BSTHashMap<const BGSScene*, SCENE_QUESTSTAGEDATA> BGSScene_PlayerDialogueFOVOverrideMap;
extern BSTHashMap<const BGSScene*, BGSKeywordForm*> BGSScene_AllKeywordDataMap;

class BGSScene
{
public:
    static void KillSDM();
};

// src: PC_PDB_2019 0x14058a7e0
void BGSScene::KillSDM()
{
    BGSScene_DialogueCameraDistanceOverrideMap.Clear();
    BGSScene_PlayerDialogueDistanceOverrideMap.Clear();
    BGSScene_PlayerDialogueFOVOverrideMap.Clear();
    BGSScene_AllKeywordDataMap.Clear();
}
}   // namespace ns_BGSScene_KillSDM

// @f4 0x14058aa30  shared/tesforms/character/BGSScene.cpp:836
namespace ns_BGSScene_AddActorAlias {
class BGSScenePhase;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Find(const T& value) const
    {
        unsigned int index = UINT32_MAX;
        for (unsigned int i = 0; i < this->size && index == UINT32_MAX; ++i) {
            if (static_cast<const T*>(this->data)[i] == value)
                index = i;
        }
        return index;
    }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(value);
    }
};

class BGSScene {
public:
    void AddActorAlias(unsigned int aiAliasID);

private:
    unsigned char formAndFlags[0x30];
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
};

extern "C" unsigned int uiActorProgressionFlagDefaults; // src: PC_PDB_2019 uiActorProgressionFlagDefaults

// src: PC_PDB_2019 0x14058aa30
void BGSScene::AddActorAlias(unsigned int aiAliasID)
{
    if (aiAliasID != UINT32_MAX && ActorsA.Find(aiAliasID) == UINT32_MAX) {
        ActorsA.PushBack(aiAliasID);
        ActorFlagsA.PushBack(0);
        ActorProgressionFlagsA.PushBack(uiActorProgressionFlagDefaults);
    }
}
}   // namespace ns_BGSScene_AddActorAlias

// @f4 0x14058ab80  shared/tesforms/character/BGSScene.cpp:857
namespace ns_BGSScene_RemoveActorAlias {
class BGSScenePhase;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(this->data)[index];
    }

    unsigned int Find(const T& value) const
    {
        const unsigned int count = this->size;
        unsigned int index = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < count && index == static_cast<unsigned int>(-1); ++i) {
            if ((*this)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            for (unsigned int i = 0; i < this->size; ++i)
                items[i].~T();
            this->size = 0;
        }
    }

    void RemoveAt(unsigned int index)
    {
        if (this->size == 1) {
            Clear();
        } else {
            this->MoveItems(this->data, index, index + 1, this->size - index - 1, sizeof(T));
            --this->size;
        }
    }
};

class BGSScene {
public:
    void RemoveActorAlias(unsigned int aiAliasID);

private:
    unsigned char formAndFlags[0x30];
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
};

// src: PC_PDB_2019 0x14058ab80
void BGSScene::RemoveActorAlias(unsigned int aiAliasID)
{
    const unsigned int index = ActorsA.Find(aiAliasID);
    if (index < static_cast<unsigned int>(-1)) {
        ActorsA.RemoveAt(index);
        ActorFlagsA.RemoveAt(index);
        ActorProgressionFlagsA.RemoveAt(index);
    }
}
}   // namespace ns_BGSScene_RemoveActorAlias

// @f4 0x14058acc0  shared/tesforms/character/BGSScene.cpp:869
namespace ns_BGSScene_AddPhase {
class BGSScenePhase;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }

    unsigned int Find(const T& value) const
    {
        const unsigned int count = this->size;
        unsigned int index = UINT32_MAX;
        for (unsigned int i = 0; i < count && index == UINT32_MAX; ++i) {
            if ((*this)[i] == value)
                index = i;
        }
        return index;
    }

    bool Insert(unsigned int index, const T& value);
    void PushBack(const T& value)
    {
        const T item = value;
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(item);
    }
};

class BGSScene {
public:
    void AddPhase(BGSScenePhase* apPhase, unsigned int auiIndex);

private:
    unsigned char formAndKeywordData[0x28];
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
};

// src: PC_PDB_2019 0x14058acc0
void BGSScene::AddPhase(BGSScenePhase* apPhase, unsigned int auiBeforePosition)
{
    if (apPhase && PhasesA.Find(apPhase) == UINT32_MAX) {
        if (auiBeforePosition != UINT32_MAX) {
            PhasesA.Insert(auiBeforePosition, apPhase);
            for (unsigned int i = 0; i < ActionsA.size; ++i) {
                if (ActionsA[i]->iStartPhase >= auiBeforePosition)
                    ++ActionsA[i]->iStartPhase;
                if (ActionsA[i]->iEndPhase >= auiBeforePosition)
                    ++ActionsA[i]->iEndPhase;
            }
        } else {
            PhasesA.PushBack(apPhase);
        }
    }
}
}   // namespace ns_BGSScene_AddPhase

// @f4 0x14058ae00  shared/tesforms/character/BGSScene.cpp:916
namespace ns_BGSScene_RemovePhase {
struct BGSScene {
    uint8_t unk00[0x30];
    uint64_t* PhasesA_pBuffer;
    uint32_t PhasesA_iAllocSize;
    uint32_t unk3C;
    BSTArrayBase base;
    void RemovePhase(uint64_t val);
};

void BGSScene::RemovePhase(uint64_t apPhase) {
    uint32_t size = base.size;
    int32_t idx = -1;
    for (uint32_t i = 0; i < size && idx == -1; ++i) {
        if (PhasesA_pBuffer[i] == apPhase) {
            idx = (int32_t)i;
        }
    }
    if (idx != -1) {
        if (size == 1) {
            if (PhasesA_pBuffer) {
                base.size = 0;
            }
        } else {
            base.MoveItems(PhasesA_pBuffer, (uint32_t)idx, (uint32_t)(idx + 1), size - (uint32_t)idx - 1, sizeof(uint64_t));
            base.size--;
        }
    }
}
}   // namespace ns_BGSScene_RemovePhase

// @f4 0x14058ae90  shared/tesforms/character/BGSScene.cpp:926
namespace ns_BGSScene_AddAction {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor
{
    void* m_o0;
    void* m_o8;
};

struct Array
{
    uint64_t* m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint32_t m_o10;
};

struct BGSScene
{
    uint8_t m_o0[0x90];
    Array ActionsA;
    void AddAction(uint64_t ullVal);
};

void BGSScene::AddAction(uint64_t apAction)
{
    if (apAction == 0)
    {
        return;
    }

    Array* pArr = &ActionsA;
    uint32_t uiFound = 0xFFFFFFFF;
    uint32_t uiCount = pArr->m_o10;
    for (uint32_t i = 0; i < uiCount && uiFound == 0xFFFFFFFF; ++i)
    {
        if (pArr->m_o0[i] == apAction)
        {
            uiFound = i;
        }
    }

    if (uiFound != 0xFFFFFFFF)
    {
        return;
    }

    Functor kFunctor;
    kFunctor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    kFunctor.m_o8 = pArr;

    uint32_t uiIndex = BSTArrayBase_AddUninitialized(&pArr->m_o10, &kFunctor, pArr->m_o8, 8);
    if (uiIndex != 0xFFFFFFFF)
    {
        uint64_t* pDst = &pArr->m_o0[uiIndex];
        if (pDst != nullptr)
        {
            *pDst = apAction;
        }
    }
}
}   // namespace ns_BGSScene_AddAction

// @f4 0x14058af40  shared/tesforms/character/BGSScene.cpp:943
struct ListOwner_140058af40 {
    uint8_t unk00[0x90];
    void* items;
    uint8_t unk98[8];
    BSTArrayBase array;
};

void BGSScene_RemoveAction(ListOwner_140058af40* owner, void* value)
{
    BSTArrayBase* array = &owner->array;
    uint32_t count = array->size;
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < count && index == 0xffffffff; ++i) {
        if (static_cast<void**>(owner->items)[i] == value)
            index = i;
    }

    if (index < 0xffffffff) {
        if (array->size == 1) {
            if (owner->items != 0)
                array->size = 0;
        } else {
            array->MoveItems(owner->items, index, index + 1, array->size - index - 1, sizeof(void*));
            --array->size;
        }
    }
}

// @f4 0x14058afe0  shared/tesforms/character/BGSScene.cpp:962
namespace ns_BGSScene_HasKeyword {
extern unsigned char BGSScene_AllKeywordDataMap_uiSize[];
extern unsigned char BGSScene_AllKeywordDataMap_pTerminator[];
extern unsigned char BGSScene_AllKeywordDataMap_pTable[];
unsigned char BSCRC32_GenerateCRC_uint64(__int64, __int64, int);

bool BGSScene_HasKeyword(__int64 self, __int64 apKeyword, __int64 apData)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    int v_lh0;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    bool v1043;
    __int64 t5;
    __int64 t6;
    v1004 = (__int64)((__int64)(self) + (__int64)(-32));
    v1005 = (__int64)((__int64)(apData));
    v1006 = (__int64)((__int64)(apKeyword));
    v1007 = (__int64)((__int64)&v_lh0);
    v1008 = (unsigned int)((unsigned int)0);
    v1009 = (__int64)(v1004);
    v1014 = (unsigned char)BSCRC32_GenerateCRC_uint64((__int64)(v1007), (__int64)(v1009), (int)((int)(v1008)));
    v1023 = (__int64)((__int64)(*(__int64*)BGSScene_AllKeywordDataMap_pTable));
    if (v1023 != (__int64)0) {
        v1024 = (unsigned int)((int)(*(int*)BGSScene_AllKeywordDataMap_uiSize));
        v1025 = (unsigned int)(v_lh0);
        v1026 = (unsigned int)(v1024 - (unsigned int)1);
        v1027 = (__int64)(v1026 & v1025);
        t5 = (__int64)(v1027 << (int)1);
        v1028 = (__int64)(v1027 + t5);
        t6 = (__int64)(v1028 << (int)3);
        v1014 = (__int64)(v1023 + t6);
        if (v1014 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1014) + 16) != (__int64)0) {
                v1029 = (__int64)((__int64)(*(__int64*)BGSScene_AllKeywordDataMap_pTerminator));
                LocalL:;
                if ((__int64)*(__int64*)((char*)(v1014)) == v1004) goto LType;
                v1014 = (__int64)(*(__int64*)((char*)(v1014) + 16));
                if (v1014 != (__int64)0) {
                    if (v1014 != v1029) goto LocalL;
                }
            }
        }
    }
    LCopy:;
    return false;
    LType:;
    if ((uint64_t)v1014 <= (uint64_t)0) goto LCopy;
    v1034 = (__int64)(*(__int64*)((char*)(v1014) + 8));
    if (v1034 == (__int64)0) goto LCopy;
    v1035 = (__int64)(*(__int64*)((char*)(v1034) + 8));
    v1036 = (__int64)(v1034 + (__int64)8);
    v1037 = (__int64)(v1005);
    v1038 = (__int64)(v1006);
    v1043 = ((bool (*)(__int64, __int64, __int64, __int64))(*(__int64*)((char*)(v1035) + 8)))((__int64)(v1036), (__int64)(v1038), (__int64)(v1037), (__int64)(v1023));
    return v1043;
}
}   // namespace ns_BGSScene_HasKeyword

// @f4 0x14058b0a0  shared/tesforms/character/BGSScene.cpp:974
namespace ns_BGSScene_CollectAllKeywords {
template <class T> class BSScrapArray;


class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instance) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& keywords,
                                    const TBO_InstanceData* instance) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {};

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& keywords,
                                    const TBO_InstanceData* instance) const override;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int initial);
}

template <class Key, class Value> class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* FindEntry(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    unsigned int bookkeeping;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
    Entry* endEntry;
    Entry* entries;
};

extern BSTScatterTableBase<const BGSScene*, BGSKeywordForm*> BGSScene_AllKeywordDataMap_at_8;

// src: PC_PDB_2019 0x14058b0a0
void BGSScene::CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const
{
    BGSKeywordForm* keywordForm = nullptr;
    BGSScene_AllKeywordDataMap_at_8.GetAt(this, keywordForm);
    if (keywordForm)
        keywordForm->CollectAllKeywords(arOutKeywordA, apData);
}
}   // namespace ns_BGSScene_CollectAllKeywords

// @f4 0x14058b8f0  shared/tesforms/character/BGSScene.cpp:463
namespace ns_BGSScene_InitItemImpl {
class BGSScene;
class BGSStoryEventManager;
class TESFile;
class TESQuest;

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void InitItemImpl();

    TESFile* GetFile(int index);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
    static TESForm* GetFormByNumericID(unsigned int formID);

    bool IsDeleted() const { return ((iFormFlags >> 3) & 1u) != 0; }
    unsigned char GetFormType() const { return cFormType; }

private:
    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};


class TESQuest : public TESForm {
public:
    void AddScene(BGSScene* scene);
    BGSBaseAlias* GetAlias(unsigned int aliasID) const;
    bool GetHasStage(unsigned short stage) const;

    unsigned char questData[0xf8 - sizeof(TESForm)];
    unsigned int uiEventID;
};


class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
    unsigned int GetEventIndex(unsigned int eventCode) const;
};

class TESCondition {
public:
    void InitItem(TESForm* owner);

private:
    TESConditionItem* firstCondition;
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BGSScenePhase {
public:
    ~BGSScenePhase();
    void InitItem(BGSScene* scene);
    void GetQuestStages(unsigned short& begin, unsigned short& end) const;

    static void operator delete(void* memory)
    {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }
};

enum SCENE_ACTION_TYPE {
    kTimerAction = 2,
    kRadioAction = 6
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);
    virtual void ClearData();
    virtual void SetActive(bool active);
    virtual void Copy(BGSSceneAction* action);
    virtual bool AllowsMissingActor() const;
    virtual void Reset();
    virtual SCENE_ACTION_TYPE GetType() const;

    unsigned int GetActorID() const { return actorID; }
    unsigned int GetActionID() const { return actionIDAndFlags & 0x3fffffffu; }

private:
    unsigned int actorID;
    unsigned char actionData[0x18 - 0xc];
    unsigned int actionIDAndFlags;
};

class BGSSceneActionTimer : public BGSSceneAction {
public:
    unsigned short GetQuestStage() const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }

    unsigned int Find(const T& value) const
    {
        const unsigned int count = size;
        unsigned int result = UINT32_MAX;
        for (unsigned int index = 0; index < count && result == UINT32_MAX; ++index) {
            if ((*this)[index] == value)
                result = index;
        }
        return result;
    }

    T* GetAt(unsigned int index)
    {
        return index < size ? static_cast<T*>(this->data) + index : nullptr;
    }

    void Clear(bool freeMemory = true)
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            for (unsigned int index = 0; index < size; ++index)
                items[index].~T();
            if (freeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    void RemoveAt(unsigned int index)
    {
        if (size == 1) {
            Clear(false);
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int previous);
}

extern const unsigned short TESQuestStage_usInvalidStageIndexC;
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

template <class Value>
class SceneMap {
    struct Entry {
        const BGSScene* key;
        Value value;
        Entry* next;
    };

public:
    bool GetAt(const BGSScene* scene, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(scene), 0);
        const Entry* entry = Find(scene, hash);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    const Entry* Find(const BGSScene* scene, unsigned int hash) const
    {
        const Entry* found = nullptr;
        if (entries) {
            const Entry* entry = entries + ((capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == scene) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        return found;
    }

    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* end;
    unsigned __int64 allocatorData;
    Entry* entries;
};

struct SCENE_QUESTSTAGEDATA {
    SCENE_QUESTSTAGEDATA() : begin(TESQuestStage_usInvalidStageIndexC), end(TESQuestStage_usInvalidStageIndexC) {}
    unsigned short begin;
    unsigned short end;
};

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual void InitializeDataComponent();
    virtual void RevertDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* owner);
};

extern SceneMap<BGSKeywordForm*> BGSScene_AllKeywordDataMap_at_8;
extern SceneMap<SCENE_QUESTSTAGEDATA> BGSScene_AllQuestStageDataMap_at_8;

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    virtual void InitItemImpl();

private:
    enum {
        kActorDialogue = 1u << 4,
        kRadioScene = 1u << 8,
        kActorDialogueState = 1u << 5,
        kQuestFormType = 0x50,
        kActorDialogueEvent = 0x41494441,
        kDialogueProgressionAction = 2,
        kActorActionCount = 4,
        kNoActorProgression = 0
    };

    void GetQuestStages(unsigned short& begin, unsigned short& end) const
    {
        SCENE_QUESTSTAGEDATA stages;
        BGSScene_AllQuestStageDataMap_at_8.GetAt(this, stages);
        begin = stages.begin;
        end = stages.end;
    }

    void VerifyQuestStage(unsigned short stage, const char*) const
    {
        if (stage != TESQuestStage_usInvalidStageIndexC && pParentQuest)
            pParentQuest->GetHasStage(stage);
    }

    bool QPlayerDialogueScene() const;
    bool AllowsPlayerDialogue() const
    {
        if (pTemplateScene)
            return pTemplateScene->QPlayerDialogueScene();
        return ((uiFlags >> 5) & 1u) != 0;
    }

    bool HasRadioFlag() const { return ((uiFlags >> 8) & 1u) != 0; }

    static unsigned int ReplaceProgressionFlags(unsigned int flags, unsigned int actionType, unsigned int progression)
    {
        // Each action has one bit for pausing the scene and one for ending it.
        for (unsigned int type = 0; type < 2; ++type) {
            const unsigned int mask = 1u << (actionType * 2 + type);
            if (type + 1 == progression)
                flags |= mask;
            else
                flags &= ~mask;
        }
        return flags;
    }

    void ClearDialogueProgressionFlags(unsigned int aliasID)
    {
        const unsigned int index = ActorsA.Find(aliasID);
        if (index < ActorProgressionFlagsA.GetSize()) {
            const unsigned int flags = ActorProgressionFlagsA[index];
            ActorProgressionFlagsA[index] = ReplaceProgressionFlags(flags, kDialogueProgressionAction, kNoActorProgression);
        }
    }

    void SetActorProgressionFlags(unsigned int aliasID, unsigned int actionType, unsigned int progression)
    {
        const unsigned int index = ActorsA.Find(aliasID);
        if (index < ActorProgressionFlagsA.GetSize()) {
            unsigned int* flags = ActorProgressionFlagsA.GetAt(index);
            *flags = ReplaceProgressionFlags(*flags, actionType, progression);
        }
    }

    unsigned int m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    // The loader stores numeric IDs in these slots until the scene is linked.
    union {
        TESQuest* pParentQuest;
        unsigned int parentQuestFormID;
    };
    union {
        BGSScene* pTemplateScene;
        unsigned int templateSceneFormID;
    };
    unsigned int uiFlags;
    TESCondition RepeatConditions;
};

// src: PC_PDB_2019 0x14058b8f0
void BGSScene::InitItemImpl()
{
    if (!IsDeleted()) {
        bool radio = false;
        unsigned int uiid = templateSceneFormID;
        if (uiid) {
            AddCompileIndex(uiid, GetFile(-1));
            pTemplateScene = dynamic_cast<BGSScene*>(GetFormByNumericID(uiid));
        }

        unsigned int iid = parentQuestFormID;
        AddCompileIndex(iid, GetFile(-1));
        TESForm* parent = GetFormByNumericID(iid);
        TESQuest* quest;
        if (parent && parent->GetFormType() == kQuestFormType) {
            quest = static_cast<TESQuest*>(parent);
            pParentQuest = quest;
            quest->AddScene(this);
            if (quest->uiEventID == BGSStoryEventManager::QInstance().GetEventIndex(kActorDialogueEvent)) {
                uiFlags |= kActorDialogue;
                m_uFlags |= kActorDialogueState;
            }

            unsigned short usbeginStage, usendStage;
            GetQuestStages(usbeginStage, usendStage);
            VerifyQuestStage(usbeginStage, "scene begin");
            VerifyQuestStage(usendStage, "scene end");

            char sbuffer[80];
            for (unsigned int phaseIndex = 0; phaseIndex < PhasesA.GetSize(); ++phaseIndex) {
                PhasesA[phaseIndex]->InitItem(this);
                PhasesA[phaseIndex]->GetQuestStages(usbeginStage, usendStage);
                if (usbeginStage != TESQuestStage_usInvalidStageIndexC) {
                    FormatTextBuffer(sbuffer, sizeof(sbuffer), "phase %u begin", phaseIndex + 1);
                    VerifyQuestStage(usbeginStage, sbuffer);
                }
                if (usendStage != TESQuestStage_usInvalidStageIndexC) {
                    FormatTextBuffer(sbuffer, sizeof(sbuffer), "phase %u end", phaseIndex + 1);
                    VerifyQuestStage(usendStage, sbuffer);
                }
            }

            for (unsigned int actorIndex = 0; actorIndex < ActorsA.GetSize(); ++actorIndex) {
                if (!pParentQuest->GetAlias(ActorsA[actorIndex])) {
                    ActorsA.RemoveAt(actorIndex);
                    --actorIndex;
                }
            }

            for (unsigned int actionIndex = 0; actionIndex < ActionsA.GetSize(); ++actionIndex) {
                ActionsA[actionIndex]->InitItem(this);
                unsigned int actorID = ActionsA[actionIndex]->GetActorID();
                switch (ActionsA[actionIndex]->GetType()) {
                case kTimerAction: {
                    BGSSceneActionTimer* timer = static_cast<BGSSceneActionTimer*>(ActionsA[actionIndex]);
                    usendStage = timer->GetQuestStage();
                    if (usendStage != TESQuestStage_usInvalidStageIndexC) {
                        FormatTextBuffer(sbuffer, sizeof(sbuffer), "action %u", timer->GetActionID());
                        VerifyQuestStage(usendStage, sbuffer);
                    }
                    break;
                }
                case kRadioAction:
                    if (!HasRadioFlag())
                        uiFlags |= kRadioScene;
                    radio = true;
                    break;
                default:
                    radio = false;
                    break;
                }
                if (!pParentQuest->GetAlias(actorID)) {
                    ActionsA[actionIndex]->ClearData();
                    ActionsA.RemoveAt(actionIndex);
                    --actionIndex;
                }
            }
        } else {
            quest = nullptr;
            for (unsigned int phaseIndex = 0; phaseIndex < PhasesA.GetSize(); ++phaseIndex)
                delete PhasesA[phaseIndex];
            for (unsigned int actionIndex = 0; actionIndex < ActionsA.GetSize(); ++actionIndex)
                delete ActionsA[actionIndex];
            PhasesA.Clear();
            ActionsA.Clear();
            ActorsA.Clear();
            ActorFlagsA.Clear();
            ActorProgressionFlagsA.Clear();
            pParentQuest = nullptr;
        }

        RepeatConditions.InitItem(this);
        BGSKeywordForm* keywordForm = nullptr;
        if (BGSScene_AllKeywordDataMap_at_8.GetAt(this, keywordForm) && keywordForm)
            keywordForm->InitComponent(quest);

        if (AllowsPlayerDialogue()) {
            for (unsigned int actorIndex = 0; actorIndex < ActorsA.GetSize(); ++actorIndex)
                ClearDialogueProgressionFlags(ActorsA[actorIndex]);
        }
        if (radio) {
            for (unsigned int actorIndex = 0; actorIndex < ActorsA.GetSize(); ++actorIndex) {
                for (unsigned int actionType = 0; actionType < kActorActionCount; ++actionType)
                    SetActorProgressionFlags(ActorsA[actorIndex], actionType, kNoActorProgression);
            }
        }
    }
}
}   // namespace ns_BGSScene_InitItemImpl

// @f4 0x14058c480  shared/tesforms/character/BGSScene.cpp:3087
namespace ns_BGSScene_SetAltered {
class TESForm {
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
    virtual void SetActive(bool active);
};

class TESObjectREFR {
public:
    bool IsDisabled() const { return ((formFlags >> 14) & 1) != 0; }
    bool IsPersistent() const { return ((formFlags >> 3) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t formFlags;
    uint8_t unk14[0x94];
    TESForm* controller;
};

void TESForm_SetAltered(TESObjectREFR* ref, bool enable);

// Activates the controller when enabling a persistent, not disabled reference, then applies the change.
void BGSScene_SetAltered(TESObjectREFR* ref, bool abVal) {
    if (!ref->IsDisabled() && abVal && ref->IsPersistent() && ref->controller) {
        ref->controller->SetActive(true);
    }
    TESForm_SetAltered(ref, abVal);
}
}   // namespace ns_BGSScene_SetAltered

// @f4 0x14058c4e0  shared/tesforms/character/BGSScene.cpp:3111
namespace ns_BGSScene_BelongsInGroup {
// addr: 0x140560680
// src: public PC_PDB_2019 0x140560680 BGSDialogueBranch::BelongsInGroup

struct FORM
{
    unsigned int form;
    unsigned int length;
    unsigned int flags;
    unsigned int iFormID;
};

struct TESForm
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
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual bool BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

struct BGSScene
{
    char pad00[0x20];
    unsigned int uiFlags;
    char pad24[4];
    uint8_t gap1[0x80];
    TESForm* pParentQuest;
};

extern unsigned int formEnumString_2_iFormString;
extern unsigned int formEnumString_126_iFormString;

bool TESForm_FormIDMatchesWithoutIndex(const TESForm* apForm, unsigned int aiFormID);

bool BGSScene_BelongsInGroup(BGSScene* self, FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString_2_iFormString)
    {
        TESForm* quest = self->pParentQuest;
        if (quest)
        {
            if (abAllowParentGroups)
                result = quest->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!result)
            {
                if (apGroupFORM->iFormID == 10 && TESForm_FormIDMatchesWithoutIndex(quest, apGroupFORM->flags))
                    result = true;
                else if (apGroupFORM->iFormID == 0 && apGroupFORM->flags == formEnumString_126_iFormString)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_BGSScene_BelongsInGroup

// @f4 0x14058c5b0  shared/tesforms/character/BGSScene.cpp:3148
namespace ns_BGSScene_CreateGroupData {
// Fills a group header for the form's quest when there is a header, a top-level quest group as the parent, and a quest: group type 10 labelled with the quest's form ID. Without that, only the header's record code is cleared.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// FORM after CommonLibF4 TESFile.h.
struct FORM
{
    uint32_t form;             // 00
    uint32_t length;           // 04
    uint32_t flags;            // 08
    uint32_t formID;           // 0C
    uint32_t versionControl;   // 10
    uint16_t formVersion;      // 14
    uint16_t vcVersion;        // 16
};

// FORM_GROUP (CommonLibF4 TESFile.h names the type only); its fields are named by their offset.
struct FORM_GROUP
{
    unsigned char unknown00[0x8];
    uint32_t GroupData_flags;   // 08
    uint32_t GroupData_iFormID;   // 0C
};

// One entry of the game's table of form types; the record code is named in our own words.
struct FormTypeEntry
{
    uint32_t recordCode;   // 00
    unsigned char unknown04[0x14];
};

extern FormTypeEntry formEnumString_0_iFormString[];   // the form type table

// src: RTTI (TESForm); formID after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0xC];
    uint32_t formID;   // 014
    unsigned char unknown018[0x8];
};

// src: RTTI (TESQuest)
class TESQuest : public TESForm
{
};

// src: RTTI (BGSScene); parentQuest after CommonLibF4 TESForms.h
class BGSScene : public TESForm
{
public:
    void CreateGroupData(FORM* header, FORM_GROUP* group);   // CreateGroupData

    unsigned char unknown020[0x88];
    TESQuest* parentQuest;   // 0A8
};

void BGSScene::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (apOutGroupFORM)
    {
        apOutGroupFORM->form = 0;
        if (apParentGroup)
        {
            TESQuest* owner = parentQuest;
            if (owner && apParentGroup->GroupData_iFormID == 0 && apParentGroup->GroupData_flags == formEnumString_0_iFormString[0x50].recordCode)
            {
                apOutGroupFORM->form = formEnumString_0_iFormString[2].recordCode;
                apOutGroupFORM->formID = 10;
                apOutGroupFORM->flags = owner->formID;
                apOutGroupFORM->length = 0;
                apOutGroupFORM->versionControl = 0;
            }
        }
    }
}
}   // namespace ns_BGSScene_CreateGroupData

// @f4 0x14058c610  shared/tesforms/character/BGSScene.cpp:3015
namespace ns_BGSScene_SetSceneProgressionType {
struct LayerData
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;

    uint32_t Find(uint32_t id) const;
};

struct BGSScene
{
    uint8_t objectState[0x48];
    LayerData layerIds;
    void* ActorFlagsA_pBuffer;
    void* flagsAllocator;
    void* flagsStorage;
    LayerData layerFlags;

    void BGSScene_SetSceneProgressionType(uint32_t layerId, uint32_t channel, uint32_t mode);
};

inline uint32_t LayerData::Find(uint32_t id) const
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < count && index == uint32_t(-1); ++i)
        if (entries[i] == id)
            index = i;
    return index;
}

void BGSScene::BGSScene_SetSceneProgressionType(uint32_t aiAliasID, uint32_t aeAction, uint32_t aeProgression)
{
    const uint32_t bit = aeAction * 2;
    uint32_t index = layerIds.Find(aiAliasID);
    if (index < layerFlags.count)
    {
        uint32_t& word = layerFlags.entries[index];
        uint32_t updated = word;
        if (aeProgression == SCENE_PROGRESSION_PAUSE)
            updated |= 1u << bit;
        else
            updated &= ~(1u << bit);

        if (aeProgression == SCENE_PROGRESSION_END)
            updated |= 1u << (bit + 1);
        else
            updated &= ~(1u << (bit + 1));
        word = updated;
    }
}
}   // namespace ns_BGSScene_SetSceneProgressionType

// @f4 0x14058c6c0  shared/tesforms/character/BGSScene.cpp:3041
namespace ns_BGSScene_GetSceneProgressionType {
// An array of ids: the heap allocator followed by the shared base with its size.
// src: BSTArray layout
struct IdArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The object this function belongs to: two inline id arrays and the pointer to
// the shared owner that holds the live ones.  src: reasoned name
struct BGSScene
{
    uint8_t pad00[0x48];  // 0x00
    IdArray ActorsA;          // 0x48
    uint8_t pad60[0x18];  // 0x60
    IdArray ActorProgressionFlagsA;        // 0x78
    uint8_t pad90[0x20];  // 0x90
    BGSScene* pTemplateScene;          // 0xb0
    uint32_t GetSceneProgressionType(uint32_t key, uint32_t slot);
};

// Returns the live id array of the owner.  src: reasoned name
extern "C" IdArray* BGSScene_GetActors(void* owner);
// Returns the live flag array of the owner.  src: reasoned name
extern "C" IdArray* BGSScene_GetActorProgressionFlags(void* owner);

// Finds the key's position in the id array, then reads the two flag bits that
// belong to the slot and returns 1 for the first set bit, 2 for the second, or
// 0 when neither is set.  src: reasoned name
uint32_t BGSScene::GetSceneProgressionType(uint32_t aiAliasID, uint32_t aeAction)
{
    void* owner = pTemplateScene;
    uint32_t result = 0;
    IdArray* ids = owner ? BGSScene_GetActors(owner) : &ActorsA;
    uint32_t count = ids->base.size;
    uint32_t bitBase = aeAction * 2;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (((uint32_t*)ids->allocator.data)[i] == aiAliasID)
            found = i;
    }
    IdArray* flags = owner ? BGSScene_GetActorProgressionFlags(owner) : &ActorProgressionFlagsA;
    if (found < flags->base.size) {
        uint32_t bits = ((uint32_t*)flags->allocator.data)[found];
        uint32_t i = 1;
        uint32_t bit = bitBase - 1;
        while (result == 0) {
            if (i - 1 >= 2)
                break;
            uint8_t b = (uint8_t)(bit + i);
            if (bits & (1u << b))
                result = i;
            ++i;
        }
    }
    return result;
}
}   // namespace ns_BGSScene_GetSceneProgressionType

// @f4 0x14058c7a0  shared/tesforms/character/BGSScene.cpp:3064
namespace ns_BGSScene_GetSceneActorFlagValue {
// src: PC_PDB_2019 (class key; members as the game's BSTArray: heap block, then the count)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    // src: PC_PDB_2019 GetItemIndex (kept copy 0x14018d660): the index of the first item equal to the given one, or -1
    int GetItemIndex(const T& aItem, uint32_t auiStartIndex = 0) const
    {
        int iIndex = -1;
        for (uint32_t i = auiStartIndex; i < size && iIndex == -1; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == aItem)
                iIndex = i;
        }
        return iIndex;
    }
};

// src: PC_PDB_2019 (enum key; the value is a bit number in the actor flag words)
enum SCENE_ACTOR_FLAG
{
};

class BGSScenePhase;
class TESQuest;

// src: PC_PDB_2019 (layout from offset 0x28; the TESForm / IKeywordFormBase bases are not used here)
class BGSScene
{
public:
    // src: PC_PDB_2019 GetActors (kept copy 0x14058cb40): the template scene's actors when there is one
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& GetActors() const
    {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }

    // src: reasoned name (the actor flags twin of GetActors; kept copy 0x14058cbb0, not in the map)
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& BGSScene_GetActorFlags() const
    {
        return pTemplateScene ? pTemplateScene->BGSScene_GetActorFlags() : ActorFlagsA;
    }

    bool GetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag) const;

    uint8_t unk000[0x28];                                                   // 00 TESForm, IKeywordFormBase
    uint32_t m_uFlags;                                                      // 28 NiTFlags<unsigned int,BGSScene>
    BSTArray<BGSScenePhase*, BSTArrayHeapAllocator> PhasesA;                // 30
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;                  // 48
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorFlagsA;              // 60
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorProgressionFlagsA;   // 78
    BSTArray<BGSSceneAction*, BSTArrayHeapAllocator> ActionsA;              // 90
    TESQuest* pParentQuest;                                                 // a8
    BGSScene* pTemplateScene;                                               // b0
};

// src: PC_PDB_2019 0x14058c7a0
bool BGSScene::GetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag) const
{
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& rActors = GetActors();
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& rFlags = BGSScene_GetActorFlags();
    const uint32_t uiIndex = rActors.GetItemIndex(aiAliasID);
    int iValue;  // Q14: an int result with if/else gives the game's mov eax,1 / jb select; a bool local or a return expression gives setb
    if (uiIndex < rFlags.size && (rFlags[uiIndex] & (1 << aeFlag)))
        iValue = 1;
    else
        iValue = 0;
    return iValue != 0;
}
}   // namespace ns_BGSScene_GetSceneActorFlagValue

// @f4 0x14058c870  shared/tesforms/character/BGSScene.cpp:3074
namespace ns_BGSScene_SetSceneActorFlagValue {
// Scene actor flag index. The routine only shifts by it, so no enumerators are
// needed here.
enum SCENE_ACTOR_FLAG : unsigned int;

// One engine array of 32-bit values: element block at 0, the shared element
// count at 0x10.
struct SceneValueArray
{
    unsigned int* data;  // 0x00
    uint64_t data08;     // 0x08
    BSTArrayBase base;   // 0x10
};

// A scene. Only the two actor arrays are used by this routine; the rest of the
// layout follows the original class.
class TESQuest;
struct BGSScene
{
    uint64_t data00;                         // 0x00
    uint64_t data08;                         // 0x08
    uint64_t data10;                         // 0x10
    uint64_t data18;                         // 0x18
    uint64_t data20;                         // 0x20
    uint32_t m_uFlags;                       // 0x28
    uint32_t data2c;                         // 0x2c
    SceneValueArray PhasesA;                 // 0x30
    SceneValueArray ActorsA;                 // 0x48
    SceneValueArray ActorFlagsA;             // 0x60
    SceneValueArray ActorProgressionFlagsA;  // 0x78
    SceneValueArray ActionsA;                // 0x90
    TESQuest* pParentQuest;                      // 0xa8
    BGSScene* pTemplateScene;                    // 0xb0
    uint32_t uiFlags;                        // 0xb8
    uint32_t dataBc;                         // 0xbc
    uint64_t RepeatConditions;               // 0xc0
    uint32_t iSpeakerID;                     // 0xc8
    uint32_t iCurrentActivePhase;            // 0xcc
    uint32_t iStartPhase;                    // 0xd0
    float fRandomSceneTimer;                 // 0xd4
    float fMaxREFDistanceCenter;             // 0xd8
    uint32_t hTargetRef;                     // 0xdc
    bool bShouldNotRotateToTrack;            // 0xe0

    void SetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag, bool abValue);
};

// Finds the actor's slot and sets or clears its bit in the parallel flag array.
// src: PC_PDB_2019 0x14058c870
void BGSScene::SetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag, bool abValue)
{
    unsigned int index = 0xFFFFFFFF;
    for (unsigned int i = 0; i < ActorsA.base.size && index == 0xFFFFFFFF; ++i)
    {
        if (ActorsA.data[i] == aiAliasID)
            index = i;
    }

    if (abValue)
        ActorFlagsA.data[index] |= 1u << aeFlag;
    else
        ActorFlagsA.data[index] &= ~(1u << aeFlag);
}
}   // namespace ns_BGSScene_SetSceneActorFlagValue

// @f4 0x14058c8e0  shared/tesforms/character/BGSScene.cpp:1006
namespace ns_BGSScene_GetUsesAlias {
extern "C" void* BGSScene_GetActors(void* self);

struct BGSScene {
    uint8_t unk00[0x48];
    uint8_t unk48[0x68];
    BGSScene* pTemplateScene;
};

struct Table {
    uint32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" bool BGSScene_GetUsesAlias(BGSScene* self, uint32_t aiID)
{
    void* p = self->pTemplateScene;
    Table* table;
    if (p != nullptr) {
        table = static_cast<Table*>(BGSScene_GetActors(p));
    } else {
        table = reinterpret_cast<Table*>(self->unk48);
    }
    uint32_t count = table->count;
    uint32_t idx = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && idx == 0xFFFFFFFF; ++i) {
        if (table->data[i] == aiID) {
            idx = i;
        }
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace ns_BGSScene_GetUsesAlias

// @f4 0x14058c950  shared/tesforms/character/BGSScene.cpp:996
namespace ns_BGSScene_GetActionFromID {
// addr: 0x14058c950
// src: reasoned, PC_PDB_2019 0x14058c950

class BGSSceneAction;

struct LocalBSTArray
{
    BGSSceneAction** pData;
    uint32_t uiCapacity;
    uint32_t unk0c;
    uint32_t uiSize;
    uint32_t unk14;
};

bool CompareActionID(BGSSceneAction* apAction, unsigned int aiUniqueID);

class BGSScene
{
public:
    BGSSceneAction* BGSScene_GetActionFromID(unsigned int aiUniqueID);
    char pad000[0x90];
    LocalBSTArray ActionsA;
};

BGSSceneAction* BGSScene::BGSScene_GetActionFromID(unsigned int aiUniqueID)
{
    BGSSceneAction* result = nullptr;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t n = ActionsA.uiSize;
    for (uint32_t i = 0; i < n && idx == 0xFFFFFFFF; i++)
    {
        BGSSceneAction** p = ActionsA.pData;
        if (CompareActionID(p[i], aiUniqueID))
            idx = i;
    }
    if (idx != 0xFFFFFFFF)
        result = ActionsA.pData[idx];
    return result;
}
}   // namespace ns_BGSScene_GetActionFromID

// @f4 0x14058c9e0  shared/tesforms/character/BGSScene.cpp:2831
namespace ns_BGSScene_ComputeSceneActorFlagValue {
struct TESQuest;
struct BGSBaseAlias;
struct BGSScene;

enum SCENE_ACTOR_FLAG : unsigned int
{
    SCENE_ACTOR_FLAG_NONE = 0
};

struct BGSBaseAlias
{
    uint8_t pad0[0x1f];
    uint8_t flags;
};

struct TESQuest
{
    BGSBaseAlias* GetAlias(unsigned int aliasID) const;
};

struct BGSScene
{
    uint8_t pad0[0xa8];
    TESQuest* pParentQuest;

    unsigned int GetReferencesSceneID(const TESObjectREFR* apRef) const;
    bool GetSceneActorFlagValue(unsigned int auiSceneID, SCENE_ACTOR_FLAG aeFlag) const;
    bool ComputeSceneActorFlagValue(const TESObjectREFR* apRef, SCENE_ACTOR_FLAG aeFlag) const;
};

unsigned int BGSScene_GetReferencesSceneID(const BGSScene* scene, const TESObjectREFR* ref);
BGSBaseAlias* TESQuest_GetAlias_uint(const TESQuest* quest, unsigned int aliasID);
bool BGSScene_GetSceneActorFlagValue(const BGSScene* scene, unsigned int sceneID, SCENE_ACTOR_FLAG flag);

// src: PC_PDB_2019 0x14058c9e0
bool BGSScene::ComputeSceneActorFlagValue(const TESObjectREFR* apRef, SCENE_ACTOR_FLAG aeFlag) const
{
    unsigned int sceneID = BGSScene_GetReferencesSceneID(this, apRef);
    bool result = false;
    if (aeFlag == SAF_OPTIONAL)
    {
        BGSBaseAlias* alias = TESQuest_GetAlias_uint(pParentQuest, sceneID);
        if (alias != nullptr)
        {
            result = (alias->flags & (uint8_t)aeFlag) != 0;
        }
    }
    if (!result)
    {
        result = BGSScene_GetSceneActorFlagValue(this, sceneID, aeFlag);
    }
    return result;
}
}   // namespace ns_BGSScene_ComputeSceneActorFlagValue

// @f4 0x14058ca40  shared/tesforms/character/BGSScene.cpp:730
namespace ns_BGSScene_CopyInheritedPhasesAndActions {
class BGSScene;

class BGSScenePhase
{
public:
	bool IsFlagA() const { return (flags & 1) != 0; }
	bool IsFlagC() const { return ((flags >> 2) & 1) != 0; }

	uint8_t unk00[0x10];
	uint16_t flags;  // 10
};

struct PhaseArray
{
	BGSScenePhase** data;  // 00
	uint32_t capacity;     // 08
	uint32_t pad0C;
	uint32_t size;         // 10
	uint32_t pad14;
};

struct ActionCopier
{
	uint32_t* phaseIndex;
	BGSScene* scene;
	uint32_t* newPhaseIndex;
};

struct ActionArray
{
	void BSTArray_BGSSceneAction_BSTArrayHeapAllocator_ForEach_lambda_d9ad01da(ActionCopier& a_func);
	uint8_t unk00[0x18];
};

class BGSScene
{
public:
	void CopyInheritedPhasesAndActions();
	void AddPhase(BGSScenePhase* a_phase, uint32_t a_index);

	bool InheritedCopied() const { return ((formFlags >> 11) & 1) != 0; }

	uint8_t unk00[0x28];
	uint32_t formFlags;       // 28
	uint32_t unk2C;
	PhaseArray phases;        // 30
	uint8_t unk48[0x90 - 0x48];
	ActionArray actions;      // 90
	uint8_t unkA8[0xB0 - 0xA8];
	BGSScene* parentScene;    // B0
};

// src: PC_PDB_2019 0x14058ca40
void BGSScene::CopyInheritedPhasesAndActions()
{
	if (!InheritedCopied() && parentScene) {
		uint32_t count = parentScene->phases.size;
		for (uint32_t i = 0; i < count; ++i) {
			BGSScenePhase* phase = parentScene->phases.data[i];
			if (phase && phase->IsFlagA() && phase->IsFlagC()) {
				AddPhase(phase, 0xFFFFFFFF);
				uint32_t uiphaseIndex = phases.size - 1;
				ActionCopier copier = { &i, this, &uiphaseIndex };
				parentScene->actions.BSTArray_BGSSceneAction_BSTArrayHeapAllocator_ForEach_lambda_d9ad01da(copier);
			}
		}
	}
	formFlags |= 0x800;
}
}   // namespace ns_BGSScene_CopyInheritedPhasesAndActions

// @f4 0x14058cb40  shared/tesforms/character/BGSScene.cpp:3194
namespace ns_BGSScene_GetActors {
struct ParentedRecord
{
    char reserved00[0x48];
    char block[0xb0 - 0x48];
    ParentedRecord* parent;
};

char* BGSScene_GetActors(ParentedRecord* record);

// src: reasoned name (walks to the root through the parent pointer at +0xb0, returns the root's block at +0x48)
char* ParentedRecord_GetRootBlock(ParentedRecord* record)
{
    if (record->parent)
        return BGSScene_GetActors(record->parent);
    return record->block;
}
}   // namespace ns_BGSScene_GetActors

// @f4 0x14058cb60  shared/tesforms/character/BGSScene.cpp:3200
namespace ns_BGSScene_GetActorCount {
struct Result { void* field00; void* field08; uint32_t value; };
class TESFileArray;
class TESQuest;
struct BGSScene {
    void* field00;
    TESFileArray* SourceFiles;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* PhasesA_pBuffer;
    void* field38;
    void* field40;
    Result ActorsA;
    void* ActorFlagsA_pBuffer;
    void* field68;
    void* field70;
    void* ActorProgressionFlagsA_pBuffer;
    void* field80;
    void* field88;
    void* ActionsA_pBuffer;
    void* field98;
    void* fieldA0;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    uint32_t GetActorCount();
};
Result* BGSScene_GetActors(BGSScene*);
uint32_t BGSScene::GetActorCount()
{
    BGSScene* parent = pTemplateScene;
    if (parent) {
        Result* result = parent->pTemplateScene ? BGSScene_GetActors(parent->pTemplateScene) : &parent->ActorsA;
        return result->value;
    }
    return ActorsA.value;
}
}   // namespace ns_BGSScene_GetActorCount

// @f4 0x14058cbb0  shared/tesforms/character/BGSScene.cpp:3206
namespace ns_BGSScene_GetActorFlags {
struct ParentedRecord
{
    char reserved00[0x60];
    char block[0xb0 - 0x60];
    ParentedRecord* parent;
};

char* BGSScene_GetActorFlags(ParentedRecord* record);

// src: reasoned name (walks to the root through the parent pointer at +0xb0, returns the root's block at +0x60)
char* ParentedRecord_GetRootBlock(ParentedRecord* record)
{
    if (record->parent)
        return BGSScene_GetActorFlags(record->parent);
    return record->block;
}
}   // namespace ns_BGSScene_GetActorFlags

// @f4 0x14058cbd0  shared/tesforms/character/BGSScene.cpp:3212
namespace ns_BGSScene_GetActorProgressionFlags {
struct ParentedRecord
{
    char reserved00[0x78];
    char block[0xb0 - 0x78];
    ParentedRecord* parent;
};

char* BGSScene_GetActorProgressionFlags(ParentedRecord* record);

// src: reasoned name (walks to the root through the parent pointer at +0xb0, returns the root's block at +0x78)
char* ParentedRecord_GetRootBlock(ParentedRecord* record)
{
    if (record->parent)
        return BGSScene_GetActorProgressionFlags(record->parent);
    return record->block;
}
}   // namespace ns_BGSScene_GetActorProgressionFlags

// @f4 0x14058cbf0  shared/tesforms/character/BGSScene.cpp:2950
namespace ns_BGSScene_GetQuestStages {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern const unsigned short TESQuestStage_usInvalidStageIndexC; // the "no stage" value (0xffff)

// Scatter-table hash map keyed by pointer (24-byte entries: key, value, next; a sentinel marks the chain end).
template <class Key, class Value> class BSTHashMap
{
public:
	struct Entry
	{
		Key key;
		Value value;
		Entry* pNext;
	};

	Entry* Find(const Key& arKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
		if (!pEntries)
			return 0;
		Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
		if (!pEntry || !pEntry->pNext)
			return 0;
		Entry* pResult = 0;
		do
		{
			if (pEntry->key == arKey)
			{
				pResult = pEntry;
				break;
			}
			pEntry = pEntry->pNext;
		} while (pEntry && pEntry != pSentinel);
		return pResult;
	}

	bool GetAt(const Key& arKey, Value& arValue) const
	{
		Entry* pEntry = Find(arKey);
		if (!pEntry)
			return false;
		arValue = pEntry->value;
		return true;
	}

	char pad00[0xc];
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	Entry* pSentinel;
	char pad20[0x8];
	Entry* pEntries;
};

class BGSScene
{
public:
	struct QuestStageData
	{
		unsigned short usBeginStage;
		unsigned short usEndStage;
	};

	void GetQuestStages(unsigned short& arusBeginStage, unsigned short& arusEndStage) const;
};

extern BSTHashMap<const BGSScene*, BGSScene::QuestStageData> BGSScene_AllQuestStageDataMap; // scene -> quest stage range

// src: PC_PDB_2019 0x14058cbf0
void BGSScene::GetQuestStages(unsigned short& arusBeginStage, unsigned short& arusEndStage) const
{
	QuestStageData kstageData;
	kstageData.usBeginStage = TESQuestStage_usInvalidStageIndexC;
	kstageData.usEndStage = TESQuestStage_usInvalidStageIndexC;
	BGSScene_AllQuestStageDataMap.GetAt(this, kstageData);
	arusBeginStage = kstageData.usBeginStage;
	arusEndStage = kstageData.usEndStage;
}
}   // namespace ns_BGSScene_GetQuestStages

// @f4 0x14058ccb0  shared/tesforms/character/BGSScene.cpp:2966
namespace ns_BGSScene_SetQuestStages {
struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t gap;
    HashEntry* entries;
};

struct KeyPair
{
    uint16_t first;
    uint16_t second;
};

extern HashTable BGSScene_AllQuestStageDataMap_at_8;
extern uint16_t TESQuestStage_usInvalidStageIndexC;

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, uint64_t* key, KeyPair* pair, uint8_t* result);
extern void BSTScatterTableBase_Rehash_BGSScene_SCENE_QUESTSTAGEDATA(HashTable* table);

// Removes the entry for a key from a chained hash table when both values equal the default, otherwise inserts it.
void BGSScene_SetQuestStages(uint64_t key, uint16_t first, uint16_t ausEndStage)
{
    if (first == TESQuestStage_usInvalidStageIndexC && ausEndStage == TESQuestStage_usInvalidStageIndexC) {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        HashEntry* entries = BGSScene_AllQuestStageDataMap_at_8.entries;
        if (entries) {
            HashEntry* entry = &entries[hash & (BGSScene_AllQuestStageDataMap_at_8.capacity - 1)];
            if (entry->next) {
                HashEntry* previous = 0;
                do {
                    if (entry->key == key) {
                        HashEntry* next = entry->next;
                        if (next == BGSScene_AllQuestStageDataMap_at_8.chainEnd) {
                            if (previous)
                                previous->next = BGSScene_AllQuestStageDataMap_at_8.chainEnd;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = 0;
                        }
                        ++BGSScene_AllQuestStageDataMap_at_8.freeCount;
                        return;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != BGSScene_AllQuestStageDataMap_at_8.chainEnd);
            }
        }
    } else {
        uint64_t keyCopy = key;
        KeyPair kstageData;
        kstageData.first = first;
        kstageData.second = ausEndStage;
        uint32_t hash;
        uint8_t result;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        uint32_t hashCopy = hash;
        if (!BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(&BGSScene_AllQuestStageDataMap_at_8, BGSScene_AllQuestStageDataMap_at_8.entries, hashCopy, &keyCopy, &kstageData, &result)) {
            do {
                BSTScatterTableBase_Rehash_BGSScene_SCENE_QUESTSTAGEDATA(&BGSScene_AllQuestStageDataMap_at_8);
            } while (!BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(&BGSScene_AllQuestStageDataMap_at_8, BGSScene_AllQuestStageDataMap_at_8.entries, hashCopy, &keyCopy, &kstageData, &result));
        }
    }
}
}   // namespace ns_BGSScene_SetQuestStages

// @f4 0x14058d540  shared/tesforms/character/BGSScene.cpp:2234
namespace ns_BGSScene_CanActorsRunScene {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T>
class BSTArrayConstIterator {
    const T* current;
public:
    explicit BSTArrayConstIterator(const T* p) : current(p) {}
    bool operator==(const BSTArrayConstIterator& rhs) const { return current == rhs.current; }
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
    const T& operator*() const { return *current; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> Iterator;
    Iterator begin() const {
        if (!size) return Iterator(0);
        return Iterator(static_cast<const T*>(data));
    }
    Iterator end() const {
        if (!size) return Iterator(0);
        return Iterator(static_cast<const T*>(data) + size);
    }
};

extern bool bRandomscenerunning;   // bRandomscenerunning
extern float fAnotherRandomSceneTimer;  // fAnotherRandomSceneTimer

class CombatFormulas {
public:
    static float GetRandomBetween(float minimum, float maximum);
};

class BGSScene {
    unsigned char baseClasses[40];
    unsigned int m_uFlags;
    unsigned char beforeActors[28];
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;
    unsigned char beforeTemplate[80];
    BGSScene* pTemplateScene;

public:
    class CanActorsRunSceneFunctor {
    public:
        BGSScene* pScene;
        bool bCanRun, bInHigh, bEndInterrupt;

        CanActorsRunSceneFunctor() : bCanRun(true), bInHigh(false), bEndInterrupt(false) {}
        BSContainer::ForEachResult operator()(unsigned int actorID);
    };

    const BSTArray<unsigned int, BSTArrayHeapAllocator>& GetActors() const {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }
    void SetSceneRandomDialoguePack();
    bool HasSceneFlag(unsigned int bit) const { return ((m_uFlags >> bit) & 1) != 0; }
    bool CanActorsRunScene();
};

// src: PC_PDB_2019 0x14058d540
bool BGSScene::CanActorsRunScene() {
    bool canRun = true;
    CanActorsRunSceneFunctor func;
    func.pScene = this;
    SetSceneRandomDialoguePack();

    const auto& actors = GetActors();
    auto actor = actors.begin();
    const auto last = actors.end();
    // Q14: Take the result separately on early termination and on exhaustion.
    while (actor != last) {
        if (func(*actor) != BSContainer::Continue) {
            canRun = func.bCanRun;
            break;
        }
        if (++actor == last) {
            canRun = func.bCanRun;
            break;
        }
    }

    if (HasSceneFlag(5)) {
        if (bRandomscenerunning || fAnotherRandomSceneTimer > 0.0f) {
            canRun = false;
        } else {
            bRandomscenerunning = true;
            fAnotherRandomSceneTimer = CombatFormulas::GetRandomBetween(5.0f, 10.0f);
        }
    }
    return canRun;
}
}   // namespace ns_BGSScene_CanActorsRunScene

// @f4 0x14058d740  shared/tesforms/character/BGSScene.cpp:1442
uint64_t BSTArray_ForEach_CalculateActorScenePackageFunctor(uint64_t, uint64_t);

uint64_t BGSScene_CheckforScenePackage(uint64_t self, uint64_t apActor)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = apActor;
    localState1.value1 = self;
    const uint64_t callResult1 = BSTArray_ForEach_CalculateActorScenePackageFunctor((self + 0x90), reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}

// @f4 0x14058d770  shared/tesforms/character/BGSScene.cpp:1451
namespace ns_BGSScene_GetDialogueActionPlayerFOV {
struct BGSScene;

struct Accumulator
{
    BGSScene* owner;
    float first;
    float second;
};

int CalculateDialogueActionPlayerFOVFunctor_operator_call(Accumulator* acc, void* item);

struct BGSScene
{
    char pad00[0x90];
    void** ActionsA_pBuffer;            // 0x90
    char pad98[0xa0 - 0x98];
    uint32_t ActionsA_iSize;          // 0xa0

    void** begin() { return ActionsA_iSize == 0 ? 0 : ActionsA_pBuffer; }
    void** end() { return ActionsA_iSize == 0 ? 0 : ActionsA_pBuffer + ActionsA_iSize; }

    float BGSScene_GetDialogueActionPlayerFOV(float* out);
};

float BGSScene::BGSScene_GetDialogueActionPlayerFOV(float* afChange)
{
    Accumulator func;
    func.owner = this;
    func.first = 0.0f;
    void** it = begin();
    void** last = end();
    for (; it != last; ++it)
    {
        if (CalculateDialogueActionPlayerFOVFunctor_operator_call(&func, *it) != 1)
            break;
    }
    *afChange = func.second;
    return func.first;
}
}   // namespace ns_BGSScene_GetDialogueActionPlayerFOV

// @f4 0x14058d820  shared/tesforms/character/BGSScene.cpp:1461
namespace ns_BGSScene_CompleteActionforRef {
struct BGSScene;
struct QuestAlias;
struct WorldReference;

struct QuestAliasArray
{
    QuestAlias** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    QuestAlias** IteratorAt(uint32_t index) const
    {
        QuestAlias** result = 0;
        if (count)
            result = entries + index;
        return result;
    }

    QuestAlias** Begin() const { return IteratorAt(0); }
    QuestAlias** End() const { return IteratorAt(count); }
};

struct ReferenceAliasVisitor
{
    BGSScene* quest;
    WorldReference* reference;

    uint32_t CompleteReferenceCurrentActionFunctor_operator_call(QuestAlias* alias);
};

struct BGSScene
{
    QuestAliasArray& Aliases()
    {
        const size_t aliasArrayOffset = 0x90;
        return *reinterpret_cast<QuestAliasArray*>(reinterpret_cast<char*>(this) + aliasArrayOffset);
    }

    void BGSScene_CompleteActionforRef(WorldReference* reference);
};

void BGSScene::BGSScene_CompleteActionforRef(WorldReference* apRef)
{
    ReferenceAliasVisitor func = { this, apRef };
    QuestAlias** entry = Aliases().Begin();
    QuestAlias** end = Aliases().End();
    for (; entry != end; ++entry)
    {
        if (func.CompleteReferenceCurrentActionFunctor_operator_call(*entry) != 1)
            break;
    }
}
}   // namespace ns_BGSScene_CompleteActionforRef

// @f4 0x14058d890  shared/tesforms/character/BGSScene.cpp:2560
namespace ns_BGSScene_EvaluateOutsideActorAction {
class BGSScene;
class TESObjectREFR;
extern "C" int32_t BGSScene_GetReferencesSceneID(void* self, void* pData);
extern "C" int32_t BGSScene_GetSceneProgressionType(void* self, int32_t iIndex, uint32_t uiFlags);
extern "C" void    BGSScene_EvaluateProgressionFlag(void* self, int32_t iIndex, bool bFlag, uint32_t uiFlags);

// Maps the data block into the object's storage and stamps the entry with the
// caller's flags.  src: reasoned name
void BGSScene_EvaluateOutsideActorAction(void* self, void* apRef, uint32_t aeAction, bool abActionDone)
{
    if (apRef == 0)
        return;

    int32_t iIndex = BGSScene_GetReferencesSceneID(self, apRef);
    if (iIndex == -1)
        return;

    int32_t iSlot = BGSScene_GetSceneProgressionType(self, iIndex, aeAction);
    BGSScene_EvaluateProgressionFlag(self, iSlot, abActionDone, aeAction);
}
}   // namespace ns_BGSScene_EvaluateOutsideActorAction

// @f4 0x14058e450  shared/tesforms/character/BGSScene.cpp:1419
namespace ns_BGSScene_SetCurrentActionComplete {
class TESObjectREFR;
// The list owner: the pointer block at +0x90 and the count at +0xa0.
// src: reasoned name
struct BGSScene {
    uint8_t pad000[0x90];
    void** ActionsA_pBuffer;    // +0x90
    uint8_t pad098[0x08];
    uint32_t ActionsA_iSize; // +0xa0
    void SetCurrentActionComplete(TESObjectREFR* pArg, int32_t iArg);
};

// The context handed to each element.  src: reasoned name
struct VisitContext {
    void* m_pOwner;   // +0x00
    void* m_pArg;     // +0x08
    int32_t m_iArg;   // +0x10
};

// Visits one element; returns 1 to continue.  src: traced callee
extern "C" int32_t BGSScene_SetCurrentActionCompleteFunctor_operator_call(VisitContext* pContext, void* pElement);

// Visits the elements until one of them stops the walk.
// src: reasoned name
void BGSScene::SetCurrentActionComplete(TESObjectREFR* apRef, int32_t aeType)
{
    VisitContext func;
    func.m_pOwner = this;
    func.m_pArg = apRef;
    func.m_iArg = aeType;

    void** end = NULL;
    void** it = NULL;
    if (ActionsA_iSize)
        it = ActionsA_pBuffer;
    if (ActionsA_iSize)
        end = ActionsA_pBuffer + ActionsA_iSize;

    for (; it != end; ++it)
    {
        if (BGSScene_SetCurrentActionCompleteFunctor_operator_call(&func, *it) != 1)
            break;
    }
}
}   // namespace ns_BGSScene_SetCurrentActionComplete

// @f4 0x14058e4c0  shared/tesforms/character/BGSScene.cpp:1932
namespace ns_BGSScene_GetSceneActionComplete {
struct BGSScene_GetSceneActionComplete_Data
{
    uint8_t unk00[0x14];
    uint8_t unkLow : 1;
    uint8_t flag : 1; // 0x14
    uint8_t unkHigh : 6;
};

struct BGSScene;
BGSScene_GetSceneActionComplete_Data* BGSScene_GetActionFromID(BGSScene* object);

// Reasoned: whether the object's data has the flag set (bit 0 at 0x7c).
struct BGSScene
{
    bool BGSScene_GetSceneActionComplete();
};

bool BGSScene::BGSScene_GetSceneActionComplete()
{
    BGSScene_GetSceneActionComplete_Data* data = BGSScene_GetActionFromID(this);
    if (data)
        return data->flag;
    return false;
}
}   // namespace ns_BGSScene_GetSceneActionComplete

// @f4 0x14058e4f0  shared/tesforms/character/BGSScene.cpp:1946
namespace ns_BGSScene_GetSceneActionPercent {
struct BGSSceneAction;

BGSSceneAction* BGSScene_GetActionFromID(void* object);

struct BGSSceneAction
{
    virtual void unk00();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual void GetActionType();
    virtual void QActionCanEnd();
    virtual void IsPackageActive();
    virtual void LoadGame();
    virtual void SaveGame();
    virtual void Revert();
    virtual void InitLoadGame();
    virtual void ResetActionData();
    virtual void SetInput();
    virtual float GetActionPercentDone(void* object);
};

float BGSScene_GetSceneActionPercent(void* object)
{
    BGSSceneAction* result = BGSScene_GetActionFromID(object);
    if (result)
        return result->GetActionPercentDone(object);
    return 0.0f;
}
}   // namespace ns_BGSScene_GetSceneActionPercent

// @f4 0x14058e530  shared/tesforms/character/BGSScene.cpp:2852
namespace ns_BGSScene_ScriptCallback {
uint64_t TESForm_GetFormByNumericID();

void BGSScene_ScriptCallback()
{
    const uint64_t callResult1 = TESForm_GetFormByNumericID();
    if (callResult1 == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x28);
    if ((value2 & 1) == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(callResult1 + 0x28) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x28) | 8);
    return;
}
}   // namespace ns_BGSScene_ScriptCallback

// @f4 0x14058e560  shared/tesforms/character/BGSScene.cpp:1126
namespace ns_BGSScene_GetLastSpeaker {
extern uint32_t hPlayer_2;

struct Result
{
    uint32_t value;
};

void TESQuest_GetAliasedRef(void* source, Result* out, int index);

class TESQuest;
class BGSScene
{
public:
    Result* BGSScene_GetLastSpeaker(Result* out);

    char pad00[0xa8];
    TESQuest* pParentQuest;           // 0xa8
    char padb0[0x18];
    int iSpeakerID;              // 0xc8
};

Result* BGSScene::BGSScene_GetLastSpeaker(Result* out)
{
    if (iSpeakerID == -2)
        out->value = hPlayer_2;
    else
        TESQuest_GetAliasedRef(pParentQuest, out, iSpeakerID);
    return out;
}
}   // namespace ns_BGSScene_GetLastSpeaker

// @f4 0x14058e5b0  shared/tesforms/character/BGSScene.cpp:1135
namespace ns_BGSScene_SetLastSpeakerID {
bool BGSScene_QPlayerDialogueScene(void* object);

struct BGSScene
{
    uint8_t unk00[0xB0];
    BGSScene* pTemplateScene;
    uint32_t uiFlags;
    uint8_t unkBC[0xC];
    uint32_t iSpeakerID;
    void SetLastSpeakerID(uint32_t value);
};

void BGSScene::SetLastSpeakerID(uint32_t aiValue)
{
    void* owner = pTemplateScene;
    bool flag;
    if (owner != 0)
        flag = BGSScene_QPlayerDialogueScene(owner);
    else
        flag = ((uiFlags >> 5) & 1) != 0;

    uint32_t bits = uiFlags;
    uint32_t result;
    if (flag)
        result = (uint32_t)(uint8_t)(~(uint8_t)(bits >> 11)) & 1;
    else
        result = (bits >> 11) & 1;

    if ((uint8_t)result != 0)
    {
        iSpeakerID = aiValue;
        return;
    }

    bool flag2;
    if (owner != 0)
        flag2 = BGSScene_QPlayerDialogueScene(owner);
    else
        flag2 = ((bits >> 5) & 1) != 0;

    if (flag2)
        iSpeakerID = aiValue;
}
}   // namespace ns_BGSScene_SetLastSpeakerID

// @f4 0x14058e640  shared/tesforms/character/BGSScene.cpp:1142
namespace ns_BGSScene_GetLastTarget {
// BGSScene_GetLastTarget: returns the 32-bit handle at +0xDC by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct BGSScene {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t PhasesA_pBuffer;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t ActorsA_pBuffer;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t ActorFlagsA_pBuffer;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t ActorProgressionFlagsA_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t ActionsA_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t pParentQuest;  // A8
    uint64_t pTemplateScene;  // B0
    uint64_t unkB8;  // B8
    uint64_t RepeatConditions;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint32_t fMaxREFDistanceCenter;  // D8
    uint32_t hTargetRef;  // DC

    Handle BGSScene_GetLastTarget();
};

Handle BGSScene::BGSScene_GetLastTarget()
{
    return Handle(hTargetRef);
}
}   // namespace ns_BGSScene_GetLastTarget

// @f4 0x14058e660  shared/tesforms/character/BGSScene.cpp:1621
namespace ns_BGSScene_IsScenePackageActionActive {
class TESPackage;
class BGSScene;

class BGSSceneAction
{
public:
    virtual void v0();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual void GetActionType();
    virtual void QActionCanEnd();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);   // slot 10

    uint8_t pad08[0x0c];
    uint8_t ucFlags;             // 0x14
};

template <class T>
struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
};

class BGSScene
{
public:
    bool BGSScene_IsScenePackageActionActive(TESPackage* apPackage, Actor* apActor);

    uint8_t pad00[0x90];
    SceneArray<BGSSceneAction*> ActionsA;   // 0x90
};

// addr: 0x14058e660
// src: RTTI, PC_PDB_2019 0x14058e660 (BGSScene::IsScenePackageActionActive)
bool BGSScene::BGSScene_IsScenePackageActionActive(TESPackage* apPackage, Actor* apActor)
{
    bool bActive = false;
    BGSSceneAction** pLast = 0;
    BGSSceneAction** pFirst = pLast;
    if (ActionsA.size != 0) {
        pFirst = static_cast<BGSSceneAction**>(ActionsA.data);
    }
    if (ActionsA.size != 0) {
        pLast = static_cast<BGSSceneAction**>(ActionsA.data) + ActionsA.size;
    }
    for (BGSSceneAction** ppAction = pFirst; ppAction != pLast; ++ppAction) {
        BGSSceneAction* pAction = *ppAction;
        if (pAction && (pAction->ucFlags & 1)) {
            bActive = pAction->IsPackageActive(this, apPackage, apActor);
            if (bActive) {
                break;
            }
        }
    }
    return bActive;
}
}   // namespace ns_BGSScene_IsScenePackageActionActive

// @f4 0x14058ec40  shared/tesforms/character/BGSScene.cpp:2526
namespace ns_BGSScene_Revert {
class BGSLoadFormBuffer;
struct BGSScene;
struct BGSSceneAction;

struct BGSScene
{
    uint8_t pad0[0x28];
    unsigned int m_uFlags_Flags;
    uint8_t pad2c[0x4];
    void* PhasesA_pBuffer;
    uint8_t pad38[0x8];
    unsigned int PhasesA_iSize;
    uint8_t pad44[0x4c];
    void* ActionsA_pBuffer;
    uint8_t pad98[0x8];
    unsigned int ActionsA_iSize;
    uint8_t pada4[0x14];
    unsigned int uiFlags;
    uint8_t padbc[0xc];
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
    uint8_t padd0[0xc];
    int hTargetRef_iBits;
    unsigned char bShouldNotRotateToTrack;
};

struct BGSSceneAction
{
    virtual void vf0();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual void GetActionType();
    virtual void QActionCanEnd();
    virtual void IsPackageActive();
    virtual void LoadGame();
    virtual void SaveGame();
    virtual void* Revert(void*);
};

extern "C" float fAnotherRandomSceneTimer;
extern "C" int BSUntypedPointerHandle_21_5_hNull;
extern "C" void* TESForm_Revert(void*, void*);
extern "C" void* BGSScenePhase_Revert(void*, void*);

void BGSScene_Revert(BGSScene* apThis, BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm_Revert(apThis, apLoadGameBuffer);
    unsigned int i = 0;
    apThis->m_uFlags_Flags = 0;
    (&apThis->uiFlags)[0] &= 0xffffff7f;
    apThis->iCurrentActivePhase = 0xffffffff;
    unsigned int actionIndex = 0;
    if (apThis->ActionsA_iSize > 0)
    {
        do
        {
            BGSSceneAction* action = (BGSSceneAction*)(((void**)apThis->ActionsA_pBuffer)[actionIndex]);
            action->Revert(apLoadGameBuffer);
            ++actionIndex;
        } while (actionIndex < apThis->ActionsA_iSize);
    }
    if (apThis->PhasesA_iSize > 0)
    {
        do
        {
            BGSScenePhase_Revert(((void**)apThis->PhasesA_pBuffer)[i], apLoadGameBuffer);
            ++i;
        } while (i < apThis->PhasesA_iSize);
    }
    if (((unsigned int)((uint8_t)(apThis->m_uFlags_Flags >> 5)) & 1) != 0)
    {
        fAnotherRandomSceneTimer = 0.0f;
    }
    apThis->iSpeakerID = 0xffffffff;
    apThis->hTargetRef_iBits = BSUntypedPointerHandle_21_5_hNull;
    (&apThis->bShouldNotRotateToTrack)[0] = 0;
    apThis->m_uFlags_Flags &= 0xfffffffb;
}
}   // namespace ns_BGSScene_Revert

// @f4 0x14058ed30  shared/tesforms/character/BGSScene.cpp:2550
namespace ns_BGSScene_InitLoadGame {
// BGSScene virtual slot 19: broadcast to the scene's object list.
// src: reasoned name (BGSScene method, virtual slot 19 from RTTI)

class BGSScene;

class BGSSceneAction {
public:
    virtual void slot00() = 0;
    virtual void Load() = 0;
    virtual void InitItem() = 0;
    virtual void OnDelete() = 0;
    virtual void ClearData() = 0;
    virtual void Copy() = 0;
    virtual void QIsLooping() = 0;
    virtual void QFaceHeadTrackTarget() = 0;
    virtual void GetActionType() = 0;
    virtual void QActionCanEnd() = 0;
    virtual void IsPackageActive() = 0;
    virtual void LoadGame() = 0;
    virtual void SaveGame() = 0;
    virtual void Revert() = 0;
    virtual void visit(BGSScene* scene, void* arg) = 0;
};

class SceneArg;

class BGSScene {
public:
    void broadcast(void* arg);

private:
    char reserved[0x90];
    BGSSceneAction** objects;
    char reserved2[8];
    unsigned int objectCount;
};

void BGSScene::broadcast(void* apLoadGameBuffer)
{
    for (unsigned int i = 0; i < objectCount; ++i) {
        objects[i]->visit(this, apLoadGameBuffer);
    }
}
}   // namespace ns_BGSScene_InitLoadGame

// @f4 0x14058ee80  shared/tesforms/character/BGSScene.cpp:2878
namespace ns_BGSScene_StartWalkAway {
// Advance the cursor past entries whose low flag bit is clear, stopping at the
// first flagged one or at the end of the list. src: reasoned name

struct Entry {
    uint64_t u00;    // 0x00
    uint64_t u08;    // 0x08
    uint8_t  flags;  // 0x10
};

struct BGSScene {
    uint64_t u00, u08, u10, u18, u20, u28;
    Entry** PhasesA_pBuffer;   // 0x30
    uint64_t u38;               // 0x38
    uint32_t PhasesA_iSize;             // 0x40
    void StartWalkAway();
};

void BGSScene::StartWalkAway()
{
    uint32_t* cursor = (uint32_t*)((char*)this + 0xcc);
    uint32_t limit = PhasesA_iSize;

    if (*cursor >= limit)
        return;

    Entry** entries = PhasesA_pBuffer;
    do {
        if (entries[*cursor]->flags & 1)
            return;
        ++*cursor;
    } while (*cursor < limit);
}
}   // namespace ns_BGSScene_StartWalkAway

// @f4 0x14058eed0  shared/tesforms/character/BGSScene.cpp:1504
namespace ns_BGSScene_ResetSpeechChallengeInfos {
class BGSSceneAction
{
public:
    virtual void v0();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual uint32_t GetType();   // slot 8
};

class BGSSceneActionPlayerDialogue : public BGSSceneAction
{
public:
    void ResetSpeechChallengeInfo();
};

template <class T>
struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* begin() { return size ? data : 0; }
    T* end() { return size ? data + size : 0; }
};

class BGSScene
{
public:
    void ResetSpeechChallengeInfos();

    uint8_t pad00[0x30];
    SceneArray<BGSScenePhase*> PhasesA;               // 0x30
    SceneArray<uint32_t> ActorsA;                     // 0x48
    SceneArray<uint32_t> ActorFlagsA;                 // 0x60
    SceneArray<uint32_t> ActorProgressionFlagsA;      // 0x78
    SceneArray<BGSSceneAction*> ActionsA;             // 0x90
};

// src: PC_PDB_2019 0x14058eed0
void BGSScene::ResetSpeechChallengeInfos()
{
    BGSSceneAction** last = 0;
    BGSSceneAction** it = 0;
    if (ActionsA.size)
        it = static_cast<BGSSceneAction**>(ActionsA.data);
    if (ActionsA.size)
        last = static_cast<BGSSceneAction**>(ActionsA.data) + ActionsA.size;
    for (; it != last; ++it)
    {
        BGSSceneAction* action = *it;
        if (action->GetType() == 3)
            static_cast<BGSSceneActionPlayerDialogue*>(action)->ResetSpeechChallengeInfo();
    }
}
}   // namespace ns_BGSScene_ResetSpeechChallengeInfos

// @f4 0x14058ef40  shared/tesforms/character/BGSScene.cpp:1496
namespace ns_BGSScene_ResetAllSceneActions {
// src: PC_PDB_2019 (BGSSceneAction, reduced: Reset(void*) is virtual slot 13)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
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
    virtual void Reset(void* apData);
};

// src: PC_PDB_2019 (BSTArray<BGSSceneAction*,BSTArrayHeapAllocator>)
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
    BGSSceneAction** begin() { BGSSceneAction** p = 0; if (size) p = (BGSSceneAction**)data; return p; }
    BGSSceneAction** end() { BGSSceneAction** p = 0; if (size) p = (BGSSceneAction**)data + size; return p; }
};

// src: PC_PDB_2019 (BGSScene, reduced)
class BGSScene
{
public:
    void ResetAllSceneActions();

    char unk00[0x90];
    BGSSceneActionPtrArray ActionsA;  // 90
};

// src: PC_PDB_2019 0x14058ef40
void BGSScene::ResetAllSceneActions()
{
    for (BGSSceneAction** it = ActionsA.begin(), **last = ActionsA.end(); it != last; ++it)
    {
        if (*it)
            (*it)->Reset(0);
    }
}
}   // namespace ns_BGSScene_ResetAllSceneActions

// @f4 0x14058efa0  shared/tesforms/character/BGSScene.cpp:1513
namespace ns_BGSScene_CompleteAllActions {
class BGSSceneAction
{
public:
    virtual void v0();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual bool IsComplete();   // slot 6

    uint8_t pad08[6];
    uint16_t usPhase;            // 0x0e
    uint8_t pad10[4];
    uint8_t ucFlags;             // 0x14
};

template <class T>
struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        T* p;
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(T* o) const { return p != o; }
    };
    iterator begin() { iterator r; r.p = 0; if (size) r.p = static_cast<T*>(data); return r; }
    T* end() { T* r = 0; if (size) r = static_cast<T*>(data) + size; return r; }
};

class BGSScenePhase;
class BGSScene
{
public:
    void BGSScene_CompleteAllActions(uint32_t auiPhase);   // CompleteAllActions

    uint8_t pad00[0x30];
    SceneArray<BGSScenePhase*> PhasesA;               // 0x30
    SceneArray<uint32_t> ActorsA;                     // 0x48
    SceneArray<uint32_t> ActorFlagsA;                 // 0x60
    SceneArray<uint32_t> ActorProgressionFlagsA;      // 0x78
    SceneArray<BGSSceneAction*> ActionsA;             // 0x90
    uint8_t pad_a8[0xcc - 0xa8];
    uint32_t iCurrentActivePhase;                     // 0xcc
};

// addr: 0x14058efa0
// src: reasoned from PC_PDB_2019 0x14058efa0 (BGSScene::CompleteAllActions)
void BGSScene::BGSScene_CompleteAllActions(uint32_t auiPhase)
{
    SceneArray<BGSSceneAction*>::iterator it = ActionsA.begin();
    BGSSceneAction** last = ActionsA.end();
    for (; it != last; ++it)
    {
        BGSSceneAction* action = *it;
        if (action && action->usPhase < auiPhase)
        {
            if (!action->IsComplete())
                action->ucFlags |= 2;
            action->ucFlags &= ~1;
        }
    }
    iCurrentActivePhase = 0xFFFFFFFF;
}
}   // namespace ns_BGSScene_CompleteAllActions

// @f4 0x14058f050  shared/tesforms/character/BGSScene.cpp:2573
namespace ns_BGSScene_EndAllSceneDialogue {
// addr: 0x14058f050
// src: public symbol name, PC_PDB_2019 0x14058f050

class BGSScene;


class LocalTESForm {
public:
    virtual ~LocalTESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    uint8_t unk08[0x18];
};

class TESObjectREFR : public LocalTESForm, public BSHandleRefObject {
public:
    virtual BGSScene* GetCurrentScene() const;
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void SetCurrentScene(BGSScene* apScene);
};

// Receives a strong reference to the object a handle names; the caller releases it.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* get() const { return m_pObject; }

    T* m_pObject;
};

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESQuest {
public:
    BSPointerHandle<TESObjectREFR> TESQuest_GetAliasedRef(uint32_t auiAliasID) const;  // GetAliasedRef
};

template <class T>
struct SimpleArray {
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPadding;
    uint32_t uiSize;
};

namespace RadioManager {
void StopSceneSounds(uint32_t auiSceneID);
}

class BGSScene;
const SimpleArray<uint32_t>* BGSScene_GetActors(BGSScene* apScene);  // BGSScene::GetActors
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arSmartPointerOut);  // GetSmartPointer

// Returns the referenced object with one strong reference held for the caller, or null.
inline TESObjectREFR* AcquireReference(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spObject;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, spObject);
    return spObject.get();
}

class BGSScene {
public:
    virtual ~BGSScene();
    void BGSScene_EndAllSceneDialogue();  // EndAllSceneDialogue

    const SimpleArray<uint32_t>& GetActors()
    {
        return pTemplateScene ? *BGSScene_GetActors(pTemplateScene) : ActorsA;
    }

    uint8_t unk08[0x0c];
    uint32_t iFormID;
    uint8_t unk18[0x10];
    uint32_t m_uFlags;
    uint8_t unk2C[0x1c];
    SimpleArray<uint32_t> ActorsA;
    uint8_t unk60[0x48];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
};

void BGSScene::BGSScene_EndAllSceneDialogue()
{
    if (m_uFlags & 1) {
        const SimpleArray<uint32_t>& actors = GetActors();
        for (uint32_t i = 0; i < actors.uiSize; ++i) {
            const uint32_t* p = actors.pData;
            TESObjectREFR* pActor = AcquireReference(pParentQuest->TESQuest_GetAliasedRef(p[i]));
            if (pActor) {
                if (pActor->GetCurrentScene() == this)
                    pActor->SetCurrentScene(0);
                pActor->DecRefCount();
            }
        }
        RadioManager::StopSceneSounds(iFormID);
    }
}
}   // namespace ns_BGSScene_EndAllSceneDialogue

// @f4 0x14058f140  shared/tesforms/character/BGSScene.cpp:2938
namespace ns_BGSScene_SetSoundForRadioAction {
// addr: 0x14058f140
// src: reasoned; PC_PDB_2019 0x14058f140

struct BGSSoundDescriptorForm;

struct ObjectRefHandle {
    uint32_t iBits;
    bool operator==(const ObjectRefHandle& rhs) const { return iBits == rhs.iBits; }
};

struct TESObjectREFR {
    // TESObjectREFR::GetHandle
    ObjectRefHandle TESObjectREFR_GetHandle();
};

struct TESQuest {
    // TESQuest::GetAliasedRef
    ObjectRefHandle TESQuest_GetAliasedRef(uint32_t aiAliasID) const;
};

struct BGSSceneAction {
    virtual void v0();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual uint32_t GetType();

    uint32_t uiAliasID;                         // 0x08
    uint8_t pad0c[8];
    uint8_t ucFlags;                            // 0x14
    uint8_t pad15[0x2b];
    BGSSoundDescriptorForm* pSound;   // 0x40
    uint8_t pad48[4];
    uint32_t uiSoundID;                         // 0x4c
};

struct ActionIter {
    BGSSceneAction** p;
    ActionIter(BGSSceneAction** a) : p(a) {}
    BGSSceneAction* operator*() const { return *p; }
    ActionIter& operator++() { ++p; return *this; }
    bool operator!=(const ActionIter& o) const { return p != o.p; }
};

struct ActionArray {
    BGSSceneAction** pData;           // 0x00
    uint32_t uiCapacity;                        // 0x08
    uint8_t pad0c[4];
    uint32_t uiSize;                            // 0x10

    ActionIter begin() { BGSSceneAction** p = 0; if (uiSize) p = pData; return ActionIter(p); }
    ActionIter end() { BGSSceneAction** p = 0; if (uiSize) p = pData + uiSize; return ActionIter(p); }
};

struct BGSScene {
    uint8_t pad00[0x90];
    ActionArray Actions;              // 0x90
    TESQuest* pParentQuest;           // 0xa8

    void BGSScene_SetSoundForRadioAction(TESObjectREFR* apRef, BGSSoundDescriptorForm* apSound, uint32_t aiID);
};

struct SetSoundFunctor {
    BGSScene* pScene;
    TESObjectREFR* pRef;
    BGSSoundDescriptorForm* pSound;
    uint32_t uiID;
    void operator()(BGSSceneAction* pAction) const
    {
        if (pAction && pAction->GetType() == 6 && (pAction->ucFlags & 1) && !(pAction->ucFlags & 2)) {
            uint32_t uiAlias = pAction->uiAliasID;
            TESQuest* pQuest = pScene->pParentQuest;
            if (pQuest->TESQuest_GetAliasedRef(uiAlias) == pRef->TESObjectREFR_GetHandle()) {
                pAction->pSound = pSound;
                pAction->uiSoundID = uiID;
            }
        }
    }
};

void BGSScene::BGSScene_SetSoundForRadioAction(TESObjectREFR* apRef, BGSSoundDescriptorForm* apSound, uint32_t aiID)
{
    SetSoundFunctor kFunctor = { this, apRef, apSound, aiID };
    ActionIter it = Actions.begin();
    ActionIter itEnd = Actions.end();
    for (; it != itEnd; ++it) {
        kFunctor(*it);
    }
}
}   // namespace ns_BGSScene_SetSoundForRadioAction

// @f4 0x14058f240  shared/tesforms/character/BGSScene.cpp:2780
namespace ns_BGSScene_GetOnlyStartSceneActionActiveInPhase {
// src: PC_PDB_2019 0x14058f240

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual bool IsDisabled() const;

    uint32_t uiActorID;
    uint16_t usIndex;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    uint16_t usPad12;
    uint32_t uiFlags;
};

class BGSSceneActionStartScene : public BGSSceneAction
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }
};

class BGSScene
{
public:
    bool GetOnlyStartSceneActionActiveInPhase(BGSSceneActionStartScene* apAction);

    uint8_t aucFormData[0x90];
    BSTArray<BGSSceneAction*> ActionsA;
};

bool BGSScene::GetOnlyStartSceneActionActiveInPhase(BGSSceneActionStartScene* apAction)
{
    bool bOnlyAction = true;
    for (BGSSceneAction* action : ActionsA)
    {
        if (action && action != apAction && !action->IsDisabled() && !(action->uiFlags & 2))
        {
            if (apAction->usStartPhase == action->usStartPhase)
                bOnlyAction = false;
        }
    }
    return bOnlyAction;
}
}   // namespace ns_BGSScene_GetOnlyStartSceneActionActiveInPhase

// @f4 0x14058f530  shared/tesforms/character/BGSScene.cpp:2915
namespace ns_BGSScene_CalcClosestActorDistSq {
// The largest float, kept as a named constant.
extern const float real_7f7fffff;

// An array of 32-bit handles, laid out as the engine's dynamic array.
struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    // The address of an element, or null when the array is empty.
    uint32_t* Iterator(uint32_t index, uint32_t available) const
    {
        uint32_t* iterator = 0;
        if (available) {
            iterator = static_cast<uint32_t*>(data) + index;
        }
        return iterator;
    }
};

struct BGSScene;
HandleArray* BGSScene_GetActors(BGSScene* parent);

struct BGSScene {
    float BGSScene_CalcClosestActorDistSq();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t PhasesA_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    HandleArray ActorsA;
    uint64_t ActorFlagsA_pBuffer;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t ActorProgressionFlagsA_pBuffer;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t ActionsA_pBuffer;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t pParentQuest;
    BGSScene* pTemplateScene;
};

// Keeps the smallest value seen while visiting handles.
struct MinimumVisitor {
    MinimumVisitor(BGSScene* entrySet, float& result, float initialMinimum)
    {
        minimum = &result;
        result = initialMinimum;
        owner = entrySet;
    }

    uint32_t BGSScene_lambda_ed088ae5_operator_call(uint32_t handle);

    BGSScene* owner;
    float* minimum;
};

// Walks the handles of the set (its parent's, when it has a parent) and returns the smallest value the visitor
// finds, or the largest float when there are none. The walk stops early when the visitor asks for it.
float BGSScene::BGSScene_CalcClosestActorDistSq()
{
    const float initialMinimum = real_7f7fffff;
    float closestActorDistSq;
    MinimumVisitor visitor(this, closestActorDistSq, initialMinimum);
    HandleArray* array = pTemplateScene ? BGSScene_GetActors(pTemplateScene) : &ActorsA;
    const uint32_t count = array->size;
    uint32_t* handle = array->Iterator(0, count);
    uint32_t* last = array->Iterator(count, count);
    if (handle != last) {
        do {
            if (visitor.BGSScene_lambda_ed088ae5_operator_call(*handle) != 1) {
                break;
            }
            ++handle;
        } while (handle != last);
        return closestActorDistSq;
    }
    return initialMinimum;
}
}   // namespace ns_BGSScene_CalcClosestActorDistSq

// @f4 0x14058f5e0  shared/tesforms/character/BGSScene.cpp:2591
namespace ns_BGSScene_GetReferencesSceneID {
// addr: 0x14058f5e0
// src: public symbol name, PC_PDB_2019 0x14058f5e0
// BGSScene::GetReferencesSceneID looks a reference up in the scene's actor list and returns the
// alias it is registered under, or an invalid id when the reference does not belong to it.


struct ObjectRefHandle
{
    uint32_t value;
};

struct NiPointer;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& handle, NiPointer& out) throw();   // GetSmartPointer

struct NiPointer
{
    TESObjectREFR* m_pObject;
    NiPointer(const ObjectRefHandle& arHandle) throw() : m_pObject(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, *this); }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    operator TESObjectREFR*() const throw() { return m_pObject; }
};

struct TESQuest
{
    ObjectRefHandle TESQuest_GetAliasedRef(uint32_t uiAliasID) const throw();   // GetAliasedRef
};

struct ActorArray
{
    uint32_t* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t& operator[](uint32_t index) const throw() { return data[index]; }
};

struct BGSScene;
ActorArray* BGSScene_GetActors(BGSScene* apScene) throw();

struct BGSScene
{
    char pad_0000[0x48];
    ActorArray ActorsA;            // 0x48
    char pad_0060[0x48];
    TESQuest* pParentQuest;       // 0xa8
    BGSScene* pTemplateScene;     // 0xb0

    uint32_t BGSScene_GetReferencesSceneID(const TESObjectREFR* apRef);
};

uint32_t BGSScene::BGSScene_GetReferencesSceneID(const TESObjectREFR* apRef)
{
    ActorArray* pActors = pTemplateScene ? BGSScene_GetActors(pTemplateScene) : &ActorsA;

    uint32_t result = 0xFFFFFFFF;
    for (uint32_t i = 0; i < pActors->size; i++)
    {
        const uint32_t* pIDs = pActors->data;
        NiPointer spref(pParentQuest->TESQuest_GetAliasedRef(pIDs[i]));
        if (spref == apRef)
        {
            result = (*pActors)[i];
            break;
        }
    }
    return result;
}
}   // namespace ns_BGSScene_GetReferencesSceneID

// @f4 0x14058f6f0  shared/tesforms/character/BGSScene.cpp:2222
namespace ns_BGSScene_DisplayPlayerSpeechChallenge {
class BGSScene;

class BGSScenePhase {
public:
    bool CheckStartConditions(BGSScene* apScene) const;
};

class BGSSceneAction {
public:
    virtual void vf00();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual uint32_t GetType();

    bool GetInPhaseRange(uint32_t auiPhase);

    bool HasFlag25() const { return ((uiActionFlags >> 25) & 1) != 0; }
    bool IsActive() const { return (ucStateFlags & 1) != 0; }
    bool IsComplete() const { return (ucStateFlags & 2) != 0; }

    uint64_t unk08;
    uint32_t uiActionFlags;
    uint8_t ucStateFlags;
    uint8_t pad15[3];
};

class BGSSceneActionPlayerDialogue : public BGSSceneAction {
public:
    void DisplaySpeechChallenge(BGSScene* apScene);

    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;
    void* pSpeechChallengeData;
};

template <class T>
struct SimpleBSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    struct iterator {
        T* p;
        iterator(T* ptr) : p(ptr) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        iterator& operator++() { ++p; return *this; }
        T& operator*() const { return *p; }
    };

    iterator begin() {
        T* p = 0;
        if (base.size)
            p = static_cast<T*>(alloc.data);
        return iterator(p);
    }

    iterator end() {
        T* p = 0;
        if (base.size)
            p = static_cast<T*>(alloc.data) + base.size;
        return iterator(p);
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(alloc.data)[index];
    }

    uint32_t size() const { return base.size; }
};

class BGSScene {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t m_uFlags;
    uint32_t pad2C;
    SimpleBSTArray<BGSScenePhase*> PhasesA;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88;
    SimpleBSTArray<BGSSceneAction*> ActionsA;
    uint64_t pParentQuest;
    uint64_t pTemplateScene;
    uint32_t uiFlags;
    uint32_t padBC;
    uint64_t RepeatConditions;
    uint32_t iSpeakerID;
    uint32_t iCurrentActivePhase;

    bool HasFlag10() const { return ((uiFlags >> 10) & 1) != 0; }
    bool DisplayPlayerSpeechChallenge();
};

// src: PC_PDB_2019 0x14058f6f0
bool BGSScene::DisplayPlayerSpeechChallenge()
{
        bool bDisplayed = false;
    uint32_t uiPhase = iCurrentActivePhase;
    for (BGSSceneAction* pAction : ActionsA)
    {
        if (pAction && pAction->GetType() == 3)
        {
            bool bFound = false;
            while (!bFound && uiPhase < PhasesA.size())
            {
                BGSScenePhase* pPhase = PhasesA[uiPhase];
                if (pPhase)
                {
                    if (pPhase->CheckStartConditions(this))
                        bFound = true;
                    else
                        ++uiPhase;
                }
            }

            BGSSceneActionPlayerDialogue* pDialogue = static_cast<BGSSceneActionPlayerDialogue*>(pAction);
            if ((pDialogue->IsActive() && !pDialogue->IsComplete()
                    && (!pDialogue->HasFlag25() || pDialogue->pSpeechChallengeData == 0))
                || (HasFlag10() && pDialogue->GetInPhaseRange(uiPhase)
                    && !pDialogue->IsActive() && !pDialogue->IsComplete()))
            {
                pDialogue->DisplaySpeechChallenge(this);
                bDisplayed = true;
                break;
            }
        }
    }

    return bDisplayed;
}
}   // namespace ns_BGSScene_DisplayPlayerSpeechChallenge

// @f4 0x14058f810  shared/tesforms/character/BGSScene.cpp:2147
namespace ns_BGSScene_SaveGameStaticData {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" uint8_t bRandomscenerunning;
extern "C" float fAnotherRandomSceneTimer;

struct BGSSaveGameBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void BGSScene_SaveGameStaticData(BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t edi = apSaveGameBuffer->iBufferPosition + 1;
    uint8_t sil = bRandomscenerunning;
    if (edi > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, edi);
    }
    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = sil;
    apSaveGameBuffer->iBufferPosition = edi;
    edi += 4;
    float xmm6 = fAnotherRandomSceneTimer;
    if (edi > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, edi);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = xmm6;
    apSaveGameBuffer->iBufferPosition = edi;
}
}   // namespace ns_BGSScene_SaveGameStaticData

// @f4 0x14058f8a0  shared/tesforms/character/BGSScene.cpp:2155

class BGSLoadGameBuffer;
extern unsigned char bRandomscenerunning[];
extern unsigned char fAnotherRandomSceneTimer[];
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);

void BGSScene::LoadGameStaticData(BGSLoadGameBuffer* apArg1)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, bRandomscenerunning, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apArg1, fAnotherRandomSceneTimer, 4, 4);
}


// @f4 0x14058f8f0  shared/tesforms/character/BGSScene.cpp:2163
namespace ns_BGSScene_RevertStaticData {
extern uint8_t bRandomscenerunning;
extern float fAnotherRandomSceneTimer;

void BGSScene_RevertStaticData()
{
    bRandomscenerunning = 0;
    fAnotherRandomSceneTimer = 0.0f;
}
}   // namespace ns_BGSScene_RevertStaticData

// @f4 0x14058f910  shared/tesforms/character/BGSScene.cpp:1795
namespace ns_BGSScene_SetInputActionsScene {
// src: RTTI for class names, with reasoned names for the partial action layout.
class BGSScene;
class BGSScenePhase;
class TESFile;
class TESQuest;
class TESConditionItem;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESTopic;

enum SCENE_ACTION_TYPE
{
    kPlayerDialogue = 3
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile*);
    virtual void InitItem(BGSScene*);
    virtual void Copy(BGSSceneAction*);
    virtual void StartAction(BGSScene*);
    virtual void EndAction(BGSScene*);
    virtual void UpdateAction(BGSScene*);
    virtual void ResetActionData(BGSScene*);
    virtual SCENE_ACTION_TYPE GetType() const;
    virtual void LoadGame(BGSScene*, BGSLoadFormBuffer*);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void InitLoadGame(BGSScene*, BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual float GetActionPercentDone(const BGSScene*);
    virtual bool QFaceHeadTrackTarget(const BGSScene*) const;
    virtual bool IsActionComplete() const;
    virtual void SetInputActionScene();

    bool GetInPhaseRange(unsigned int phase);

    enum Status
    {
        kRunning = 1,
        kComplete = 2
    };

    uint32_t actorID;
    uint32_t actionID;
    uint32_t actionFlags;
    uint8_t status;
    uint32_t startPhase;
    uint32_t endPhase;

    enum FlagShift
    {
        kUsesResponseSceneShift = 25
    };
};

// src: RTTI and reasoned names for dialogue state.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class Iterator
    {
    public:
        explicit Iterator(T* item) : item(item) {}
        T& operator*() const { return *item; }
        Iterator& operator++()
        {
            ++item;
            return *this;
        }
        bool operator==(T* other) const { return item == other; }
        bool operator!=(T* other) const { return item != other; }

    private:
        T* item;
    };

    Iterator begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(data);
        return Iterator(first);
    }

    T* end()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data) + size;
    }
};

class BGSSceneActionConversationBase : public BGSSceneAction
{
    BSTArray<uint32_t> headTrackActors;
    BSTArray<TESTopic*> dialogueTopics;
    BSTArray<uint32_t> dialogueActors;
};

class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    TESTopic* positiveResponse;
    TESTopic* negativeResponse;
    TESTopic* neutralResponse;
    TESTopic* questionResponse;
    TESTopic* failureResponse;
    TESTopic* successResponse;
    BGSScene* responseScene;
};


// src: PC_PDB_2019 0x14058f910
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    void SetInputActionsScene();

private:
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
};

// src: PC_PDB_2019 0x14058f910
void BGSScene::SetInputActionsScene()
{
    BGSSceneAction* pendingAction = nullptr;
    uintptr_t activeAction = 0;
    auto current = ActionsA.begin();
    const auto end = ActionsA.end();
    if (current == end)
        return;

    do
    {
        BGSSceneAction* action = *current;
        if (action->GetType() == kPlayerDialogue)
        {
            const uint8_t status = action->status;
            if ((status & BGSSceneAction::kRunning) && !(status & BGSSceneAction::kComplete))
            {
                BGSSceneActionPlayerDialogue* dialogue = static_cast<BGSSceneActionPlayerDialogue*>(action);
                // Q14: Test the flag in the shifted byte.
                const uint8_t responseFlags = static_cast<uint8_t>(dialogue->actionFlags >> BGSSceneAction::kUsesResponseSceneShift);
                if (!(responseFlags & 1) || !dialogue->responseScene)
                {
                    activeAction = reinterpret_cast<uintptr_t>(action);
                    break;
                }
            }

            if (action->GetInPhaseRange(iCurrentActivePhase + 1) && !(action->status & BGSSceneAction::kRunning))
                pendingAction = action;
        }
        else if (action->status & BGSSceneAction::kRunning)
        {
            action->SetInputActionScene();
        }
    } while (++current != end);

    // Q14: The integer test preserves the null check on the selected action.
    if (activeAction > 0)
        reinterpret_cast<BGSSceneAction*>(activeAction)->SetInputActionScene();
    else if (pendingAction)
        pendingAction->SetInputActionScene();
}
}   // namespace ns_BGSScene_SetInputActionsScene

// @f4 0x14058fa10  shared/tesforms/character/BGSScene.cpp:1523
namespace ns_BGSScene_RestartAllCurrentPhaseActions {
class BGSScene;
class BGSScenePhase;
class TESFile;
class TESQuest;

// src: reasoned scene action layout and virtual dispatch names
class BGSSceneAction
{
public:
    enum ActionType
    {
        kDialogue = 0,
        kPlayerDialogue = 3,
        kNPCResponseDialogue = 5
    };

    enum StateFlag
    {
        kRunning = 1,
        kComplete = 2
    };

    virtual ~BGSSceneAction();
    virtual void Unidentified1();
    virtual void Unidentified2();
    virtual void Unidentified3();
    virtual void Unidentified4();
    virtual void Unidentified5();
    virtual void Unidentified6();
    virtual void Unidentified7();
    virtual ActionType GetType() const;
    virtual void Unidentified9();
    virtual void Unidentified10();
    virtual void Unidentified11();
    virtual void Unidentified12();
    virtual void Unidentified13();
    virtual void Unidentified14();
    virtual void Unidentified15();
    virtual void Unidentified16();
    virtual void Unidentified17();
    virtual void StartAction(BGSScene* scene);

    uint32_t actorID;
    uint32_t startPhase;
    uint32_t endPhase;
    uint8_t stateFlags;
};


// src: reasoned typed iteration over the shared array bases
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class Iterator
    {
    public:
        explicit Iterator(T* position = nullptr) : position(position) {}

        T& operator*() const { return *position; }
        Iterator& operator++()
        {
            ++position;
            return *this;
        }
        bool operator!=(const T* other) const { return position != other; }

    private:
        T* position;
    };

    Iterator begin()
    {
        Iterator first;
        if (this->size != 0)
            first = Iterator(static_cast<T*>(this->data));
        return first;
    }

    const T* end()
    {
        return this->size ? static_cast<T*>(this->data) + this->size : nullptr;
    }
};

// src: PC_PDB_2019 scene member layout
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    void RestartAllCurrentPhaseActions();

private:
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<uint32_t> ActorsA;
    BSTArray<uint32_t> ActorFlagsA;
    BSTArray<uint32_t> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
};

// src: PC_PDB_2019 0x14058fa10
void BGSScene::RestartAllCurrentPhaseActions()
{
    // Q14: Compare the iterator to the end pointer.
    auto current = ActionsA.begin();
    const auto last = ActionsA.end();
    for (; current != last; ++current)
    {
        BGSSceneAction* action = *current;
        if (!action)
            continue;
        const uint8_t stateFlags = action->stateFlags;
        if (!(stateFlags & BGSSceneAction::kRunning))
            continue;
        if (stateFlags & BGSSceneAction::kComplete)
            continue;
        if (action->GetType() == BGSSceneAction::kDialogue)
            continue;
        if (action->GetType() == BGSSceneAction::kPlayerDialogue)
            continue;
        if (action->GetType() == BGSSceneAction::kNPCResponseDialogue)
            continue;
        action->StartAction(this);
    }
}
}   // namespace ns_BGSScene_RestartAllCurrentPhaseActions

// @f4 0x14058fac0  shared/tesforms/character/BGSScene.cpp:1428
namespace ns_BGSScene_UpdateCurrentPhaseActions {
struct BGSScene;

struct Visitor
{
    BGSScene* owner;      // 0x00
    uint32_t value;             // 0x08
    bool valid;                 // 0x0c
};

int BGSScene_UpdateCurrentPhaseActionsFunctor_operator_call(Visitor* visitor, void* item);

struct ItemList
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct BGSScene
{
    char pad00[0x28];
    uint32_t m_uFlags;             // 0x28
    char pad2c[0x64];
    ItemList items;   // 0x90
    char pada8[0x24];
    uint32_t value;             // 0xcc

    void BGSScene_UpdateCurrentPhaseActions();
};

void BGSScene::BGSScene_UpdateCurrentPhaseActions()
{
    Visitor func;
    func.owner = this;
    func.value = value;
    func.valid = true;
    void** it = items.begin();
    void** last = items.end();
    for (; it != last; ++it)
    {
        if (BGSScene_UpdateCurrentPhaseActionsFunctor_operator_call(&func, *it) != 1)
            break;
    }
    if (func.valid)
        m_uFlags |= 2;
    else
        m_uFlags &= 0xfffffffd;
    m_uFlags &= 0xfffffbff;
}
}   // namespace ns_BGSScene_UpdateCurrentPhaseActions

// @f4 0x14058fca0  shared/tesforms/character/BGSScene.cpp:1478
namespace ns_BGSScene_AddorRemoveSceneOnActors {
class BGSScene;
class BGSScenePhase;
class TESQuest;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }

    template <class Visitor> void ForEach(Visitor& visitor)
    {
        for (T* first = begin(), *last = end(); first != last; ++first) {
            if (visitor(*first) != BSContainer::kContinue)
                break;
        }
    }
};

class TESObjectREFR {
public:
    BGSScene* GetCurrentScene() { return vtable->getCurrentScene(this); }
    void SetCurrentScene(BGSScene* scene) { vtable->setCurrentScene(this, scene); }

private:
    struct VTable {
        void* precedingMethods[0x2e0 / sizeof(void*)];
        BGSScene* (*getCurrentScene)(TESObjectREFR*);
        void (*setCurrentScene)(TESObjectREFR*, BGSScene*);
    };
    const VTable* vtable;
};

struct ParentedRecord;
char* ParentedRecord_GetRootBlock(ParentedRecord* scene);
extern "C" bool BGSScene_QPlayerDialogueScene(BGSScene* scene);
extern "C" TESObjectREFR* pPlayer_2;

class BGSScene {
public:
    struct AddorRemoveSceneOnActorsFunctor {
        BGSScene* scene;
        bool add;
        BSContainer::ForEachResult operator()(unsigned int actorId);
    };

protected:
    void AddorRemoveSceneOnActors(bool add);

private:
    BSTArray<unsigned int>& GetActors()
    {
        if (pTemplateScene)
            return *reinterpret_cast<BSTArray<unsigned int>*>(
                ParentedRecord_GetRootBlock(reinterpret_cast<ParentedRecord*>(pTemplateScene)));
        return ActorsA;
    }

    bool UsesPlayerDialogue() const
    {
        if (pTemplateScene)
            return BGSScene_QPlayerDialogueScene(pTemplateScene);
        return (uiFlags & (1u << 5)) != 0;
    }

    char formAndKeywordData[0x28];
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x14058fca0
void BGSScene::AddorRemoveSceneOnActors(bool abAdd)
{
    AddorRemoveSceneOnActorsFunctor func = {this, abAdd};
    GetActors().ForEach(func);

    if (UsesPlayerDialogue() || pPlayer_2->GetCurrentScene() == this) {
        if (abAdd) {
            if ((m_uFlags & 1) && pPlayer_2->GetCurrentScene() != this)
                pPlayer_2->SetCurrentScene(this);
        } else if (pPlayer_2->GetCurrentScene() == this) {
            pPlayer_2->SetCurrentScene(0);
        }
    }
}
}   // namespace ns_BGSScene_AddorRemoveSceneOnActors

// @f4 0x14058fdb0  shared/tesforms/character/BGSScene.cpp:1532
extern void BGSSceneActionPlayerDialogue_ResetSpeechChallengeInfo(void *object);
// src: reasoned — processes objects selecting virtual operation three.
uint32_t ProcessOperationThreeObject(void *context, void *object) {
  (void)context;
  typedef uint32_t (*GetOperation)(void *);
  GetOperation *methods = *static_cast<GetOperation **>(object);
  if (methods[8](object) == 3)
    BGSSceneActionPlayerDialogue_ResetSpeechChallengeInfo(object);
  return 1;
}

// @f4 0x14058ffa0  shared/tesforms/character/BGSScene.cpp:1834
namespace ns_BGSScene_RestartAllCurrentPhaseActionsFunctor_operator_call {
class BGSSceneAction {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t GetActionType() = 0;
};
class DispatchInterface_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t GetActionType() = 0;
};
class DispatchInterface_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t GetActionType() = 0;
};
class DispatchInterface_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t StartAction(uint64_t) = 0;
};

struct ObservedLayout2 {
    uint64_t field0;
    uint8_t unknown8[12];
    uint8_t field14;
};

uint32_t BGSScene_RestartAllCurrentPhaseActionsFunctor_operator_call(uint64_t arg1, const ObservedLayout2* apAction)
{
    if (!(reinterpret_cast<uintptr_t>(apAction) == 0)) {
        const uint8_t value211 = apAction->field14;
        if (!((static_cast<uint8_t>(static_cast<uint32_t>(value211)) & 1) == 0)) {
            if (!((static_cast<uint8_t>(static_cast<uint32_t>(value211)) & 2) != 0)) {
                const uint64_t value331 = apAction->field0;
                const uint64_t callResult391 = reinterpret_cast<BGSSceneAction*>(reinterpret_cast<uintptr_t>(apAction))->GetActionType();
                if (!(static_cast<uint32_t>(callResult391) == 0)) {
                    const uint64_t value461 = apAction->field0;
                    const uint64_t callResult521 = reinterpret_cast<DispatchInterface_34*>(reinterpret_cast<uintptr_t>(apAction))->GetActionType();
                    if (!(static_cast<uint32_t>(callResult521) == 3)) {
                        const uint64_t value601 = apAction->field0;
                        const uint64_t callResult661 = reinterpret_cast<DispatchInterface_42*>(reinterpret_cast<uintptr_t>(apAction))->GetActionType();
                        if (!(static_cast<uint32_t>(callResult661) == 5)) {
                            const uint64_t value741 = apAction->field0;
                            const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg1);
                            reinterpret_cast<DispatchInterface_53*>(reinterpret_cast<uintptr_t>(apAction))->StartAction(value771);
                        }
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_RestartAllCurrentPhaseActionsFunctor_operator_call

// @f4 0x140590010  shared/tesforms/character/BGSScene.cpp:1844
extern "C" {
    typedef void (*VFn)(void* self, uint32_t param_edx);
}

int32_t BGSScene_ResetAllSceneActionsFunctor_operator_call(void* param_rcx, void* param_rdx)
{
    if (param_rdx != nullptr)
    {
        void** vtable = reinterpret_cast<void**>(param_rdx);
        vtable = reinterpret_cast<void**>(*vtable);
        VFn func = reinterpret_cast<VFn>(vtable[(0x68) / 8]);
        func(param_rdx, 0);
    }

    return 1;
}

// @f4 0x140590040  shared/tesforms/character/BGSScene.cpp:1853
namespace ns_BGSScene_CompleteAllActionsFunctor_operator_call {
// The table an item is validated against.  src: reasoned name
struct TableOwner {
    char pad00[0x08];
    uint32_t count;  // +0x08
};

// A list item with a virtual validity test.  src: reasoned name
struct Item {
    void** vtable;    // +0x00
    char pad08[0x06];
    uint16_t index;   // +0x0e
    char pad10[0x04];
    uint8_t flags;    // +0x14
};

typedef bool (*ItemTest)(Item* item);

// Validates the item and clears its pending flag.  src: reasoned name
int BGSScene_CompleteAllActionsFunctor_operator_call(TableOwner* self, Item* apAction)
{
    if (apAction != NULL && apAction->index < self->count) {
        bool valid = ((ItemTest)apAction->vtable[6])(apAction);
        if (!valid)
            apAction->flags |= 2;
        apAction->flags &= (uint8_t)~1;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_CompleteAllActionsFunctor_operator_call

// @f4 0x1405908e0  shared/tesforms/character/BGSScene.cpp:1807
namespace ns_BGSScene_SetInputActionsFunctor_operator_call {
struct Owner
{
    uint8_t unk00[0xcc];
    uint32_t unkCC;
};

struct Node
{
    virtual void v00();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual int GetType();
    virtual void QActionCanEnd();
    virtual void IsPackageActive();
    virtual void LoadGame();
    virtual void SaveGame();
    virtual void Revert();
    virtual void InitLoadGame();
    virtual void ResetActionData();
    virtual void OnReject();

    uint8_t pad08[8];
    uint32_t iFlags;
    uint8_t unk14;
    uint8_t pad15[0x83];
    void* unk98;
};

struct Visitor
{
    Owner* owner;
    Node* first;
    Node* second;

    int BGSScene_SetInputActionsFunctor_operator_call(Node* node);
};

extern bool BGSSceneAction_GetInPhaseRange(Node* node, uint32_t value);

int Visitor::BGSScene_SetInputActionsFunctor_operator_call(Node* apAction)
{
    uint8_t keepGoing = 1;
    if (apAction->GetType() == 3)
    {
        if ((keepGoing & apAction->unk14) && !(apAction->unk14 & 2) &&
            (!(keepGoing & static_cast<uint8_t>(apAction->iFlags >> 25)) || !apAction->unk98))
        {
            first = apAction;
            keepGoing = 0;
        }
        else if (BGSSceneAction_GetInPhaseRange(apAction, owner->unkCC + 1) && !(apAction->unk14 & 1))
        {
            second = apAction;
        }
    }
    else if (apAction->unk14 & 1)
    {
        apAction->OnReject();
    }
    return keepGoing != 0;
}
}   // namespace ns_BGSScene_SetInputActionsFunctor_operator_call

// @f4 0x140590dd0  shared/tesforms/character/BGSScene.cpp:2689
namespace ns_BGSScene_RestartActionFunctor_operator_call {
extern "C" bool BGSSceneAction_GetInPhaseRange(void* self, uint32_t id);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Cls_b {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[4];
    uint8_t flags14;
};

extern "C" int BGSScene_RestartActionFunctor_operator_call(Cls* self, Cls_b* apAction)
{
    if (apAction != nullptr) {
        if ((apAction->flags14 & 1) != 0 || BGSSceneAction_GetInPhaseRange(apAction, self->unk0c)) {
            if (self->unk08 == apAction->unk08) {
                void* vtbl = apAction->vtable;
                void* arg = self->unk00;
                typedef void (*Fn)(void*, void*);
                Fn fn = *reinterpret_cast<Fn*>(reinterpret_cast<uint8_t*>(vtbl) + 0x90);
                fn(apAction, arg);
                apAction->flags14 &= 0xFD;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_RestartActionFunctor_operator_call

// @f4 0x140590e30  shared/tesforms/character/BGSScene.cpp:2814
namespace ns_BGSScene_AllowFaceTargetFunctor_operator_call {
class BGSScene;

namespace BSContainer {
    // src: RTTI-style name from the target's decorated symbol
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// src: decorated symbol of TESQuest::GetAliasedRef
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}

    // Looks the handle up and returns the reference it names (null if none); the caller releases it.
    template <class Ptr>
    Ptr Get() const
    {
        Ptr out;
        ResolveHandle(&handle, out);
        return out;
    }

    uint32_t handle;
};


struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR
{
public:
    void* vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct SmartPtr
{
    TESObjectREFR* ptr;

    SmartPtr() : ptr(0) {}
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);

class TESQuest {
public:
    // src: decorated symbol 0x1405dcf60
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(uint32_t aliasID) const;
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual bool QFaceHeadTrackTarget(BGSScene* scene);

    uint32_t aliasID;
    uint32_t unk0C;
    uint32_t iFlags;
    uint32_t flags;
};

class BGSScene {
public:
    void* vtable;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t PhasesA_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t ActorsA_pBuffer;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t ActorFlagsA_pBuffer;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t ActorProgressionFlagsA_pBuffer;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t ActionsA_pBuffer;
    uint64_t unk98;
    uint64_t unkA0;
    TESQuest* parentQuest;

    // Asks each action whether it lets the given reference face its target.
    class AllowFaceTargetFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* action);

        BGSScene* scene;
        TESObjectREFR* target;
        bool result;
    };
};

// src: decorated symbol 0x140590e30
BSContainer::ForEachResult BGSScene::AllowFaceTargetFunctor::operator()(BGSSceneAction* action)
{
    if (action && (action->flags & 1)) {
        TESQuest* quest = scene->parentQuest;
        TESObjectREFR* refr = quest->GetAliasedRef(action->aliasID).Get<SmartPtr>().ptr;
        if (refr == target) {
            result = action->QFaceHeadTrackTarget(scene);
        }
        if (refr) {
            refr->handleRefObject.DecRefHandle();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSScene_AllowFaceTargetFunctor_operator_call

// @f4 0x140590ef0  shared/tesforms/character/BGSScene.cpp:1632
class DispatchInterface_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

bool BGSScene_IsScenePackageActionActiveFunctor_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value171 = *reinterpret_cast<const uint8_t*>(arg2 + 0x14);
        if (!((value171 & 1) == 0)) {
            const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
            const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t callResult401 = reinterpret_cast<DispatchInterface_28*>(arg2)->Invoke(value341, value301, value261);
            *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(callResult401);
        }
    }
    const uint8_t value481 = *reinterpret_cast<const uint8_t*>(arg1 + 0x10);
    return value481 == static_cast<uint8_t>(0);
}

// @f4 0x140590ff0  shared/tesforms/character/BGSScene.cpp:2706
namespace ns_BGSScene_DisplaySpeechChallengeFunctor_operator_call {
class BGSScene;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// src: PC_PDB_2019 (class name)
class BGSScenePhase {
public:
    bool CheckStartConditions(BGSScene* apScene) const;
};

// src: PC_PDB_2019 (class and member names, layout)
class BGSSceneAction {
public:
    enum Type { kDialogue = 0, kPackage = 1, kTimer = 2, kPlayerDialogue = 3 };
    enum { kFlagBit25 = 25 };

    virtual ~BGSSceneAction();
    virtual void Load(); virtual void InitItem(); virtual void OnDelete(); virtual void ClearData(); virtual void Copy();
    virtual void QIsLooping(); virtual void QFaceHeadTrackTarget();
    virtual Type GetActionType() const;  // 40

    bool GetInPhaseRange(unsigned int auiPhase);
    bool QFlag25() const { return ((iFlags >> kFlagBit25) & 1) != 0; }

    unsigned int iActorID;         // 08
    unsigned short iStartPhase;    // 0C
    unsigned short iEndPhase;      // 0E
    unsigned int iFlags;           // 10
    bool bActive : 1;              // 14
    bool bActionComplete : 1;      // 14
    unsigned int iUniqueID : 30;   // 18
};

// src: PC_PDB_2019 (class name).  Reasoned layout: only the member this functor tests.
class BGSSceneActionPlayerDialogue : public BGSSceneAction {
public:
    void DisplaySpeechChallenge(BGSScene* apScene);

    char pad020[0x98 - 0x20];
    void* pResponseTopic;          // 98
};

template <class T>
class BSTArray {
public:
    unsigned int size() const { return uiSize; }
    T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }

    T* pData;                 // 00
    unsigned int uiCapacity;  // 08
    unsigned int uiPad0C;     // 0C
    unsigned int uiSize;      // 10
};

// src: PC_PDB_2019 (class name).  Reasoned layout: only the members this functor reads.
class BGSScene {
public:
    enum { kFlagBit10 = 10 };

    bool QFlag10() const { return ((uiFlags >> kFlagBit10) & 1) != 0; }

    char pad000[0x30];
    BSTArray<BGSScenePhase*> PhasesA;  // 30
    char pad048[0xb8 - 0x48];
    unsigned int uiFlags;              // B8

    // src: PC_PDB_2019 (struct name and layout)
    struct DisplaySpeechChallengeFunctor {
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction);

        BGSScene* pScene;      // 00
        bool bFoundtext;       // 08
        unsigned int uiPhase;  // 0C
    };
};

// src: PC_PDB_2019 0x140590ff0
BSContainer::ForEachResult BGSScene::DisplaySpeechChallengeFunctor::operator()(BGSSceneAction* apAction)
{
    if (apAction && apAction->GetActionType() == BGSSceneAction::kPlayerDialogue) {
        bool bSearching = true;
        while (bSearching) {
            if (uiPhase >= pScene->PhasesA.size())
                break;
            BGSScenePhase* pPhase = pScene->PhasesA[uiPhase];
            if (pPhase) {
                if (pPhase->CheckStartConditions(pScene))
                    bSearching = false;
                else
                    ++uiPhase;
            }
        }

        BGSSceneActionPlayerDialogue* pDialogue = static_cast<BGSSceneActionPlayerDialogue*>(apAction);
        if ((apAction->bActive && !apAction->bActionComplete && !(apAction->QFlag25() && pDialogue->pResponseTopic)) ||
            (pScene->QFlag10() && apAction->GetInPhaseRange(uiPhase) && !apAction->bActive && !apAction->bActionComplete)) {
            pDialogue->DisplaySpeechChallenge(pScene);
            bFoundtext = true;
        }
    }
    return bFoundtext ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_BGSScene_DisplaySpeechChallengeFunctor_operator_call

// @f4 0x1405910c0  shared/tesforms/character/BGSScene.cpp:2749
namespace ns_BGSScene_StartSceneActionsOnEarlyExit_operator_call {
class BGSSceneAction {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t GetActionType() = 0;
};
class BGSSceneActionStartScene {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t StartAction(uint64_t) = 0;
};

uint32_t BGSScene_StartSceneActionsOnEarlyExit_operator_call(uint64_t arg1, uint64_t apAction)
{
    if (apAction == 0) {
        return BSContainer::Continue;
    }
    const uint64_t callResult1 = reinterpret_cast<BGSSceneAction*>(apAction)->GetActionType();
    if (static_cast<uint32_t>(callResult1) != 4) {
        return BSContainer::Continue;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(apAction + 0x14);
    if ((static_cast<uint8_t>(static_cast<uint32_t>(value3)) & 1) != 0) {
        return BSContainer::Continue;
    }
    if ((static_cast<uint8_t>(static_cast<uint32_t>(value3)) & 2) != 0) {
        return BSContainer::Continue;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(apAction + 0x10);
    if ((static_cast<uint8_t>((value4 >> 12)) & 1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<BGSSceneActionStartScene*>(apAction)->StartAction(value6);
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_StartSceneActionsOnEarlyExit_operator_call

// @f4 0x140591120  shared/tesforms/character/BGSScene.cpp:2764
namespace ns_BGSScene_SetSoundForRadioActionFunctor_operator_call {
struct Result
{
    uint32_t value;
};

struct Source
{
    char pad00[0xa8];
    void* source;           // 0xa8
};

class Item
{
public:
    virtual void Slot0();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual int GetKind();      // 0x40

    uint32_t id;                // 0x08
    char pad0c[8];
    uint8_t flags;              // 0x14
    char pad15[0x40 - 0x15];
    uint64_t position;          // 0x40
    char pad48[4];
    uint32_t extra;             // 0x4c
};

struct Closure
{
    void* key;                  // 0x00
    Source* owner;    // 0x08
    uint64_t position;          // 0x10
    uint32_t extra;             // 0x18

    int BGSScene_SetSoundForRadioActionFunctor_operator_call(Item* item);
};

Result* TESObjectREFR_GetHandle(void* key, Result* tmp);
Result* TESQuest_GetAliasedRef(void* source, Result* out, int index);

int Closure::BGSScene_SetSoundForRadioActionFunctor_operator_call(Item* item)
{
    if (item && item->GetKind() == 6 && (item->flags & 1) && !(item->flags & 2))
    {
        Result tmp1;
        Result tmp2;
        int id = item->id;
        void* source = owner->source;
        Result* a = TESObjectREFR_GetHandle(key, &tmp1);
        Result* b = TESQuest_GetAliasedRef(source, &tmp2, id);
        if (b->value == a->value)
        {
            item->position = position;
            item->extra = extra;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_SetSoundForRadioActionFunctor_operator_call

// @f4 0x1405913e0  shared/tesforms/character/BGSScene.cpp:2789
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t BGSScene_GetOnlyStartSceneActionActiveInPhaseFunctor_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(arg2 == value1)) {
            const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface_21*>(arg2)->Invoke();
            if (!(static_cast<uint8_t>(callResult1) != 0)) {
                const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x14);
                if (!((value4 & 2) != 0)) {
                    const uint16_t value5 = *reinterpret_cast<const uint16_t*>(arg2 + 0xe);
                    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(value6 + 0xe);
                    if (!(value7 != static_cast<uint16_t>(static_cast<uint32_t>(value5)))) {
                        *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 0;
                        return 1;
                    }
                    return 1;
                }
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}

// @f4 0x1405914a0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSScene_lambda_df2cd6fd_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1405914d0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSScene_lambda_df2cd6fd_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140591510  game/ai/AIProcess.h:1380
namespace ns_BGSScene_lambda_eb651fb8_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSScene_lambda_eb651fb8_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_lambda_eb651fb8_operator_call

// @f4 0x140591540  game/ai/AIProcess.h:1395
namespace ns_BGSScene_lambda_bd6029a0_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSScene_lambda_bd6029a0_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_lambda_bd6029a0_operator_call

// @f4 0x140591560  shared/tesforms/character/BGSScene.cpp:1714
namespace ns_CalculateActorScenePackageFunctor_operator_call {
struct ObjectReference;
struct ReferenceRegistry;
struct BGSSceneActionPackage;

struct ReferenceEntryDispatch
{
    void* baseMethods[8];
    uint32_t (*GetKind)(BGSSceneActionPackage* entry);
};

struct BGSSceneActionPackage
{
    const ReferenceEntryDispatch* dispatch;
    uint32_t iActorID;
    uint32_t state;
    uint32_t iFlags;
    uint32_t flags;
};

struct BGSScene
{
    uint8_t ownerState[0xa8];
    ReferenceRegistry* pParentQuest;
};

void TESQuest_GetAliasedRef(ReferenceRegistry* registry, uint32_t* handle, uint32_t formId);
const uint32_t* TESObjectREFR_GetHandle(ObjectReference* reference, uint32_t* handle);
void BGSSceneActionPackage_CalculateCurrentScenePackage(BGSSceneActionPackage* entry, BGSScene* owner, ObjectReference* reference);

struct ReferenceVisitor
{
    BGSScene* owner;
    ObjectReference* reference;

    uint32_t CalculateActorScenePackageFunctor_operator_call(BGSSceneActionPackage* entry);
};

uint32_t ReferenceVisitor::CalculateActorScenePackageFunctor_operator_call(BGSSceneActionPackage* entry)
{
    if (entry && (entry->flags & 1))
    {
        uint32_t entryHandle;
        TESQuest_GetAliasedRef(owner->pParentQuest, &entryHandle, entry->iActorID);

        uint32_t referenceHandle;
        if (entryHandle == *TESObjectREFR_GetHandle(reference, &referenceHandle) &&
            entry->dispatch->GetKind(entry) == 1)
        {
            BGSSceneActionPackage_CalculateCurrentScenePackage(entry, owner, reference);
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CalculateActorScenePackageFunctor_operator_call

// @f4 0x1405917f0  shared/tesforms/character/BGSScene.cpp:746
namespace ns_BGSScene_lambda_d9ad01da_operator_call {
extern "C" void* BGSSceneAction_CreateAction(uint32_t id);
extern "C" void BGSScene_AddAction(void* a, void* b);

struct Cls {
    uint32_t* unk00;
    void* unk08;
    uint16_t* unk10;
};

struct Sub {
    void** vtbl;
    uint8_t unk08[4];
    uint16_t unk0c;
    uint16_t unk0e;
};

extern "C" int BGSScene_lambda_d9ad01da_operator_call(Cls* self, Sub* apAction)
{
    uint32_t id = *self->unk00;
    if (apAction->unk0c > id) {
        return BSContainer::Continue;
    }
    if (id > apAction->unk0e) {
        return BSContainer::Continue;
    }
    void** vtbl = *reinterpret_cast<void***>(apAction);
    uint32_t v = reinterpret_cast<uint32_t(*)(void*)>(vtbl[8])(apAction);
    void* res = BGSSceneAction_CreateAction(v);
    void** vtbl2 = *reinterpret_cast<void***>(res);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[5])(res, apAction);
    BGSScene_AddAction(self->unk08, res);
    uint16_t* p = self->unk10;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(res) + 0xc) = *p;
    uint16_t* p2 = self->unk10;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(res) + 0xe) = *p2;
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_lambda_d9ad01da_operator_call

// @f4 0x1405918a0  shared/tesforms/character/BGSScene.cpp:782
// Applies the change to the object.  src: reasoned name
extern "C" void BGSScene_RemovePhase(void* aObject, void* aValue);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;     // 0x00
    void** m_pp8;   // 0x08
};

// The object being changed.  src: reasoned name
struct Object
{
    char pad000[0xb0];
    void* m_pB0;  // 0xB0
};

// Applies the owner's value when the object belongs to the owner.
// src: reasoned name
int BGSScene_lambda_639945cf_operator_call(Self* self, Object* obj)
{
    if (obj->m_pB0 == self->m_p0)
        BGSScene_RemovePhase(obj, *self->m_pp8);

    return 1;
}

// @f4 0x1405918e0  shared/tesforms/character/BGSScene.cpp:988
namespace ns_CompareActionID {
struct TargetStruct
{
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" bool CompareActionID(TargetStruct* paction, uint32_t auiID)
{
    if (paction != nullptr)
    {
        if ((paction->unk18 & 0x3FFFFFFF) == auiID)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CompareActionID

// @f4 0x140591bd0  shared/tesforms/character/BGSScene.cpp:2918
namespace ns_BGSScene_lambda_ed088ae5_operator_call {
// The player reference skipped by the distance pass.  src: PDB 1.10.155
extern "C" void* TESObjectREFR_pPlayerRefr;

// The player reference used as the distance target.  src: PDB 1.10.155
extern "C" void* pPlayer_2;

struct SmartPointer
{
    void* m_pObject;
};

struct RefVtable
{
    void* m_pSlots[0x2E0 / 8];
    void* (*m_pGetCurrentScene)(void* self);  // src: PDB 1.10.155
    void* m_pBetween[0x178 / 8];
    void* (*m_pGet3D)(void* self);  // src: PDB 1.10.155
};

struct RefBlock;

struct RefBlockVtable
{
    void* m_pUnused;
    void (*m_pDeleteThis)(RefBlock* self);  // src: PDB 1.10.155
};

struct RefBlock
{
    RefBlockVtable* m_pVtable;
    volatile long m_iRefCount;
};

unsigned int* TESQuest_GetAliasedRef(void* quest, unsigned int* handle, unsigned int aliasId);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned int* handle, SmartPointer* out);
float TESObjectREFR_GetDistanceSqFromReference(void* self, void* other, bool checkScene, bool checkActor, bool check3D);

struct ClosestActorFunctor
{
    void* m_pScene;
    float* m_pMinDistanceSq;
};

int BGSScene_lambda_ed088ae5_operator_call(ClosestActorFunctor* self, unsigned int aliasId)
{
    if (aliasId != 0xFFFFFFFFu)
    {
        void* quest = *(void**)((char*)self->m_pScene + 0xA8);
        unsigned int aliasedHandle;
        unsigned int* aliasedRef = TESQuest_GetAliasedRef(quest, &aliasedHandle, aliasId);
        SmartPointer spref = { nullptr };
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aliasedRef, &spref);
        void* target = spref.m_pObject;
        if (target != nullptr)
        {
            if (target != TESObjectREFR_pPlayerRefr)
            {
                if ((*(RefVtable**)target)->m_pGetCurrentScene(target) == self->m_pScene)
                {
                    if ((*(RefVtable**)target)->m_pGet3D(target) != nullptr)
                    {
                        float limit = *self->m_pMinDistanceSq;
                        float distance = TESObjectREFR_GetDistanceSqFromReference(target, pPlayer_2, false, false, true);
                        if (distance >= limit)
                            distance = limit;
                        *self->m_pMinDistanceSq = distance;
                    }
                }
            }
            RefBlock* ref = reinterpret_cast<RefBlock*>(reinterpret_cast<char*>(target) + 0x20);
            if ((_InterlockedDecrement(&ref->m_iRefCount) & 0x3FF) == 0)
                ref->m_pVtable->m_pDeleteThis(ref);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_lambda_ed088ae5_operator_call

// @f4 0x140591ce0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSScene_lambda_ce159524_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSScene_lambda_ce159524_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSScene_lambda_ce159524_operator_call

// @f4 0x140591d60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSScene_lambda_9987d9f7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSScene_lambda_9987d9f7_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSScene_lambda_9987d9f7_operator_call

// @f4 0x140591df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScene_lambda_c2bbe7de_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSScene_lambda_c2bbe7de_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSScene_lambda_c2bbe7de_operator_call

// @f4 0x140591e40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScene_lambda_c2bbe7de_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSScene_lambda_c2bbe7de_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSScene_lambda_c2bbe7de_helper_func_cdecl

// @f4 0x140591ec0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScene_lambda_2e3627f5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSScene_lambda_2e3627f5_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSScene_lambda_2e3627f5_operator_call

// @f4 0x140591ee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScene_lambda_2e3627f5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSScene_lambda_2e3627f5_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSScene_lambda_2e3627f5_helper_func_cdecl

// @f4 0x140591f90  game/ai/AIProcess.h:1441
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}

// @f4 0x140591fd0  game/ai/AIProcess.h:1453
namespace ns_BGSScene_lambda_f8af395d_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSScene_lambda_f8af395d_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_lambda_f8af395d_operator_call

// @f4 0x140592010  game/ai/AIProcess.h:1441
namespace ns_BGSScene_lambda_4bd41d9b_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSScene_lambda_4bd41d9b_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_lambda_4bd41d9b_operator_call

// @f4 0x140592060  bscore/BSTArray.inl:629
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_int {
// src: reasoned -- the engine array's append: the allocator's capacity is handed to
// BSTArrayBase::AddUninitialized and the new index is left in eax.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t Append(int value);
};

uint32_t IntArray::Append(int aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(int));
    if (index != UINT32_MAX) {
        int* slot = static_cast<int*>(data) + index;
        if (slot)
            *slot = aP0;
    }
    return index;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_int

// @f4 0x1405920c0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSSceneActionDialogue: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSSceneActionDialogue(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1405920e0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSSceneActionDialogue_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSSceneActionDialogue_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSSceneActionDialogue_BSIntToType

// @f4 0x140592100  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSScene: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSScene(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140592120  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSScene_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSScene_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSScene_BSIntToType

// @f4 0x140592140  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_float {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_float

// @f4 0x140592210  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_BGSKeywordForm {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_BGSKeywordForm

// @f4 0x1405922e0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_SCENE_QUESTSTAGEDATA {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140592440  bscore/bstarrayalg.h:197
namespace ns_Find_BGSSceneAction_bool {
struct Entry;

struct EntryArray
{
    Entry** entries;
    uint64_t capacity;
    uint32_t count;
};

typedef bool (*EntryPredicate)(const Entry* entry, uint32_t key);

uint32_t Find_BGSSceneAction_bool(const EntryArray* arArray, const uint32_t& arValue,
                       uint32_t aiStartIndex, EntryPredicate arFunctor)
{
    const uint32_t count = arArray->count;
    uint32_t match = uint32_t(-1);
    for (uint32_t index = aiStartIndex; index < count && match == uint32_t(-1); ++index)
    {
        Entry** entries = arArray->entries;
        if (arFunctor(entries[index], arValue))
            match = index;
    }
    return match;
}
}   // namespace ns_Find_BGSSceneAction_bool

// @f4 0x1405924d0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSSceneAction_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSSceneAction_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSSceneAction_ArrayEqualFunctor

// @f4 0x140592520  bscore/bstarrayalg.h:220
namespace ns_Find_BGSSceneAction_BSTArrayHeapAllocator_BGSSceneAction {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSSceneAction_BSTArrayHeapAllocator_BGSSceneAction(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSSceneAction_BSTArrayHeapAllocator_BGSSceneAction

// @f4 0x140592570  bscore/bstarrayalg.h:197
namespace ns_Find_BGSScenePhase {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSScenePhase(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSScenePhase

// @f4 0x1405925c0  bscore/bstarrayalg.h:220
namespace ns_Find_BGSScenePhase_BSTArrayHeapAllocator_BGSScenePhase {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSScenePhase_BSTArrayHeapAllocator_BGSScenePhase(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSScenePhase_BSTArrayHeapAllocator_BGSScenePhase

// @f4 0x140592610  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_ForEach_lambda_d9ad01da {
// addr: 0x140592610
// src: public symbol name, PC_PDB_2019 0x140592610
// BSTArray<BGSSceneAction*>::ForEach with the lambda that copies the actions of one phase into another

enum SCENE_ACTION_TYPE
{
    SCENE_ACTION_TYPE_DIALOGUE = 0
};

class BGSSceneAction
{
public:
    virtual void v00();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction* apSource);     // 0x28
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual SCENE_ACTION_TYPE GetActionType();      // 0x40

    uint32_t iActorID;                                        // 0x08
    uint16_t iStartPhase;                                      // 0x0c
    uint16_t iEndPhase;                                        // 0x0e
};

class LocalBGSScene;

// BGSSceneAction::CreateAction
BGSSceneAction* BGSSceneAction_CreateAction(SCENE_ACTION_TYPE aeType);
// BGSScene::AddAction
void BGSScene_AddAction(LocalBGSScene* apScene, BGSSceneAction* apAction);

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// captures of the lambda: the source phase, the scene and the new phase
struct DuplicatePhaseLambda
{
    uint32_t* puiPhase;
    LocalBGSScene* pScene;
    uint16_t* pusNewPhase;

    ForEachResult operator()(BGSSceneAction* apAction) const
    {
        if (apAction->iStartPhase <= *puiPhase && *puiPhase <= apAction->iEndPhase)
        {
            BGSSceneAction* pNew = BGSSceneAction_CreateAction(apAction->GetActionType());
            pNew->Copy(apAction);
            BGSScene_AddAction(pScene, pNew);
            pNew->iStartPhase = *pusNewPhase;
            pNew->iEndPhase = *pusNewPhase;
        }
        return kContinue;
    }
};

struct ActionArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        BGSSceneAction** p;
        BGSSceneAction*& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(BGSSceneAction** o) const { return p != o; }
    };
    iterator begin() { iterator r; r.p = 0; if (size) r.p = static_cast<BGSSceneAction**>(data); return r; }
    BGSSceneAction** end() { BGSSceneAction** r = 0; if (size) r = static_cast<BGSSceneAction**>(data) + size; return r; }

    ForEachResult BSTArray_BGSSceneAction_BSTArrayHeapAllocator_ForEach_lambda_d9ad01da(DuplicatePhaseLambda& arFunctor);
};

ForEachResult ActionArray::BSTArray_BGSSceneAction_BSTArrayHeapAllocator_ForEach_lambda_d9ad01da(DuplicatePhaseLambda& functor)
{
    iterator it = begin();
    BGSSceneAction** itEnd = end();
    for (; it != itEnd; ++it)
    {
        if (functor(*it) == kStop)
            return kStop;
    }
    return kContinue;
}
}   // namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_ForEach_lambda_d9ad01da

// @f4 0x1405926e0  bscore/BSTArray.h:712
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_ed088ae5 {
class Visitor
{
public:
    uint32_t BGSScene_lambda_ed088ae5_operator_call(uint32_t value);
};

class ValueArray
{
public:
    uint32_t BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_ed088ae5(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_ed088ae5(Visitor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->BGSScene_lambda_ed088ae5_operator_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_ed088ae5

// @f4 0x140592750  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_AddorRemoveSceneOnActorsFunctor {
class AddorRemoveSceneOnActorsFunctor
{
public:
    uint32_t BGSScene_AddorRemoveSceneOnActorsFunctor_operator_call(uint32_t value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_AddorRemoveSceneOnActorsFunctor(AddorRemoveSceneOnActorsFunctor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_AddorRemoveSceneOnActorsFunctor(AddorRemoveSceneOnActorsFunctor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->BGSScene_AddorRemoveSceneOnActorsFunctor_operator_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_AddorRemoveSceneOnActorsFunctor

// @f4 0x1405927c0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_AllowFaceTargetFunctor {
struct Item;
struct Context;

uint32_t BGSScene_AllowFaceTargetFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_AllowFaceTargetFunctor(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_AllowFaceTargetFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_AllowFaceTargetFunctor

// @f4 0x140592830  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CalculateActorScenePackageFunctor {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESFile;
class BGSScene;

enum SCENE_ACTION_TYPE
{
    SAT_DIALOGUE = 0,
    SAT_PACKAGE = 1
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;
};

class BGSScene
{
public:
    uint8_t unk00[0xA8];
    TESQuest* pParentQuest;
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(BGSScene* apScene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction* apOther);
    virtual bool QIsLooping();
    virtual bool QFaceHeadTrackTarget(const BGSScene* apScene);
    virtual SCENE_ACTION_TYPE GetActionType();

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t iFlags;
    uint8_t bActive : 1;
    uint8_t bActionComplete : 1;
};

class BGSSceneActionPackage : public BGSSceneAction
{
public:
    void CalculateCurrentScenePackage(BGSScene* apScene, Actor* apActor);
};

// Finds the package action of the functor's actor and lets it pick the current scene package.
class CalculateActorScenePackageFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
    {
        if (apAction && apAction->bActive)
        {
            BSPointerHandle<TESObjectREFR> aliased = pParentScene->pParentQuest->GetAliasedRef(apAction->iActorID);
            if (aliased == pActor->GetHandle() && apAction->GetActionType() == SAT_PACKAGE)
            {
                static_cast<BGSSceneActionPackage*>(apAction)->CalculateCurrentScenePackage(pParentScene, pActor);
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }

    BGSScene* pParentScene;
    Actor* pActor;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        T* pEntry;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x140592830
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach<CalculateActorScenePackageFunctor>(CalculateActorScenePackageFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSSceneAction*& action : *this)
    {
        result = functor(action);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CalculateActorScenePackageFunctor

// @f4 0x140592910  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CalculateDialogueActionPlayerFOVFunctor {
struct Item;
struct Context;

uint32_t CalculateDialogueActionPlayerFOVFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_CalculateDialogueActionPlayerFOVFunctor(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = CalculateDialogueActionPlayerFOVFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CalculateDialogueActionPlayerFOVFunctor

// @f4 0x140592980  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_CanActorsRunSceneFunctor {
class CanActorsRunSceneFunctor
{
public:
    uint32_t BGSScene_CanActorsRunSceneFunctor_operator_call(uint32_t value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_CanActorsRunSceneFunctor(CanActorsRunSceneFunctor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_CanActorsRunSceneFunctor(CanActorsRunSceneFunctor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->BGSScene_CanActorsRunSceneFunctor_operator_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CanActorsRunSceneFunctor

// @f4 0x1405929f0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CompleteAllActionsFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;

// src: PC_PDB_2019 (class name).  Reasoned layout: phase range and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };

    virtual ~BGSSceneAction();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual bool IsComplete();

    uint32_t uiID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    uint32_t uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class CompleteAllActionsFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && apAction->usEndPhase < iPhase) {
                if (!apAction->IsComplete()) {
                    apAction->cStatus |= BGSSceneAction::kStatus_Incomplete;
                }
                apAction->cStatus &= ~BGSSceneAction::kStatus_Running;
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
        unsigned int iPhase;
    };
};

// src: PC_PDB_2019 0x1405929f0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::CompleteAllActionsFunctor&);
}   // namespace ns_BSTArray_ForEach_CompleteAllActionsFunctor

// @f4 0x140592a70  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CompleteReferenceCurrentActionFunctor {
struct Item;
struct Context;

uint32_t CompleteReferenceCurrentActionFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_CompleteReferenceCurrentActionFunctor(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = CompleteReferenceCurrentActionFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CompleteReferenceCurrentActionFunctor

// @f4 0x140592ae0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_DisplaySpeechChallengeFunctor {
struct Item;
struct Context;

uint32_t BGSScene_DisplaySpeechChallengeFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_DisplaySpeechChallengeFunctor(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_DisplaySpeechChallengeFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_DisplaySpeechChallengeFunctor

// @f4 0x140592b50  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_FindCenterPointFunctor {
class FindCenterPointFunctor
{
public:
    uint32_t BGSScene_FindCenterPointFunctor_operator_call(uint32_t value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_FindCenterPointFunctor(FindCenterPointFunctor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_FindCenterPointFunctor(FindCenterPointFunctor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->BGSScene_FindCenterPointFunctor_operator_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FindCenterPointFunctor

// @f4 0x140592bc0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_GetOnlyStartSceneActionActiveInPhaseFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class name).  Reasoned layout: phase range and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };

    virtual ~BGSSceneAction();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual bool IsComplete();
    virtual void QFaceHeadTrackTarget();
    virtual void GetActionType();
    virtual bool IsIgnoredForPhase();

    uint32_t uiID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    uint32_t uiFlags;
    uint8_t cStatus;
};

class BGSSceneActionStartScene : public BGSSceneAction {};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class GetOnlyStartSceneActionActiveInPhaseFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && apAction != pAction && !apAction->IsIgnoredForPhase() &&
                !(apAction->cStatus & BGSSceneAction::kStatus_Incomplete) && pAction->usEndPhase == apAction->usEndPhase) {
                bOnlyAction = false;
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
        BGSSceneActionStartScene* pAction;
        bool bOnlyAction;
    };
};

// src: PC_PDB_2019 0x140592bc0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::GetOnlyStartSceneActionActiveInPhaseFunctor&);
}   // namespace ns_BSTArray_ForEach_GetOnlyStartSceneActionActiveInPhaseFunctor

// @f4 0x140592c50  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_IsDialogueWaitFunctor {
class IsDialogueWaitFunctor
{
public:
    uint32_t BGSScene_IsDialogueWaitFunctor_operator_call(uint32_t value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_IsDialogueWaitFunctor(IsDialogueWaitFunctor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_IsDialogueWaitFunctor(IsDialogueWaitFunctor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->BGSScene_IsDialogueWaitFunctor_operator_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_IsDialogueWaitFunctor

// @f4 0x140592cc0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_IsScenePackageActionActiveFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual functions: alias, phase range, flags and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };
    enum {
        kType_StartScene = 4
    };

    virtual ~BGSSceneAction();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual bool IsComplete();
    virtual void QFaceHeadTrackTarget();
    virtual int GetType();
    virtual bool IsIgnoredForPhase();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void LoadGame();
    virtual void SaveGame();
    virtual void Revert();
    virtual void InitLoadGame();
    virtual void ResetActionData();
    virtual void SetInput();
    virtual void GetActionPercentDone();
    virtual void StartAction(BGSScene* apScene);

    bool GetInPhaseRange(unsigned int auiPhase);
    bool RunsOnEarlyExit() const { return ((uiFlags >> 12) & 1) != 0; }

    unsigned int uiAliasID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    unsigned int uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class IsScenePackageActionActiveFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && (apAction->cStatus & BGSSceneAction::kStatus_Running)) {
                bActive = apAction->IsPackageActive(pParentScene, pPackage, pActor);
            }
            return bActive ? BSContainer::Stop : BSContainer::Continue;
        }

        BGSScene* pParentScene;
        TESPackage* pPackage;
        bool bActive;
        Actor* pActor;
    };
};

// src: PC_PDB_2019 0x140592cc0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::IsScenePackageActionActiveFunctor&);
}   // namespace ns_BSTArray_ForEach_IsScenePackageActionActiveFunctor

// @f4 0x140592d60  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ResetAllSceneActionsFunctor {
class BGSSceneAction
{
public:
    virtual void unknown000();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual void GetActionType();
    virtual void QActionCanEnd();
    virtual void IsPackageActive();
    virtual void LoadGame();
    virtual void SaveGame();
    virtual void Revert(void* context);
};

class EntryArray
{
public:
    uint32_t BSTArray_ForEach_ResetAllSceneActionsFunctor();

    BGSSceneAction** entries;
    uint8_t Load[0x8];
    uint32_t count;
};

uint32_t EntryArray::BSTArray_ForEach_ResetAllSceneActionsFunctor()
{
    BGSSceneAction** current = count == 0 ? 0 : entries;
    BGSSceneAction** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        BGSSceneAction* entry = *current;
        if (entry != 0)
            entry->Revert(0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_ResetAllSceneActionsFunctor

// @f4 0x140592db0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ResetSpeechChallengeInfosFunctor {
class BGSScene;

extern "C" int BSTArray_ForEach_ResetSpeechChallengeInfosFunctor(BGSScene* object, BGSScene* functor);

class BGSSceneAction
{
public:
    virtual void unknown000();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual void QIsLooping();
    virtual void QFaceHeadTrackTarget();
    virtual uint32_t GetActionType();
};

class BGSSceneActionArray
{
public:
    BGSSceneAction** data;
    uint8_t Load[0x8];
    uint32_t count;
};

class BGSScene
{
public:
    BGSSceneActionArray actions;
    uint8_t OnDelete[0x58];
};


int BSTArray_ForEach_ResetSpeechChallengeInfosFunctor(BGSScene* object, BGSScene* functor)
{
    BGSSceneAction** current = object->actions.count == 0 ? 0 : object->actions.data;
    BGSSceneAction** end = object->actions.count == 0 ? 0 : object->actions.data + object->actions.count;
    for (; current != end; ++current)
    {
        BGSSceneAction* action = (BGSSceneAction*)*current;
        if (action->GetActionType() == 3)
            ((BGSSceneActionPlayerDialogue*)action)->ResetSpeechChallengeInfo();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_ResetSpeechChallengeInfosFunctor

// @f4 0x140592e20  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_RestartActionFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual functions: alias, phase range, flags and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };
    enum {
        kType_StartScene = 4
    };

    virtual ~BGSSceneAction();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual bool IsComplete();
    virtual void QFaceHeadTrackTarget();
    virtual int GetType();
    virtual bool IsIgnoredForPhase();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void LoadGame();
    virtual void SaveGame();
    virtual void Revert();
    virtual void InitLoadGame();
    virtual void ResetActionData();
    virtual void SetInput();
    virtual void GetActionPercentDone();
    virtual void StartAction(BGSScene* apScene);

    bool GetInPhaseRange(unsigned int auiPhase);
    bool RunsOnEarlyExit() const { return ((uiFlags >> 12) & 1) != 0; }

    unsigned int uiAliasID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    unsigned int uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class RestartActionFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && ((apAction->cStatus & BGSSceneAction::kStatus_Running) || apAction->GetInPhaseRange(iCurrentPhase)) &&
                iAliasID == apAction->uiAliasID) {
                apAction->StartAction(pParentScene);
                apAction->cStatus &= ~BGSSceneAction::kStatus_Incomplete;
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
        unsigned int iAliasID;
        int iCurrentPhase;
    };
};

// src: PC_PDB_2019 0x140592e20
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::RestartActionFunctor&);
}   // namespace ns_BSTArray_ForEach_RestartActionFunctor

// @f4 0x140592eb0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_RestartAllCurrentPhaseActionsFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual functions: alias, phase range, flags and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };
    enum {
        kType_StartScene = 4
    };

    virtual ~BGSSceneAction();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual bool IsComplete();
    virtual void QFaceHeadTrackTarget();
    virtual int GetType();
    virtual bool IsIgnoredForPhase();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void LoadGame();
    virtual void SaveGame();
    virtual void Revert();
    virtual void InitLoadGame();
    virtual void ResetActionData();
    virtual void SetInput();
    virtual void GetActionPercentDone();
    virtual void StartAction(BGSScene* apScene);

    bool GetInPhaseRange(unsigned int auiPhase);
    bool RunsOnEarlyExit() const { return ((uiFlags >> 12) & 1) != 0; }

    unsigned int uiAliasID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    unsigned int uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class RestartAllCurrentPhaseActionsFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction) {
                const uint8_t cStatus = apAction->cStatus;
                if ((cStatus & BGSSceneAction::kStatus_Running) && !(cStatus & BGSSceneAction::kStatus_Incomplete) &&
                    apAction->GetType() != 0 && apAction->GetType() != 3 && apAction->GetType() != 5) {
                    apAction->StartAction(pParentScene);
                }
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
    };
};

// src: PC_PDB_2019 0x140592eb0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::RestartAllCurrentPhaseActionsFunctor&);
}   // namespace ns_BSTArray_ForEach_RestartAllCurrentPhaseActionsFunctor

// @f4 0x140592f60  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_SetCurrentActionCompleteFunctor {
struct Item;
struct Context;

uint32_t BGSScene_SetCurrentActionCompleteFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_SetCurrentActionCompleteFunctor(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_SetCurrentActionCompleteFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SetCurrentActionCompleteFunctor

// @f4 0x140592fd0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_SetInputActionsFunctor {
struct Item;
struct Context;

uint32_t BGSScene_SetInputActionsFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_SetInputActionsFunctor(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_SetInputActionsFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SetInputActionsFunctor

// @f4 0x140593040  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_SetSoundForRadioActionFunctor {
struct Item;
struct Context;

uint32_t BGSScene_SetSoundForRadioActionFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_SetSoundForRadioActionFunctor(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_SetSoundForRadioActionFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SetSoundForRadioActionFunctor

// @f4 0x1405930b0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_StartSceneActionsOnEarlyExit {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual functions: alias, phase range, flags and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };
    enum {
        kType_StartScene = 4
    };

    virtual ~BGSSceneAction();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual bool IsComplete();
    virtual void QFaceHeadTrackTarget();
    virtual int GetType();
    virtual bool IsIgnoredForPhase();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void LoadGame();
    virtual void SaveGame();
    virtual void Revert();
    virtual void InitLoadGame();
    virtual void ResetActionData();
    virtual void SetInput();
    virtual void GetActionPercentDone();
    virtual void StartAction(BGSScene* apScene);

    bool GetInPhaseRange(unsigned int auiPhase);
    bool RunsOnEarlyExit() const { return ((uiFlags >> 12) & 1) != 0; }

    unsigned int uiAliasID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    unsigned int uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class StartSceneActionsOnEarlyExit {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && apAction->GetType() == BGSSceneAction::kType_StartScene) {
                const uint8_t cStatus = apAction->cStatus;
                if (!(cStatus & BGSSceneAction::kStatus_Running) && !(cStatus & BGSSceneAction::kStatus_Incomplete) &&
                    apAction->RunsOnEarlyExit()) {
                    apAction->StartAction(pParentScene);
                }
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
    };
};

// src: PC_PDB_2019 0x1405930b0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::StartSceneActionsOnEarlyExit&);
}   // namespace ns_BSTArray_ForEach_StartSceneActionsOnEarlyExit

// @f4 0x140593150  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_StopAllActionsFunctor {
struct Item;
struct Context;

uint32_t BGSScene_StopAllActionsFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_StopAllActionsFunctor(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_StopAllActionsFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_StopAllActionsFunctor

// @f4 0x1405931c0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_UpdateCurrentPhaseActionsFunctor {
int BGSScene_UpdateCurrentPhaseActionsFunctor_operator_call(void* visitor, void* item);

struct ItemList
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_UpdateCurrentPhaseActionsFunctor(ItemList* list, void* functor)
{
    void** it = list->begin();
    void** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = BGSScene_UpdateCurrentPhaseActionsFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_UpdateCurrentPhaseActionsFunctor

// @f4 0x140593230  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_639945cf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class BGSScene
{
public:
    void RemovePhase(BGSScenePhase* phase);

    uint8_t unknown000[0xb0];
    BGSScenePhase* pTemplateScene;
};

struct FormArray
{
    BGSScene** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct RemovePhaseLambda
{
    BGSScenePhase* capturedPhase;
    BGSScenePhase** phaseArgument;
};


class TESDataHandler
{
public:
    void ForEachFormOfType(ENUM_FORM_ID aeType, const RemovePhaseLambda& arFunc);

    uint8_t unknown000[0x68];
    FormArray pFormArrayA[159];
};

void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const RemovePhaseLambda& arFunc)
{
    FormArray& forms = pFormArrayA[aeType];
    BGSScene** begin = forms.count == 0 ? 0 : forms.items;
    BGSScene** end = forms.count == 0 ? 0 : forms.items + forms.count;
    for (; begin != end; ++begin)
    {
        BGSScene* scene = *begin;
        if (scene != 0)
        {
            BGSScenePhase* captured = arFunc.capturedPhase;
            if (scene->pTemplateScene == captured)
                scene->RemovePhase(*arFunc.phaseArgument);
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_639945cf

// @f4 0x1405932b0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSScene_BGSKeywordForm_BGSScene(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x140593320  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BGSScene(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x140593390  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSScene_2 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BGSScene_2(Table* table, TableEntry* apTable, uint32_t auiHashValue, void** aKey, uint32_t* aValue)
{
    TableEntry* found = 0;
    if (apTable) {
        TableEntry* node = &apTable[(table->size - 1) & auiHashValue];
        if (node && node->next) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *aValue = found->value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSScene_2

// @f4 0x140593440  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_BGSScene_TESForm_DefaultFormIDResolver_BGSScene {
class TESFile;


TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_BGSScene_TESForm_DefaultFormIDResolver_BGSScene(BGSScene** apData, unsigned int& auiID, TESForm* apOwner)
{
    auiID = *reinterpret_cast<unsigned int*>(apData);
    if (auiID && apOwner) {
        TESForm::AddCompileIndex(auiID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(auiID);
        *apData = dynamic_cast<BGSScene*>(pForm);
        return *apData ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_BGSScene_TESForm_DefaultFormIDResolver_BGSScene

// @f4 0x1405934c0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSScene_float_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSScene_float_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSScene_float_BSTScatterTableHeapAllocator

// @f4 0x140593580  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSScene_BGSKeywordForm {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

typedef void (*EntryDestroy)(HashEntry* entry, uint64_t* value);

// Hash map (BSTScatterTable layout).
struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;     // 0x04
    uint32_t freeCount;    // 0x08
    uint32_t freeOffset;   // 0x0c
    uint8_t pad10[0x10];
    HashEntry* entries;    // 0x20

    void BSTScatterTableBase_KillTable_BGSScene_BGSKeywordForm(EntryDestroy destroy, bool freeStorage);
};

// Destroys every used slot through destroy, optionally frees the slots, and resets the free counters.
void HashTable::BSTScatterTableBase_KillTable_BGSScene_BGSKeywordForm(EntryDestroy aFunctor, bool abFreeMemory)
{
    HashEntry* entry = entries;
    if (entry)
    {
        uint32_t count = capacity;
        while (count)
        {
            --count;
            if (entry->next)
            {
                aFunctor(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            GameHeapFree(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSScene_BGSKeywordForm

// @f4 0x140593640  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSScene_SCENE_QUESTSTAGEDATA {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSScene_SCENE_QUESTSTAGEDATA(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140593700  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSScene_float_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSScene_float_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableHeapAllocator(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSScene_float_NoOpPreviousValueFunctor

// @f4 0x140593870  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSScene_BGSKeywordForm(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSScene_BGSKeywordForm(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_NoOpPreviousValueFunctor

// @f4 0x1405939e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSScene_SCENE_QUESTSTAGEDATA(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSScene_SCENE_QUESTSTAGEDATA(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor

// @f4 0x140593b50  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_float_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableHeapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSScene_float_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSScene_float_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSScene_float_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableHeapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_float_BSTScatterTableKernel

// @f4 0x140593be0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_BGSKeywordForm_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSScene_BGSKeywordForm(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSScene_BGSKeywordForm_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSScene_BGSKeywordForm(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_BGSKeywordForm_BSTScatterTableKernel

// @f4 0x140593c70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_SCENE_QUESTSTAGEDATA_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSScene_SCENE_QUESTSTAGEDATA(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSScene_SCENE_QUESTSTAGEDATA_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSScene_SCENE_QUESTSTAGEDATA(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_SCENE_QUESTSTAGEDATA_BSTScatterTableKernel

// @f4 0x140593d00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSSceneAction_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_ctor

// @f4 0x140593d20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSScenePhase_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_ctor

// @f4 0x1405940b0  shared/tesforms/world/TESObjectREFR_Events.h:92
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_ctor_SceneResultsCallBack {
extern "C" {
    extern const void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneResultsCallBack;
    extern void* imp_strncpy_s;
    void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* self);
}

struct SceneResultsCallBack {
    const void* vtable;
    char name[0x50];
    uint64_t unk58;
};

extern "C" SceneResultsCallBack* REFREventCallbacks_ConcreteEventCallbackFactory_ctor_SceneResultsCallBack(SceneResultsCallBack* self, const char* apType)
{
    self->unk58 = 0;
    self->vtable = &REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneResultsCallBack;
    typedef int (__cdecl *strncpy_s_t)(char*, size_t, const char*, size_t);
    reinterpret_cast<strncpy_s_t>(imp_strncpy_s)(self->name, 0x50, apType, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(self);
    return self;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_ctor_SceneResultsCallBack

// @f4 0x140594100  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSScene_126_ctor {
class BGSScene;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSScene, 126>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(126, this);
}
}   // namespace ns_ConcreteFormFactory_BGSScene_126_ctor

// @f4 0x1405943e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_dtor {
struct BGSSceneAction;  // BGSSceneAction
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSSceneAction_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSSceneActionPtrArray::BSTArray_BGSSceneAction_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_dtor

// @f4 0x140594420  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_dtor {
struct BGSScenePhase;  // BGSScenePhase
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSScenePhase*, BSTArrayHeapAllocator>
struct BGSScenePhasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSScenePhase_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSScenePhasePtrArray::BSTArray_BGSScenePhase_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_dtor

// @f4 0x140594560  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableHeapAllocator {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableHeapAllocator(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableHeapAllocator(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableHeapAllocator(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableHeapAllocator

// @f4 0x140594620  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSScene_BGSKeywordForm {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSScene_BGSKeywordForm(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSScene_BGSKeywordForm(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSScene_BGSKeywordForm(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSScene_BGSKeywordForm

// @f4 0x1405946e0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSScene_SCENE_QUESTSTAGEDATA {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSScene_SCENE_QUESTSTAGEDATA(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSScene_SCENE_QUESTSTAGEDATA(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSScene_SCENE_QUESTSTAGEDATA(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140594850  shared/tesforms/world/TESObjectREFR_Events.h:96
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_dtor_SceneResultsCallBack {
extern void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneResultsCallBack[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor_SceneResultsCallBack(void** apThis)
{
	*apThis = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneResultsCallBack;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_dtor_SceneResultsCallBack

// @f4 0x140594880  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSScene_126_dtor {
class BGSScene;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSScene, 126>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(126);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSScene_126_dtor

// @f4 0x1405949f0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSScene_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSScene.
BGSScene* TESForm_DefaultFormIDResolver_BGSScene_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSScene*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSScene_operator_call

// @f4 0x140594a50  shared/tesforms/character/BGSScene.cpp:105
namespace ns_SceneResultsCallBack_operator_call {
uint64_t TESForm_GetFormByNumericID(uint32_t);

void SceneResultsCallBack_operator_call(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    if (callResult1 == 0) {
        return;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x28);
    if ((value3 & 1) == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(callResult1 + 0x28) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x28) | 8);
    return;
}
}   // namespace ns_SceneResultsCallBack_operator_call

// @f4 0x140594a80
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSScene {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSScene(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSScene

// @f4 0x140594ad0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSScene_BGSKeywordForm {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSScene_BGSKeywordForm(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSScene_BGSKeywordForm

// @f4 0x140594b20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSScene_SCENE_QUESTSTAGEDATA {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSScene_SCENE_QUESTSTAGEDATA(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140594b70
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_SceneResultsCallBack {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneResultsCallBack[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfSceneResultsCallBack; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfSceneResultsCallBack(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneResultsCallBack;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(object);
    REFREventCallbacks_IEventCallbackFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_SceneResultsCallBack

// @f4 0x140594be0
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSScene_126_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSScene; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSScene(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSScene_126_vftable;
    IFormFactory_UnregisterFormFactory(126);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x140594c50
namespace ns_BGSScene_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSScene_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSScene_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSScene_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSScene_scalar_deleting_dtor

// @f4 0x140594cb0
namespace ns_BGSScenePhase_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSScenePhase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSScenePhase_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSScenePhase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSScenePhase_scalar_deleting_dtor

// @f4 0x140594d10
namespace ns_SceneResultsCallBack_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* SceneResultsCallBack_scalar_deleting_dtor(void* object, uint32_t flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_SceneResultsCallBack_scalar_deleting_dtor

// @f4 0x140594d80  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_Add {
struct Element;

struct ArrayStorage
{
    Element** elements;
    uint32_t capacity;
};

struct Array
{
    ArrayStorage storage;
    uint32_t size;
};

extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct ArrayAllocator
{
    const void* vtable;
    ArrayStorage* storage;

    explicit ArrayAllocator(ArrayStorage& owner) : vtable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), storage(&owner) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, ArrayAllocator* allocator, uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_BGSSceneAction_BSTArrayHeapAllocator_Add(Array* array, Element* const& aValue)
{
    ArrayAllocator allocator(array->storage);
    uint32_t index = BSTArrayBase_AddUninitialized(&array->size, &allocator, array->storage.capacity, sizeof(Element*));
    if (index != uint32_t(-1))
        new (array->storage.elements + index) Element*(aValue);
    return index;
}
}   // namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_Add

// @f4 0x140594de0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSScenePhase_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_Add

// @f4 0x140594e40  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_AddUninitialized {
struct BGSSceneAction;  // BGSSceneAction

// BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSSceneActionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSSceneAction*));
}
}   // namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140594e80  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_AddUninitialized {
struct BGSScenePhase;  // BGSScenePhase

// BSTArray<BGSScenePhase*, BSTArrayHeapAllocator>
struct BGSScenePhasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSScenePhasePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSScenePhase*));
}
}   // namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140594ec0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSScene_float {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSScene_float(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSScene_float

// @f4 0x140594f10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSScene_BGSKeywordForm {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSScene_BGSKeywordForm(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSScene_BGSKeywordForm

// @f4 0x140594f60  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSScene_SCENE_QUESTSTAGEDATA {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSScene_SCENE_QUESTSTAGEDATA(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140594fb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_Clear {
struct BGSSceneAction;  // BGSSceneAction

// BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSSceneActionPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_Clear

// @f4 0x140594fe0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_Clear {
struct BGSScenePhase;  // BGSScenePhase

// BSTArray<BGSScenePhase*, BSTArrayHeapAllocator>
struct BGSScenePhasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSScenePhasePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_Clear

// @f4 0x1405950d0  shared/tesforms/world/TESObjectREFR_Events.h:100
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_Create_SceneResultsCallBack {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace REFREventCallbacks
{
class IEventCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IEventCallback();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

class IEventCallbackFactory
{
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const = 0;
};

template <class T>
class ConcreteEventCallbackFactory : public IEventCallbackFactory
{
public:
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const;
};

template <class T>
void ConcreteEventCallbackFactory<T>::Create(BSTSmartPointer<IEventCallback>& apNewObj) const
{
    apNewObj = new T();
}
}

namespace
{
class SceneResultsCallBack : public REFREventCallbacks::IEventCallback
{
public:
    SceneResultsCallBack() : uiUnk10(0) {}
    virtual ~SceneResultsCallBack();
    unsigned int uiUnk10;
};
}

// src: PC_PDB_2019 0x1405950d0
template class REFREventCallbacks::ConcreteEventCallbackFactory<SceneResultsCallBack>;
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_Create_SceneResultsCallBack

// @f4 0x140595170  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSScene_126_Create {
class MemoryManager;
class BGSScene;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSScene* BGSScene_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSScene, static_cast<ENUM_FORM_ID>(126)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSScene* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSScene* ConcreteFormFactory<BGSScene, static_cast<ENUM_FORM_ID>(126)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0xe8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSScene_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSScene_126_Create

// @f4 0x1405951c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSScene_float {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSScene_float(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSScene_float

// @f4 0x140595200  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSScene_BGSKeywordForm {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSScene_BGSKeywordForm(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSScene_BGSKeywordForm

// @f4 0x140595240  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSScene_SCENE_QUESTSTAGEDATA {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSScene_SCENE_QUESTSTAGEDATA(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140595310  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSScene_3 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BGSScene_3(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSScene_3

// @f4 0x140595370  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSScene_BGSKeywordForm_BGSScene_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSScene_BGSKeywordForm_BGSScene_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSScene_BGSKeywordForm_BGSScene_2

// @f4 0x1405953d0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSScene_4 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BGSScene_4(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSScene_4

// @f4 0x140595430  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSceneActionDialogue {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BGSSceneActionDialogue(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSceneActionDialogue

// @f4 0x1405954d0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSKeywordForm {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BGSKeywordForm(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSKeywordForm

// @f4 0x140595570  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSScene_SCENE_QUESTSTAGEDATA {
// Looks a 64-bit key up in a scatter table; when it is there, copies its 32-bit value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint32_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_BGSScene_SCENE_QUESTSTAGEDATA(const uint64_t& key, uint32_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_BGSScene_SCENE_QUESTSTAGEDATA(const uint64_t& aKey, uint32_t& aValue) const
{
    uint32_t hash = HashKey(aKey);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140595610  shared/tesforms/world/TESObjectREFR_Events.h:104
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_SceneResultsCallBack {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_SceneResultsCallBack(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_SceneResultsCallBack

// @f4 0x140595620  shared/tesforms/character/BGSSceneActionDialogue.h:167
namespace ns_BGSSceneActionDialogue_GetFOVChangeRate {
// src: RTTI (class key)
class BGSSceneActionDialogue;

// Two values kept together in the dialogue camera settings table.  src: reasoned (8 bytes, copied whole)
struct DialogueFOV {
    float maxFOV;
    float changeRate;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the dialogue-camera-settings hash table.  src: reasoned (key, value, next: 24 bytes)
struct DialogueFOVEntry {
    const BGSSceneActionDialogue* key;
    DialogueFOV value;
    DialogueFOVEntry* next;
};

// A hash table from dialogue action to dialogue camera settings.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct DialogueFOVMap {
    DialogueFOVEntry* Find(const BGSSceneActionDialogue* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        DialogueFOVEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    DialogueFOVEntry* sentinel;
    uint64_t pad20;
    DialogueFOVEntry* entries;
};

// The dialogue camera settings of each dialogue action.  src: reasoned (read by GetFOVChangeRate)
extern DialogueFOVMap BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap;

// src: RTTI
class BGSSceneActionDialogue {
public:
    float GetFOVChangeRate() const;
};

// The rate at which the camera field of view changes during this dialogue action, or 0.  src: modding community (Buffout 4 PDB)
float BGSSceneActionDialogue::GetFOVChangeRate() const
{
    float result = 0.0f;
    DialogueFOVEntry* entry = BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap.Find(this);
    if (entry) {
        DialogueFOV fovdata = entry->value;
        result = fovdata.changeRate;
    }
    return result;
}
}   // namespace ns_BGSSceneActionDialogue_GetFOVChangeRate

// @f4 0x1405956b0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSScene_126_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSScene;

const ENUM_FORM_ID kSCEN = static_cast<ENUM_FORM_ID>(0x7E);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSScene, kSCEN>*)
{
    return kSCEN;
}
}   // namespace ns_ConcreteFormFactory_BGSScene_126_GetFormID

// @f4 0x1405956c0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSScene_126_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSScene_126_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSScene_126_GetFormName

// @f4 0x1405956d0  shared/tesforms/character/BGSSceneActionDialogue.h:147
namespace ns_BGSSceneActionDialogue_GetMaxDialogueFOV {
// src: RTTI (class key)
class BGSSceneActionDialogue;

// Two values kept together in the dialogue camera settings table.  src: reasoned (8 bytes, copied whole)
struct DialogueFOV {
    float maxFOV;
    float changeRate;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the dialogue-camera-settings hash table.  src: reasoned (key, value, next: 24 bytes)
struct DialogueFOVEntry {
    const BGSSceneActionDialogue* key;
    DialogueFOV value;
    DialogueFOVEntry* next;
};

// A hash table from dialogue action to dialogue camera settings.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct DialogueFOVMap {
    DialogueFOVEntry* Find(const BGSSceneActionDialogue* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        DialogueFOVEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    DialogueFOVEntry* sentinel;
    uint64_t pad20;
    DialogueFOVEntry* entries;
};

// The dialogue camera settings of each dialogue action.  src: reasoned (read by GetMaxDialogueFOV)
extern DialogueFOVMap BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap;

// src: RTTI
class BGSSceneActionDialogue {
public:
    float GetMaxDialogueFOV() const;
};

// The largest camera field of view during this dialogue action, or 0.  src: modding community (Buffout 4 PDB)
float BGSSceneActionDialogue::GetMaxDialogueFOV() const
{
    float result = 0.0f;
    DialogueFOVEntry* entry = BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap.Find(this);
    if (entry) {
        DialogueFOV fovdata = entry->value;
        result = fovdata.maxFOV;
    }
    return result;
}
}   // namespace ns_BGSSceneActionDialogue_GetMaxDialogueFOV

// @f4 0x140595760  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableHeapAllocator {
// Scatter table bookkeeping (BSTScatterTable layout, public modding-community facts).
struct ScatterTable
{
    uint32_t pad;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t freeIndex;  // 0x0c
};

// Finds an unused slot by walking down from the last free index; null when the table is full.
ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* apTable)
{
    ScatterEntry* entry = 0;
    if (table->freeCount)
    {
        uint32_t mask = table->capacity - 1;
        do
        {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry* candidate = &apTable[table->freeIndex];
            if (!candidate->next)
                entry = candidate;
        } while (!entry);
        --table->freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableHeapAllocator

// @f4 0x1405957c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSScene_BGSKeywordForm {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSScene_BGSKeywordForm(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSScene_BGSKeywordForm

// @f4 0x140595820  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSScene_SCENE_QUESTSTAGEDATA {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSScene_SCENE_QUESTSTAGEDATA(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140595880  shared/tesforms/world/TESObjectREFR_Events.h:108
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_SceneResultsCallBack {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_SceneResultsCallBack(UnkObject* self) {
    return self->unk58;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_SceneResultsCallBack

// @f4 0x140595890  shared/tesforms/character/BGSScene.cpp:123
namespace ns_SceneResultsCallBack_GetType {
extern void* SceneResultsCallBack_sCallbackTypeC;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da8e0.
void* SceneResultsCallBack_GetType()
{
    return &SceneResultsCallBack_sCallbackTypeC;
}
}   // namespace ns_SceneResultsCallBack_GetType

// @f4 0x1405958a0  shared/tesforms/character/BGSScenePhase.h:130
namespace ns_BGSScenePhase_HasScriptRun {
struct BGSScenePhase {
    uint64_t StartConditions;
    uint64_t CompletionConditions;
    uint16_t iPhaseFlags;
    uint8_t bActive;
    uint8_t bScriptEndRun;
    unsigned int HasScriptRun();
};

unsigned int BGSScenePhase::HasScriptRun() {
    return bScriptEndRun;
}
}   // namespace ns_BGSScenePhase_HasScriptRun

// @f4 0x1405958b0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSSceneActionDialogue_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BGSSceneActionDialogue_Hash(void* object, void* const& aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSSceneActionDialogue_Hash

// @f4 0x1405958d0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSScene_Hash {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int* outCrc, unsigned __int64 value, int initialCrc);

// BSTScatterTableDefaultHashPolicy<BGSScene const*>::Hash  // src: PDB 1.10.155
__int64 BSTScatterTableDefaultHashPolicy_BGSScene_Hash(void* aThis, const void* const* aKey)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC_uint64(&aiCRC, (unsigned __int64)*aKey, 0);
    return aiCRC;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSScene_Hash

// @f4 0x140595a40  bscore/BSTArray.inl:745
namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BGSScenePhase_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_Insert

// @f4 0x140595ab0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSScenePhase_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_BGSScenePhase_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x140595b10  shared/tesforms/character/BGSScene.cpp:126
namespace ns_SceneResultsCallBack_Load {
class BSStorage
{
public:
    virtual void v00(); virtual void GetSize(); virtual void GetPosition(); virtual void Seek();
    virtual int Read(uint64_t auiSize, void* apBuffer) const;
};

class BGSNumericIDIndex
{
public:
    BGSNumericIDIndex() { data[0] = 0; data[1] = 0; data[2] = 0; }
    uint32_t GetNumericID();
    uint8_t data[3];
};

namespace REFREventCallbacks {
class IEventCallback
{
protected:
    virtual bool Load(const BSStorage& akStorage);
    char pad8[8];
};
}

class SceneResultsCallBack : public REFREventCallbacks::IEventCallback
{
protected:
    virtual bool Load(const BSStorage& akStorage);
    uint32_t uiSceneID;
};

// src: PC_PDB_2019 0x140595b10
bool SceneResultsCallBack::Load(const BSStorage& akStorage)
{
    bool bLoaded = IEventCallback::Load(akStorage);
    BGSNumericIDIndex formIDIndex;
    bool bResult = bLoaded && akStorage.Read(3, &formIDIndex) == 0;
    uiSceneID = formIDIndex.GetNumericID();
    return bResult;
}
}   // namespace ns_SceneResultsCallBack_Load

// @f4 0x140595b70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_MoveItems {
struct BGSSceneAction;  // BGSSceneAction

// BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSSceneActionPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSSceneAction*));
}
}   // namespace ns_BSTArray_BGSSceneAction_BSTArrayHeapAllocator_MoveItems

// @f4 0x140595ba0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_MoveItems {
struct BGSScenePhase;  // BGSScenePhase

// BSTArray<BGSScenePhase*, BSTArrayHeapAllocator>
struct BGSScenePhasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSScenePhasePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSScenePhase*));
}
}   // namespace ns_BSTArray_BGSScenePhase_BSTArrayHeapAllocator_MoveItems

// @f4 0x140595bd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableHeapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableHeapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSScene_float_BSTScatterTableHeapAllocator

// @f4 0x140595be0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSScene_BGSKeywordForm()
{
}

// @f4 0x140595bf0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSScene_SCENE_QUESTSTAGEDATA {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSScene_SCENE_QUESTSTAGEDATA()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140595c00  shared/tesforms/character/BGSScene.h:340
namespace ns_BGSScene_QActions {
    struct BGSScene { char m_pad[1];
    BGSScene* QActions();
};
BGSScene* BGSScene::QActions() { return (BGSScene*)(this + 0x90); }
}   // namespace ns_BGSScene_QActions

// @f4 0x140595c10  shared/tesforms/character/BGSScenePhase.h:125
namespace ns_BGSScenePhase_QActive {
struct BGSScenePhase {
    uint64_t StartConditions;
    uint64_t CompletionConditions;
    uint16_t iPhaseFlags;
    uint8_t bActive;
    unsigned int QActive();
};

unsigned int BGSScenePhase::QActive() {
    return bActive;
}
}   // namespace ns_BGSScenePhase_QActive

// @f4 0x140595c20  game/ai/Actor.h:2202
namespace ns_Actor_QAddingToOrRemovingFromScene {
    struct Actor { char m_pad[1];
    Actor* QAddingToOrRemovingFromScene();
};
Actor* Actor::QAddingToOrRemovingFromScene() { return (Actor*)(this + 0x430); }
}   // namespace ns_Actor_QAddingToOrRemovingFromScene

// @f4 0x140595c30  shared/tesforms/character/BGSScene.h:372
namespace ns_BGSScene_QBroadCastScene {
struct BGSScene
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 PhasesA_pBuffer;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 ActorsA_pBuffer;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 ActorFlagsA_pBuffer;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 ActorProgressionFlagsA_pBuffer;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 ActionsA_pBuffer;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 pParentQuest;
    unsigned __int64 pTemplateScene;
    unsigned int uiFlags;
    unsigned char QBroadCastScene() const;
};
unsigned char BGSScene::QBroadCastScene() const
{
    unsigned char bits = static_cast<unsigned char>(uiFlags >> 8);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSScene_QBroadCastScene

// @f4 0x140595c40  shared/tesforms/character/BGSScene.h:557
namespace ns_BGSScene_QCombatPause {
struct BGSScene
{
    uint32_t BGSScene_QCombatPause() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 6; // 0x28
    uint32_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t BGSScene::BGSScene_QCombatPause() const
{
    return flag;
}
}   // namespace ns_BGSScene_QCombatPause

// @f4 0x140595c50  shared/tesforms/character/BGSSceneActionConversationBase.h:151
namespace ns_BGSSceneActionConversationBase_QCurrentTopic {
struct BGSSceneActionConversationBase {
    char m_pad_0x0[0x88];
    TESTopic* pCurrentTopic;
    TESTopic* QCurrentTopic();
};

TESTopic* BGSSceneActionConversationBase::QCurrentTopic() { return pCurrentTopic; }
}   // namespace ns_BGSSceneActionConversationBase_QCurrentTopic

// @f4 0x140595c60  shared/tesforms/character/BGSScene.h:560
namespace ns_BGSScene_QDialoguePause {
struct BGSScene
{
    uint32_t BGSScene_QDialoguePause() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 7; // 0x28
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t BGSScene::BGSScene_QDialoguePause() const
{
    return flag;
}
}   // namespace ns_BGSScene_QDialoguePause

// @f4 0x140595c70  game/ai/Actor.h:1865
namespace ns_Actor_QDisableQueued {
struct Actor
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 pParentCell;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 data_pObjectReference;
    unsigned __int64 unke8;
    unsigned __int64 pLoadedData;
    unsigned __int64 pInventoryList;
    unsigned __int64 spExtraList;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 pPostUpdateDispelList;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 mLock;
    unsigned __int64 pSinksA_pBuffer;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 pPendingRegistersA_pBuffer;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 pPendingUnregistersA_pBuffer;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 pEditorLocForm;
    unsigned __int64 pEditorLocation;
    unsigned __int64 pCurrentProcess;
    unsigned __int64 pActorMover;
    unsigned __int64 pSpeakingAnimArchType;
    unsigned __int64 spMovementController;
    unsigned __int64 pInitialPackage;
    unsigned __int64 pCombatController;
    unsigned __int64 pVendorFaction;
    unsigned __int64 AVStorage_BaseValuesA_pBuffer;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 AVStorage_ModifiersA_pBuffer;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 AVStorage_AVLock;
    unsigned __int64 pExclusiveBranch;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 AddedSpellsA_ExtendedBuffer_Core_Buffer;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 pCastPowerItems;
    unsigned __int64 pSelectedPower;
    unsigned __int64 pRace;
    unsigned __int64 pPerks;
    unsigned __int64 spBiped;
    unsigned __int64 unk430;
    unsigned __int64 unk438;
    unsigned int uiMoreFlags;
    unsigned char QDisableQueued() const;
};
unsigned char Actor::QDisableQueued() const
{
    unsigned char bits = static_cast<unsigned char>(uiMoreFlags >> 10);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QDisableQueued

// @f4 0x140595c80  shared/tesforms/character/BGSSceneAction.h:132
namespace ns_BGSSceneAction_QEndPhase {
struct BGSSceneAction {
    uint64_t unk00;
    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    unsigned int QEndPhase();
};

unsigned int BGSSceneAction::QEndPhase() {
    return iEndPhase;
}
}   // namespace ns_BGSSceneAction_QEndPhase

// @f4 0x140595c90  gamebryo/corelibs/nimain/niflags.h:30
// Returns the object itself.
void* NiTFlags_unsigned_int_BGSScene_QFlags(void* self) { return self; }

// @f4 0x140595ca0  shared/tesforms/character/BGSScene.h:563
namespace ns_BGSScene_QGamePause {
struct BGSScene
{
    uint32_t BGSScene_QGamePause() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 22; // 0x28
    uint32_t flag : 1;    // bit 22
};

// Returns flag bit 22.
uint32_t BGSScene::BGSScene_QGamePause() const
{
    return flag;
}
}   // namespace ns_BGSScene_QGamePause

// @f4 0x140595cb0  shared/tesforms/character/TESQuest.h:329
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightWordAtF4ByF(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[122]) >> 0xf;
}

// @f4 0x140595cc0  shared/tesforms/character/BGSSceneAction.h:134
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt18By3FFFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[6]) & 0x3fffffff;
}

// @f4 0x140595cd0  shared/tesforms/character/BGSScenePhase.h:117
struct Flags
{
	char pad00[0x10];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool BGSScenePhase_QInheritPhase(const Flags* apThis)
{
	return apThis->ucField;
}

// @f4 0x140595ce0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BGSSceneActionDialogue_FOVDATA_QKey(void* self) { return self; }

// @f4 0x140595cf0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BGSScene_BGSKeywordForm_QKey(void* self) { return self; }

// @f4 0x140595d00  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BGSScene_SCENE_QUESTSTAGEDATA_QKey(void* self) { return self; }

// @f4 0x140595d10  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSSceneActionDialogue(void* self) { return self; }

// @f4 0x140595d20  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSKeywordForm(void* self) { return self; }

// @f4 0x140595d30  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSScene_SCENE_QUESTSTAGEDATA(void* self) { return self; }

// @f4 0x140595d40  game/dialogue/MenuTopic.h:132
struct MenuTopicManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pInputLayer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint16_t unk50;
    uint8_t bLeaveMenuOpen;
    unsigned int QLeaveOpen();
};

unsigned int MenuTopicManager::QLeaveOpen() {
    return bLeaveMenuOpen;
}

// @f4 0x140595d50  shared/tesforms/character/BGSScene.h:382
namespace ns_BGSScene_QLookAhead {
struct BGSScene
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 PhasesA_pBuffer;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 ActorsA_pBuffer;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 ActorFlagsA_pBuffer;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 ActorProgressionFlagsA_pBuffer;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 ActionsA_pBuffer;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 pParentQuest;
    unsigned __int64 pTemplateScene;
    unsigned int uiFlags;
    unsigned char QLookAhead() const;
};
unsigned char BGSScene::QLookAhead() const
{
    unsigned char bits = static_cast<unsigned char>(uiFlags >> 10);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSScene_QLookAhead

// @f4 0x140595d60  shared/tesforms/character/BGSScene.h:580
namespace ns_BGSScene_QNeedsToEnd {
struct BGSScene
{
    uint32_t BGSScene_QNeedsToEnd() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 4; // 0x28
    uint32_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t BGSScene::BGSScene_QNeedsToEnd() const
{
    return flag;
}
}   // namespace ns_BGSScene_QNeedsToEnd

// @f4 0x140595d70  shared/tesforms/character/BGSScene.h:379
// Reasoned: bit 12 of the flags at 0xb8.
struct BGSScene_QNoFollowerIdleChatter_Object
{
    bool BGSScene_QNoFollowerIdleChatter() const;
    bool IsBit() const { return bit12 ? true : false; }

    uint8_t  unk00[0xb8];
    uint32_t unkLow : 12; // 0xb8
    uint32_t bit12 : 1;
    uint32_t unkHigh : 19;
};

bool BGSScene_QNoFollowerIdleChatter_Object::BGSScene_QNoFollowerIdleChatter() const
{
    return IsBit();
}

// @f4 0x140595d80  shared/tesforms/character/BGSScene.h:615
namespace ns_BGSScene_QNoUpdate {
struct BGSScene
{
    uint32_t BGSScene_QNoUpdate() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 10; // 0x28
    uint32_t flag : 1;    // bit 10
};

// Returns flag bit 10.
uint32_t BGSScene::BGSScene_QNoUpdate() const
{
    return flag;
}
}   // namespace ns_BGSScene_QNoUpdate

// @f4 0x140595d90  shared/tesforms/character/BGSScene.h:567
namespace ns_BGSScene_QObserveCombatPause {
struct BGSScene
{
    uint32_t BGSScene_QObserveCombatPause() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 8; // 0x28
    uint32_t flag : 1;    // bit 8
};

// Returns flag bit 8.
uint32_t BGSScene::BGSScene_QObserveCombatPause() const
{
    return flag;
}
}   // namespace ns_BGSScene_QObserveCombatPause

// @f4 0x140595da0  shared/tesforms/character/BGSScene.h:583
namespace ns_BGSScene_QPhaseActionsDone {
struct BGSScene
{
    uint32_t BGSScene_QPhaseActionsDone() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 1; // 0x28
    uint32_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t BGSScene::BGSScene_QPhaseActionsDone() const
{
    return flag;
}
}   // namespace ns_BGSScene_QPhaseActionsDone

// @f4 0x140595db0  shared/tesforms/character/BGSScene.h:338
namespace ns_BGSScene_QPhases {
struct BGSScene {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    void* QPhases();
};

void* BGSScene::QPhases() {
    return &unk30;
}
}   // namespace ns_BGSScene_QPhases

// @f4 0x140595dc0  shared/tesforms/character/BGSScene.h:553
namespace ns_BGSScene_QQueueSceneInactive {
struct BGSScene
{
    uint32_t BGSScene_QQueueSceneInactive() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 20; // 0x28
    uint32_t flag : 1;    // bit 20
};

// Returns flag bit 20.
uint32_t BGSScene::BGSScene_QQueueSceneInactive() const
{
    return flag;
}
}   // namespace ns_BGSScene_QQueueSceneInactive

// @f4 0x140595dd0  shared/tesforms/character/BGSSceneActionStartScene.h:105
namespace ns_BGSSceneActionStartScene_QRunEndEarly {
struct BGSSceneActionStartScene
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int iFlags;
    unsigned char QRunEndEarly() const;
};
unsigned char BGSSceneActionStartScene::QRunEndEarly() const
{
    unsigned char bits = static_cast<unsigned char>(iFlags >> 12);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSSceneActionStartScene_QRunEndEarly

// @f4 0x140595de0  game/ai/PlayerCharacter.h:1382
struct PlayerCharacter_QSceneAllowsDialogueCamera_Struct {
    uint64_t unk00;
    uint8_t unk08[0xd68];
    uint64_t unkD70;
};

extern "C" uint64_t PlayerCharacter_QSceneAllowsDialogueCamera(PlayerCharacter_QSceneAllowsDialogueCamera_Struct* self)
{
    typedef uint64_t (*VFunc)(PlayerCharacter_QSceneAllowsDialogueCamera_Struct*);
    uint64_t result = reinterpret_cast<VFunc>(reinterpret_cast<uint64_t*>(self->unk00)[0x5c])(self);
    if (result != 0) {
        return reinterpret_cast<VFunc>(reinterpret_cast<uint64_t*>(self->unk00)[0x5c])(self);
    }
    return self->unkD70;
}

// @f4 0x140595f50  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableHeapAllocator {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: reasoned
struct ActorRefLinkMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorRefLinkMapTag> ActorRefLinkScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableHeapAllocator(
    ActorRefLinkScatterTable* table,
    ActorRefLinkScatterTable::Entry* entries,
    uint32_t hash,
    ActorRefLinkScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorRefLinkMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorRefLinkMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableHeapAllocator

// @f4 0x140596060  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSScene_BGSKeywordForm {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: reasoned
struct ActorRefSecondaryMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorRefSecondaryMapTag> ActorRefSecondaryScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_BSTScatterTableHeapAllocator(
    ActorRefSecondaryScatterTable* table,
    ActorRefSecondaryScatterTable::Entry* entries,
    uint32_t hash,
    ActorRefSecondaryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorRefSecondaryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorRefSecondaryMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSScene_BGSKeywordForm

// @f4 0x140596170  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSScene_SCENE_QUESTSTAGEDATA {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: reasoned
struct ActorRefTertiaryMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorRefTertiaryMapTag> ActorRefTertiaryScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator(
    ActorRefTertiaryScatterTable* table,
    ActorRefTertiaryScatterTable::Entry* entries,
    uint32_t hash,
    ActorRefTertiaryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorRefTertiaryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorRefTertiaryMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140596280  bscore/BSTArray.inl:1040
void BSTArray_BGSSceneAction_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1405962e0  bscore/BSTArray.inl:1040
void BSTArray_BGSScenePhase_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140596340  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSScene_float {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_float(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSScene_float(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_float(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSScene_float

// @f4 0x140596390  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSScene_BGSKeywordForm {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_BGSKeywordForm(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSScene_BGSKeywordForm(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_BGSKeywordForm(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSScene_BGSKeywordForm

// @f4 0x1405963e0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSScene_SCENE_QUESTSTAGEDATA {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_SCENE_QUESTSTAGEDATA(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSScene_SCENE_QUESTSTAGEDATA(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_SCENE_QUESTSTAGEDATA(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140596430  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSScene_float {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_float(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSScene_float(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_float(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSScene_float

// @f4 0x140596450  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSScene_BGSKeywordForm {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_BGSKeywordForm(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSScene_BGSKeywordForm(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_BGSKeywordForm(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSScene_BGSKeywordForm

// @f4 0x140596470  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSScene_SCENE_QUESTSTAGEDATA {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_SCENE_QUESTSTAGEDATA(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSScene_SCENE_QUESTSTAGEDATA(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_SCENE_QUESTSTAGEDATA(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140596490  bscore/BSTScatterTable.h:1159
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_float(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSScene_float(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_float(a_map, a_map->entries, hash, a_key, &result);
}

// @f4 0x1405964e0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSScene_BGSKeywordForm {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_BGSKeywordForm(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSScene_BGSKeywordForm(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_BGSKeywordForm(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSScene_BGSKeywordForm

// @f4 0x140596530  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSScene_SCENE_QUESTSTAGEDATA {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_SCENE_QUESTSTAGEDATA(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSScene_SCENE_QUESTSTAGEDATA(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSScene_SCENE_QUESTSTAGEDATA(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSScene_SCENE_QUESTSTAGEDATA

// @f4 0x140596580  shared/tesforms/character/BGSScene.cpp:110
namespace ns_SceneResultsCallBack_Save {
struct SceneResultsCallBack;
struct BSStorage;

struct SceneResultsCallBack
{
    uint8_t pad0[0x10];
    int uiSceneFormID; // +0x10
    bool Save(BSStorage& apArg2);
};

struct BSStorage
{
    virtual void vf0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int Write(int, void*);
};

struct StackObj30
{
    uint8_t m0;
    uint8_t m0_hi; // +0x0
    unsigned char m2; // +0x2
};

unsigned char REFREventCallbacks_IEventCallback_Save(void*, void*);
void* BGSNumericIDIndex_SetNumericID(void*, int);

bool SceneResultsCallBack::Save(BSStorage& arkStorage)
{
    StackObj30 formIDIndex;
    unsigned char result = REFREventCallbacks_IEventCallback_Save(this, &arkStorage);
    int value2 = uiSceneFormID;
    formIDIndex.m0 = 0x0; formIDIndex.m0_hi = 0x0;
    formIDIndex.m2 = 0;
    BGSNumericIDIndex_SetNumericID(&formIDIndex, value2);
    if (result != 0)
    {
        int result3 = arkStorage.Write(3, &formIDIndex);
        if (result3 == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_SceneResultsCallBack_Save

// @f4 0x140596630  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableHeapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableHeapAllocator

// @f4 0x140596780  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSScene_BGSKeywordForm(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSScene_BGSKeywordForm(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_BSTScatterTableHeapAllocator

// @f4 0x1405968d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSScene_SCENE_QUESTSTAGEDATA(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSScene_SCENE_QUESTSTAGEDATA(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator

// @f4 0x140596a20  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_float_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSScene_float_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableHeapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSScene_float_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSScene_float_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableHeapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_float_BSTScatterTableHeapAllocator

// @f4 0x140596ab0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_BGSKeywordForm_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSScene_BGSKeywordForm(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSScene_BGSKeywordForm_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSScene_BGSKeywordForm(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_BGSKeywordForm_BSTScatterTableHeapAllocator

// @f4 0x140596b40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator {


// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const*, SCENE_QUESTSTAGEDATA, ...>>  // src: PDB 1.10.155
struct BSTScatterTableBase
{
    uint8_t pad0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterTableEntry* pTerminator;
    uint8_t pad18[8];
    ScatterTableEntry* pTable;
    bool SetAtImpl(const BGSScene** aKey, const SCENE_QUESTSTAGEDATA* aValue);
};

// BSTScatterTableKernel<...>::SetAt  // src: PDB 1.10.155
bool BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(BSTScatterTableBase* self, ScatterTableEntry* pTable, uint32_t uiHash, const BGSScene** aKey,
                   const SCENE_QUESTSTAGEDATA* aValue, NoOpPreviousValueFunctor& previousValue);
// BSTScatterTableBase<...>::Rehash  // src: PDB 1.10.155
void BSTScatterTableBase_Rehash_BGSScene_SCENE_QUESTSTAGEDATA(BSTScatterTableBase* self);
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_uint64(uint32_t* pcrc, uint64_t uiKey, uint32_t uiHash);

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
// Inserts the key/value pair; while the insertion fails the table is rehashed and the insert retried.
bool BSTScatterTableBase::SetAtImpl(const BGSScene** aKey, const SCENE_QUESTSTAGEDATA* aValue)
{
    uint32_t aiCRC;
    BSCRC32_GenerateCRC_uint64(&aiCRC, (uint64_t)*aKey, 0);
    uint32_t uiHash = aiCRC;

    NoOpPreviousValueFunctor functor;
    bool result = BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(this, pTable, uiHash, aKey, aValue, functor);
    while (!result)
    {
        BSTScatterTableBase_Rehash_BGSScene_SCENE_QUESTSTAGEDATA(this);
        result = BSTScatterTableKernel_SetAt_BGSScene_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(this, pTable, uiHash, aKey, aValue, functor);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator

// @f4 0x140596c00  shared/tesforms/character/BGSScene.h:467
namespace ns_BGSScene_SetDialogueCameraDistance {
struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t gap;
    HashEntry* entries;
};

extern HashTable BGSScene_DialogueCameraDistanceOverrideMap_at_8;
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSScene_float_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const float& amount, void* result);
extern void BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableHeapAllocator(HashTable* table);

// Adds a key to a global scatter table when the amount is positive, otherwise removes it.
void BGSScene_SetDialogueCameraDistance(uint64_t key, float afDistance)
{
    if (!(afDistance > 0.0f)) {
        uint32_t& hash = *reinterpret_cast<uint32_t*>(&afDistance);
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        HashEntry* entries = BGSScene_DialogueCameraDistanceOverrideMap_at_8.entries;
        if (entries) {
            HashEntry* entry = &entries[size_t(hash) & (BGSScene_DialogueCameraDistanceOverrideMap_at_8.capacity - 1)];
            if (entry->next) {
                HashEntry* previous = 0;
                do {
                    if (entry->key == key) {
                        HashEntry* following = entry->next;
                        if (following == BGSScene_DialogueCameraDistanceOverrideMap_at_8.chainEnd) {
                            if (previous)
                                previous->next = BGSScene_DialogueCameraDistanceOverrideMap_at_8.chainEnd;
                            entry->next = 0;
                            ++BGSScene_DialogueCameraDistanceOverrideMap_at_8.freeCount;
                            return;
                        }
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
                        following->next = 0;
                        ++BGSScene_DialogueCameraDistanceOverrideMap_at_8.freeCount;
                        return;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != BGSScene_DialogueCameraDistanceOverrideMap_at_8.chainEnd);
            }
        }
    } else {
        uint64_t keyCopy = key;
        uint32_t insertHash;
        uint8_t result;
        BSCRC32_GenerateCRC_uint64(&insertHash, key, 0);
        uint32_t hashValue = insertHash;
        if (!BSTScatterTableKernel_SetAt_BGSScene_float_NoOpPreviousValueFunctor(&BGSScene_DialogueCameraDistanceOverrideMap_at_8, BGSScene_DialogueCameraDistanceOverrideMap_at_8.entries, hashValue, &keyCopy, afDistance, &result)) {
            do {
                BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableHeapAllocator(&BGSScene_DialogueCameraDistanceOverrideMap_at_8);
            } while (!BSTScatterTableKernel_SetAt_BGSScene_float_NoOpPreviousValueFunctor(&BGSScene_DialogueCameraDistanceOverrideMap_at_8, BGSScene_DialogueCameraDistanceOverrideMap_at_8.entries, hashValue, &keyCopy, afDistance, &result));
        }
    }
}
}   // namespace ns_BGSScene_SetDialogueCameraDistance

// @f4 0x140596df0  shared/tesforms/character/BGSScene.h:491
namespace ns_BGSScene_SetMaxDialogueDistance {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSScene;

typedef BSTScatterTableTraits<BGSScene*, float, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSScene*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene*, float,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> BGSScene_PlayerDialogueDistanceOverrideMap_at_8;        // BGSScene -> max dialogue distance

// src: PC_PDB_2019
class BGSScene
{
public:
    void SetMaxDialogueDistance(float afDistance);
};

// src: PC_PDB_2019 0x140596df0
void BGSScene::SetMaxDialogueDistance(float afDistance)
{
    if (!(afDistance > 0.0f))
        BGSScene_PlayerDialogueDistanceOverrideMap_at_8.Remove(this);
    else
        BGSScene_PlayerDialogueDistanceOverrideMap_at_8.SetAt(this, afDistance);
}
}   // namespace ns_BGSScene_SetMaxDialogueDistance

// @f4 0x140596f60  shared/tesforms/character/BGSScene.h:522
namespace ns_BGSScene_SetMaxDialogueFOV {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSScene;

typedef BSTScatterTableTraits<BGSScene*, float, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSScene*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene*, float,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> BGSScene_PlayerDialogueFOVOverrideMap_at_8;        // BGSScene -> max dialogue FOV

// src: PC_PDB_2019
class BGSScene
{
public:
    void SetMaxDialogueFOV(float afFOV);
};

// src: PC_PDB_2019 0x140596f60
void BGSScene::SetMaxDialogueFOV(float afFOV)
{
    if (!(afFOV > 0.0f))
        BGSScene_PlayerDialogueFOVOverrideMap_at_8.Remove(this);
    else
        BGSScene_PlayerDialogueFOVOverrideMap_at_8.SetAt(this, afFOV);
}
}   // namespace ns_BGSScene_SetMaxDialogueFOV

// @f4 0x1405970e0  shared/tesforms/world/TESObjectREFR_Events.h:115
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58* a_previous);
};

struct Owner58
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58* current;
};

void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_SceneResultsCallBack(Owner58* a_this, Handler58* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}

// @f4 0x1429d4b60  shared/tesforms/character/BGSScene.cpp:62
namespace ns_init_BGSScene_AllKeywordDataMap {
extern uint8_t atexit_BGSScene_AllKeywordDataMap;
void* atexit_atonexit(void*);

void* init_BGSScene_AllKeywordDataMap(void) {
    return atexit_atonexit(&atexit_BGSScene_AllKeywordDataMap);
}
}   // namespace ns_init_BGSScene_AllKeywordDataMap

// @f4 0x1429d4b70  shared/tesforms/character/BGSScene.cpp:63
namespace ns_init_BGSScene_AllQuestStageDataMap {
extern uint8_t atexit_BGSScene_AllQuestStageDataMap;
void* atexit_atonexit(void*);

void* init_BGSScene_AllQuestStageDataMap(void) {
    return atexit_atonexit(&atexit_BGSScene_AllQuestStageDataMap);
}
}   // namespace ns_init_BGSScene_AllQuestStageDataMap

// @f4 0x1429d4b80  shared/tesforms/character/BGSScene.cpp:68
namespace ns_init_BGSScene_DialogueCameraDistanceOverrideMap {
extern uint8_t atexit_BGSScene_DialogueCameraDistanceOverrideMap;
void* atexit_atonexit(void*);

void* init_BGSScene_DialogueCameraDistanceOverrideMap(void) {
    return atexit_atonexit(&atexit_BGSScene_DialogueCameraDistanceOverrideMap);
}
}   // namespace ns_init_BGSScene_DialogueCameraDistanceOverrideMap

// @f4 0x1429d4b90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScene {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScene();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScene() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScene);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScene

// @f4 0x1429d4bc0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSScene(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d4bd0  bscore/bstsingleton.h:138
// The three 16-byte blocks hold a lone unit float at offsets 0, 4 and 8
// respectively; the remaining words are cleared.
union InitWord {
    uint64_t all;
    struct { float lo; float hi; } half;
};

struct InitBlock {
    InitWord first;
    InitWord second;
};

extern InitBlock Scaleform_Render_Matrix3x4_float_Identity;
extern InitBlock Scaleform_Render_Matrix3x4_float_Identity_M_1_0;
extern InitBlock Scaleform_Render_Matrix3x4_float_Identity_M_2_0;

void init_Scaleform_Render_Matrix3x4_float_Identity_BGSScene()
{
    Scaleform_Render_Matrix3x4_float_Identity.first.all = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_0.first.all = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_0.second.all = 0;

    Scaleform_Render_Matrix3x4_float_Identity.first.half.lo = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_0.first.half.hi = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_0.second.half.lo = 1.0f;

    Scaleform_Render_Matrix3x4_float_Identity.second.all = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_0.second.all = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_0.first.all = 0;
}

// @f4 0x1429d4c20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScene {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScene;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScene(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScene);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScene

// @f4 0x1429d4c30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSScene {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSScene;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSScene(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSScene);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSScene

// @f4 0x1429d4c40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScene {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScene;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScene(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScene);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScene

// @f4 0x1429d4c50  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSScene;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSScene(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSScene);
}

// @f4 0x1429d4c60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSScene {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSScene;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSScene(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSScene);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSScene

// @f4 0x1429d4c70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScene {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScene;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScene(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScene);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScene

// @f4 0x1429d4c80  shared/tesforms/character/BGSScene.cpp:69
namespace ns_init_BGSScene_PlayerDialogueDistanceOverrideMap {
extern uint8_t atexit_BGSScene_PlayerDialogueDistanceOverrideMap;
void* atexit_atonexit(void*);

void* init_BGSScene_PlayerDialogueDistanceOverrideMap(void) {
    return atexit_atonexit(&atexit_BGSScene_PlayerDialogueDistanceOverrideMap);
}
}   // namespace ns_init_BGSScene_PlayerDialogueDistanceOverrideMap

// @f4 0x1429d4c90  shared/tesforms/character/BGSScene.cpp:70
namespace ns_init_BGSScene_PlayerDialogueFOVOverrideMap {
extern uint8_t atexit_BGSScene_PlayerDialogueFOVOverrideMap;
void* atexit_atonexit(void*);

void* init_BGSScene_PlayerDialogueFOVOverrideMap(void) {
    return atexit_atonexit(&atexit_BGSScene_PlayerDialogueFOVOverrideMap);
}
}   // namespace ns_init_BGSScene_PlayerDialogueFOVOverrideMap

// @f4 0x1429d4ca0  shared/tesforms/character/BGSScene.cpp:145
namespace ns_init_SceneResultsCallBack_sCallbackTypeC {
class BSFixedString;

extern BSFixedString SceneResultsCallBack_sCallbackTypeC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_SceneResultsCallBack_sCallbackTypeC();
extern int atexit_atonexit(void (*cleanup)());

void init_SceneResultsCallBack_sCallbackTypeC()
{
    BSFixedString_ctor_char(&SceneResultsCallBack_sCallbackTypeC, "SceneResults");
    atexit_atonexit(atexit_SceneResultsCallBack_sCallbackTypeC);
}
}   // namespace ns_init_SceneResultsCallBack_sCallbackTypeC

// @f4 0x1429d4cd0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSScene {
extern float DEG_1_BGSScene;
extern float real_41700000;
extern float DEG_15_BGSScene;

void init_DEG_15_BGSScene()
{
	DEG_15_BGSScene = real_41700000 * DEG_1_BGSScene;
}
}   // namespace ns_init_DEG_15_BGSScene

// @f4 0x1429d4cf0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSScene {
extern float DEG_TO_RAD_BGSScene;
extern float DEG_1_BGSScene;

void init_DEG_1_BGSScene()
{
    DEG_1_BGSScene = DEG_TO_RAD_BGSScene;
}
}   // namespace ns_init_DEG_1_BGSScene

// @f4 0x1429d4d10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSScene[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSScene()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSScene, 0);
}

// @f4 0x1429d4d20  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSScene {
extern float fHk2BSScaleSC_BGSScene;
extern float fBS2HkScaleSC_BGSScene;

float init_bhkConvert_fBS2HkScaleSC_BGSScene()
{
    fBS2HkScaleSC_BGSScene = 1.0f / fHk2BSScaleSC_BGSScene;
    return 1.0f / fHk2BSScaleSC_BGSScene;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSScene

// @f4 0x1429d4d40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScene {
extern float DEG_15_BGSScene;
extern float fMaxAngleToConsiderForwardC_BGSScene;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScene()
{
    fMaxAngleToConsiderForwardC_BGSScene = DEG_15_BGSScene;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScene

// @f4 0x1429d4d60  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSScene {
extern float DEG_15_BGSScene;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSScene;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSScene()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSScene = DEG_15_BGSScene;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSScene

// @f4 0x1429d4d80  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSScene {
extern float DEG_1_BGSScene;
extern float fSmallAngleS_BGSScene;

void init_Movement_Constants_fSmallAngleS_BGSScene()
{
    fSmallAngleS_BGSScene = DEG_1_BGSScene;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSScene

// @f4 0x1429d4da0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSScene {
extern float DEG_1_BGSScene;
extern float fSmallAngleSpeedS_BGSScene;

void init_Movement_Constants_fSmallAngleSpeedS_BGSScene()
{
    fSmallAngleSpeedS_BGSScene = DEG_1_BGSScene;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSScene

// @f4 0x1429d4dc0  shared/tesforms/character/BGSScene.cpp:86
namespace ns_init_sSceneFactory {
extern char sSceneFactory;
void IFormFactory_RegisterFormFactory(unsigned char type, void *factory);
void atexit_sSceneFactory();
void atexit_atonexit(void (*callback)());

void init_sSceneFactory()
{
    IFormFactory_RegisterFormFactory(0x7e, &sSceneFactory);
    atexit_atonexit(atexit_sSceneFactory);
}
}   // namespace ns_init_sSceneFactory

// @f4 0x1429d4df0  shared/tesforms/character/BGSScene.cpp:146
namespace ns_init_sSceneResultsCallbackFactory {
const char* BSFixedString_QString(void* name);
void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* factory);
int atexit_atonexit(void (*handler)());
void atexit_sSceneResultsCallbackFactory();

extern char SceneResultsCallBack_sCallbackTypeC;
extern void* sSceneResultsCallbackFactory;
extern char sSceneResultsCallbackFactory_pType_0[0x50];
extern void* sSceneResultsCallbackFactory_pNext;
extern void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneResultsCallBack[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void init_sSceneResultsCallbackFactory()
{
    const char* name = BSFixedString_QString(&SceneResultsCallBack_sCallbackTypeC);
    sSceneResultsCallbackFactory = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneResultsCallBack;
    sSceneResultsCallbackFactory_pNext = 0;
    strncpy_s(sSceneResultsCallbackFactory_pType_0, 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&sSceneResultsCallbackFactory);
    atexit_atonexit(atexit_sSceneResultsCallbackFactory);
}
}   // namespace ns_init_sSceneResultsCallbackFactory

// @f4 0x1429d4e50  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSScene;
extern float vBS2HkScaleSC_BGSScene;
extern float vBS2HkScaleSC_m128_f32_1_BGSScene;
extern float vBS2HkScaleSC_m128_f32_2_BGSScene;

// Copies one float constant into three consecutive float globals.
void init_bhkConvert_vBS2HkScaleSC_BGSScene()
{
    float value = fBS2HkScaleSC_BGSScene;
    vBS2HkScaleSC_BGSScene = value;
    vBS2HkScaleSC_m128_f32_1_BGSScene = value;
    vBS2HkScaleSC_m128_f32_2_BGSScene = value;
}

// @f4 0x1429d4e80  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSScene {
extern float fHk2BSScaleSC_BGSScene;
extern float vHk2BSScaleSC_BGSScene;
extern float vHk2BSScaleSC_m128_f32_1_BGSScene;
extern float vHk2BSScaleSC_m128_f32_2_BGSScene;

void init_bhkConvert_vHk2BSScaleSC_BGSScene()
{
	vHk2BSScaleSC_BGSScene = fHk2BSScaleSC_BGSScene;
	vHk2BSScaleSC_m128_f32_1_BGSScene = fHk2BSScaleSC_BGSScene;
	vHk2BSScaleSC_m128_f32_2_BGSScene = fHk2BSScaleSC_BGSScene;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSScene

// @f4 0x142b6dcc0
namespace ns_atexit_BGSScene_AllKeywordDataMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSScene_AllKeywordDataMap_at_8;
void BSTScatterTableBase_dtor_BGSScene_BGSKeywordForm(void *object);

void atexit_BGSScene_AllKeywordDataMap() { BSTScatterTableBase_dtor_BGSScene_BGSKeywordForm(&BGSScene_AllKeywordDataMap_at_8); }
}   // namespace ns_atexit_BGSScene_AllKeywordDataMap

// @f4 0x142b6dcd0
namespace ns_atexit_BGSScene_AllQuestStageDataMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSScene_AllQuestStageDataMap_at_8;
void BSTScatterTableBase_dtor_BGSScene_SCENE_QUESTSTAGEDATA(void *object);

void atexit_BGSScene_AllQuestStageDataMap() { BSTScatterTableBase_dtor_BGSScene_SCENE_QUESTSTAGEDATA(&BGSScene_AllQuestStageDataMap_at_8); }
}   // namespace ns_atexit_BGSScene_AllQuestStageDataMap

// @f4 0x142b6dce0
namespace ns_atexit_BGSScene_DialogueCameraDistanceOverrideMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSScene_DialogueCameraDistanceOverrideMap_at_8;
void BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableHeapAllocator(void *object);

void atexit_BGSScene_DialogueCameraDistanceOverrideMap() { BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableHeapAllocator(&BGSScene_DialogueCameraDistanceOverrideMap_at_8); }
}   // namespace ns_atexit_BGSScene_DialogueCameraDistanceOverrideMap

// @f4 0x142b6dcf0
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

// @f4 0x142b6dd50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScene {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScene()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScene

// @f4 0x142b6dd60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSScene {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSScene()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSScene

// @f4 0x142b6dd70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScene {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScene()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScene

// @f4 0x142b6dd80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSScene {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSScene()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSScene

// @f4 0x142b6dd90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSScene {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSScene()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSScene

// @f4 0x142b6dda0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScene {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScene()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScene

// @f4 0x142b6ddb0
namespace ns_atexit_BGSScene_PlayerDialogueDistanceOverrideMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSScene_PlayerDialogueDistanceOverrideMap_at_8;
void BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableHeapAllocator(void *object);

void atexit_BGSScene_PlayerDialogueDistanceOverrideMap() { BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableHeapAllocator(&BGSScene_PlayerDialogueDistanceOverrideMap_at_8); }
}   // namespace ns_atexit_BGSScene_PlayerDialogueDistanceOverrideMap

// @f4 0x142b6ddc0
namespace ns_atexit_BGSScene_PlayerDialogueFOVOverrideMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSScene_PlayerDialogueFOVOverrideMap_at_8;
void BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableHeapAllocator(void *object);

void atexit_BGSScene_PlayerDialogueFOVOverrideMap() { BSTScatterTableBase_dtor_BGSScene_float_BSTScatterTableHeapAllocator(&BGSScene_PlayerDialogueFOVOverrideMap_at_8); }
}   // namespace ns_atexit_BGSScene_PlayerDialogueFOVOverrideMap

// @f4 0x142b6ddd0
namespace ns_atexit_SceneResultsCallBack_sCallbackTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SceneResultsCallBack_sCallbackTypeC;
void BSFixedString_dtor(void *object);

void atexit_SceneResultsCallBack_sCallbackTypeC() { BSFixedString_dtor(&SceneResultsCallBack_sCallbackTypeC); }
}   // namespace ns_atexit_SceneResultsCallBack_sCallbackTypeC

// @f4 0x142b6de10
namespace ns_atexit_sSceneResultsCallbackFactory {
extern unsigned char REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneResultsCallBack[];
extern void* sSceneResultsCallbackFactory;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void atexit_sSceneResultsCallbackFactory()
{
    sSceneResultsCallbackFactory = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneResultsCallBack;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&sSceneResultsCallbackFactory);
    REFREventCallbacks_IEventCallbackFactory_dtor(&sSceneResultsCallbackFactory);
}
}   // namespace ns_atexit_sSceneResultsCallbackFactory
