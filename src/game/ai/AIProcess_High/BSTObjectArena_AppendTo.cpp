#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

namespace AnimationSpeedInformationTypes {
struct AnimationStateAdjustment {
  union Variable {
    float fVariableValue;
    int iVariableValue;
  };
  BSFixedString AdjustmentName;
  Variable AdjustmentVariable;
  bool bUseFloat;
  bool bIsVariable;
};
}

// Add receives the destination array as its object and the current entry by reference.
extern unsigned int BSTArray_Add_AnimationStateAdjustment(
    BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>* array,
    const AnimationSpeedInformationTypes::AnimationStateAdjustment& value);


template <class T, class A, unsigned N>
class BSTObjectArena : public A {
  struct Page {
    T entries[N];
    Page *pNext;
  };
  struct Iterator {
    T *pEntry;
    Page *pPage;
    Iterator(T *p, Page *pg) : pEntry(p), pPage(pg) {}
    Iterator(const Iterator &other) : pEntry(other.pEntry), pPage(other.pPage) {}
    void Next() {
      if (++pEntry >= pPage->entries + N) {
        pPage = pPage->pNext;
        if (pPage)
          pEntry = pPage->entries;
      }
    }
  };
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
  Iterator end() const {
    T *limit = reinterpret_cast<T *>(pCurrAddPos);
    if (pCurr && limit >= pCurr->entries + N && pCurr->pNext)
      limit = pCurr->pNext->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? reinterpret_cast<T *>(pCurrHeadPos) : 0, pHead);
  }

public:
  template <class B>
  bool AppendTo(BSTArray<T, B> &arDestArray) const;
};

template <>
template <>
// src: PC_PDB_2019 0x140e65c40
bool BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,
                    BSTObjectArenaScrapAlloc, 16>::
    AppendTo(BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment,
                      BSTArrayHeapAllocator> &arDestArray) const {
  unsigned int uiNewSize = Size + arDestArray.size;
  bool appended = true;
  if (arDestArray.capacity < uiNewSize) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arDestArray);
    if (!arDestArray.SetAllocSize(functor, arDestArray.capacity, uiNewSize, sizeof(AnimationSpeedInformationTypes::AnimationStateAdjustment)))
      appended = false;
  }
  if (appended) {
    Iterator it = begin();
    Iterator last = end();
    for (; it.pEntry != last.pEntry; it.Next())
      BSTArray_Add_AnimationStateAdjustment(&arDestArray, *it.pEntry);
  }
  return appended;
}
