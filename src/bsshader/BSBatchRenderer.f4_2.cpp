// Functions of bsshader/BSBatchRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14287e860  bsshader/BSBatchRenderer.cpp:249
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
extern void BSTSmallIndexScatterTableUtil_DeleteTable(void*) throw();
extern __declspec(thread) unsigned etMemContextS;

struct RenderHeapScope {
    unsigned previous;
    RenderHeapScope() : previous(etMemContextS) { etMemContextS = 30; }
    ~RenderHeapScope() { etMemContextS = previous; }
};
inline void FreeRenderMemory(void *memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}
struct BSRenderPass;
struct PassGroup {
    BSRenderPass *passHead;
    unsigned passEnum;
    unsigned short nextPassGroup, commandBufferPasses;
};
struct CommandBufferEntry { void *data; unsigned __int64 groupAndPass; };
template<class T> struct PassIterator {
         T *ptr;
         PassIterator(T *p): ptr(p) {}

         T &operator*() const {return *ptr;}
         PassIterator &operator++(){++ptr; return *this;}
         bool operator!=(const PassIterator &other) const {return ptr!=other.ptr;}
     };
template<class T> struct PassArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool empty() const { return count.size == 0; }
    PassIterator<T> begin() const { return empty() ? 0 : static_cast<T*>(storage.data); }
    PassIterator<T> end() const { return empty() ? 0 : static_cast<T*>(storage.data) + count.size; }
    ~PassArray() throw() {
        if (storage.data) {
            storage.Deallocate();
            count.size = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};
struct PassMap {
    void *allocator, *entries;
    unsigned capacity, mask, freeCount, freeIndex;
    ~PassMap() throw() { BSTSmallIndexScatterTableUtil_DeleteTable(entries); }
};
class BSBatchRenderer;
struct GeometryGroup {
    BSBatchRenderer *renderer;
    BSRenderPass *head, *tail;
    float depth;
    unsigned count;
    unsigned char flags, group;
    ~GeometryGroup() throw();
    static void operator delete(void *p) { FreeRenderMemory(p); }
    static void operator delete[](void *p) { FreeRenderMemory(p); }
};
struct PassRange { unsigned first, last; };
class BSBatchRenderer {
public:
    virtual ~BSBatchRenderer() throw();
    PassArray<PassGroup> passes[13];
    PassMap indices[13];
    PassRange ranges[13];
    unsigned currentFirstPass, currentLastPass;
    bool autoClear;
    GeometryGroup *groups[23], *alphaGroup;
    unsigned alphaCount;
    GeometryGroup *alphaGroups;
    PassArray<CommandBufferEntry> pending;
    PassMap pendingIndex;
    CommandBufferEntry *current, *head, **tail;
    unsigned frame;
};
inline GeometryGroup::~GeometryGroup() throw() {
    if (renderer) {
        delete renderer;
        renderer = 0;
    }
}
// src: RTTI and the geometry group and pass-array layout.
BSBatchRenderer::~BSBatchRenderer() throw() {
    RenderHeapScope heap;
    {
        RenderHeapScope clearHeap;
        for (unsigned index = 0; index < 13; ++index) {
            for (PassGroup &entry : passes[index])
                entry.passHead = 0;
            ranges[index].last = 0xffff;
            ranges[index].first = 0xffff;
        }
    }
    for (unsigned i = 0; i < 23; ++i)
        delete groups[i];
    delete alphaGroup;
#ifdef __clang__
    // The game's MSVC 2012 new[] stores a 32-bit count in an 8-byte
    // cookie. Clang's delete[] also reads the uninitialized high word.
    if (alphaGroups) {
        static_assert(sizeof(GeometryGroup) == 0x28, "geometry group stride");
        char* cookie = reinterpret_cast<char*>(alphaGroups) - 8;
        unsigned count;
        __builtin_memcpy(&count, cookie, sizeof(count));
        while (count)
            alphaGroups[--count].~GeometryGroup();
        GeometryGroup::operator delete[](cookie);
    }
#else
    delete[] alphaGroups;
#endif
    for (CommandBufferEntry &entry : pending) {
        if (entry.data)
            FreeRenderMemory(entry.data);
    }
}
