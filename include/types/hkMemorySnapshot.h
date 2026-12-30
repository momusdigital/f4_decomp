// hkMemorySnapshot: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkMemoryAllocator;

class hkMemorySnapshot
{
public:
    void setAllocator(hkMemoryAllocator *);
    int addProvider(const char *, int);
    void setCallStack(int, const unsigned __int64 *, int);
    void sort();

    hkMemoryAllocator *m_mem;   // 0x0
    __declspec(align(8)) uint8_t m_allocations[0x10];   // hkArrayBase<hkMemorySnapshot::Allocation>, 0x8
    __declspec(align(8)) uint8_t m_providers[0x10];   // hkArrayBase<hkMemorySnapshot::Provider>, 0x18
    int m_routerWiring[5];   // 0x28
    __declspec(align(8)) uint8_t m_callTree[0x20];   // hkStackTracer::CallTree, 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void swap(hkMemorySnapshot &);
    void clear();
    void addParentProvider(int, int);
};   // 0x60
