// Functions of game/dialogue/DialogueItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140ca15d0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_DialogueResponse {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }

    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// One line of a dialogue topic.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct DialogueResponse {
    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    BSFixedStringCS text;
    uint8_t pad08[0x10];
    BSFixedString speakerIdle;  // src: reasoned (+0x18)
};

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<DialogueResponse*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<DialogueResponse> >(
    BSContainer::ArrayElementDeleter<DialogueResponse>& functor)
{
    for (DialogueResponse*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_DialogueResponse
