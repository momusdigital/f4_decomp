// Functions of bsmain/BSTextureStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <Windows.h>

// @f4 0x141cb3e50  bscore/BSTArray.inl:584
struct RefObject {
    char pad[0xc];
    volatile long refs;

    void AddRef() {
        long seen = refs;
        long expected;
        do {
            expected = seen;
            seen = _InterlockedCompareExchange(&refs, expected + 0x1000, expected);
        } while (seen != expected);
    }
};

struct RefArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
    RefObject** items() { return (RefObject**)data; }
};

uint32_t BSTArray_Add_Stream(RefArray* self, RefObject** aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, self->capacity, 8);
    if (index != 0xFFFFFFFF) {
        RefObject** slot = self->items() + index;
        if (slot) {
            *slot = *aValue;
            RefObject* obj = *aValue;
            if (obj)
                obj->AddRef();
        }
    }
    return index;
}
