// Functions of bscore/BSSmallBlockAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b1c3a0  bscore/BSSmallBlockAllocator.cpp:962
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

void BSSmallBlockAllocator_PopUnusedBlockPages(void* heap);

// src: reasoned; holds a critical section for its scope
struct SectionLock {
    void* section;
    explicit SectionLock(void* section) : section(section) { EnterCriticalSection(section); }
    ~SectionLock()
    {
        if (section) {
            LeaveCriticalSection(section);
        }
    }
};

struct BSSmallBlockAllocator {
    char unk0000[0x1208];
    char section[0x28];  // 1208
    void RequestDecommit();
};

// src: Windows import (Enter/LeaveCriticalSection); runs BSSmallBlockAllocator_PopUnusedBlockPages under the heap lock. Name unknown.
void BSSmallBlockAllocator::RequestDecommit()
{
    SectionLock lock(section);
    BSSmallBlockAllocator_PopUnusedBlockPages(this);
}
