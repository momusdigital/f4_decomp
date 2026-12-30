// hkSemaphore: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkSemaphore
{
public:
    static void release(hkSemaphore *, int);
    void release(int);

    void *m_semaphore;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void acquire(hkSemaphore *);
    void acquire();
};   // 0x8
