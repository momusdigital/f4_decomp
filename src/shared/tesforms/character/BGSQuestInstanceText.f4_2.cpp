// Functions of shared/tesforms/character/BGSQuestInstanceText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140574810  shared/tesforms/character/BGSQuestInstanceText.cpp:49
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~HeapArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ArrayPair {
    uint64_t unk00;
    HeapArray first;
    HeapArray second;

    ~ArrayPair();
};

// src: reasoned name (destructor of an unidentified class that holds two heap arrays)
ArrayPair::~ArrayPair()
{
}
