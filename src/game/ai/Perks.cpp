// Functions of game/ai/Perks in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/PointerEntry.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "Actor.h"
#include "shared/BSTArrayIterator.h"
#include "types/BGSPerk.h"
#include "types/PerkRankData.h"

// @f4 0x1409c87e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Perks_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool Perks_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_Perks_lambda_3917b636_operator_call

// @f4 0x1409c8830  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Perks_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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

// @f4 0x1409c8880  game/ai/Perks.cpp:33
namespace ns_Perks_dtor {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void Perks_dtor(int64_t *self)

{
  int64_t *value1;

  value1 = (int64_t *)*self;
  if ((value1 != (int64_t *)0x0) && (*value1 != 0)) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
    *(uint32_t *)(value1 + 2) = 0;
  }
  value1 = (int64_t *)*self;
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
  }
  value1 = (int64_t *)self[2];
  if ((value1 != (int64_t *)0x0) && (*value1 != 0)) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
    *(uint32_t *)(value1 + 2) = 0;
  }
  value1 = (int64_t *)self[2];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
  }
  value1 = (int64_t *)self[1];
  if ((value1 != (int64_t *)0x0) && (*value1 != 0)) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
    *(uint32_t *)(value1 + 2) = 0;
  }
  value1 = (int64_t *)self[1];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
  }
  return;
}
}   // namespace ns_Perks_dtor

// @f4 0x1409c8a00  game/ai/Perks.cpp:212
namespace ns_Perks_AddPerk {
class BGSPerk;
class PerkRankData;
class ReferenceCountedPerk;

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

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* initState);
};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                               uint32_t capacity, uint32_t itemSize);

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:

    unsigned int Find(const T& value) const
    {
        unsigned int found = -1;
        for (unsigned int i = 0; i < size; ++i) {
            if (found != static_cast<unsigned int>(-1))
                break;
            if (static_cast<const T*>(data)[i] == value)
                found = i;
        }
        return found;
    }

    void Add(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != static_cast<unsigned int>(-1)) {
            T* item = static_cast<T*>(data) + index;
            if (item)
                *item = value;
        }
    }
};

class Perks {
public:
    void AddPerk(Actor& owner, BGSPerk* perk, unsigned char rank);

private:
    bool AddPerkImpl(Actor& owner, BGSPerk* perk, unsigned char rank);

    BSTArray<PerkRankData*>* perkRanks;
    BSTArray<BGSPerk*>* permanentPerks;
    BSTArray<ReferenceCountedPerk>* temporaryPerks;
};

// src: PC_PDB_2019 0x1409c8a00
void Perks::AddPerk(Actor& arOwner, BGSPerk* apPerk, unsigned char acRank)
{
    AddPerkImpl(arOwner, apPerk, acRank);
    typedef BSTArray<BGSPerk*> PerkArray;
    PerkArray* perks = permanentPerks;
    if (!perks) {
        void* storage = MemoryManager::GetSingleton().Allocate(sizeof(PerkArray), 0, false);
        if (storage) {
            perks = static_cast<PerkArray*>(storage);
            BSTArrayHeapAllocator_ctor(perks);
            BSTArrayBase_ctor(perks);
            const BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(perks);
            BSTArrayBase_InitialReserve(perks, allocator, 4, sizeof(BGSPerk*));
        } else {
            perks = nullptr;
        }
    }
    permanentPerks = perks;
    if (perks->Find(apPerk) == static_cast<unsigned int>(-1))
        perks->Add(apPerk);
}
}   // namespace ns_Perks_AddPerk

// @f4 0x1409c8b30  game/ai/Perks.cpp:248
namespace ns_Perks_RemovePerk {
class BGSPerk;
extern "C" void* TaskQueueInterface_pInstance;
extern "C" void TaskQueueInterface_QueueRemovePerk(void* self, void* a2, void* a3, int a4);

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

struct Perks {
    Node* pPerkRankA;
    Node* pPermanentPerksA;
    Node* pTemporaryPerksA;
};

extern "C" void Perks_RemovePerk(Perks* self, void* arOwner, BGSPerk* apPerk)
{
    if (apPerk == nullptr) {
        return;
    }
    Node* n = self->pPerkRankA;
    if (n != nullptr && n->unk10 != 0) {
        TaskQueueInterface_QueueRemovePerk(TaskQueueInterface_pInstance, arOwner, apPerk, 0);
        return;
    }
    n = self->pPermanentPerksA;
    if (n != nullptr && n->unk10 != 0) {
        TaskQueueInterface_QueueRemovePerk(TaskQueueInterface_pInstance, arOwner, apPerk, 0);
        return;
    }
    n = self->pTemporaryPerksA;
    if (n == nullptr || n->unk10 == 0) {
        return;
    }
    TaskQueueInterface_QueueRemovePerk(TaskQueueInterface_pInstance, arOwner, apPerk, 0);
}
}   // namespace ns_Perks_RemovePerk

// @f4 0x1409c8b80  game/ai/Perks.cpp:300
namespace ns_Perks_AddTemporaryPerk {

struct ReferenceCountedPerk {
    BGSPerk* pPerk;
    unsigned int uiRefCount;
};

extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern void BSTArrayHeapAllocator_ctor(void* self) throw();
extern void BSTArrayBase_ctor(void* self) throw();
struct ArrayFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    T& operator[](unsigned i) { return GetData()[i]; }
    bool empty() const { return size == 0; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(empty() ? 0 : GetData()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(empty() ? 0 : GetData() + size); }

    void Reserve(uint32_t auiCount) {
        ArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        InitialReserve(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), auiCount, sizeof(T));
    }
    template <class U> unsigned int Add(U apItem);
};

template <class T, class U> static __forceinline unsigned int FindIndex(BSTArray<T, BSTArrayHeapAllocator>& arr, U apItem) {
    unsigned int index = (unsigned int)-1;
    unsigned int count = arr.size;
    for (unsigned int i = 0; i < count && index == (unsigned int)-1; ++i) {
        if (arr[i] == apItem)
            index = i;
    }
    return index;
}

class Perks {
public:
    void AddTemporaryPerk(Actor& arOwner, BGSPerk* apPerk);

    BSTArray<void*, BSTArrayHeapAllocator>* pPerkRankA;
    BSTArray<BGSPerk*, BSTArrayHeapAllocator>* pPermanentPerksA;
    BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>* pTemporaryPerksA;

private:
    bool AddPerkImpl(Actor& arOwner, BGSPerk* apPerk, unsigned char acRank);
};

typedef BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator> PerkArray;
static __forceinline PerkArray* Construct(void* apMemory) {
    PerkArray* pArray = static_cast<PerkArray*>(apMemory);
    BSTArrayHeapAllocator_ctor(pArray);
    BSTArrayBase_ctor(static_cast<BSTArrayBase*>(pArray));
    pArray->Reserve(4);
    return pArray;
}

// src: PC_PDB_2019 0x1409c8b80
void Perks::AddTemporaryPerk(Actor& arOwner, BGSPerk* apPerk) {
    if (!apPerk)
        return;
    PerkArray* pArray = pTemporaryPerksA;
    if (!pArray) {
        void* pMemory = MemoryManager::Instance().Allocate(sizeof(PerkArray), 0, false);
        pArray = pMemory ? Construct(pMemory) : 0;
    }
    pTemporaryPerksA = pArray;
    for (ReferenceCountedPerk& perk : *pArray) {
        if (perk.pPerk == apPerk) {
            ++perk.uiRefCount;
            return;
        }
    }
    pArray->Add(apPerk);
    if (!pPermanentPerksA || FindIndex(*pPermanentPerksA, apPerk) == (unsigned int)-1)
        AddPerkImpl(arOwner, apPerk, 1);
}
}   // namespace ns_Perks_AddTemporaryPerk

// @f4 0x1409c8cf0  game/ai/Perks.cpp:324
class EventSource;
class EventSink;
class EventManager;

extern EventManager* TaskQueueInterface_pInstance;  // the manager singleton

void TaskQueueInterface_QueueRemovePerk(EventManager* manager, EventSource* source, EventSink* sink, bool flag);

// src: reasoned name. Registers a non-null sink for the source with the manager (flag = true).
void Perks_RemoveTemporaryPerk(void* unused, EventSource* source, EventSink* sink)
{
    if (sink) {
        TaskQueueInterface_QueueRemovePerk(TaskQueueInterface_pInstance, source, sink, true);
    }
}

// @f4 0x1409c8d10  game/ai/Perks.cpp:50
namespace ns_Perks_ForEachPerk {
void BSTArray_PerkRankData_BSTArrayHeapAllocator_ForEach_PerkRankVisitor(void* apObject);

void Perks_ForEachPerk(void** apThis)
{
	if (*apThis)
		BSTArray_PerkRankData_BSTArrayHeapAllocator_ForEach_PerkRankVisitor(*apThis);
}
}   // namespace ns_Perks_ForEachPerk

// @f4 0x1409c8d30  game/ai/Perks.cpp:333
namespace ns_Perks_ApplyPerksFromBase {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator; Q14: nothrow
void BSTArrayBase_ctor(BSTArrayBase* apThis) throw();            // BSTArrayBase::BSTArrayBase; Q14: nothrow
bool BSTArrayBase_InitialReserve(BSTArrayBase* apThis, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount, uint32_t auiItemSize) throw();   // BSTArrayBase::InitialReserve; Q14: nothrow

namespace BSContainer { enum ForEachResult { STOP = 0, CONTINUE = 1 }; }

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    __forceinline BSTArray(uint32_t auiReserve)
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        BSTArrayBase_InitialReserve(this, kFunctor, auiReserve, sizeof(T));
    }
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }

    template <class F>
    void ForEach(F& arFunctor) const
    {
        T* p = begin();
        T* pEnd = end();
        for (; p != pEnd; ++p)
            if (arFunctor(*p) != BSContainer::CONTINUE)
                break;
    }
};

class BGSPerk;
struct PerkRankData;
struct ReferenceCountedPerk;

class PerkRankVisitor
{
public:
    virtual BSContainer::ForEachResult operator()(PerkRankData* apData);
};

class BGSPerk
{
public:
    class ApplyPerksVisitor : public PerkRankVisitor
    {
    public:
        ApplyPerksVisitor(Actor& arOwner) : pOwner(&arOwner) {}
        virtual BSContainer::ForEachResult operator()(PerkRankData* apData);
        Actor* pOwner;
    };
};

class Perks
{
public:
    void ApplyPerksFromBase(Actor& arOwner);
    BSTArray<PerkRankData*>* pPerkRankA;          // 00
    BSTArray<BGSPerk*>* pPermanentPerksA;         // 08
    BSTArray<ReferenceCountedPerk>* pTemporaryPerksA;   // 10
};

// src: PC_PDB_2019 0x1409c8d30
void Perks::ApplyPerksFromBase(Actor& arOwner)
{
    BSTArray<PerkRankData*>* pArray = pPerkRankA;
    if (!pArray)
        pArray = new BSTArray<PerkRankData*>(4);
    pPerkRankA = pArray;
    BGSPerk::ApplyPerksVisitor visitor(arOwner);
    if (pArray)
        pArray->ForEach(visitor);
}
}   // namespace ns_Perks_ApplyPerksFromBase

// @f4 0x1409c8e50  game/ai/Perks.cpp:259
namespace ns_Perks_DoRemovePerk {

struct ReferenceCountedPerk {
    BGSPerk* pPerk;
    unsigned int uiRefCount;
};

extern bool FindReferenceCountedPerk(const ReferenceCountedPerk* self, BGSPerk* apPerk);


template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    T& operator[](unsigned i) { return GetData()[i]; }
    bool empty() const { return size == 0; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(empty() ? 0 : GetData()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(empty() ? 0 : GetData() + size); }

    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

template <class T, class U> static __forceinline unsigned int FindIndex(BSTArray<T, BSTArrayHeapAllocator>& arr, U apItem) {
    unsigned int index = (unsigned int)-1;
    unsigned int count = arr.size;
    for (unsigned int i = 0; i < count && index == (unsigned int)-1; ++i) {
        if (arr[i] == apItem)
            index = i;
    }
    return index;
}

static __forceinline bool operator==(const ReferenceCountedPerk& arPerk, BGSPerk* apPerk) {
    return FindReferenceCountedPerk(&arPerk, apPerk);
}

class Perks {
public:
    void DoRemovePerk(Actor& arOwner, BGSPerk* apPerk, bool abTemporary);

    BSTArray<void*, BSTArrayHeapAllocator>* pPerkRankA;
    BSTArray<BGSPerk*, BSTArrayHeapAllocator>* pPermanentPerksA;
    BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>* pTemporaryPerksA;

private:
    void RemovePerkImpl(Actor& arOwner, BGSPerk* apPerk);
};

// src: PC_PDB_2019 0x1409c8e50
void Perks::DoRemovePerk(Actor& arOwner, BGSPerk* apPerk, bool abTemporary) {
    if (!apPerk)
        return;
    if (!abTemporary) {
        if (!pTemporaryPerksA || FindIndex(*pTemporaryPerksA, apPerk) == (unsigned int)-1)
            RemovePerkImpl(arOwner, apPerk);
        if (pPermanentPerksA) {
            unsigned int index = FindIndex(*pPermanentPerksA, apPerk);
            if (index < (unsigned int)-1)
                pPermanentPerksA->RemoveFast(index, 1);
        }
    } else if (pTemporaryPerksA) {
        unsigned int index = 0;
        for (ReferenceCountedPerk& perk : *pTemporaryPerksA) {
            if (perk.pPerk == apPerk) {
                if (--perk.uiRefCount == 0 && index < (unsigned int)-1) {
                    pTemporaryPerksA->RemoveFast(index, 1);
                    if (!pPermanentPerksA || FindIndex(*pPermanentPerksA, apPerk) == (unsigned int)-1)
                        RemovePerkImpl(arOwner, apPerk);
                }
                return;
            }
            ++index;
        }
    }
}
}   // namespace ns_Perks_DoRemovePerk

// @f4 0x1409c9020  game/ai/Perks.cpp:344
namespace ns_Perks_SaveGame {


// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (PerkRankData)
struct PerkRankData
{
    // src: reasoned name
    BGSPerk* pPerk;         // 00
    // src: reasoned name
    int8_t cRank;           // 08
};

// src: PC_PDB_2019 (ReferenceCountedPerk)
struct ReferenceCountedPerk
{
    // src: reasoned name
    BGSPerk* pPerk;         // 00
    // src: reasoned name
    uint32_t uiRefCount;    // 08
};

// src: PC_PDB_2019 (Perks)
class Perks
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSTArray<PerkRankData*>* pPerkRankA;                // 00
    BSTArray<BGSPerk*>* pPermanentPerksA;               // 08
    BSTArray<ReferenceCountedPerk>* pTemporaryPerksA;   // 10
};

// src: PC_PDB_2019 0x1409c9020
void Perks::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    {
        const uint32_t count = pPerkRankA ? pPerkRankA->size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            PerkRankData* const& rank = (*pPerkRankA)[i];
            apSaveGameBuffer->SaveFormID(rank->pPerk, 0);
            apSaveGameBuffer->Write(rank->cRank);
        }
    }
    {
        const uint32_t count = pPermanentPerksA ? pPermanentPerksA->size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i)
            apSaveGameBuffer->SaveFormID((*pPermanentPerksA)[i], 0);
    }
    {
        const uint32_t count = pTemporaryPerksA ? pTemporaryPerksA->size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            const ReferenceCountedPerk& perk = (*pTemporaryPerksA)[i];
            apSaveGameBuffer->SaveFormID(perk.pPerk, 0);
            apSaveGameBuffer->Write(perk.uiRefCount);
        }
    }
}
}   // namespace ns_Perks_SaveGame

// @f4 0x1409c9190  game/ai/Perks.cpp:363
namespace ns_Perks_LoadGame {
class BGSLoadFormBuffer;
// Loads three perk lists from a save stream: perks with a rank, plain perks, and perks with a value.


struct PerkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct PerkRankEntry {
    BGSPerk* perk;  // 00
    uint8_t rank;   // 08
};

struct PerkValueEntry {
    BGSPerk* perk;   // 00
    uint32_t value;  // 08
};

struct Perks {
    PerkArray* pPerkRankA;   // 00
    PerkArray* pPermanentPerksA;       // 08
    PerkArray* pTemporaryPerksA;  // 10
    void LoadGame(BGSLoadFormBuffer* stream);
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_SetSize(PerkArray* array, uint32_t count);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream);
void BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* formID);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* dest, uint32_t size, uint32_t count);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

static inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}


static inline void SetSize(PerkArray* array, uint32_t count)
{
    bool ok = true;
    if (count != array->size && count > array->capacity) {
        if (array->capacity == 0)
            ok = BSTArrayHeapAllocator_Allocate(array, count, 8);
        else
            ok = BSTArrayHeapAllocator_Reallocate(array, count, array->size, 0, 0, 8);
    }
    if (ok)
        array->size = count;
}

static inline uint32_t ReadFormID(void* stream)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(stream, &formID);
    return formID;
}

static inline PerkRankEntry* NewEntry()
{
    PerkRankEntry* entry = (PerkRankEntry*)HeapAllocate(sizeof(PerkRankEntry));
    if (entry) {
        entry->perk = 0;
        entry->rank = 1;
    } else
        entry = 0;
    return entry;
}

void Perks::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (count) {
        PerkArray* array = pPerkRankA;
        if (!array) {
            array = (PerkArray*)HeapAllocate(sizeof(PerkArray));
            if (array) {
                BSTArrayHeapAllocator_ctor(array);
                BSTArrayBase_ctor(array);
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
                BSTArrayBase_InitialReserve(array, &functor, 0, 8);
            } else {
                array = 0;
            }
        }
        pPerkRankA = array;
        SetSize(array, count);
        for (uint32_t i = 0; i < count; ++i) {
            PerkRankEntry** data = (PerkRankEntry**)pPerkRankA->data;
            PerkRankEntry*& slot = data[i];
            PerkRankEntry* entry = NewEntry();
            slot = entry;
            uint32_t formID = ReadFormID(apLoadGameBuffer);
            entry->perk = dynamic_cast<BGSPerk*>(TESForm_GetFormByNumericID(formID));
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data[i]->rank, 1, 1);
        }
    }

    count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (count) {
        PerkArray* array = pPermanentPerksA;
        if (!array) {
            array = (PerkArray*)HeapAllocate(sizeof(PerkArray));
            if (array) {
                BSTArrayHeapAllocator_ctor(array);
                BSTArrayBase_ctor(array);
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
                BSTArrayBase_InitialReserve(array, &functor, 0, 8);
            } else {
                array = 0;
            }
        }
        pPermanentPerksA = array;
        SetSize(array, count);
        for (uint32_t i = 0; i < count; ++i) {
            BGSPerk** data = (BGSPerk**)pPermanentPerksA->data;
            BGSPerk*& slot = data[i];
            uint32_t formID = ReadFormID(apLoadGameBuffer);
            slot = dynamic_cast<BGSPerk*>(TESForm_GetFormByNumericID(formID));
        }
    }

    count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (count) {
        PerkArray* array = pTemporaryPerksA;
        if (!array) {
            array = (PerkArray*)HeapAllocate(sizeof(PerkArray));
            if (array) {
                BSTArrayHeapAllocator_ctor(array);
                BSTArrayBase_ctor(array);
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
                BSTArrayBase_InitialReserve(array, &functor, 0, 0x10);
            } else {
                array = 0;
            }
        }
        pTemporaryPerksA = array;
        BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_SetSize(array, count);
        for (uint32_t i = 0; i < count; ++i) {
            PerkValueEntry* data = (PerkValueEntry*)pTemporaryPerksA->data;
            PerkValueEntry& e = data[i];
            uint32_t formID = ReadFormID(apLoadGameBuffer);
            e.perk = dynamic_cast<BGSPerk*>(TESForm_GetFormByNumericID(formID));
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &e.value, 4, 4);
        }
    }
}
}   // namespace ns_Perks_LoadGame

// @f4 0x1409c95d0  game/ai/Perks.cpp:165
namespace ns_Perks_AddPerkImpl {
// src: PC_PDB_2019 0x1409c95d0

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

static inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return !size ? 0 : (T*)this->data; }
    T* end() { return !size ? 0 : (T*)this->data + size; }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i) {
            if (static_cast<const T*>(this->data)[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    __forceinline void push_back(T aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != (uint32_t)-1)
            new (&static_cast<T*>(this->data)[index]) T(aItem);
    }
};

class Actor;
class BGSPerk;

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class PerkRankData {
public:
    PerkRankData() : pPerk(0), cCurrentRank(1) {}

    BGSPerk* pPerk;
    uint8_t cCurrentRank;
};

class PerkRankVisitor {
public:
    virtual BSContainer::ForEachResult operator()(PerkRankData* apEntry) = 0;
};

class BGSPerk {
public:
    class AddPerkVisitor : public PerkRankVisitor {
    public:
        AddPerkVisitor(Actor* apActor, BGSPerk* apPerk, uint8_t acRank) : pActor(apActor), pPerk(apPerk), cRank(acRank), bFound(false) {}
        BSContainer::ForEachResult operator()(PerkRankData* apEntry);

        Actor* pActor;
        BGSPerk* pPerk;
        uint8_t cRank;
        bool bFound;
    };

    char pad00[0x5a];
    uint8_t cNumRanks;
};

class Actor {
public:
    uint8_t GetPerkRank(const BGSPerk* apPerk);
};

class TaskQueueInterface {
public:
    void QueueApplyPerk(Actor* apActor, BGSPerk* apPerk, uint8_t acOldRank, uint8_t acNewRank);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

typedef BSTArray<PerkRankData*, BSTArrayHeapAllocator> PerkRankArray;
PerkRankArray* CheckAllocArray_PerkRankData(PerkRankArray* apArray, uint32_t auiCount);

class Perks {
public:
    bool AddPerkImpl(Actor& arOwner, BGSPerk* apPerk, unsigned char acRank);

    void ForEachPerkRank(PerkRankVisitor& arVisitor)
    {
        if (pPerkRanks) {
            for (PerkRankData* pEntry : *pPerkRanks) {
                if (arVisitor(pEntry) != BSContainer::kContinue)
                    break;
            }
        }
    }

    PerkRankArray* pPerkRanks;
    void* pad08;
    void* pad10;
};

bool Perks::AddPerkImpl(Actor& arOwner, BGSPerk* apPerk, unsigned char acRank)
{
    if (apPerk) {
        if (!acRank)
            acRank = arOwner.GetPerkRank(apPerk) + 1;
        if (apPerk->cNumRanks >= acRank) {
            BGSPerk::AddPerkVisitor visitor(&arOwner, apPerk, acRank);
    ForEachPerkRank(visitor);
    if (visitor.bFound)
        return false;
    PerkRankData* pData = new (HeapAllocate(sizeof(PerkRankData))) PerkRankData();
    pData->pPerk = apPerk;
    uint8_t cMax = apPerk->cNumRanks;
        pData->cCurrentRank = acRank < cMax ? acRank : cMax;
    if (!pPerkRanks || pPerkRanks->Find(pData) == (uint32_t)-1) {
        pPerkRanks = CheckAllocArray_PerkRankData(pPerkRanks, 4);
        pPerkRanks->push_back(pData);
    }
    TaskQueueInterface_pInstance->QueueApplyPerk(&arOwner, apPerk, 0, acRank);
    return true;
        }
    }
    return false;
}
}   // namespace ns_Perks_AddPerkImpl

// @f4 0x1409c97f0  game/ai/Perks.cpp:226
namespace ns_Perks_RemovePerkImpl {

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data) + size); }
};

// Visits the perk rank entries of an actor.
class PerkRankVisitor
{
public:
    virtual BSContainer::ForEachResult operator()(PerkRankData* apRankData) = 0;
};

inline void VisitPerkRanks(const BSTArray<PerkRankData*>& arRanks, PerkRankVisitor& arVisitor)
{
    for (PerkRankData* pRankData : arRanks)
    {
        if (arVisitor(pRankData) != BSContainer::kContinue)
            break;
    }
}

class BGSPerk
{
public:
    // Finds the rank entry that belongs to one perk.
    class FindPerkInRanksVisitor : public PerkRankVisitor
    {
    public:
        explicit FindPerkInRanksVisitor(BGSPerk* apPerk) : pPerk(apPerk), pFound(0) {}

        virtual BSContainer::ForEachResult operator()(PerkRankData* apRankData);

        BGSPerk* pPerk;
        PerkRankData* pFound;
    };

    void RemovePerk(Actor* apActor);
};


void RemoveFirstEqual_PerkRankData_BSTArrayHeapAllocator_PerkRankData(BSTArray<PerkRankData*>& arArray, PerkRankData* const& arValue);

class Perks
{
public:
    void RemovePerkImpl(Actor& arOwner, BGSPerk* apPerk);

    BSTArray<PerkRankData*>* pPerkRankA;
    void* pPermanentPerksA;
    void* pTemporaryPerksA;
};

// src: PC_PDB_2019 0x1409c97f0
void Perks::RemovePerkImpl(Actor& arOwner, BGSPerk* apPerk)
{
    if (apPerk && pPerkRankA)
    {
        BGSPerk::FindPerkInRanksVisitor visitor(apPerk);
        VisitPerkRanks(*pPerkRankA, visitor);
        PerkRankData* pperkRank = visitor.pFound;
        if (pperkRank)
        {
            apPerk->RemovePerk(&arOwner);
            RemoveFirstEqual_PerkRankData_BSTArrayHeapAllocator_PerkRankData(*pPerkRankA, pperkRank);
            arOwner.ResetCachedValuesForPerk();
        }
    }
}
}   // namespace ns_Perks_RemovePerkImpl

// @f4 0x1409c98c0  game/ai/Perks.cpp:156
bool FindReferenceCountedPerk(void** slot, void* value)
{
    return *slot == value;
}

// @f4 0x1409c98d0  bsmain/BSQueuedResourceCollection.h:216
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& Perks_lambda_fd7265fe_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::Perks_lambda_fd7265fe_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}

// @f4 0x1409c98e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Perks_lambda_fd7265fe_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool Perks_lambda_fd7265fe_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_Perks_lambda_fd7265fe_operator_call

// @f4 0x1409c9960  bsmain/BSQueuedResourceCollection.h:216
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool Perks_lambda_32fe06de_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}

// @f4 0x1409c99f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Perks_lambda_b94a1f94_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Perks_lambda_b94a1f94_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Perks_lambda_b94a1f94_operator_call

// @f4 0x1409c9a10  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool Perks_lambda_b94a1f94_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}

// @f4 0x1409c9a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Perks_lambda_57839150_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Perks_lambda_57839150_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_Perks_lambda_57839150_operator_call

// @f4 0x1409c9ab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Perks_lambda_57839150_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Perks_lambda_57839150_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Perks_lambda_57839150_helper_func_cdecl

// @f4 0x1409c9b10  bscore/BSTArray.inl:629
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
};

unsigned int BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_Add_BGSPerk(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = 1;
	}
	}
	return r0;
}

// @f4 0x1409c9b70  game/ai/Perks.cpp:63
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSTArray_PerkRankData_BSTArrayHeapAllocator_ctor(unsigned __int64, unsigned int);

unsigned __int64 CheckAllocArray_PerkRankData(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	if (!auiArg0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
	if (r1)
	{
	return BSTArray_PerkRankData_BSTArrayHeapAllocator_ctor(r1, (unsigned int)auiArg1);

	}
	return r1;
	}
	return auiArg0;
}

// @f4 0x1409c9be0  game/ai/Perks.cpp:63
namespace ns_CheckAllocArray_BGSPerk {
// Global registry object and its initialization flag (named from the call pattern).
extern char MemoryManager_Instance_cbuffer;
extern int  MemoryManager_Instance_uiinitFence;

extern void  MemoryManager_UpdateInitState(void* registry, int* flag);
extern void* MemoryManager_Allocate(void* registry, uint32_t size, int a, int b);
extern void* BSTArray_BGSPerk_BSTArrayHeapAllocator_ctor_uint(void* object, int value);

// src: reasoned name — return the given object, or look one up in the global registry.
void* GetOrCreateTypeHandler(void* apArray, int auiInitialSize) {
    if (!apArray) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* found = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
        if (found)
            return BSTArray_BGSPerk_BSTArrayHeapAllocator_ctor_uint(found, auiInitialSize);
        return nullptr;
    }
    return apArray;
}
}   // namespace ns_CheckAllocArray_BGSPerk

// @f4 0x1409c9c50  game/ai/Perks.cpp:63
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_ctor(unsigned __int64, unsigned int);

unsigned __int64 CheckAllocArray_ReferenceCountedPerk(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	if (!auiArg0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
	if (r1)
	{
	return BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_ctor(r1, (unsigned int)auiArg1);

	}
	return r1;
	}
	return auiArg0;
}

// @f4 0x1409c9d50  bscore/bstarrayalg.h:197
namespace ns_Find_PerkRankData {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_PerkRankData(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PerkRankData

// @f4 0x1409c9da0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSPerk_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BGSPerk_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSPerk_ArrayEqualFunctor

// @f4 0x1409c9df0  bscore/bstarrayalg.h:215
namespace ns_Find_BGSPerk_BSTArrayHeapAllocator_BGSPerk {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BGSPerk_BSTArrayHeapAllocator_BGSPerk(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSPerk_BSTArrayHeapAllocator_BGSPerk

// @f4 0x1409c9e40  bscore/bstarrayalg.h:197
namespace ns_Find_ReferenceCountedPerk {
struct KeyedEntry
{
    const void* key;
    void* value;
};

struct KeyedArray
{
    const KeyedEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

typedef bool (*EntryMatches)(const KeyedEntry* entry, const void* key);

uint32_t Find_ReferenceCountedPerk(const KeyedArray* arArray, const void* const& arValue, uint32_t aiStartIndex, EntryMatches arFunctor)
{
    uint32_t found = UINT32_MAX;
    const uint32_t count = arArray->count;
    for (uint32_t index = aiStartIndex; index < count && found == UINT32_MAX; ++index)
    {
        if (arFunctor(&arArray->entries[index], arValue))
        {
            found = index;
        }
    }
    return found;
}
}   // namespace ns_Find_ReferenceCountedPerk

// @f4 0x1409c9f10  bscore/BSTArray.h:676
namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_ForEach_PerkRankVisitor {
struct VisitEntry;

struct PerkRankVisitor {
    virtual int Visit(VisitEntry* entry);
};

struct VisitArray {
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

int BSTArray_PerkRankData_BSTArrayHeapAllocator_ForEach_PerkRankVisitor(const VisitArray* array, PerkRankVisitor* functor)
{
    VisitEntry** end = 0;
    VisitEntry** entry = end;
    if (array->count)
        entry = array->entries;
    if (array->count)
        end = array->entries + array->count;

    int result = 1;
    for (; entry != end; ++entry) {
        const int status = functor->Visit(*entry);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_ForEach_PerkRankVisitor

// @f4 0x1409c9ff0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PerkRankData {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_PerkRankData(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_PerkRankData

// @f4 0x1409ca050  bscore/bstarrayalg.h:310
namespace ns_IsInArray_PerkRankData_BSTArrayHeapAllocator_PerkRankData {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_PerkRankData_BSTArrayHeapAllocator_PerkRankData(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_PerkRankData_BSTArrayHeapAllocator_PerkRankData

// @f4 0x1409ca0b0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSPerk {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSPerk; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSPerk(Reader* reader, BGSPerk** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSPerk*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSPerk

// @f4 0x1409ca110  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_PerkRankData {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool RemoveFirstEqual_PerkRankData(ListedItemArray* arArray, ListedItem* const* arValue)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = arArray->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(arArray->data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (arArray->data) {
                arArray->size = 0;
            }
        } else {
            arArray->MoveItems(arArray->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --arArray->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace ns_RemoveFirstEqual_PerkRankData

// @f4 0x1409ca1b0  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_PerkRankData_BSTArrayHeapAllocator_PerkRankData {
// ArrayRemovePointer: removes the pointer element equal to *value. // src: reasoned name
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ArrayRemovePointer(PointerArray* arArray, void** arValue)
{
    uint32_t const count = arArray->base.size;
    uint32_t* const sizePtr = &arArray->base.size;
    uint32_t found = 0xFFFFFFFFu;
    void** const valuePtr = arValue;
    uint32_t index = 0;

    if (count > 0) {
        uintptr_t offset = 0;
        for (; index < count && found == 0xFFFFFFFFu; ++index) {
            if (*(void**)((char*)arArray->allocator.data + offset) == *valuePtr)
                found = index;
            offset += sizeof(void*);
        }
    }

    if (found != 0xFFFFFFFFu) {
        if (count == 1) {
            if (arArray->allocator.data != nullptr)
                *sizePtr = 0;
        } else {
            arArray->base.MoveItems(arArray->allocator.data, found, found + 1, count - found - 1, 8);
            --*sizePtr;
        }
    }

    return found != 0xFFFFFFFFu;
}
}   // namespace ns_RemoveFirstEqual_PerkRankData_BSTArrayHeapAllocator_PerkRankData

// @f4 0x1409ca250  bscore/BSTArray.inl:56
namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_ctor {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_PerkRankData_BSTArrayHeapAllocator_ctor(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_ctor

// @f4 0x1409ca2b0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_ctor_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BGSPerk_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1409ca310  bscore/BSTArray.inl:56
namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_ctor

// @f4 0x1409ca460  bscore/BSTArray.inl:155
namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_dtor {
struct PerkRankData;  // PerkRankData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<PerkRankData*, BSTArrayHeapAllocator>
struct PerkRankDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_PerkRankData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void PerkRankDataPtrArray::BSTArray_PerkRankData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_dtor

// @f4 0x1409ca4a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_dtor_Perks {
struct BGSPerk;  // BGSPerk
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
struct BGSPerkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSPerk_BSTArrayHeapAllocator_dtor_Perks();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSPerkPtrArray::BSTArray_BGSPerk_BSTArrayHeapAllocator_dtor_Perks()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_dtor_Perks

// @f4 0x1409ca4e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_dtor {
struct ReferenceCountedPerk;  // ReferenceCountedPerk
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>
struct ReferenceCountedPerkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ReferenceCountedPerkArray::BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_dtor

// @f4 0x1409ca680
namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_PerkRankData_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1409ca700
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_scalar_deleting_dtor {
// Memory manager singleton: its buffer and the initialisation fence.  src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* apInitialized, unsigned int* apInitFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* apMemoryManager, void* apBlock, bool abAligned);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* apBase);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PDB 1.10.155
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// BSTArray<BGSPerk *, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BSTArray_BGSPerk
{
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// BSTArray<BGSPerk *,BSTArrayHeapAllocator>::`scalar deleting destructor'  // src: PDB 1.10.155
BSTArray_BGSPerk* BSTArray_BGSPerk_BSTArrayHeapAllocator_scalar_deleting_dtor(BSTArray_BGSPerk* this_, int aDestroy)
{
    if (this_->allocator.data != nullptr)
    {
        this_->allocator.Deallocate();
        this_->base.size = 0;
    }
    BSTArrayBase_dtor(&this_->base);
    BSTArrayHeapAllocator_dtor(&this_->allocator);
    if ((aDestroy & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this_, false);
    }
    return this_;
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1409ca780
namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1409ca800  bscore/BSTArray.inl:584
namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_PerkRankData_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_Add

// @f4 0x1409ca860  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Add_Perks {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSPerk_BSTArrayHeapAllocator_Add_Perks(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Add_Perks

// @f4 0x1409ca8c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_PerkRankData_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1409ca900  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_AddUninitialized_Perks {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_BGSPerk_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_AddUninitialized_Perks

// @f4 0x1409ca940  bscore/BSTArray.inl:731
namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_AddUninitialized(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1409ca980  bscore/BSTArray.inl:1188
namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_Clear {
struct PerkRankData;  // PerkRankData

// BSTArray<PerkRankData*, BSTArrayHeapAllocator>
struct PerkRankDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PerkRankDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_Clear

// @f4 0x1409ca9b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Clear_Perks {
struct BGSPerk;  // BGSPerk

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
struct BGSPerkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSPerkPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Clear_Perks

// @f4 0x1409ca9e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_Clear {
struct ReferenceCountedPerk;  // ReferenceCountedPerk

// BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>
struct ReferenceCountedPerkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ReferenceCountedPerkArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_Clear

// @f4 0x1409caa90  bscore/BSTArray.inl:1486
namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_InitialReserve {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void BSTArray_PerkRankData_BSTArrayHeapAllocator_InitialReserve(HeapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), aiReserveSize, 0x8);
}
}   // namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1409caad0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_InitialReserve {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void BSTArray_BGSPerk_BSTArrayHeapAllocator_InitialReserve(HeapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), aiReserveSize, 0x8);
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1409cab10  bscore/BSTArray.inl:1486
namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_InitialReserve {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x10 bytes
// through a temporary heap-allocator functor.
void BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_InitialReserve(HeapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1409cab50  bscore/BSTArray.inl:1478
namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_PerkRankData_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1409cab80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_BGSPerk_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_MoveItems

// @f4 0x1409cabb0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::MoveItems, one instance of the template). Moves count 0x10-byte items from
// srcIndex to destIndex inside the block.
void BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_MoveItems(HeapArray10* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}
}   // namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_MoveItems

// @f4 0x1409cac60  bscore/BSTArray.inl:1040
void BSTArray_PerkRankData_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x1409cacc0  bscore/BSTArray.inl:1146
void BSTArray_BGSPerk_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x1409cad20  bscore/BSTArray.inl:1146
void BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}

// @f4 0x1409cad80  bscore/BSTArray.inl:380
namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_PerkRankData_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_PerkRankData_BSTArrayHeapAllocator_SetSize

// @f4 0x1409cae10  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSPerk_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_SetSize

// @f4 0x1409caea0  bscore/BSTArray.inl:380
namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_SetSize {

// The element type named by the PDB declaration of SetSize (a struct). Its layout is inferred, not a
// PDB fact: 16 bytes, a perk pointer then a 32-bit reference count, both zeroed by the default
// constructor; the field names and the count's type are guesses.
struct ReferenceCountedPerk {
	ReferenceCountedPerk() : pPerk(NULL), uiRefCount(0) {}

	BGSPerk* pPerk;
	uint32_t uiRefCount;
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1409caea0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	// Default-constructs aiCount elements in place, starting at aiStartIndex.
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			new (pItem) T();
		}
	}

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			pItem->~T();
		}
	}
};

typedef BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator> ReferenceCountedPerkArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x1409caea0
template <>
bool ReferenceCountedPerkArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		if (data) {
			DestructItems(0, size);
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(ReferenceCountedPerk));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(ReferenceCountedPerk));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace ns_BSTArray_ReferenceCountedPerk_BSTArrayHeapAllocator_SetSize

// @f4 0x142a740a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Perks {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Perks();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Perks() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Perks);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Perks

// @f4 0x142a740d0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Perks()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a740e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Perks {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Perks;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Perks()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Perks);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Perks

// @f4 0x142a740f0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Perks;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Perks()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Perks);
}

// @f4 0x142a74100  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Perks {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Perks;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Perks()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Perks);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Perks

// @f4 0x142a74110  bscore/bscoremath.h:47
extern float DEG_1_Perks;
extern float real_41700000;
extern float DEG_15_Perks;

void init_DEG_15_Perks()
{
	DEG_15_Perks = real_41700000 * DEG_1_Perks;
}

// @f4 0x142a74130  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Perks {
extern float DEG_TO_RAD_Perks;
extern float DEG_1_Perks;

void init_DEG_1_Perks()
{
    DEG_1_Perks = DEG_TO_RAD_Perks;
}
}   // namespace ns_init_DEG_1_Perks

// @f4 0x142a74150  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Perks[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Perks()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Perks, 0);
}

// @f4 0x142a74160  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Perks {
extern float fHk2BSScaleSC_Perks;
extern float fBS2HkScaleSC_Perks;

float init_bhkConvert_fBS2HkScaleSC_Perks()
{
    fBS2HkScaleSC_Perks = 1.0f / fHk2BSScaleSC_Perks;
    return 1.0f / fHk2BSScaleSC_Perks;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Perks

// @f4 0x142a74180  bspathfinding/MovementDefines.h:247
extern float DEG_15_Perks;
extern float fMaxAngleToConsiderForwardC_Perks;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Perks()
{
    fMaxAngleToConsiderForwardC_Perks = DEG_15_Perks;
}

// @f4 0x142a741a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Perks {
extern float DEG_1_Perks;
extern float fSmallAngleS_Perks;

void init_Movement_Constants_fSmallAngleS_Perks()
{
    fSmallAngleS_Perks = DEG_1_Perks;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Perks

// @f4 0x142a741c0  bspathfinding/MovementDefines.h:208
extern float DEG_1_Perks;
extern float fSmallAngleSpeedS_Perks;

void init_Movement_Constants_fSmallAngleSpeedS_Perks()
{
    fSmallAngleSpeedS_Perks = DEG_1_Perks;
}

// @f4 0x142a741e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Perks {
extern float fBS2HkScaleSC_Perks;
extern float vBS2HkScaleSC_Perks;
extern float vBS2HkScaleSC_m128_f32_1_Perks;
extern float vBS2HkScaleSC_m128_f32_2_Perks;

void init_bhkConvert_vBS2HkScaleSC_Perks()
{
	vBS2HkScaleSC_Perks = fBS2HkScaleSC_Perks;
	vBS2HkScaleSC_m128_f32_1_Perks = fBS2HkScaleSC_Perks;
	vBS2HkScaleSC_m128_f32_2_Perks = fBS2HkScaleSC_Perks;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Perks

// @f4 0x142a74210  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_Perks;
extern float vHk2BSScaleSC_Perks;
extern float vHk2BSScaleSC_m128_f32_1_Perks;
extern float vHk2BSScaleSC_m128_f32_2_Perks;

void init_bhkConvert_vHk2BSScaleSC_Perks()
{
	vHk2BSScaleSC_Perks = fHk2BSScaleSC_Perks;
	vHk2BSScaleSC_m128_f32_1_Perks = fHk2BSScaleSC_Perks;
	vHk2BSScaleSC_m128_f32_2_Perks = fHk2BSScaleSC_Perks;
}

// @f4 0x142bc6330
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Perks {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Perks()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Perks

// @f4 0x142bc6390
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Perks()
{
}

// @f4 0x142bc63a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Perks {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Perks()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Perks

// @f4 0x142bc63b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Perks()
{
}
