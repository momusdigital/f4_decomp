#include <intrin.h>
#include <string.h>

extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void BSTScatterTableBase_Rehash_BGSWaterCollisionManager(void *self);

class BGSWaterUpdateI {
public:
  virtual ~BGSWaterUpdateI();
  long refCount;
};

class BGSWaterCollisionManager {
public:
  typedef ::BGSWaterUpdateI BGSWaterUpdateI;
};

class WaterPtr {
public:
  BGSWaterUpdateI *ptr;
  WaterPtr(BGSWaterUpdateI *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  WaterPtr(const WaterPtr &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~WaterPtr() {
    if (ptr && !_InterlockedDecrement(&ptr->refCount))
      delete ptr;
  }
};

struct WaterEntry {
  WaterPtr key;
  WaterEntry *next;
  void Init(const WaterPtr &k, WaterEntry *n) {
    key.ptr = k.ptr;
    if (key.ptr)
      _InterlockedIncrement(&key.ptr->refCount);
    next = n;
  }
};

class WaterTable {
public:
  unsigned traits, capacity, freeCount, lastFree;
  WaterEntry *sentinel;
  void *allocator;
  WaterEntry *entries;

  static unsigned Hash(unsigned __int64 key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    return hash;
  }
  __forceinline WaterEntry *GetNewEntry(WaterEntry *table, unsigned mask, WaterEntry *fresh) {
    unsigned count = freeCount;
    if (!count)
      return 0;
    do {
      lastFree = (lastFree - 1) & mask;
      WaterEntry *candidate = &table[lastFree];
      if (!candidate->next)
        fresh = candidate;
    } while (!fresh);
    freeCount = count - 1;
    return fresh;
  }
  __forceinline bool SetAt(WaterEntry *table, unsigned hash, const WaterPtr &key, WaterEntry *fresh) {
    if (!table)
      return false;
    WaterEntry *target = &table[hash & (capacity - 1)];
    if (!target->next) {
      target->Init(key, sentinel);
      --freeCount;
      return true;
    }
    WaterEntry *entry = target;
    do {
      if (entry->key.ptr == key.ptr)
        return true;
      entry = entry->next;
    } while (entry != sentinel);
    fresh = GetNewEntry(table, capacity - 1, fresh);
    if (!fresh)
      return false;
    WaterEntry *home = &table[Hash(reinterpret_cast<unsigned __int64>(target->key.ptr)) & (capacity - 1)];
    if (target == home) {
      fresh->Init(key, target->next);
      target->next = fresh;
    } else {
      while (home->next != target)
        home = home->next;
      memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
      home->next = fresh;
      target->Init(key, sentinel);
    }
    return true;
  }
  __forceinline void Insert(const WaterPtr &key) {
    unsigned hash = Hash(reinterpret_cast<unsigned __int64>(key.ptr));
    WaterEntry *fresh = 0;
    while (!SetAt(entries, hash, key, fresh))
      BSTScatterTableBase_Rehash_BGSWaterCollisionManager(this);
  }
};

class TESObjectCELL {
public:
  char cellPad[0x98];
  WaterTable WaterSet;
  void AddWaterObject(BGSWaterCollisionManager::BGSWaterUpdateI &arWater);
};

// src: PC_PDB_2019 0x1403b8bb0
void TESObjectCELL::AddWaterObject(BGSWaterCollisionManager::BGSWaterUpdateI &arWater) {
  WaterPtr spWater(&arWater);
  WaterSet.Insert(spWater);
}
