// Functions of shared/misc/BGSInventoryList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1401ab1c0  shared/misc/BGSInventoryList.cpp:77
// src: PC_PDB_2019 0x1401ab1c0

namespace BGSInventoryListEvent {
    struct Event {};
}

template <class T>
class BSTEventSource {
public:
    ~BSTEventSource();
    uint8_t pad[0x58];
};

class BGSInventoryItem {
public:
    ~BGSInventoryItem();
    uint8_t pad[0x10];
};

extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t pad14;
    ~BSTArray() {
        if (this->data) {
            uint32_t n = this->size;
            if (n) {
                T* p = static_cast<T*>(this->data);
                for (size_t i = n; i != 0; --i) {
                    p->~T();
                    ++p;
                }
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    ~BGSInventoryList();
    void Clear();

    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    uint64_t RWLock;
};

BGSInventoryList::~BGSInventoryList() {
    Clear();
}
