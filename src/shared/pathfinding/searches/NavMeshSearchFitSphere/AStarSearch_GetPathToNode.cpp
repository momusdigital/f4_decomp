#include "BSTArray.h"
#include <new>

extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *,
                          const BSTArrayBase::IAllocatorFunctor &, unsigned,
                          unsigned, unsigned);
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
  struct Functor {
    const void **table;
    Allocator *allocator;
  };

public:
  T *data() { return static_cast<T *>(this->Allocator::data); }
  __forceinline void clear() {
    if (data())
      size = 0;
  }
  void reserveExtra(unsigned n) {
    unsigned requested = this->size + n, uiCapacity = this->capacity;
    if (requested > uiCapacity) {
      Functor f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
      BSTArrayBase_SetAllocSize(this, reinterpret_cast<IAllocatorFunctor &>(f),
                    uiCapacity, requested, sizeof(T));
    }
  }
  void append(const T &item) {
    unsigned uiCapacity = this->capacity;
    Functor f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                  uiCapacity, sizeof(T));
    f.table = BSTArrayBase_IAllocatorFunctor_vftable;
    if (i != ~0u) {
      T *slot = data() + i;
      if (slot)
        new (slot) T(item);
    }
  }
  unsigned Add(const T &aValue);
};

template <class T> inline void Swap(T &a, T &b) {
  T tmp = a;
  a = b;
  b = tmp;
}
template <class T, class Allocator>
void Reverse(BSTArray<T, Allocator> &arArray) {
  if (arArray.size > 1) {
    for (unsigned i = 0, j = arArray.size - 1; i < j; ++i, --j) {
      Swap(arArray.data()[i], arArray.data()[j]);
    }
  }
}

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &r) : x(r.x), y(r.y), z(r.z) {}
};
class BSNavmeshInfo;
struct BSFastNavmeshTriLocation {
  struct Tri {
    const BSNavmeshInfo *pNavmeshInfo;
    unsigned short usTriangle;
    Tri(const Tri &r) : pNavmeshInfo(r.pNavmeshInfo), usTriangle(r.usTriangle) {}
  } Triangle;
  NiPoint3 Location;
};
template <>
void Reverse<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>(
    BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &arArray);

template <class T, class Link> class AStarNode {
public:
  float fCost, fHeuristic;
  T NodeData;
  Link ParentLink;
  unsigned __int64 iKey;
  const AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
template <class T, class Link, int bits> class AStarSearch {
public:
  template <class Allocator>
  void GetPathToNode(const AStarNode<T, Link> *apFinalNode,
                     BSTArray<T, Allocator> &arReturnArray,
                     BSTArray<Link, Allocator> &arReturnLinkArray);
};
// src: PC_PDB_2019 0x140786850
template <>
template <>
void AStarSearch<BSFastNavmeshTriLocation, void *, 3>::GetPathToNode<
    BSTArrayHeapAllocator>(
    const AStarNode<BSFastNavmeshTriLocation, void *> *apFinalNode,
    BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &arReturnArray,
    BSTArray<void *, BSTArrayHeapAllocator> &arReturnLinkArray) {
  if (!apFinalNode)
    return;
  arReturnArray.clear();
  arReturnLinkArray.clear();
  arReturnArray.reserveExtra(32);
  arReturnLinkArray.reserveExtra(32);
  while (apFinalNode->pParentAStarNode) {
    arReturnArray.append(apFinalNode->NodeData);
    arReturnLinkArray.append(apFinalNode->ParentLink);
    apFinalNode = apFinalNode->pParentAStarNode;
  }
  arReturnArray.Add(apFinalNode->NodeData);
  Reverse(arReturnArray);
  Reverse(arReturnLinkArray);
}
