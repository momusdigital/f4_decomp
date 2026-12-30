// hclBufferUsageTracker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hclClothData;
class hkBool;

struct hclBufferUsage;
class hclBufferUsageTracker
{
public:
    void flagAllVerticesRead(unsigned int, int);
    void flagAllVerticesWritten(unsigned int, int);
    void flagVertexRead(unsigned int, unsigned int, int);
    void flagVertexWritten(unsigned int, unsigned int, int);
    const hclClothData *getClothData() const;
    hkBool isRead(unsigned int, int) const;

    const hclClothData *m_clothData;   // 0x0
    __declspec(align(8)) uint8_t m_bufferUsage[0x10];   // hkArray<hclBufferUsageTracker::BufferTracker,hkContainerHeapAllocator>, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void trackClothDataBufferUsage(hclClothData *);
    void flagTrianglesRead(unsigned int);
    void getBufferUsageResult(unsigned int, hclBufferUsage &) const;
    hkBool isReadBeforeWrite(unsigned int, int) const;
    hkBool isWritten(unsigned int, int) const;
    hkBool isFullyWritten(unsigned int, int) const;
    hkBool areTrianglesRead(unsigned int) const;
};   // 0x18
