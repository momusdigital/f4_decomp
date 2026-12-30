#include "f4_common.h"
#include "BSTArray.h"

// src: PC_PDB_2019 0x1404bbf70
// Shuffle<unsigned int, BSTArrayHeapAllocator>(BSTArray&) (Shared/TESForms/Gameplay/BGSMusicType.cpp): Fisher-Yates
// shuffle, swapping each element from the back with a random one at or before it.

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);   // src: PC_PDB_2019 0x141b12c80
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray)
{
    uint32_t uiSize = arArray.GetSize();
    if (uiSize > 1) {
        for (uint32_t i = uiSize - 1; i > 0; --i) {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            T& rA = arArray[i];
            T& rB = arArray[j];
            T tmp = rA;
            rA = rB;
            rB = tmp;
        }
    }
}

template void Shuffle<unsigned int, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator>& arArray);
