// Functions of game/ai/combat/CombatBehaviorFlowControl in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "types/ScrapHeap.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/ChildSelectorBase.h"

// @f4 0x1410c3b90  game/ai/combat/CombatBehaviorFlowControl.cpp:197
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_WeightedRandomChildSelector_SelectChild {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }
namespace BSRandom {
    float Float(float afMin, float afMax);
}

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;   // name guessed
    void* data;
    uint32_t capacity;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }

    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(Functor(this), auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    iterator end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(Functor(this), this->capacity, sizeof(T));
        if (uiIndex != uint32_t(-1))
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

template <class T, class U>
struct BSTTuple {
    BSTTuple(const T& aFirst, const U& aSecond) : first(aFirst), second(aSecond) {}
    BSTTuple(const BSTTuple& aRhs) : first(aRhs.first), second(aRhs.second) {}
    T first;
    U second;
};


template <class T>
class CombatBehaviorTreeValueNode : public CombatBehaviorTreeNode {
public:
    virtual T GetValue() const = 0;  // name is a guess
};


class WeightedRandomChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode* apNode, unsigned int auiCurrentChild);

    unsigned int uiSelectedChildren;
};

// src: PC_PDB_2019 0x1410c3b90
unsigned int WeightedRandomChildSelector::SelectChild(const CombatBehaviorTreeNode* apNode, unsigned int auiCurrentChild)
{
    BSScrapArray<BSTTuple<unsigned int, float> > childWeightArray(apNode->uiChildCount);
    float totalWeight = 0.0f;
    for (unsigned int i = 0; i < apNode->uiChildCount; ++i) {
        if (!(uiSelectedChildren & (1 << i))) {
            const CombatBehaviorTreeValueNode<float>* pChild =
                static_cast<const CombatBehaviorTreeValueNode<float>*>(apNode->pChildArray[i]);
            float weight = pChild->GetValue();
            if (weight > 0.0f) {
                childWeightArray.Add(BSTTuple<unsigned int, float>(i, weight));
                totalWeight += weight;
            }
        }
    }
    unsigned int selectedChild = (unsigned int)-1;
    if (totalWeight > 0.0f) {
        float roll = BSRandom::Float(0.0f, totalWeight);
        for (BSScrapArray<BSTTuple<unsigned int, float> >::iterator it = childWeightArray.begin(), last = childWeightArray.end(); it != last; ++it) {
            roll -= it->second;
            if (roll < 0.0f) {
                selectedChild = it->first;
                uiSelectedChildren |= 1 << selectedChild;
                break;
            }
        }
    }
    return selectedChild;
}
}   // namespace ns_WeightedRandomChildSelector_SelectChild
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
