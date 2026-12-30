// BSNavmeshGrid: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiPoint3;

struct BSNavmeshGrid
{
public:
    void Clear();
    void GetGridRowAndColumn(const NiPoint3 &, unsigned int *, unsigned int *) const;
    unsigned int GetGridIndex(const NiPoint3 &) const;
    void GetTriangleData(const NiPoint3 &, const BSTArray<unsigned short,BSTArrayHeapAllocator> *&) const;
    void GetAllTriangleDataSorted(const NiPoint3 &, BSTArray<BSTArray<unsigned short,BSTArrayHeapAllocator> const *,BSTArrayHeapAllocator> *) const;
    BSTArray<unsigned short,BSTArrayHeapAllocator> *GetTriangleArray(unsigned int, unsigned int);
    const BSTArray<unsigned short,BSTArrayHeapAllocator> *GetTriangleArray(unsigned int) const;
    const BSTArray<unsigned short,BSTArrayHeapAllocator> *GetTriangleArray(unsigned int, unsigned int) const;
    bool IsTriangleInGridCell(unsigned short, unsigned int) const;
    bool IsTriangleInGridCell(unsigned short, unsigned int, unsigned int) const;
    NiPoint3 GetGridPosition(unsigned int, unsigned int);
    void SetTriangleData(unsigned short, unsigned int, unsigned int);
    void SetBoundingExtents(const NiPoint3 &, const NiPoint3 &, unsigned int);
    void Write(BSPathingStreamWrite &);
    void Read(BSPathingStreamRead &);

    unsigned int iGridSize;   // 0x0
    float fColumnSectionLen;   // 0x4
    float fRowSectionLen;   // 0x8
    NiPoint3 GridBoundsMin;   // 0xc
    NiPoint3 GridBoundsMax;   // 0x18
    BSTArray<unsigned short,BSTArrayHeapAllocator> *GridData;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsValid() const;
    void GetTriangleDataForAABB(const NiPoint3 &, const NiPoint3 &, BSTArray<unsigned short,BSTArrayHeapAllocator> &) const;
    void GetMeshBounds(NiPoint3 &, NiPoint3 &) const;
    unsigned int GetGridSize() const;
    void CopyTo(BSNavmeshGrid *) const;
};   // 0x30
