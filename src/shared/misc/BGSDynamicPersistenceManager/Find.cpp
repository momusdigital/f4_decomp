#include "f4_common.h"
#include "BSTArray.h"

// The engine's dynamic array: the heap block, then the element count.  src: modding community (layout)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    int32_t GetItemIndex(const T& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
template <class T, class Allocator>
int32_t BSTArray<T, Allocator>::GetItemIndex(const T& arValue, uint32_t aiStartIndex) const
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < size && index == -1; ++i) {
        if (static_cast<T*>(data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}

template int32_t BSTArray<void*>::GetItemIndex(void* const& item, uint32_t startIndex) const;
