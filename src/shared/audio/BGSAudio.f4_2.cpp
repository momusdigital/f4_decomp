// Functions of shared/audio/BGSAudio in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/BSTArrayIterator.h"

// @f4 0x140831260  bscore/BSTArray.h:700
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

namespace {
struct KeywordStringSearchNode {
    BSTArray<KeywordStringSearchNode*, BSTArrayHeapAllocator> children;

    static void operator delete(void* memory) {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};
}

void KeywordStringSearchNode_ClearAllChildren(KeywordStringSearchNode* node);

struct ClearChildFunctor {
    BSContainer::ForEachResult operator()(KeywordStringSearchNode* node) const {
        KeywordStringSearchNode_ClearAllChildren(node);
        delete node;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140831260
template<> template<>
BSContainer::ForEachResult BSTArray<KeywordStringSearchNode*>::ForEach(const ClearChildFunctor& functor) {
    for (auto& element : *this) {
        if (functor(element) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
