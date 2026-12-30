#include "f4_common.h"
#include "BSTArray.h"
#include <new>

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

class ScrapHeap;
class MemoryManager;

void MemoryManager_UpdateInitState(void* buffer, uint32_t* initFence);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* mgr);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t align);
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t align) {
        return ScrapHeap_Allocate(this, size, align);
    }
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    ScrapHeap* GetThreadScrapHeap() {
        return MemoryManager_GetThreadScrapHeap(this);
    }
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() throw() : allocator(0), data(0), capacity(0) {}

    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() throw() : Allocator() {
        BSTArrayBase_ctor(this);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() throw() : BSTArray<T, BSScrapArrayAllocator>() {}
};

void std_default_delete_operator_call_BSScrapArray(void* deleter, void* ptr);

template <class T>
class SimpleUniquePtr {
public:
    void reset(T* ptr) {
        if (ptr != m_ptr) {
            if (m_ptr != 0) {
                std_default_delete_operator_call_BSScrapArray(this, m_ptr);
            }
            m_ptr = ptr;
        }
    }

    T* m_ptr;
};

namespace BSScript {
    namespace Internal {
        class ReadableStringTable {
        public:
            class StringEntry;

        private:
            BSScrapArray<StringEntry>& GetEntryArray();

            void* spScrapPages;
            SimpleUniquePtr<BSScrapArray<StringEntry> > spEntries;
            uint32_t IndexSize;
        };
    }
}

inline void* operator new(size_t size, ScrapHeap* heap) {
    void* mem = heap->Allocate(size + 8, 8);
    if (mem != 0) {
        *reinterpret_cast<ScrapHeap**>(mem) = heap;
        mem = reinterpret_cast<uint8_t*>(mem) + 8;
    }
    return mem;
}

inline void operator delete(void*, ScrapHeap*) {}

// src: PC_PDB_2019 0x14270e620
BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>&
BSScript::Internal::ReadableStringTable::GetEntryArray()
{
    if (spEntries.m_ptr == 0) {
        spEntries.reset(new (MemoryManager::GetSingleton()->GetThreadScrapHeap()) BSScrapArray<StringEntry>());
    }
    return *spEntries.m_ptr;
}
