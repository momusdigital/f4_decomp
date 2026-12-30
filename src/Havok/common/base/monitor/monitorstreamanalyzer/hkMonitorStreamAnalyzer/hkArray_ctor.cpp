#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141aa5e10
// hkArray<`anonymous namespace'::hkMonitorStreamAnalyzer_TimerCollector,hkContainerTempAllocator>::hkArray(int)
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc; // hkContainerTempAllocator::s_alloc

// hkContainerTempAllocator with its allocator reached through the placeholder (s_alloc is not in the symbol map)
struct TempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

struct LocalHkMonitorStreamAnalyzer_TimerCollector
{
    char data[0x60];
    hkArray<int, hkContainerHeapAllocator> m_children; // +0x60
    char data70[0x40];
};

template hkArray<LocalHkMonitorStreamAnalyzer_TimerCollector, TempAllocator>::hkArray(int);
