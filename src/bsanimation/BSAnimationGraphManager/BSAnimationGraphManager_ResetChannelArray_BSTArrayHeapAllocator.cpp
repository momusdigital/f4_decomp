#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "types/ScrapHeap.h"
#include "types/BSAnimationGraphChannel.h"

// A BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }
};

// A pointer that holds a reference to its object.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }

    T* ptr;
};


// Runs the animation graphs of an object.  src: RTTI
class BSAnimationGraphManager {
public:
    // BSAnimationGraphManager::ResetChannelArray  // src: modding community (Buffout 4 PDB)
    template <class Allocator>
    void ResetChannelArray(BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, Allocator>& channels);
};

// Resets every channel of the array.
template <>
void BSAnimationGraphManager::ResetChannelArray<BSTArrayHeapAllocator>(BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator>& channels)
{
    for (BSTSmartPointer<BSAnimationGraphChannel>& channel : channels) {
        channel->ResetImpl();
    }
}
