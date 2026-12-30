// Functions of shared/tesforms/gameplay/BGSMusicSingleTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1404b98f0  bscore/bstarrayalg.inl:49
template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& value, const T& pivot) const { return value > pivot; }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x1404b98f0
unsigned ArrayPartitionRecursive(BSTArray<float, BSTArrayHeapAllocator>& arArray,
                                 const ArrayQuickSortFunctor<float>& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const float& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last) {
            float& lower = arArray[left];
            float& upper = arArray[last];
            uint32_t temp;
            memcpy(&temp, &lower, sizeof(lower));
            memcpy(&lower, &upper, sizeof(lower));
            memcpy(&upper, &temp, sizeof(upper));
        }
    }
    float& first = arArray[aiLowIndex];
    float& end = arArray[last];
    uint32_t temp;
    memcpy(&temp, &first, sizeof(first));
    memcpy(&first, &end, sizeof(first));
    memcpy(&end, &temp, sizeof(end));
    return last;
}
