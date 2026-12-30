#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new.h>
#include <string.h>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/TESQuestTarget.h"
#include "types/BSTObjectArenaScrapAlloc.h"

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

extern SettingT<INISettingCollection> iMaxQuestObjectives;

class TESQuest;
class BGSQuestObjective;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    // Q14: Both bounds return null for an empty array before computing element addresses.
    T* begin()
    {
        if (!this->size)
            return 0;
        return static_cast<T*>(this->data);
    }
    T* end()
    {
        if (!this->size)
            return 0;
        return static_cast<T*>(this->data) + this->size;
    }

    uint32_t Find(const T& item, uint32_t start = 0) const
    {
        uint32_t count = this->size;
        uint32_t index = 0xffffffff;
        for (uint32_t i = start; i < count && index == 0xffffffff; i += 1) {
            if (static_cast<const T*>(this->data)[i] == item)
                index = i;
        }
        return index;
    }

    void Insert(uint32_t index, const T& item)
    {
        if (BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->data, this->capacity, index, sizeof(T))) {
            T* slot = static_cast<T*>(this->data) + index;
            if (slot)
                new (slot) T(item);
        }
    }

    void RemoveFront(uint32_t count)
    {
        if (count == this->size) {
            if (this->data)
                this->size = 0;
        } else {
            // Q14: Pass the count-bearing base separately from the captured allocator storage.
            auto shiftItems = [&](BSTArrayBase& items) {
                items.MoveItems(this->data, 0, count, items.size - count, sizeof(T));
                items.size -= count;
            };
            shiftItems(*this);
        }
    }
};

template <class T>
class ArrayIterator {
public:
    ArrayIterator(T* apPos) : pPos(apPos) {}
    bool operator!=(const ArrayIterator& arOther) const { return pPos != arOther.pPos; }
    T* operator->() const { return pPos; }
    ArrayIterator& operator++()
    {
        ++pPos;
        return *this;
    }

    T* pPos;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t count) { BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(T)); }
    ~BSScrapArray()
    {
        if (this->data) {
            BSScrapArrayAllocator::Deallocate();
            this->size = 0;
        }
    }
};

class QuestTargetArray : public BSTArray<TESQuestTarget*, BSTArrayHeapAllocator> {
public:
    QuestTargetArray(const BSScrapArray<TESQuestTarget*>& arTargets);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint64_t uiNextRepath;
};



template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(const T* apElement, const Page* apPage) : pElement(apElement), pPage(apPage) {}
        // Q14: Copy both the current element and its page for traversal across page boundaries.
        const_iterator(const const_iterator& rhs) : pElement(rhs.pElement), pPage(rhs.pPage) {}
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T& operator*() const { return *pElement; }
        const_iterator& operator++()
        {
            ++pElement;
            if (reinterpret_cast<const char*>(pElement) >= pPage->data + sizeof(pPage->data)) {
                pPage = pPage->pNext;
                if (pPage)
                    pElement = reinterpret_cast<const T*>(pPage->data);
            }
            return *this;
        }

        const T* pElement;
        const Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), uiSize(0) {}
    ~BSTObjectArena();

    const T* EndPos() const
    {
        const char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->data + sizeof(pCurr->data)) {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = pNext->data;
        }
        return reinterpret_cast<const T*>(pPos);
    }
    const_iterator end() const { return const_iterator(EndPos(), 0); }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const char* pPos = pCurrHeadPos;
        const Page* pPage = pHead;
        const char* pPageEnd = pPage->data + sizeof(pPage->data);
        uint32_t uiCount = uiSize;
        while (uiCount-- && eResult == BSContainer::kContinue) {
            eResult = arFunctor(*reinterpret_cast<const T*>(pPos));
            pPos += sizeof(T);
            if (pPos >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->data;
                    pPageEnd = pPage->data + sizeof(pPage->data);
                }
            }
        }
        return eResult;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

typedef BSTObjectArena<BGSQuestObjective*, BSTObjectArenaScrapAlloc, 32> ObjectiveArena;

class TESQuest {
public:
    void GetObjectiveORBlock(ObjectiveArena& arORBlock, BGSQuestObjective* apObjective);
    void SetKeepInstance(bool abKeep);
};

class BGSQuestObjective {
public:
    void UpdateCurrentTargetList(QuestTargetArray& arTargets, bool abForce);
    void UpdateCurrentTargetList(BSScrapArray<TESQuestTarget*>& arTargets, bool abForce);

    void* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    unsigned int uiNumTargets;
    unsigned short usIndex;
    bool bInitialized;
    char cState;
    int uiFlags;
};

class BGSInstancedQuestObjective {
public:
    BGSInstancedQuestObjective(BGSQuestObjective* apObjective, unsigned int auiInstanceID);
    bool operator==(const BGSInstancedQuestObjective& arOther) const;
    void RefreshState();

    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    unsigned int eInstanceState;
};

namespace PlayerCharacterQuestEvent {
struct Event {
    int eType;
    BGSInstancedQuestObjective* pObjective;
    Event& operator=(const Event& rhs_) { eType = rhs_.eType; pObjective = rhs_.pObjective; return *this; }
};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);
};

BSTEventSource<PlayerCharacterQuestEvent::Event>& PlayerCharacterQuestEvent_QEventSource();  // PlayerCharacterQuestEvent::QEventSource

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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
    ~BSTScatterTableEntry() { next = 0; }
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
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<T*> {
    static bool Equal(T* const& left, T* const& right) { return left == right; }
    static unsigned int Hash(T* const& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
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

// The shared map names the quest-target specialization separately.
struct TESQuestQuestTargetArrayEntry;
class TESQuestQuestTargetArrayEntryKernel {
public:
    TESQuestQuestTargetArrayEntry* GetNewEntry(TESQuestQuestTargetArrayEntry* table);
};

template <class Traits> class BSTScatterTableBase;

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

    Entry* GetNewEntry()
    {
        // SetAt allocates against the current table under QuestTargetLock.
        Entry* table = static_cast<BSTScatterTableBase<Traits>*>(this)->entries;
        // Q14: Use the mapped concrete names at the quest table allocation boundary.
        TESQuestQuestTargetArrayEntryKernel* kernel = reinterpret_cast<TESQuestQuestTargetArrayEntryKernel*>(this);
        TESQuestQuestTargetArrayEntry* entries = reinterpret_cast<TESQuestQuestTargetArrayEntry*>(table);
        return reinterpret_cast<Entry*>(kernel->GetNewEntry(entries));
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140ed4130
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
template <class F>
__forceinline bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->SetNext(0);
                        } else {
                            entry->SetNext(0);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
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
        uint32_t hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

    __forceinline bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V>
struct BSTDefaultScatterTable {
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    __forceinline bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class PlayerCharacter {
public:
    void UpdateInstancedQuestObjective(BGSQuestObjective* apObj, unsigned int auiInstanceID);

    uint64_t unk000[0x628 / 8];
    BSSpinLock ActorToDisplayOnHUDLock;
    BSSpinLock QuestTargetLock;
    uint64_t unk638[(0x7d8 - 0x638) / 8];
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;
    BSTHashMap<TESQuest*, QuestTargetArray*, BSTDefaultScatterTable> QuestTargets;
};

// src: PC_PDB_2019 0x140ea4240
void PlayerCharacter::UpdateInstancedQuestObjective(BGSQuestObjective* apObj, unsigned int auiInstanceID)
{
    AutoMemContext memContext(0x66);
    BSAutoLock<BSSpinLock> locker(QuestTargetLock);

    BGSInstancedQuestObjective objInst(apObj, auiInstanceID);
    {
      unsigned int uiinsertionIdx = listObjectives.Find(objInst);
      if (uiinsertionIdx != 0xffffffff) {
          listObjectives[uiinsertionIdx].RefreshState();
          PlayerCharacterQuestEvent::Event event = { 1, &listObjectives[uiinsertionIdx] };
          PlayerCharacterQuestEvent_QEventSource().Notify(event);
      } else {
          uiinsertionIdx = listObjectives.size;
          ObjectiveArena newGuyORBlock;
          objInst.pObjective->pOwnerQuest->GetObjectiveORBlock(newGuyORBlock, apObj);

          bool bcontinue = true;
          {
            unsigned int uicurIndex = 0;
            while (bcontinue && uicurIndex < listObjectives.size) {
                if (newGuyORBlock.uiSize == 0) {
                    ObjectiveArena existingGuyORBlock;
                    BGSQuestObjective* pexisting = listObjectives[uicurIndex].pObjective;
                    pexisting->pOwnerQuest->GetObjectiveORBlock(existingGuyORBlock, pexisting);
                    // Q14: Keep the start and end iterators in separate locals for this search.
                    ObjectiveArena::const_iterator it = existingGuyORBlock.begin();
                    ObjectiveArena::const_iterator itEnd = existingGuyORBlock.end();
                    for (; it != itEnd; ++it) {
                        if (*it == apObj) {
                            uiinsertionIdx = uicurIndex;
                            bcontinue = false;
                            break;
                        }
                    }
                } else {
                    auto functor = [&](BGSQuestObjective* apBlockObj) -> BSContainer::ForEachResult {
                        if (listObjectives[uicurIndex].pObjective == apBlockObj && listObjectives[uicurIndex].uiInstanceID == auiInstanceID) {
                            if (apObj->usIndex > apBlockObj->usIndex) {
                                uiinsertionIdx = uicurIndex + 1;
                            } else {
                                bcontinue = false;
                                uiinsertionIdx = uicurIndex;
                            }
                            return BSContainer::kStop;
                        }
                        return BSContainer::kContinue;
                    };
                    newGuyORBlock.ForEach(functor);
                }
                ++uicurIndex;
            }
          }

          listObjectives.Insert(uiinsertionIdx, objInst);
          PlayerCharacterQuestEvent::Event addEvent = { 0, &objInst };
          PlayerCharacterQuestEvent_QEventSource().Notify(addEvent);

          if (apObj->pOwnerQuest)
              apObj->pOwnerQuest->SetKeepInstance(true);

          if (listObjectives.size > iMaxQuestObjectives.uValue.u) {
              // Q14: Take the first owner as an argument and count its leading run through a local array reference.
              auto countFirstQuestObjectives = [&](TESQuest* firstQuest) -> unsigned int {
                  auto& arItems = listObjectives;
                  unsigned int uiremove = 0;
                  ArrayIterator<BGSInstancedQuestObjective> it(arItems.begin());
                  ArrayIterator<BGSInstancedQuestObjective> itEnd(arItems.end());
                  // Q14: Advance the same iterator through a reference while counting removals.
                  ArrayIterator<BGSInstancedQuestObjective>& iter = it;
                  while (iter != itEnd && iter->pObjective->pOwnerQuest == firstQuest) {
                      ++iter;
                      ++uiremove;
                  }
                  return uiremove;
              };
              listObjectives.RemoveFront(countFirstQuestObjectives(listObjectives[0].pObjective->pOwnerQuest));
              PlayerCharacterQuestEvent::Event removeEvent = { 2, static_cast<BGSInstancedQuestObjective*>(listObjectives.data) };
              PlayerCharacterQuestEvent_QEventSource().Notify(removeEvent);
          }

          TESQuest* powner = apObj->pOwnerQuest;
          QuestTargetArray* pobjTargetArray;
          bool callRes1 = QuestTargets.GetAt(powner, pobjTargetArray);
          if (callRes1) {
              apObj->UpdateCurrentTargetList(*pobjTargetArray, false);
              if (pobjTargetArray->size == 0) {
                  QuestTargets.RemoveAt(powner);
                  delete pobjTargetArray;
                  PlayerCharacterQuestEvent::Event clearEvent = { 3, &objInst };
                  PlayerCharacterQuestEvent_QEventSource().Notify(clearEvent);
              }
          } else {
              BSScrapArray<TESQuestTarget*> temparray(16);
              apObj->UpdateCurrentTargetList(temparray, false);
              if (temparray.size) {
                  pobjTargetArray = new QuestTargetArray(temparray);
                  QuestTargets.SetAt(powner, pobjTargetArray);
                  PlayerCharacterQuestEvent::Event targetEvent = { 4, &objInst };
                  PlayerCharacterQuestEvent_QEventSource().Notify(targetEvent);
              }
          }
      }
    }
}

