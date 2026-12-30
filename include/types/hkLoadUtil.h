// hkLoadUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkMemoryAllocator;
class hkStringBuf;
class hkStringPtr;

class hkLoadUtil
{
public:
    void *toAllocation(int *, hkMemoryAllocator &);
    int toString(char *, int);
    bool toString(hkStringPtr &);
    bool toString(hkStringBuf &);

    const char *m_fileName;   // 0x0
    __declspec(align(8)) uint8_t m_reader[0x8];   // hkRefPtr<hkStreamReader>, 0x8
};   // 0x10
