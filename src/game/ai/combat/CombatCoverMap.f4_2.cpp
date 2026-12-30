// Functions of game/ai/combat/CombatCoverMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include "types/BSNavmeshInfo.h"
#include "types/CombatCoverEdgeSegment.h"

// @f4 0x141004ef0  game/ai/combat/CombatCoverMap.cpp:645
namespace ns_CombatCoverMap_FindCoverReservations {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *) throw();
extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue) throw();

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) {
    pLock->LockForRead();
  }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
template <class T, unsigned N> class BSTSmallArray;

struct BSNavmeshTriangleHandle {
  const BSNavmeshInfo *meshInfo;
  unsigned short triangle;
  BSNavmeshTriangleHandle(const BSNavmeshTriangleHandle &rhs)
      : meshInfo(rhs.meshInfo), triangle(rhs.triangle) {}
};
struct BSNavmeshEdgeHandle {
  BSNavmeshTriangleHandle triangle;
  int edge;
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};

class CombatCoverEdge {
public:
  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2];
  NiPoint3 Normal;
  NiPoint3 EdgeVector;
  float fLength;
  unsigned int uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
class CombatCoverSearch;

class CombatCoverReservation {
public:
  __forceinline CombatCoverReservation(const CombatCoverEdge &arCoverEdge)
      : CoverEdge(arCoverEdge) {}
  bool FindCoverReservations(const CombatCoverEdge &arCoverEdge,
                             const CombatCoverEdgeSegment &arCoverEdgeSegment,
                             const CombatCoverSearch *apCoverSearch,
                             BSTSmallArray<float, 32> &arOffsetArray) const;
  CombatCoverEdge CoverEdge;
  BSTArray<unsigned int> ReservationArray;
};

template <class K, class V> struct BSTHashMapEntry {
  K key;
  V value;
  BSTHashMapEntry *next;
};
template <class K, class V> class BSTHashMap {
public:
  typedef BSTHashMapEntry<K, V> Entry;
  unsigned __int64 pad00;
  unsigned pad08, capacity, freeCount, goodCount;
  Entry *sentinel;
  unsigned __int64 pad20;
  Entry *entries;
  __forceinline Entry *find(K key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *iter = entries + ((capacity - 1) & hash);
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
  __forceinline bool GetAt(K key, V &out) const {
    Entry *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
};

class CombatCoverMap {
public:
  bool FindCoverReservations(const CombatCoverEdge &arCoverEdge,
                             const CombatCoverEdgeSegment &arCoverEdgeSegment,
                             const CombatCoverSearch *apCoverSearch,
                             BSTSmallArray<float, 32> &arOffsetArray) const;
  void *singletonVtbl;
  BSTHashMap<unsigned int, CombatCoverReservation *> CoverMap;
  mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141004ef0
bool CombatCoverMap::FindCoverReservations(
    const CombatCoverEdge &arCoverEdge,
    const CombatCoverEdgeSegment &arCoverEdgeSegment,
    const CombatCoverSearch *apCoverSearch,
    BSTSmallArray<float, 32> &arOffsetArray) const {
  BSAutoReadLock locker(&Lock);
  CombatCoverReservation *reservation;
  if (CoverMap.GetAt(arCoverEdge.uiCoverKey, reservation))
    return reservation->FindCoverReservations(arCoverEdge, arCoverEdgeSegment,
                                              apCoverSearch, arOffsetArray);
  return CombatCoverReservation(arCoverEdge)
      .FindCoverReservations(arCoverEdge, arCoverEdgeSegment, apCoverSearch,
                             arOffsetArray);
}
}   // namespace ns_CombatCoverMap_FindCoverReservations
