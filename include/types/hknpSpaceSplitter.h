// hknpSpaceSplitter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkVector4f;

class hknpSpaceSplitter : public hkBaseObject
{
public:
    virtual ~hknpSpaceSplitter();
    virtual void onShiftWorld(const hkVector4f &);
    int getCellIdx(const hkVector4f &) const;
    int getNumCells() const;
    static int getLinkIdx(int, int);
    static int isLinkFlipped(int, int);
    static int getLinkIdxUnchecked(int, int);
    int getNumLinks() const;
    void setNumCells(int);
    void initSortedLinks(int);
    static void scheduleLinks(int, int, void *, void *);

    __declspec(align(8)) uint8_t m_linksSortedForMultithreadedSolving[0x10];   // hkArray<hknpSpaceSplitter::Link,hkContainerHeapAllocator>, 0x8
    __declspec(align(4)) uint8_t m_type[0x4];   // hkPadSpu<unsigned int>, 0x18
    __declspec(align(4)) uint8_t m_numGridCells[0x4];   // hkPadSpu<int>, 0x1c
    __declspec(align(4)) uint8_t m_numLinks[0x4];   // hkPadSpu<int>, 0x20
};   // 0x28
