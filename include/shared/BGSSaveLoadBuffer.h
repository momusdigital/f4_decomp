#pragma once
#include "f4_common.h"

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyBuffer(const char *, unsigned int);
    void AllocateBuffer(unsigned int);
    void DeleteBuffer();
    void ReleaseBuffer();
    bool QEmpty() const;
};
