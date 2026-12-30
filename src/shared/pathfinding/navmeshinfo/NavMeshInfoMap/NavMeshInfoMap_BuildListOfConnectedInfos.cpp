#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <new>

#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingDoor.h"
#include "types/BSNavmesh.h"
#include "types/BSCompressedNavmeshBounds.h"

template <class T> struct BSReadLockPolicy {
  static void Lock(T &lock) { lock.LockForRead(); }
  static void Unlock(T &lock) { lock.UnlockRead(); }
};
template <class T, class Allocator>
static inline unsigned GetSize(const BSTArray<T, Allocator> &array) {
  return array.size;
}

template <class T, class Allocator>
static inline T &Element(const BSTArray<T, Allocator> &array, size_t i) {
  return static_cast<T *>(array.data)[i];
}

template <class T, class Allocator>
static inline unsigned AppendSlot(BSTArray<T, Allocator> &array) {
  BSTArrayAllocatorFunctor<Allocator> functor(&array);
  return array.AddUninitialized(functor, array.QAllocSize(), sizeof(T));
}
template <class T, class Allocator>
static inline void Append(BSTArray<T, Allocator> &array, const T &value) {
  unsigned i = AppendSlot(array);
  if (i != ~0u)
    new (&Element(array, i)) T(value);
}
class TESObjectCELL;
class TESWorldSpace : public TESForm {};
class PathingCell : public BSPathingCell {
public:
  TESWorldSpace *GetWorldSpace() const;
  TESObjectCELL *GetCell() const;
};
class BSNavmeshInfo {
public:
  unsigned NavMeshID;
  TESWorldSpace *GetWorldSpace() const {
    return GetPathingCell()->GetWorldSpace();
  }
  unsigned GetID() const { return NavMeshID; }
  PathingCell *GetPathingCell() const {
    return static_cast<PathingCell *>(spCell.pPtr);
  }
  NiPoint3 ApproxLocation;
  BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>
      *pConnectedDoorsA;
  unsigned *pAdjacentMeshesA;
  BSTArray<unsigned, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
  unsigned short usConnectedDoorCount, usAdjacentMeshCount;
  float fPreferredPercent;
  BSNavmesh *pNavMesh;
  BSCompressedNavmeshBounds *pBounds;
  BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
  unsigned short usPreferredStartIndex;
  unsigned char uiFlags;
  unsigned short GetAdjacentMeshCount() const {
    return static_cast<unsigned short>(usAdjacentMeshCount +
                                       GetSize(AdjacentDynamicMeshesA));
  }
  unsigned GetAdjacentMesh(unsigned short index) const {
    unsigned id = 0;
    if (index < usAdjacentMeshCount) {
      if (pAdjacentMeshesA)
        id = pAdjacentMeshesA[index];
    } else {
      index -= usAdjacentMeshCount;
      if (index < GetSize(AdjacentDynamicMeshesA))
        id = Element(AdjacentDynamicMeshesA, index);
    }
    return id;
  }
};
typedef BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> InfoArray;
template <class T> class BSTSingletonExplicit {};
class BSNavmeshInfoMap : public BSTSingletonExplicit<BSNavmeshInfoMap> {
public:
  virtual ~BSNavmeshInfoMap();
  virtual void BuildListOfConnectedInfos(const BSNavmeshInfo *,
                                         InfoArray *) = 0;
};
template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
    bool Occupied() const { return next != 0; }
    const K &Key() const { return key; }
    const V &Value() const { return value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Entries() const { return entries; }
  unsigned Capacity() const { return capacity; }
  Entry *End() const { return Entries() ? Entries() + Capacity() : 0; }
  class Iterator {
  public:
    Entry *current, *end;
    Iterator() : current(0), end(0) {}
    bool AtEmpty() const { return IsEmpty(current, end); }
    static bool IsEmpty(Entry *const &current, Entry *const &end) {
      return current < end && !current->Occupied();
    }
    void Next() {
      do {
        ++current;
      } while (current < end && !current->Occupied());
    }
    bool Read(K &key, V &value) const {
      if (!current)
        return false;
      key = current->Key();
      value = current->Value();
      return true;
    }
  };
  Iterator Begin() const {
    Iterator it;
    if (Entries()) {
      it.current = Entries();
      it.end = End();
      while (it.AtEmpty())
        ++it.current;
    }
    return it;
  }
};
typedef BSTHashMap<unsigned __int64, InfoArray *, BSTDefaultScatterTable>
    InfoTable;
class BSPrecomputedNavmeshInfoPathMap
    : public BSTSingletonExplicit<BSPrecomputedNavmeshInfoPathMap> {
public:
  BSTArray<BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> *,
           BSTArrayHeapAllocator>
      AllPaths;
  BSTHashMap<const BSNavmeshInfo *, unsigned, BSTDefaultScatterTable>
      InfoToIndexMap;
};
class PrecomputedNavmeshInfoPathMap : public BSPrecomputedNavmeshInfoPathMap {};
class NavMeshInfo;
class NavMeshInfoMap : public TESForm,
                       public BSNavmeshInfoMap,
                       public PrecomputedNavmeshInfoPathMap {
public:
  bool bUpdateAll;
  InfoArray StaleNavmeshInfos;
  BSTHashMap<unsigned, NavMeshInfo *, BSTDefaultScatterTable> InfoMap;
  InfoTable CKNavMeshInfoMap;
  BSReadWriteLock MapLock;
  bool bInit;
  const InfoArray *FindNavMeshInfoForInteriorCell(TESObjectCELL *);
  virtual void BuildListOfConnectedInfos(const BSNavmeshInfo *, InfoArray *);
};

// src: PC_PDB_2019 0x14074efd0
void NavMeshInfoMap::BuildListOfConnectedInfos(
    const BSNavmeshInfo *apNavMeshInfo, InfoArray *apReturnArray) {
  BSAutoLock<BSReadWriteLock, BSReadLockPolicy> lock(MapLock);
  if (!apNavMeshInfo->GetWorldSpace()) {
    const InfoArray *infos = FindNavMeshInfoForInteriorCell(
        apNavMeshInfo->GetPathingCell()->GetCell());
    if (infos) {
      unsigned count = GetSize(*infos);
      for (unsigned i = 0; i < count; ++i) {
        BSNavmeshInfo *const &info = Element(*infos, i);
        int adjacent = info->GetAdjacentMeshCount();
        for (unsigned short j = 0; j < adjacent; ++j) {
          if (info->GetAdjacentMesh(j) == apNavMeshInfo->GetID()) {
            Append(*apReturnArray, info);
            break;
          }
        }
      }
    }
  } else {
    unsigned __int64 worldKey = static_cast<unsigned __int64>(
                                    apNavMeshInfo->GetWorldSpace()->GetFormID())
                                << 32;
    // A live table entry supplies the key on every visit.
    unsigned __int64 key;
    for (InfoTable::Iterator it = CKNavMeshInfoMap.Begin();
         it.current != CKNavMeshInfoMap.End(); it.Next()) {
      InfoArray *infos = 0;
      it.Read(key, infos);
      if ((key & 0xffffffff00000000ULL) == worldKey && infos) {
        unsigned count = GetSize(*infos);
        for (unsigned i = 0; i < count; ++i) {
          BSNavmeshInfo *const &info = Element(*infos, i);
          unsigned short adjacent = info->GetAdjacentMeshCount();
          for (unsigned short j = 0; j < adjacent; ++j) {
            if (info->GetAdjacentMesh(j) == apNavMeshInfo->GetID()) {
              Append(*apReturnArray,
                     static_cast<BSNavmeshInfo **>(infos->QBuffer())[i]);
              break;
            }
          }
        }
      }
    }
  }
}
