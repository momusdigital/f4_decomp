#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkMatrixfNm
#include "hkPlanarPrelude.h"

// src: Havok 2013.2 source, Common/Base/Math/Matrix/hkMatrixfNm.cpp (g_pivotMaskMap, the pivot bits to comparison mask map)
extern "C" { extern const hkUint8 g_pivotMaskMap[16]; }

// src: Havok 2013.2 source, Common/Base/Math/Matrix/hkMatrixfNm.cpp:608
// src: PC_PDB_2019 0x1418c99b0
hkResult hkMatrixfNm::invert()
{
    const int floatStride = getRealStride();

    const int size = m_numCols;
    const int numVecs = (size + 3) >> 2;

    const int inplaceSize = 32;

    hkInplaceArray<int, inplaceSize> colIndex; colIndex.setSize(size);
    hkInplaceArray<int, inplaceSize> rowIndex; rowIndex.setSize(size);

    const int inplacePivotSize = (inplaceSize + 7) >> 3;
    hkInplaceArray<hkUint8, inplacePivotSize> pivoted; pivoted.setSize(numVecs, 0);
    hkInplaceArray<hkFloat32*, inplaceSize> cols; cols.setSize(size);

    // Set up the rows
    {
        hkFloat32* cur = (hkFloat32*)m_elements.begin();

        for (int i = 0; i < size; i++)
        {
            cols[i] = cur;
            cur += floatStride;
        }
    }

    // Work out the shift

    // We want to add 1 if its not a power of 2
    int maxShift = 0;
    while ( numVecs > (1 << maxShift)) maxShift++;

    // Add 2 - as its in floats (numVecs is in vec4s)
    maxShift += 2;

    // The stride between elements from the max calculation - rounded to a power of 2, to make extraction of col/row fast
    const int maxStride = 1 << maxShift;

    // Set up constants
    hkVector4f indicesStep = hkVector4f::getConstant<HK_QUADREAL_4>();
    hkVector4f skipColStep; skipColStep.setAll(hkFloat32(maxStride));
    hkVector4f remainColStep; remainColStep.setAll(hkFloat32(maxStride - (numVecs * 4)));

    // elimination by full pivoting
    for (int i = 0; i < size; i++)
    {
        hkVector4f vMax; vMax.setZero();
        hkVector4f maxIndices = hkVector4f::getConstant<HK_QUADREAL_MINUS1>();

        hkVector4f indices; indices.set(0.25f, 1.25f, 2.25f, 3.25f);

        for (int j = 0; j < size; j++)
        {
            if ((pivoted[j >> 2] & (1 << (j & 3))) == 0)
            {
                // Work out the max
                const hkVector4f* vecCol = (const hkVector4f*)cols[j];

                for (int k = 0; k < numVecs; k++)
                {
                    int pivotMask = pivoted[k];
                    if (pivotMask != 0xf)
                    {
                        hkVector4f t; t.setAbs(vecCol[k]);

                        // Bit 1 corresponds to MASK_X etc, so the pivot mask map is applied.
                        hkVector4fComparison mask; mask.set(hkVector4ComparisonMask::Mask(g_pivotMaskMap[pivotMask]));
                        t.zeroIfTrue(mask);

                        hkVector4fComparison cmp = t.greater(vMax);

                        vMax.setSelect(cmp, t, vMax);
                        maxIndices.setSelect( cmp, indices, maxIndices );
                    }

                    indices.add(indicesStep);
                }
                indices.add(remainColStep);
            }
            else
            {
                indices.add(skipColStep);
            }
        }

        // Find the max index
        int index = 0;
        for (int j = 1; j < 4; j++)
        {
            if (vMax(j) > index)
            {
                index = j;
            }
        }

        const hkFloat32 rowColIndexReal = maxIndices(index);
        if (rowColIndexReal < 0.0f)
        {
            return HK_FAILURE;
        }

        const int colRowIndex = hkMath::hkToIntFast(rowColIndexReal);

        const int col = colRowIndex >> maxShift;
        const int row = colRowIndex & (maxStride - 1);

        // Mark as pivoted
        pivoted[row >> 2] |= (1 << (row & 3));

        // swap rows so that a[row][row] contains the pivot entry
        if (row != col)
        {
            hkFloat32* swap = cols[row];
            cols[row] = cols[col];
            cols[col] = swap;
        }

        // keep track of the permutations of the rows
        rowIndex[i] = row;
        colIndex[i] = col;

        // scale the row so that the pivot entry is 1
        hkFloat32 inv = 1.0f / cols[row][row];

        cols[row][row] = 1.0f;

        {
            hkVector4f* colVecs = (hkVector4f*)(cols[row]);
            hkVector4f t; t.setAll(inv);
            for (int j = 0; j < numVecs; j++)
            {
                colVecs[j].mul(t);
            }
        }

        // zero out the pivot column locations in the other cols
        for (int j = 0; j < size; j++)
        {
            if (j != row)
            {
                hkFloat32* dstCol = cols[j];

                hkVector4f t; t.setAll(-dstCol[row]);
                dstCol[row] = 0.0f;

                hkVector4f* dstVecCol = (hkVector4f*)dstCol;
                const hkVector4f* srcVecCol = (const hkVector4f*)cols[row];
                for (int k = 0; k < numVecs; k++)
                {
                    dstVecCol[k].addMul(srcVecCol[k], t);
                }
            }
        }
    }

    // reorder cols so that A[][] stores the inverse of the original matrix
    {
        for (int i = size - 1; i >= 0; i--)
        {
            if (rowIndex[i] != colIndex[i])
            {
                // Swap the columns
                hkFloat32* a = ((hkFloat32*)m_elements.begin()) + rowIndex[i];
                hkFloat32* b = ((hkFloat32*)m_elements.begin()) + colIndex[i];
                for (int j = 0; j < size; j++, a += floatStride, b += floatStride)
                {
                    hkFloat32 swap = *a;
                    *a = *b;
                    *b = swap;
                }
            }
        }
    }

    // Need to reorder based on the col pointers
    {
        hkArray<hkVector4f> work;
        work.setSize(m_elements.getSize());

        // Copy the rows over
        {
            hkVector4f* dst = work.begin();

            for (int i = 0; i < size; i++)
            {
                const hkVector4f* src = (hkVector4f*)cols[i];
                // Copy the col
                for (int j = 0; j < numVecs; j++)
                {
                    dst[j] = src[j];
                }
                // Down a row
                dst += numVecs;
            }
        }
        m_elements.swap(work);
    }

    return HK_SUCCESS;
}
