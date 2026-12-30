// Functions of shared/tesforms/world/BGSLocation in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "types/BGSLoadGameBuffer.h"

// @f4 0x140381ae0  shared/tesforms/world/BGSLocation.cpp:2116
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

extern BSReadWriteLock MetaMapLock;
extern __declspec(thread) unsigned etMemContextS;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

struct FormPair {
  unsigned first, second;
};
struct SpecialRefMetaData {
  unsigned flags, referenceState;
};
struct PairArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Resize(unsigned count) {
    if (!count) {
      if (data)
        size = 0;
    } else if (count != size && count > capacity) {
      bool success;
      if (!capacity)
        success = Allocate(count, sizeof(FormPair));
      else
        success = Reallocate(count, size, 0, 0, sizeof(FormPair));
      if (!success)
        return;
    }
    size = count;
  }
};

template <class T> struct ScatterTable {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    void Init(const unsigned &k, T v, Entry *link) {
      key = k;
      value = v;
      next = link;
    }
  };
  unsigned allocatorState, capacity, freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
extern ScatterTable<SpecialRefMetaData> BGSLocation_MetaDataMap_at_8;
extern ScatterTable<PairArray *> BGSLocation_LocLinkMap_at_8;
extern bool BSTScatterTableKernel_SetAt_SpecialRefMetaData_NoOpPreviousValueFunctor(void *, void *, unsigned, unsigned const &,
                          SpecialRefMetaData const &, void *);
extern void BSTScatterTableBase_Rehash_SpecialRefMetaData(void *);
extern void BSTScatterTableBase_Rehash_BSTArray_BSTTuple(void *);
extern "C" __declspec(dllimport) int __cdecl
memcpy_s(void *, size_t, const void *, size_t) throw();

struct ScopedMemoryContext {
  unsigned saved;
  ScopedMemoryContext(unsigned tag) : saved(etMemContextS) {
    etMemContextS = tag;
  }
  ~ScopedMemoryContext() { etMemContextS = saved; }
};
__forceinline bool SetAt(unsigned hash, const unsigned &uikeyID,
                         PairArray *pairs) {
  ScatterTable<PairArray *> &table = BGSLocation_LocLinkMap_at_8;
  typedef ScatterTable<PairArray *>::Entry Entry;

  Entry *entries = table.entries;
  bool inserted = false;
  if (entries) {
    unsigned mask = table.capacity - 1;
    Entry *bucket = entries + (size_t(hash) & mask);
    if (!bucket->next) {
      bucket->Init(uikeyID, pairs, table.sentinel);
      --table.freeCount;
      return true;
    }
    Entry *it = bucket;
    do {
      if (it->key == uikeyID) {
        it->value = pairs;
        return true;
      }
      it = it->next;
    } while (it != table.sentinel);
    Entry *freeEntry = 0;
    unsigned freeCount = table.freeCount;
    if (freeCount) {
      while (!freeEntry) {
        table.freeOffset = (table.freeOffset - 1) & mask;
        Entry *candidate = entries + table.freeOffset;
        if (!candidate->next)
          freeEntry = candidate;
      }
      --table.freeCount;
      unsigned oldHash;
      BSCRC32::GenerateCRC(oldHash, bucket->key, 0);
      Entry *home = entries + (size_t(oldHash) & (table.capacity - 1));
      if (bucket == home) {
        freeEntry->Init(uikeyID, pairs, bucket->next);
        bucket->next = freeEntry;
      } else {
        while (home->next != bucket)
          home = home->next;
        memcpy_s(freeEntry, sizeof(Entry), bucket, sizeof(Entry));
        home->next = freeEntry;
        bucket->Init(uikeyID, pairs, table.sentinel);
      }
      inserted = true;
    }
  }
  return inserted;
}
inline unsigned Hash(unsigned key) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, key, 0);
  return crc;
}
class BGSLocation {
public:
  static void LoadGameStaticData(BGSLoadGameBuffer *apLoadGameBuffer) throw();
};

// src: PC_PDB_2019 0x140381ae0
void BGSLocation::LoadGameStaticData(
    BGSLoadGameBuffer *apLoadGameBuffer) throw() {
  ScopedMemoryContext tag(104);
  MetaMapLock.LockForWrite();
  unsigned metadataCount = apLoadGameBuffer->LoadVariableSizedValue();
  if (metadataCount) {
    size_t remaining = metadataCount;
    do {
      unsigned uirefID;
      SpecialRefMetaData metadata;
      metadata.flags = 0;
      metadata.referenceState = 0;
      apLoadGameBuffer->LoadFormID(uirefID);
      apLoadGameBuffer->LoadDataEndian(&metadata, sizeof(metadata), 1);
      unsigned hash;
      BSCRC32::GenerateCRC(hash, uirefID, 0);
      char handler;
      unsigned bucketHash = hash;
      while (!BSTScatterTableKernel_SetAt_SpecialRefMetaData_NoOpPreviousValueFunctor(&BGSLocation_MetaDataMap_at_8, BGSLocation_MetaDataMap_at_8.entries, bucketHash,
                            uirefID, metadata, &handler))
        BSTScatterTableBase_Rehash_SpecialRefMetaData(&BGSLocation_MetaDataMap_at_8);
    } while (--remaining);
  }
  MetaMapLock.UnlockWrite();
  unsigned linkArrayCount = apLoadGameBuffer->LoadVariableSizedValue();
  if (linkArrayCount) {
    size_t remaining = linkArrayCount;
    do {
      unsigned uikeyID = 0;
      apLoadGameBuffer->LoadFormID(uikeyID);
      PairArray *pairs =
          new (MemoryManager::Instance().Allocate(sizeof(PairArray), 0, false))
              PairArray;
      unsigned count = apLoadGameBuffer->LoadVariableSizedValue();
      pairs->Resize(count);
      for (unsigned i = 0; i < count; ++i) {
        FormPair &pair = static_cast<FormPair *>(pairs->data)[i];
        apLoadGameBuffer->LoadFormID(pair.first);
        apLoadGameBuffer->LoadFormID(pair.second);
      }
      unsigned hash = Hash(uikeyID);
      while (!SetAt(hash, uikeyID, pairs))
        BSTScatterTableBase_Rehash_BSTArray_BSTTuple(&BGSLocation_LocLinkMap_at_8);

    } while (--remaining);
  }
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
