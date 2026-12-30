// Functions of game/ai/movement/MovementAvoidanceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "types/ScrapHeap.h"

// @f4 0x140f25a20  bscore/bstarrayalg.inl:49
class IMovementAvoidanceManager {
public:
    struct AvoidanceData {
        uint32_t words[11];
    };
};
template<class First, class Second> struct BSTTuple {
    First first;
    Second second;
};
namespace TupleUtils {
template<class First, class Second> struct SecondObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& value,
                    const BSTTuple<First, Second>& pivot) const {
        return value.second > pivot.second;
    }
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
};

extern void BSTArrayInternal_SwapElements(void * apBuffer1, void * apBuffer2, void * apBufferTemp, unsigned int aiElemSize);
template<class Item, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<Item, Allocator>&, const Order&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x140f25a20
unsigned ArrayPartitionRecursive(BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>& arArray,
                                 const TupleUtils::SecondObjectSortingFunctor<IMovementAvoidanceManager::AvoidanceData, float>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex) {
  typedef BSTTuple<IMovementAvoidanceManager::AvoidanceData, float> Item;
  unsigned left = aiLowIndex;
  const Item &pivot = arArray[aiLowIndex];
  Item temporary;
  unsigned last = aiHighIndex;
  while (left < last) {
    while (left < last && arFunctor(arArray[last], pivot))
      --last;
    while (left < last && !arFunctor(arArray[left], pivot))
      ++left;
    if (left < last)
      BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], &temporary,
                    sizeof(temporary));
  }
  BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], &temporary,
                sizeof(temporary));
  return last;
}
