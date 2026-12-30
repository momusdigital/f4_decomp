#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, 8 bytes)
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (RefrInteraction: intrusive reference count at 0x8, its type at 0x10)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();

    long iRefCount;
    uint32_t uiPad0C;
    uint32_t uiType;
};

template <>
class BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        RefrInteraction* pInteraction = arPointer.pPtr;   // Q14: the source pointer is read into a local before the increment
        if (pInteraction)
            _InterlockedIncrement(&pInteraction->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            delete pPtr;
    }
    RefrInteraction* operator->() const { return pPtr; }

    RefrInteraction* pPtr;
};

typedef BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> RefrInteractionPtr;

// The lambda in Actor.cpp that notes whether an interaction of one type is present.
class lambda_8fcb0e5b4ffc00355b7da7cac10e1122
{
public:
    BSContainer::ForEachResult operator()(RefrInteractionPtr aspInteraction) const
    {
        if (aspInteraction->uiType == ruiType)
        {
            rbFound = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    const uint32_t& ruiType;
    bool& rbFound;
};

template <>
class BSTArray<RefrInteractionPtr, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(RefrInteractionPtr* apItem) : pItem(apItem) {}
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        RefrInteractionPtr& operator*() const { return *pItem; }
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }

        RefrInteractionPtr* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<RefrInteractionPtr*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<RefrInteractionPtr*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x140dd33e0
template <>
BSContainer::ForEachResult BSTArray<RefrInteractionPtr, BSTArrayHeapAllocator>::ForEach<lambda_8fcb0e5b4ffc00355b7da7cac10e1122>(
    const lambda_8fcb0e5b4ffc00355b7da7cac10e1122& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    iterator first = begin();
    iterator last = end();
    iterator& it = first;   // Q14: the loop runs through a reference, so the iterator stays on the stack
    for (; it != last; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
