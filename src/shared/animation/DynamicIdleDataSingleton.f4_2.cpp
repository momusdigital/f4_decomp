// Functions of shared/animation/DynamicIdleDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "TESObjectREFR.h"
#include "shared/BSStaticStringT.h"
#include "types/ScrapHeap.h"

// @f4 0x14003a3c0  shared/animation/DynamicIdleDataSingleton.cpp:115
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern void BSCRC32_GenerateCRC_2(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, void *arFunctor, unsigned auiReserveSize, unsigned auiElemSize);
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

class BSAutoReadLock {
public:
  BSReadWriteLock *pLock;
  explicit BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { BSReadWriteLock_LockForRead(pLock); }
  ~BSAutoReadLock() {
    if (pLock)
      BSReadWriteLock_UnlockRead(pLock);
  }
};

namespace BSResource {
struct ID {
  unsigned uiFile;
  unsigned uiExt;
  unsigned uiDir;
  ID(const char *apPath);
};
}

class BSFixedString {
public:
  ~BSFixedString();
  const char *data;
};

class BSScrapArrayAllocator {
public:
  ScrapHeap* heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  static void DestructItems(T *apItems, unsigned auiCount) {
    for (unsigned i = 0; i < auiCount; ++i)
      apItems[i].~T();
  }
  explicit BSScrapArray(unsigned auiReserve) {
    BSTArrayBase_ctor(this);
    ScrapFunctor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &functor, auiReserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      DestructItems(static_cast<T *>(data), size);
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

template <class T> struct Slot {
  unsigned key;
  T value;
  Slot *next;
};
template <class T> struct Table {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  Slot<T> *sentinel;
  void *allocator;
  Slot<T> *entries;
  __forceinline Slot<T> *find(unsigned key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    Slot<T> *match = 0;
    if (entries) {
      Slot<T> *iter = entries + ((capacity - 1) & hash);
      if (iter && iter->next) {
        do {
          if (iter->key == key) {
            match = iter;
            break;
          }
          iter = iter->next;
        } while (iter && iter != sentinel);
      }
    }
    return match;
  }
  __forceinline bool get(unsigned key, T &out) const {
    Slot<T> *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
};

extern bool DynamicIdleDataSingleton_GetRandomFileName(TESObjectREFR &arActor, BSScrapArray<BSFixedString> &arRandomFilenameA, BSStaticStringT<260> &arOutPath);
extern BSStaticStringT<260> &BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(BSStaticStringT<260> *self, const char *apString);

class DynamicIdleDataSingletonHelper {
public:
  struct FileInfo;
  struct FileArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
  struct CollectNames {
    BSScrapArray<BSFixedString> &rNames;
    explicit CollectNames(BSScrapArray<BSFixedString> &arNames) : rNames(arNames) {}
  };
  void *sinks[3];
  void *mapHeader;
  Table<FileArray *> DirectoryToFileLookup;
  char DataLock[8];
  bool GetFilePath(const char *apDirectory, TESObjectREFR &arActor, BSStaticStringT<260> &arOutPath) const;
};
extern void BSTArray_ForEach_DynamicIdleDataSingletonHelper(DynamicIdleDataSingletonHelper::FileArray *self, const DynamicIdleDataSingletonHelper::CollectNames &arFunctor);

// src: PC_PDB_2019 0x14003a3c0
bool DynamicIdleDataSingletonHelper::GetFilePath(const char *apDirectory, TESObjectREFR &arActor,
                                                 BSStaticStringT<260> &arOutPath) const {
  BSAutoReadLock lock((BSReadWriteLock *)DataLock);
  BSResource::ID sdir(apDirectory);
  bool result = false;
  FileArray *pFiles = 0;
  if (DirectoryToFileLookup.get(sdir.uiDir, pFiles) && pFiles && pFiles->size) {
    BSScrapArray<BSFixedString> randomAnimA(pFiles->size);
    BSTArray_ForEach_DynamicIdleDataSingletonHelper(pFiles, CollectNames(randomAnimA));
    result = DynamicIdleDataSingleton_GetRandomFileName(arActor, randomAnimA, arOutPath);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&arOutPath, ".hkx");
  }
  return result;
}
