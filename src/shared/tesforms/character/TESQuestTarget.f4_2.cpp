// Functions of shared/tesforms/character/TESQuestTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405fad80  shared/tesforms/character/TESQuestTarget.cpp:61
// src: PDB 1.10.155  TESQuestTarget::~TESQuestTarget

class TESCondition {
public:
    ~TESCondition();
    uint64_t subject;
    uint64_t flags;
    uint64_t extra;
};

namespace BSContainer {

enum ForEachResult { ForEachResult_Continue, ForEachResult_Stop };

template <class T>
struct ArrayElementDeleter {};

}  // namespace BSContainer

void BSTArrayBase_dtor(void* obj);  // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(void* obj);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

template <class T, class Alloc>
class BSTArray {
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

    void clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    ~BSTArray() {
        clear();
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    Alloc allocator;
    BSTArrayBase base;
};

class TESQuestTarget {
public:
    struct REF_DATA {
        uint64_t a;
        uint64_t b;
    };

    ~TESQuestTarget();

    void* head;
    TESCondition condition;
    BSTArray<REF_DATA*, BSTArrayHeapAllocator> refs;
};

TESQuestTarget::~TESQuestTarget() {
    BSContainer::ArrayElementDeleter<TESQuestTarget::REF_DATA> deleter;
    this->refs.ForEach(deleter);
    this->refs.clear();
}
