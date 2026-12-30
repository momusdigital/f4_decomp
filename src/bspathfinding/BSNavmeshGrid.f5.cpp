// Functions of bspathfinding/BSNavmeshGrid in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <limits.h>
#include "types/BSNavmeshGrid.h"

// @f4 0x14250c530  bspathfinding/BSNavmeshGrid.cpp:201
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

// One cell's triangle index list and the array of them.  src: PDB 1.10.155
typedef BSTArray<unsigned short, BSTArrayHeapAllocator> CellTriangles;
typedef const CellTriangles* CellTrianglesPtr;
typedef BSTArray<CellTrianglesPtr, BSTArrayHeapAllocator> CellTrianglesArray;


namespace
{

// Rounds the low lane down to the next whole number.  The value stays in the
// SSE register it arrives in, hence the vector form.
// src: PDB 1.10.155 ?floor@@YAMM@Z   // Q14: vector signature, the original's inlined code keeps one register
inline float floor(__m128 kValue)
{
    int iValue = _mm_cvtt_ss2si(kValue);
    if (iValue != INT_MIN)
    {
        float fTruncated = (float)iValue;
        if (fTruncated != _mm_cvtss_f32(kValue))
            return (float)(iValue - (_mm_movemask_ps(_mm_unpacklo_ps(kValue, kValue)) & 1));
    }
    return _mm_cvtss_f32(kValue);
}

// Appends the triangle list of the grid cell at (aiColumn, aiRow) to apArray;
// cells outside the square grid are skipped.
// src: PC_PDB_2019 0x14250e070
void AddTriangleArray(CellTrianglesArray* apArray, const BSNavmeshGrid& aGrid, int aiColumn, int aiRow)
{
    int iGridSize = (int)aGrid.iGridSize;
    if (aiColumn >= 0 && aiColumn < iGridSize && aiRow >= 0 && aiRow < iGridSize)
    {
        CellTrianglesPtr pCell = &aGrid.GridData[aiRow * aGrid.iGridSize + aiColumn];
        unsigned int uiIndex = apArray->AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(apArray), apArray->capacity,
            sizeof(CellTrianglesPtr));
        CellTrianglesPtr* ppSlot = static_cast<CellTrianglesPtr*>(apArray->data) + uiIndex;
        if (ppSlot)
            *ppSlot = pCell;
    }
}

}

// Collects the triangle lists of the grid cells in rings around the cell that
// holds aLocStart, nearest ring first.
// src: PC_PDB_2019 0x14250c530
void BSNavmeshGrid::GetAllTriangleDataSorted(const NiPoint3& aLocStart, CellTrianglesArray* apReturnArray) const
{
    __m128 kColumn = _mm_div_ss(_mm_sub_ss(_mm_load_ss(&aLocStart.x), _mm_load_ss(&GridBoundsMin.x)),
        _mm_load_ss(&fColumnSectionLen));
    __m128 kRow = _mm_div_ss(_mm_sub_ss(_mm_load_ss(&aLocStart.y), _mm_load_ss(&GridBoundsMin.y)),
        _mm_load_ss(&fRowSectionLen));

    int iStartColumn = (int)floor(kColumn);
    int iLast = (int)iGridSize - 1;
    if (iStartColumn > iLast)
        iStartColumn = iLast;
    else if (iStartColumn < 0)
        iStartColumn = 0;

    int iStartRow = (int)floor(kRow);
    if (iStartRow > iLast)
        iStartRow = iLast;
    else if (iStartRow < 0)
        iStartRow = 0;

    int iColumn = iStartColumn;
    int iRow = iStartRow;
    for (int iRing = 0; iRing < (int)(iGridSize / 2 + 1); ++iRing)
    {
        for (; iColumn < iStartColumn + iRing; ++iColumn)
            AddTriangleArray(apReturnArray, *this, iColumn, iRow);
        for (; iRow < iStartRow + iRing; ++iRow)
            AddTriangleArray(apReturnArray, *this, iColumn, iRow);
        for (; iColumn > iStartColumn - iRing; --iColumn)
            AddTriangleArray(apReturnArray, *this, iColumn, iRow);
        for (; iRow > iStartRow - iRing; --iRow)
            AddTriangleArray(apReturnArray, *this, iColumn, iRow);
        --iRow;
        --iColumn;
    }
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
