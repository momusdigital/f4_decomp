// Functions of game/ai/combat/CombatPositionMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <xmmintrin.h>
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/DeletableObject.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PolymorphicObject.h"
#include "shared/Registrant.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterTable.h"
#include "shared/Writer.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/ActorHandle.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSTArray_inst.h"
#include "shared/CombatObjectBase.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "types/CombatPosition.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatPositionMap.h"
#include "enums/BSContainer.h"

// @f4 0x1408bf7b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatPositionMap_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatPositionMap_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatPositionMap_lambda_3917b636_operator_call

// @f4 0x1408bf800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPositionMap_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPositionMap_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatPositionMap_lambda_4b841932_operator_call

// @f4 0x1408bf8a0  game/ai/combat/CombatPositionMap.cpp:53
namespace ns_CombatPosition_SaveGame {
struct CombatPosition {
    float Location_x;
    float Location_y;
    float Location_z;
    float fRadius;
    void SaveGame(Writer* writer);
};

void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

void CombatPosition::SaveGame(Writer* apSaveGameBuffer)
{
    float x = Location_x;
    float y = Location_y;
    float z = Location_z;

    uint32_t end = apSaveGameBuffer->used + 12;
    if (end > apSaveGameBuffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, end);

    float* at = (float*)&apSaveGameBuffer->data[apSaveGameBuffer->used];
    at[0] = x;
    at[1] = y;
    at[2] = z;
    apSaveGameBuffer->used = end;

    float w = fRadius;
    end = apSaveGameBuffer->used + 4;
    if (end > apSaveGameBuffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, end);

    *(float*)&apSaveGameBuffer->data[apSaveGameBuffer->used] = w;
    apSaveGameBuffer->used = end;
}
}   // namespace ns_CombatPosition_SaveGame

// @f4 0x1408bf950  game/ai/combat/CombatPositionMap.cpp:61
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t size, uint32_t align);

extern "C" void CombatPosition_LoadGame(void* self, void* writer)
{
    BGSLoadGameBuffer_LoadDataEndian(writer, self, 0xC, 4);
    BGSLoadGameBuffer_LoadDataEndian(writer, reinterpret_cast<uint8_t*>(self) + 0xC, 4, 4);
}

// @f4 0x1408bf9a0  game/ai/combat/CombatPositionMap.cpp:68
namespace ns_CombatPositionMap_ctor {
class CombatPositionMap;
extern "C" CombatPositionMap* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;

template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T> class BSTSingletonSDM
    : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>> {
protected:
    BSTSingletonSDM() { Instance() = static_cast<T*>(this); }

private:
    static T*& Instance();
};

template <> inline CombatPositionMap*& BSTSingletonSDM<CombatPositionMap>::Instance()
{
    return BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
}

class BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockState;

public:
    BSReadWriteLock();
};

template <class Key, class Value> struct BSTScatterTableEntry;
template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value>* terminator)
        : BSTDefaultScatterTable<Key, Value>(terminator) {}
};

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap> {
public:
    class Key;
    CombatPositionMap();

private:
    BSTHashMap<Key, CombatPosition> positions;
    BSReadWriteLock lock;
};

extern "C" const BSTScatterTableEntry<CombatPositionMap::Key, CombatPosition> BSTScatterTableKernel_deadbeef_CombatPositionMap;

// src: PC_PDB_2019 0x1408bf9a0
CombatPositionMap::CombatPositionMap()
    : positions(&BSTScatterTableKernel_deadbeef_CombatPositionMap), lock(BSReadWriteLock())
{
    static_assert(offsetof(CombatPositionMap, lock) == 0x38, "position map lock layout");
}
}   // namespace ns_CombatPositionMap_ctor

// @f4 0x1408bf9f0  game/ai/combat/CombatPositionMap.cpp:73
namespace ns_CombatPositionMap_dtor {
extern "C" {
    void BSTScatterTableBase_dtor_CombatPositionMap(void* param_rcx);
    extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
}

void CombatPositionMap_dtor(void* self)
{
    void* param_rcx_adj = (void*)((uint8_t*)self + 0x10);
    BSTScatterTableBase_dtor_CombatPositionMap(param_rcx_adj);
    BSTSingletonSDMBase_pinstanceS_CombatPositionMap = 0;
}
}   // namespace ns_CombatPositionMap_dtor

// @f4 0x1408c0760  game/ai/combat/CombatPositionMap.cpp:284
namespace ns_CombatPositionMap_ReservePosition {
// src: PC_PDB_2019 0x1408c0760

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSize) throw();
}

extern SettingT<GameSettingCollection> fCombatPositionRadiusBuffer;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->m_handle = other.m_handle; }
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle() throw();
    float GetRadius() const throw();
};


template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        return uiHash;
    }
};


template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {
        void operator()(const mapped_type&) {}
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor) throw();
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    uint64_t padAlloc;
    entry_type* pTable;

    template <class Functor>
    bool SetAtImpl(const key_type& arKey, const mapped_type& arValue, Functor& arFunctor) {
        unsigned int uiHash = hash_policy::Hash(arKey);
        while (!this->SetAt(pTable, uiHash, arKey, arValue, arFunctor)) {
            Rehash();
        }
        return true;
    }

    bool SetAtImpl(const key_type& arKey, const mapped_type& arValue) {
        NoOpPreviousValueFunctor functor;
        return SetAtImpl(arKey, arValue, functor);
    }

private:
    void Rehash() throw();
};

template <class K, class V>
struct BSTDefaultScatterTable {
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            K,
            V,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<K>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
            8> >
        TableType;
};

template <class K, class V, template <class, class> class TablePolicy>
struct BSTHashMapTraits {
    typedef typename TablePolicy<K, V>::TableType table_type;
};

template <class Traits>
class BSTHashMapBase {
public:
    uint64_t pad00;
    typename Traits::table_type Table;
};

template <class K, class V, template <class, class> class TablePolicy = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, TablePolicy> > {
public:
    bool SetAt(const K& arKey, const V& arValue) {
        return this->Table.SetAtImpl(arKey, arValue);
    }
};


class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer> {
public:
    enum POSITION {
        POS_0 = 0,
        POS_1 = 1,
        POS_COUNT = 2
    };

    class Key {
    public:
        BSPointerHandle<Actor> hActor;
        POSITION ePosition;
    };

    void ReservePosition(Actor* apActor, NiPoint3 const& arLocation, CombatPositionMap::POSITION aePosition);

    BSTHashMap<CombatPositionMap::Key, CombatPosition, BSTDefaultScatterTable> Map;
    BSReadWriteLock Lock;
};

void CombatPositionMap::ReservePosition(Actor* apActor, NiPoint3 const& arLocation, CombatPositionMap::POSITION aePosition)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);
    BSPointerHandle<Actor> hactor = apActor->GetActorHandle();
    float radius = apActor->GetRadius();

    CombatPosition pos;
    pos.Location = arLocation;
    pos.fRadius = fCombatPositionRadiusBuffer.uValue.f + radius;

    Key key;
    key.hActor = hactor;
    key.ePosition = aePosition;

    Map.SetAt(key, pos);
}
}   // namespace ns_CombatPositionMap_ReservePosition

// @f4 0x1408c0890  game/ai/combat/CombatPositionMap.cpp:294
// src: reasoned name. What the lookup fills in.
struct LookupScratch {
    void* value;  // 00
};

void* Actor_GetActorHandle(void* key, LookupScratch* scratch);           // looks the key up
void* CombatPositionMap_UnreservePosition_BSPointerHandle(void* owner, void* found, uint32_t flags);    // handles what was found

// src: reasoned name. Looks the key up and hands the result to the owner with the flags.
void* CombatPositionMap_UnreservePosition(void* owner, void* key, uint32_t flags)
{
    LookupScratch scratch;
    return CombatPositionMap_UnreservePosition_BSPointerHandle(owner, Actor_GetActorHandle(key, &scratch), flags);
}

// @f4 0x1408c1790  game/ai/combat/CombatPositionMap.cpp:605
namespace ns_CombatPositionMap_LoadGame {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, *reinterpret_cast<const unsigned __int64*>(&key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1408c2b90
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    uint8_t unk08[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }
    uint32_t GetHandleIndex() const { return m_uiRefCount >> 11; }
    uint32_t m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

struct HandleEntry {
    uint32_t m_flags;
    BSHandleRefObject* m_pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& other) { m_handle = other.m_handle; return *this; }
    bool IsValid() const {
        const uint32_t index = m_handle.m_handle & 0x1fffff;
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        if ((entry.m_flags & 0x4000000) && !((entry.m_flags ^ m_handle.m_handle) & 0x3e00000))
            return entry.m_pointer->GetHandleIndex() == index;
        return false;
    }
    Handle m_handle;
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
    static BSPointerHandle<T> GetHandle(T* apPointer) {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

typedef BSPointerHandle<Actor> ActorHandle;


inline ActorHandle LoadActorHandle(BGSLoadGameBuffer* apBuffer)
{
    uint32_t uiformID = 0;
    apBuffer->LoadFormID(uiformID);
    Actor* pactor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(uiformID));
    return BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(pactor);
}

class CombatPosition {
public:
    float fX;
    float fY;
    float fZ;
    float fTime;
};

class CombatPositionMap {
public:
    class Key {
    public:
        Key() : uiIndex(0) {}
        bool operator==(const Key& o) const { return hActor.m_handle.m_handle == o.hActor.m_handle.m_handle && uiIndex == o.uiIndex; }
        ActorHandle hActor;
        uint32_t uiIndex;
    };

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint64_t unk00;
    BSTHashMap<Key, CombatPosition, BSTDefaultScatterTable> Map;
    uint64_t Lock;
};

// src: PC_PDB_2019 0x1408c1790
void CombatPositionMap::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        Key positionKey;
        positionKey.hActor = LoadActorHandle(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&positionKey.uiIndex, sizeof(positionKey.uiIndex), sizeof(positionKey.uiIndex));
        CombatPosition position;
        apLoadGameBuffer->LoadDataEndian(&position.fX, sizeof(float) * 3, sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&position.fTime, sizeof(position.fTime), sizeof(position.fTime));
        if (positionKey.hActor.IsValid())
            Map.SetAt(positionKey, position);
    }
}
}   // namespace ns_CombatPositionMap_LoadGame

// @f4 0x1408c1a30  game/ai/combat/CombatPositionMap.cpp:479

class Actor;

extern float real_3f000000;  // the scale

float Actor_GetWidth(void* object);  // the measured value

// src: reasoned name (the first parameter is the unused owner). Returns the object's value scaled by real_3f000000.
float CombatPositionMap::CalculateLOFRadius(Actor* object) const
{
    return Actor_GetWidth(object) * real_3f000000;
}


// @f4 0x1408c1c80  game/ai/combat/CombatPositionMap.cpp:517
extern float fCombatPositionRadiusBuffer_uValue_str;
extern "C" float Actor_GetRadius(void* target);

float CombatPositionMap_CalculatePositionRadius(void*, void* target)
{
    float value = Actor_GetRadius(target);
    return fCombatPositionRadiusBuffer_uValue_str + value;
}

// @f4 0x1408c1cd0  game/ai/combat/CombatPositionMap.cpp:534

class Actor;
uint8_t Actor_IsInCombatWithActor(void*, void*);

bool CombatPositionMap::CheckReservedActorValid(Actor* object, Actor* object2) const
{
    if (object2 != 0) {
        if (object2 != object) {
            if (Actor_IsInCombatWithActor(object, object2) == 0) {
                return true;
            }
        }
    }
    return false;
}


// @f4 0x1408c2090  game/ai/combat/CombatPositionMap.cpp:689
namespace ns_CombatPositionTracker_SaveGame {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void Release()
    {
        const unsigned referenceMask = 0x3ff;
        if ((_InterlockedDecrement(&m_uiRefCount) & referenceMask) == 0)
            DeleteThis();
    }
};

class TESFileArray;
struct Actor
{
    void* formDispatch;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formState;
    NiRefObject handleObject;
};


struct SaveWriter;
struct CombatPositionTracker;

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const ActorHandle* handle, Actor** actor);
void BGSSaveGameBuffer_SaveFormID_TESForm(SaveWriter* writer, Actor* actor, unsigned flags);
void CombatObjectT_SaveGame_CombatObject(CombatPositionTracker* tracker, SaveWriter* writer);

struct CombatPositionTracker
{
    void* dispatch;
    uint64_t trackerState;
    ActorHandle actorHandle;

    void CombatPositionTracker_SaveGame(SaveWriter* writer);
};

void CombatPositionTracker::CombatPositionTracker_SaveGame(SaveWriter* apSaveGameBuffer)
{
    CombatObjectT_SaveGame_CombatObject(this, apSaveGameBuffer);
    ActorHandle handle = actorHandle;
    Actor* resolvedActor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &resolvedActor);

    Actor* actor = resolvedActor;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, actor, 0);
    if (actor)
        actor->handleObject.Release();
}
}   // namespace ns_CombatPositionTracker_SaveGame

// @f4 0x1408c2110  game/ai/combat/CombatPositionMap.cpp:698
namespace ns_CombatPositionTracker_LoadGame {
// src: PC_PDB_2019 0x1408c2110 (CombatPositionTracker::LoadGame, Game/AI/Combat/CombatPositionMap.cpp)
// After the base class has read its state, read the tracked actor's handle and, when that actor has a combat
// controller, register again for the path-state and movement events the tracker listens to.


// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(NiPointer&& arPointer)
    {
        T* p = arPointer.m_pObject;
        arPointer.m_pObject = 0;
        m_pObject = p;
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle Untyped;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSLoadGameBuffer
{
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

class CombatPtr
{
public:
    CombatPtr* CombatPtr_ctor(void* apObject);

    void* pThread;
    void* pObject;
};

class CombatDelegateBase
{
public:
    CombatPtr Ptr;  // 00
};

template <class Event>
class CombatDelegate : public CombatDelegateBase
{
public:
    void (*pFunction)(const CombatPtr&, const Event&);  // 10
};

class CombatPositionTracker;

class CombatEventSource
{
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

    friend class CombatPositionTracker;
};

class CombatController : public CombatEventSource
{
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    char unk30[0x328 - 0x30];
    CombatController* pCombatController;  // 328
};

// Reasoned: looks an actor up through its handle; the reference it took is held by spActor.
struct ActorLookup
{
    ActorLookup(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }

    NiPointer<Actor> spActor;   // 00
    Actor* pActor;              // 08
};

// Reasoned: keeps an actor looked up through its handle alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(BSPointerHandle<Actor> ahActor)
    {
        ActorLookup lookup(ahActor);
        pActor = lookup.pActor;
        spActor = static_cast<NiPointer<Actor>&&>(lookup.spActor);
    }

    NiPointer<Actor> spActor;   // 00
    Actor* pActor;              // 08
};

namespace CombatDelegateUtilities
{
    template <class T, class R, class A>
    class CombatDelegateFactory1
    {
    public:
        template <R (T::*FUNC)(A)>
        static void EvaluateFunction(const CombatPtr& arPtr, A arg);
    };
}

class CombatPathStateChangeEvent;
class CombatMovementEvent;

extern unsigned int CombatEventT_CombatPathStateChangeEvent_uiEventID;  // CombatPathStateChangeEvent's combat event ID
extern unsigned int CombatEventT_CombatMovementEvent_uiEventID;  // CombatMovementEvent's combat event ID

class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* pUnknown08;
};

class CombatObjectSaveLoadManager;

template <class Base, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public Base
{
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);
};

class CombatPositionTracker
    : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw();

    void ProcessEvent(const CombatPathStateChangeEvent& arEvent);
    void ProcessEvent(const CombatMovementEvent& arEvent);

    BSPointerHandle<Actor> hActor;  // 10
};

void CombatPositionTracker::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw()
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hActor);

    ActorReferenceLock spactor(hActor);
    if (spactor.pActor && spactor.pActor->pCombatController)
    {
        CombatDelegate<CombatPathStateChangeEvent> pathDelegate;
        pathDelegate.Ptr.CombatPtr_ctor(this);
        pathDelegate.pFunction = &CombatDelegateUtilities::CombatDelegateFactory1<CombatPositionTracker, void, const CombatPathStateChangeEvent&>::EvaluateFunction<&CombatPositionTracker::ProcessEvent>;
        spactor.pActor->pCombatController->Register(CombatEventT_CombatPathStateChangeEvent_uiEventID, pathDelegate);

        CombatDelegate<CombatMovementEvent> movementDelegate;
        movementDelegate.Ptr.CombatPtr_ctor(this);
        movementDelegate.pFunction = &CombatDelegateUtilities::CombatDelegateFactory1<CombatPositionTracker, void, const CombatMovementEvent&>::EvaluateFunction<&CombatPositionTracker::ProcessEvent>;
        spactor.pActor->pCombatController->Register(CombatEventT_CombatMovementEvent_uiEventID, movementDelegate);
    }
}
}   // namespace ns_CombatPositionTracker_LoadGame

// @f4 0x1408c2210  game/ai/combat/CombatPositionMap.cpp:682
namespace ns_CombatPositionTracker_GetObjectType {
extern uint32_t CombatPositionTracker_GetClassType_local_static_guard;
extern const char str_CombatPositionTracker[];
extern uint32_t CombatPositionTracker_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPositionTracker_GetObjectType()
{
    if ((CombatPositionTracker_GetClassType_local_static_guard & 1) == 0) {
        CombatPositionTracker_GetClassType_local_static_guard |= 1;
        CombatPositionTracker_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPositionTracker);
    }
    return CombatPositionTracker_GetClassType_uiclassType;
}
}   // namespace ns_CombatPositionTracker_GetObjectType

// @f4 0x1408c2290  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatPositionMap_lambda_183adfb8_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatPositionMap_lambda_183adfb8_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatPositionMap_lambda_183adfb8_operator_call

// @f4 0x1408c2300  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatPositionMap_lambda_ed91ea8f_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatPositionMap_lambda_ed91ea8f_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatPositionMap_lambda_ed91ea8f_operator_call

// @f4 0x1408c2370  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatPositionMap_lambda_84a3d0a8_operator_call {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t CombatPositionMap_lambda_84a3d0a8_operator_call(CollisionPairQuery* query, CollisionShapeHeader* arShape)
{
    if (arShape->flags & 0x80) {
        if (Handle(arShape, query->other) != (arShape->flags & 1)) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatPositionMap_lambda_84a3d0a8_operator_call

// @f4 0x1408c23e0  game/ai/combat/CombatPositionMap.cpp:599
namespace ns_CombatPositionMap_lambda_522c9eb8_operator_call {
class BGSSaveGameBuffer;
class CombatPosition;
uint64_t CombatPositionMap_lambda_522c9eb8_operator_call(uint64_t *a1,uint32_t *a2,uint8_t *a3);
class BGSSaveGameBuffer {
public:
    void SaveFormID(TESForm const *, unsigned int);
    void SaveDataEndian(void const *, unsigned int, unsigned int, unsigned int);
};
class CombatPosition {
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

uint64_t CombatPositionMap_lambda_522c9eb8_operator_call(uint64_t *a1,uint32_t *positionKey,uint8_t *position)
{
    uint8_t *self;
    struct { uint8_t *v; } w_v3;
    uint32_t home_8;
    uint8_t *home_10;

    home_8 = *positionKey;
    self = *(uint8_t **)*a1;
    home_10 = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((uint8_t *)&home_8, (uint8_t *)&home_10);
    w_v3.v = home_10;
    ((BGSSaveGameBuffer *)(self))->SaveFormID((TESForm const *)(home_10), 0);
    if (w_v3.v != (uint8_t *)0x0) {
        DecRefCount(w_v3.v + 0x20);
    }
    ((BGSSaveGameBuffer *)(*(uint8_t **)*a1))->SaveDataEndian((void const *)((uint8_t *)(positionKey + 1)), 4, 4, 0);
    ((CombatPosition *)(position))->SaveGame((BGSSaveGameBuffer *)(*(uint8_t **)*a1));
    return BSContainer::Continue;
}
}   // namespace ns_CombatPositionMap_lambda_522c9eb8_operator_call

// @f4 0x1408c24b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatPositionMap_lambda_6450b810_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatPositionMap_lambda_6450b810_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatPositionMap_lambda_6450b810_operator_call

// @f4 0x1408c2530  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatPositionMap_lambda_62b0af7d_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatPositionMap_lambda_62b0af7d_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatPositionMap_lambda_62b0af7d_operator_call

// @f4 0x1408c25c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPositionMap_lambda_aa1eb00c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatPositionMap_lambda_aa1eb00c_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatPositionMap_lambda_aa1eb00c_operator_call

// @f4 0x1408c25e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPositionMap_lambda_aa1eb00c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CombatPositionMap_lambda_aa1eb00c_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatPositionMap_lambda_aa1eb00c_helper_func_cdecl

// @f4 0x1408c2630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPositionMap_lambda_b0cc8873_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPositionMap_lambda_b0cc8873_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatPositionMap_lambda_b0cc8873_operator_call

// @f4 0x1408c2680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPositionMap_lambda_b0cc8873_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPositionMap_lambda_b0cc8873_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatPositionMap_lambda_b0cc8873_helper_func_cdecl

// @f4 0x1408c2740  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_CombatPositionMap_Key: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_CombatPositionMap_Key(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1408c2760  bscore/BSCRC32.h:96
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_CombatPositionMap_Key_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}

// @f4 0x1408c2780  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatPositionMap {
struct Key
{
    uint32_t low;   // 00
    uint32_t high;  // 04
};

struct ScatterEntry
{
    Key key;       // 00
    uint64_t value;       // 08
    uint64_t extra;       // 10
    ScatterEntry* next;   // 18
};

struct ScatterTable
{
    uint32_t unk00;           // 00
    uint32_t capacity;        // 04
    uint32_t freeCount;       // 08
    uint32_t unk0C;           // 0C
    ScatterEntry* sentinel;   // 10

    bool BSTScatterTableKernel_ConditionalRemoveAt_CombatPositionMap(ScatterEntry* entries, uint32_t hash, const Key& key);
};

// Removes the entry with the given key from its bucket chain; returns whether one was found.
bool ScatterTable::BSTScatterTableKernel_ConditionalRemoveAt_CombatPositionMap(ScatterEntry* apTable, uint32_t auiHashValue, const Key& arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry->next) {
            ScatterEntry* previous = 0;
            do {
                if (entry->key.low == arKey.low && entry->key.high == arKey.high) {
                    ScatterEntry* end = sentinel;
                    removed = true;
                    if (entry->next == end) {
                        if (previous)
                            previous->next = end;
                        entry->next = 0;
                    } else {
                        ScatterEntry* next = entry->next;
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatPositionMap

// @f4 0x1408c2850  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatMovementEvent {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatMovementEvent(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatMovementEvent(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatMovementEvent;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatMovementEvent

// @f4 0x1408c2880  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatPositionTracker {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPositionTracker(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatPositionTracker(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPositionTracker;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatPositionTracker

// @f4 0x1408c28b0  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatMovementEvent {
struct Arg1;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	Member8_Arg1 k8;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
void CombatPtr_GetObjectA();
void CombatPositionMap_ReservePosition(unsigned __int64, unsigned __int64, void*, unsigned int);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatMovementEvent(void*, Arg1* aArgument1)
{
	CombatPtr_GetObjectA();
	CombatPositionMap_ReservePosition(BSTSingletonSDMBase_pinstanceS_CombatPositionMap, aArgument1->u0, &aArgument1->k8, 0);
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatMovementEvent

// @f4 0x1408c28e0  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPositionTracker {
void CombatPositionTracker_ProcessEvent(void*, void*);
void* CombatPtr_GetObjectA(void*, void*);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPositionTracker(void* arObjectPtr, void* aArgument1)
{
    void* result = CombatPtr_GetObjectA(arObjectPtr, aArgument1);
    CombatPositionTracker_ProcessEvent(result, aArgument1);
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPositionTracker

// @f4 0x1408c2910  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_CombatPositionMap {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The map of combat positions.  src: modding community (Buffout 4 PDB, name)
class CombatPositionMap {
public:
    // The key of a combat position.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (8 bytes)
    struct Key {
        uint32_t data[2];
    };
};


// A hash table: combat position keys to positions.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PositionTable {
public:
    struct Entry {
        CombatPositionMap::Key key;
        CombatPosition value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_522c9eb88a9daa13a9fb81cd1238e5b2_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_CombatPositionMap(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_522c9eb88a9daa13a9fb81cd1238e5b2_: the work done on each position (its type has no name in C++).
struct Work522c9eb8 {
    // _lambda_522c9eb88a9daa13a9fb81cd1238e5b2_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult CombatPositionMap_lambda_522c9eb8_operator_call(CombatPositionMap::Key& key, CombatPosition& value);

    BSContainer::ForEachResult operator()(CombatPositionMap::Key& key, CombatPosition& value) { return CombatPositionMap_lambda_522c9eb8_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void PositionTable::BSTScatterTableBase_ForEachImpl_CombatPositionMap<Work522c9eb8>(Work522c9eb8& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CombatPositionMap

// @f4 0x1408c2a00  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_CombatPositionMap {
struct CombatPosition
{
    float x;
    float y;
    float z;
    float data;
};

struct Key
{
    uint32_t a;
    uint32_t b;
};

struct Entry
{
    Key key;
    CombatPosition value;
    Entry* next;
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;
};

bool BSTScatterTableKernel_GetAt_CombatPositionMap(Table* table, Entry* apTable, uint32_t auiHashValue, const Key& aKey, CombatPosition& aValue)
{
    Entry* result = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (table->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key.a == aKey.a && e->key.b == aKey.b) {
                    result = e;
                    break;
                }
                    e = e->next;

            } while (e && e != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        aValue.x = result->value.x;
        aValue.y = result->value.y;
        aValue.z = result->value.z;
        aValue.data = result->value.data;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatPositionMap

// @f4 0x1408c2ac0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CombatPositionMap {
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

void BSTScatterTableBase_KillTable_CombatPositionMap(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                aFunctor(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (abFreeMemory) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CombatPositionMap

// @f4 0x1408c2d70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_CombatPositionMap_Key_CombatPosition_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_CombatPositionMap(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_CombatPositionMap_Key_CombatPosition_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_CombatPositionMap_Key_CombatPosition_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatPositionMap_Key_CombatPosition_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_CombatPositionMap(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CombatPositionMap_Key_CombatPosition_BSTScatterTableKernel

// @f4 0x1408c2e10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatPositionTracker_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatPositionTracker;
extern char AutoRegisterCombatObject_CombatPositionTracker_vftable;
extern unsigned int CombatPositionTracker_GetClassType_uiclassType;
extern unsigned int CombatPositionTracker_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatPositionTracker_ctor(Registrant* object)
{
    if ((CombatPositionTracker_GetClassType_local_static_guard & 1) == 0) {
        CombatPositionTracker_GetClassType_local_static_guard |= 1;
        CombatPositionTracker_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPositionTracker");
    }
    unsigned int handle;
    unsigned int id = CombatPositionTracker_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatPositionTracker;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatPositionTracker_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatPositionTracker_ctor

// @f4 0x1408c2f00  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPositionTracker {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatPositionTracker;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPositionTracker, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPositionTracker, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPositionTracker, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPositionTracker, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPositionTracker, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPositionTracker, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPositionTracker

// @f4 0x1408c2f50  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPositionTracker {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPositionTracker;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPositionTracker, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPositionTracker

// @f4 0x1408c3140  game/ai/combat/combatdelegate.h:87
extern "C" {
    void CombatPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* CombatDelegate_void_cdecl_CombatMovementEvent_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    CombatPtr_ctor(self);
    (self)->unk_field_2 = unk_arg2;
    return self;
}

// @f4 0x1408c3410  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatPositionMap {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_CombatPositionMap(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_CombatPositionMap(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_CombatPositionMap(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatPositionMap

// @f4 0x1408c3670
namespace ns_AutoRegisterCombatObject_CombatPositionTracker_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_CombatPositionTracker_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatPositionTracker_scalar_deleting_dtor

// @f4 0x1408c36c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPositionTracker {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPositionTracker, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPositionTracker_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPositionTracker

// @f4 0x1408c3710
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPositionTracker {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

template <class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterFactory_scalar_deleting_dtor_CombatPositionTracker(uint8_t flags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (flags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPositionTracker

// @f4 0x1408c3760
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPositionTracker {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPositionTracker, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPositionTracker_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPositionTracker

// @f4 0x1408c37b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatPositionMap {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatPositionMap(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatPositionMap

// @f4 0x1408c3800
namespace ns_CombatPositionTracker_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPositionTracker_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPositionTracker_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatPositionTracker_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPositionTracker_scalar_deleting_dtor

// @f4 0x1408c3860  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatPositionMap {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatPositionMap(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatPositionMap

// @f4 0x1408c3990  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatPositionTracker_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};


// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// Tracks where a combat target was.  src: RTTI (vtable name); layout src: reasoned
class CombatPositionTracker : public CombatObjectBase {
public:
    CombatPositionTracker()
    {
    }
    ~CombatPositionTracker();

    Counter count;
};

// Allocates and constructs a new CombatPositionTracker.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatPositionTracker, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x18, 0, false);  // sizeof(CombatPositionTracker)
    return memory ? new (memory) CombatPositionTracker : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatPositionTracker_CombatObjectBase_Create

// @f4 0x1408c3a00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatPositionMap {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatPositionMap(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatPositionMap

// @f4 0x1408c3a40  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_CombatPositionTracker_CombatObjectBase_Destroy {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_CombatPositionTracker_CombatObjectBase_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_CombatPositionTracker_CombatObjectBase_Destroy(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_CombatPositionTracker_CombatObjectBase_Destroy

// @f4 0x1408c3a60  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_CombatPositionMap(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x18) = 0;
}

// @f4 0x1408c3a70  bscore/bsthashmap.h:369
namespace ns_BSTHashMapBase_End_CombatPositionMap {
// src: modding community (BSTScatterTable entry, 0x20 bytes).
struct ScatterEntry20 {
    char bytes[0x20];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator20 {
    ScatterIterator20(ScatterEntry20* entry, ScatterEntry20* end) : entry(entry), end(end) {}

    ScatterEntry20* entry;  // 00
    ScatterEntry20* end;    // 08
};

// src: modding community (BSTScatterTable with 0x20-byte entries).
struct ScatterTable20E28 {
    char unk00[0xc];
    uint32_t capacity;          // c
    char unk10[0x18];
    ScatterEntry20* entries;   // 28
};

class ScatterTable20Ends : public ScatterTable20E28 {
public:
    ScatterIterator20 BSTHashMapBase_End_CombatPositionMap();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator20 ScatterTable20Ends::BSTHashMapBase_End_CombatPositionMap()
{
    if (entries) {
        ScatterEntry20* end = entries + capacity;
        return ScatterIterator20(end, end);
    }
    return ScatterIterator20(0, 0);
}
}   // namespace ns_BSTHashMapBase_End_CombatPositionMap

// @f4 0x1408c3aa0  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_CombatPositionMap {
// src: modding community (BSTScatterTable entry, 0x20 bytes).
struct ScatterEntry20 {
    char bytes[0x20];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator20 {
    ScatterIterator20(ScatterEntry20* entry, ScatterEntry20* end) : entry(entry), end(end) {}

    ScatterEntry20* entry;  // 00
    ScatterEntry20* end;    // 08
};

// src: modding community (BSTScatterTable with 0x20-byte entries).
struct ScatterTable20E20 {
    char unk00[0x4];
    uint32_t capacity;          // 4
    char unk8[0x18];
    ScatterEntry20* entries;   // 20
};

class ScatterTable20Ends : public ScatterTable20E20 {
public:
    ScatterIterator20 BSTScatterTableBase_EndImpl_CombatPositionMap();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator20 ScatterTable20Ends::BSTScatterTableBase_EndImpl_CombatPositionMap()
{
    if (entries) {
        ScatterEntry20* end = entries + capacity;
        return ScatterIterator20(end, end);
    }
    return ScatterIterator20(0, 0);
}
}   // namespace ns_BSTScatterTableBase_EndImpl_CombatPositionMap

// @f4 0x1408c3ad0  bscore/bsthashmap.h:388
namespace ns_BSTHashMapBase_GetAt_CombatPositionMap_Key_CombatPosition_BSTScatterTableHeapAllocator {
struct Key {
    uint32_t First;
    uint32_t Second;
};

struct CombatPosition {
    uint32_t Location_x;
    uint32_t Location_y;
    uint32_t Location_z;
    uint32_t fRadius;
};

struct Src {
    Key a;
    CombatPosition b;
};

extern "C" void BSTHashMapBase_GetAt_CombatPositionMap_Key_CombatPosition_BSTScatterTableHeapAllocator(void* unused, Src** aWhere, Key* aKey, CombatPosition* aValue)
{
    Src* src = *aWhere;
    if (src == nullptr) {
        return;
    }
    if (src != reinterpret_cast<Src*>(aKey)) {
        aKey->First = src->a.First;
        aKey->Second = src->a.Second;
    }
    Src* src2 = *aWhere;
    aValue->Location_x = src2->b.Location_x;
    aValue->Location_y = src2->b.Location_y;
    aValue->Location_z = src2->b.Location_z;
    aValue->fRadius = src2->b.fRadius;
}
}   // namespace ns_BSTHashMapBase_GetAt_CombatPositionMap_Key_CombatPosition_BSTScatterTableHeapAllocator

// @f4 0x1408c3b10  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_CombatPositionMap_Key_CombatPosition_BSTDefaultScatterTable {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_CombatPositionMap(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_CombatPositionMap(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_CombatPositionMap_Key_CombatPosition_BSTDefaultScatterTable(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_CombatPositionMap_Key_CombatPosition_BSTDefaultScatterTable

// @f4 0x1408c3c00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatPositionMap {
// BSTScatterTableBase_GetAtImpl_CombatPositionMap: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_CombatPositionMap(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_CombatPositionMap(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_CombatPositionMap(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_CombatPositionMap(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatPositionMap

// @f4 0x1408c3c60  game/ai/combat/CombatPositionMap.h:101
namespace ns_CombatPositionTracker_GetClassType {
extern uint32_t CombatPositionTracker_GetClassType_local_static_guard;
extern const char str_CombatPositionTracker[];
extern uint32_t CombatPositionTracker_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPositionTracker_GetClassType()
{
    if ((CombatPositionTracker_GetClassType_local_static_guard & 1) == 0) {
        CombatPositionTracker_GetClassType_local_static_guard |= 1;
        CombatPositionTracker_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPositionTracker);
    }
    return CombatPositionTracker_GetClassType_uiclassType;
}
}   // namespace ns_CombatPositionTracker_GetClassType

// @f4 0x1408c3ca0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatPositionMap {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_CombatPositionMap(Table* t, Entry* apTable) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &apTable[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatPositionMap

// @f4 0x1408c3cf0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_CombatPositionMap {
// BSTScatterTableKernel_GetOccupied_CombatPositionMap: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_CombatPositionMap(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_CombatPositionMap

// @f4 0x1408c3d10  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_CombatPositionMap_Key_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_CombatPositionMap_Key_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_CombatPositionMap_Key_Hash

// @f4 0x1408c3da0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatPositionMap {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatPositionMap()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatPositionMap

// @f4 0x1408c3db0  game/ai/combat/CombatEvents.h:137
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatMovementEvent_QActor(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}

// @f4 0x1408c3dc0  game/ai/combat/CombatPositionMap.h:54
namespace ns_CombatPositionMap_Key_QActor {
// A four-byte value returned through memory.
struct Value
{
    Value(const Value& other) : value(other.value) {}

    uint32_t value;
};

struct Key
{
    Value CombatPositionMap_Key_QActor() const;

    Value First; // 0x00
};

// Returns a copy of the value.
Value Key::CombatPositionMap_Key_QActor() const
{
    return First;
}
}   // namespace ns_CombatPositionMap_Key_QActor

// @f4 0x1408c3dd0  game/ai/PlayerCharacter.h:1094
// src: reasoned name. An owner with an embedded member at +0x720.
struct PlayerCharacter {
    char unk00[0x720];
    char member[1];  // 720
    void* QBulletAutoAim();
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* PlayerCharacter::QBulletAutoAim()
{
    return member;
}

// @f4 0x1408c3de0  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_CombatPositionMap {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_CombatPositionMap(void*);

void BSTHashMapBase_QContainsKey_CombatPositionMap(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_CombatPositionMap(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_CombatPositionMap

// @f4 0x1408c3df0  bscore/BSTScatterTable.h:360
unsigned char BSTScatterTableKernel_QContainsKey_CombatPositionMap(__int64 obj, __int64 value, int value2, __int64 obj2)
{
    __int64 value3;
    __int64 ptr;
    unsigned int value4;
    value3 = 0;
    if (value != 0) {
        ptr = (((__int64)((unsigned int)*(int*)(obj + 4) - 1) & (unsigned int)value2) << 5) + value;
        if (ptr != 0) {
            if (*(__int64*)(ptr + 0x18) != value3) {
                value4 = *(int*)obj2;
                again:
                if (*(int*)ptr == (int)value4) {
                    if (*(int*)(ptr + 4) == (int)(unsigned int)*(int*)(obj2 + 4)) goto done;
                }
                ptr = *(__int64*)(ptr + 0x18);
                if (ptr == 0) goto done2;
                if (ptr == *(__int64*)(obj + 0x10)) goto done2;
                goto again;
                done:
                value3 = ptr;
            }
        }
    }
    done2:
    return value3 != 0;
}

// @f4 0x1408c3e40  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_CombatPositionMap {
struct Key {
    uint32_t a;
    uint32_t b;
};

struct Entry {
    uint32_t a;
    uint32_t b;
    uint64_t pad8;
    uint64_t pad10;
    Entry* next;
};

struct HashMap {
    uint32_t unk0;
    uint32_t mask;
    uint64_t pad8;
    Entry* sentinel;
    uint64_t pad18;
    uint8_t* table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t key, int flag);

char BSTScatterTableBase_QContainsKeyImpl_CombatPositionMap(HashMap* map, Key* aKey)
{
    uint32_t hash[2];
    BSCRC32_GenerateCRC_uint64(hash, *(uint64_t*)aKey, 0);
    Entry* found;
    found = nullptr;
    if (map->table)
    {
        Entry* e = (Entry*)(map->table + (((uint64_t)hash[0] & (uint64_t)(map->mask - 1)) << 5));
        if (e && e->next)
        {
            while (true)
            {
                if (e->a == aKey->a && e->b == aKey->b)
                {
                    found = e;
                    break;
                }
                e = e->next;
                if (!e)
                    break;
                if (e == map->sentinel)
                    break;
            }
        }
    }
    return found != nullptr;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_CombatPositionMap

// @f4 0x1408c3f30  game/ai/combat/CombatInventory.h:126
    struct CombatInventory { unsigned char unknown[0x1b0]; float first; float unknown2[2]; float second;
    float QRawMaxRange() const;
};

float CombatInventory::QRawMaxRange() const
{
    return first - second;
}

// @f4 0x1408c3fa0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatPositionMap {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_CombatPositionMap
{
    unsigned __int64 key;
    void* value;
    void* value2;
    Entry_BSTScatterTableBase_Rehash_CombatPositionMap* next;
};

struct Table_BSTScatterTableBase_Rehash_CombatPositionMap
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_CombatPositionMap* entries;
};

void BSTScatterTableKernel_SetAt_CombatPositionMap_Key_CombatPosition_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_CombatPositionMap* table, Entry_BSTScatterTableBase_Rehash_CombatPositionMap* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_CombatPositionMap* source);

void BSTScatterTableBase_Rehash_CombatPositionMap(Table_BSTScatterTableBase_Rehash_CombatPositionMap* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_CombatPositionMap* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_CombatPositionMap* entries = (Entry_BSTScatterTableBase_Rehash_CombatPositionMap*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_CombatPositionMap), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_CombatPositionMap* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_CombatPositionMap_Key_CombatPosition_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatPositionMap

// @f4 0x1408c40b0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_CombatPositionMap {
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
void BSTScatterTableKernel_ConditionalRemoveAt_CombatPositionMap(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_CombatPositionMap(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_CombatPositionMap(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_CombatPositionMap

// @f4 0x1408c4100  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_CombatPositionMap {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_CombatPositionMap(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_CombatPositionMap(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatPositionMap(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CombatPositionMap

// @f4 0x1408c4120  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CombatPositionMap {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CombatPositionMap(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_CombatPositionMap(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_CombatPositionMap(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CombatPositionMap

// @f4 0x1408c4190  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_CombatPositionMap_Key_CombatPosition_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_CombatPositionMap_Key_CombatPosition_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatPositionMap_Key_CombatPosition_BSTScatterTableHeapAllocator

// @f4 0x1408c4330  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatPositionMap_Key_CombatPosition_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CombatPositionMap(HashMap* map);

void BSTScatterTableBase_SetAtImpl_CombatPositionMap_Key_CombatPosition_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatPositionMap_Key_CombatPosition_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_CombatPositionMap(map);
}

// @f4 0x142a727f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPositionMap {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPositionMap();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPositionMap() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPositionMap);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPositionMap

// @f4 0x142a72820  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPositionMap()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a72830  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPositionMap {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPositionMap;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPositionMap()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPositionMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPositionMap

// @f4 0x142a72840  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPositionMap {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPositionMap;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPositionMap()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPositionMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPositionMap

// @f4 0x142a72850  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPositionMap {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPositionMap;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPositionMap()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPositionMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPositionMap

// @f4 0x142a72860  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatMovementEvent_uiEventID_CombatPositionMap {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatMovementEvent_uiEventID;

void init_CombatEventT_CombatMovementEvent_uiEventID_CombatPositionMap()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatMovementEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatMovementEvent_uiEventID_CombatPositionMap

// @f4 0x142a72880  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatPathStateChangeEvent_uiEventID_CombatPositionMap {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;

void init_CombatEventT_CombatPathStateChangeEvent_uiEventID_CombatPositionMap()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatPathStateChangeEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatPathStateChangeEvent_uiEventID_CombatPositionMap

// @f4 0x142a728a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatPositionMap {
extern float DEG_1_CombatPositionMap;
extern float real_41700000;
extern float DEG_15_CombatPositionMap;

void init_DEG_15_CombatPositionMap()
{
	DEG_15_CombatPositionMap = real_41700000 * DEG_1_CombatPositionMap;
}
}   // namespace ns_init_DEG_15_CombatPositionMap

// @f4 0x142a728c0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_CombatPositionMap {
extern float DEG_1_CombatPositionMap;
extern float real_43340000;
extern float DEG_180_CombatPositionMap;

void init_DEG_180_CombatPositionMap()
{
	DEG_180_CombatPositionMap = real_43340000 * DEG_1_CombatPositionMap;
}
}   // namespace ns_init_DEG_180_CombatPositionMap

// @f4 0x142a728e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatPositionMap {
extern float DEG_TO_RAD_CombatPositionMap;
extern float DEG_1_CombatPositionMap;

void init_DEG_1_CombatPositionMap()
{
    DEG_1_CombatPositionMap = DEG_TO_RAD_CombatPositionMap;
}
}   // namespace ns_init_DEG_1_CombatPositionMap

// @f4 0x142a72900  bscore/bscoremath.h:58
namespace ns_init_DEG_360_CombatPositionMap {
extern float DEG_1_CombatPositionMap;
extern float real_43b40000;
extern float DEG_360_CombatPositionMap;

void init_DEG_360_CombatPositionMap()
{
	DEG_360_CombatPositionMap = real_43b40000 * DEG_1_CombatPositionMap;
}
}   // namespace ns_init_DEG_360_CombatPositionMap

// @f4 0x142a72920  bscore/bscoremath.h:52
namespace ns_init_DEG_90_CombatPositionMap {
extern float DEG_1_CombatPositionMap;
extern float real_42b40000;
extern float DEG_90_CombatPositionMap;

void init_DEG_90_CombatPositionMap()
{
	DEG_90_CombatPositionMap = real_42b40000 * DEG_1_CombatPositionMap;
}
}   // namespace ns_init_DEG_90_CombatPositionMap

// @f4 0x142a72940  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatPositionMap {
extern unsigned char EmptyIdentifierSC_CombatPositionMap[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatPositionMap()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatPositionMap, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatPositionMap

// @f4 0x142a729b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPositionMap {
extern float fHk2BSScaleSC_CombatPositionMap;
extern float fBS2HkScaleSC_CombatPositionMap;

float init_bhkConvert_fBS2HkScaleSC_CombatPositionMap()
{
    fBS2HkScaleSC_CombatPositionMap = 1.0f / fHk2BSScaleSC_CombatPositionMap;
    return 1.0f / fHk2BSScaleSC_CombatPositionMap;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPositionMap

// @f4 0x142a729d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPositionMap {
extern float DEG_15_CombatPositionMap;
extern float fMaxAngleToConsiderForwardC_CombatPositionMap;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPositionMap()
{
    fMaxAngleToConsiderForwardC_CombatPositionMap = DEG_15_CombatPositionMap;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPositionMap

// @f4 0x142a729f0  bspathfinding/MovementDefines.h:205
extern float DEG_1_CombatPositionMap;
extern float fSmallAngleS_CombatPositionMap;

void init_Movement_Constants_fSmallAngleS_CombatPositionMap()
{
    fSmallAngleS_CombatPositionMap = DEG_1_CombatPositionMap;
}

// @f4 0x142a72a10  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatPositionMap {
extern float DEG_1_CombatPositionMap;
extern float fSmallAngleSpeedS_CombatPositionMap;

void init_Movement_Constants_fSmallAngleSpeedS_CombatPositionMap()
{
    fSmallAngleSpeedS_CombatPositionMap = DEG_1_CombatPositionMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatPositionMap

// @f4 0x142a72a30  game/ai/combat/CombatPositionMap.cpp:39
namespace ns_init_registerCombatPositionTracker {
extern unsigned char registerCombatPositionTracker[];
void AutoRegisterCombatObject_CombatPositionTracker_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatPositionTracker();

void init_registerCombatPositionTracker()
{
    AutoRegisterCombatObject_CombatPositionTracker_ctor(registerCombatPositionTracker);
    atexit_atonexit(atexit_registerCombatPositionTracker);
}
}   // namespace ns_init_registerCombatPositionTracker

// @f4 0x142a72a50  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPositionMap {
extern float fBS2HkScaleSC_CombatPositionMap;
extern float vBS2HkScaleSC_CombatPositionMap;
extern float vBS2HkScaleSC_m128_f32_1_CombatPositionMap;
extern float vBS2HkScaleSC_m128_f32_2_CombatPositionMap;

void init_bhkConvert_vBS2HkScaleSC_CombatPositionMap()
{
	vBS2HkScaleSC_CombatPositionMap = fBS2HkScaleSC_CombatPositionMap;
	vBS2HkScaleSC_m128_f32_1_CombatPositionMap = fBS2HkScaleSC_CombatPositionMap;
	vBS2HkScaleSC_m128_f32_2_CombatPositionMap = fBS2HkScaleSC_CombatPositionMap;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPositionMap

// @f4 0x142a72a80  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPositionMap {
extern float fHk2BSScaleSC_CombatPositionMap;
extern float vHk2BSScaleSC_CombatPositionMap;
extern float vHk2BSScaleSC_m128_f32_1_CombatPositionMap;
extern float vHk2BSScaleSC_m128_f32_2_CombatPositionMap;

void init_bhkConvert_vHk2BSScaleSC_CombatPositionMap()
{
	vHk2BSScaleSC_CombatPositionMap = fHk2BSScaleSC_CombatPositionMap;
	vHk2BSScaleSC_m128_f32_1_CombatPositionMap = fHk2BSScaleSC_CombatPositionMap;
	vHk2BSScaleSC_m128_f32_2_CombatPositionMap = fHk2BSScaleSC_CombatPositionMap;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPositionMap

// @f4 0x142bc5b30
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

// @f4 0x142bc5b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPositionMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPositionMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPositionMap

// @f4 0x142bc5ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPositionMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPositionMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPositionMap

// @f4 0x142bc5bb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPositionMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPositionMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPositionMap

// @f4 0x142bc5c00
namespace ns_atexit_registerCombatPositionTracker {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatPositionTracker;

void atexit_registerCombatPositionTracker()
{
    registerCombatPositionTracker = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPositionTracker
