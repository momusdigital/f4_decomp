#pragma once
#include "f4_common.h"

class ScrapHeap;

class BGSSaveLoadScrapBuffer
{
public:
    unsigned char* pBuffer;
    ScrapHeap* pScrapHeap;
    unsigned int uiAllocationSize;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetBufferSize(unsigned int);
    char *QBufferPtr() const;
    void AllocateBuffer(unsigned int);
    void DeleteBuffer();
    unsigned int QSize() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyBuffer(const char *, unsigned int);
};
