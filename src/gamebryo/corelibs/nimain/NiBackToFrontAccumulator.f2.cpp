// Functions of gamebryo/corelibs/nimain/NiBackToFrontAccumulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "types/BSGeometry.h"
#include "types/NiBackToFrontAccumulator.h"

// @f4 0x141bdab20  gamebryo/corelibs/nimain/NiBackToFrontAccumulator.cpp:59
// Back-to-front depth sort of the accumulated geometry list.
//
// The geometry pointers live in m_ppkItems and their view-space sort values in
// m_pfDepths; both arrays are kept in lockstep. This is Hoare partitioning with a
// median-of-three pivot: the scans move `high` down while it is still greater than
// the pivot and `low` up while it is still smaller, then the two elements swap.
// When the scans meet, the left part is sorted recursively and the right part is
// handled by looping, so only one of the two halves costs a stack frame. A split
// that lands on `r` itself would recurse on the whole range, so that case only
// shrinks `r` instead.



// src: PC_PDB_2019 0x141bdab20
void NiBackToFrontAccumulator::SortObjectsByDepth(int l, int r)
{
    while (r > l)
    {
        int low = l - 1;
        int high = r + 1;
        int mid = (r + l) >> 1;

        // Median of the first, middle and last sort value.
        float fPivot;
        if (m_pfDepths[l] < m_pfDepths[mid])
        {
            if (m_pfDepths[mid] < m_pfDepths[r])
                fPivot = m_pfDepths[mid];
            else if (m_pfDepths[l] < m_pfDepths[r])
                fPivot = m_pfDepths[r];
            else
                fPivot = m_pfDepths[l];
        }
        else
        {
            if (m_pfDepths[l] < m_pfDepths[r])
                fPivot = m_pfDepths[l];
            else if (m_pfDepths[mid] < m_pfDepths[r])
                fPivot = m_pfDepths[r];
            else
                fPivot = m_pfDepths[mid];
        }

        for (;;)
        {
            // Walk down past everything that belongs on the right of the pivot.
            do
            {
                --high;
            } while (fPivot < m_pfDepths[high]);

            // Walk up past everything that belongs on the left of it.
            do
            {
                ++low;
            } while (fPivot > m_pfDepths[low]);

            if (low >= high)
                break;

            BSGeometry* pkItem = m_ppkItems[low];
            m_ppkItems[low] = m_ppkItems[high];
            m_ppkItems[high] = pkItem;

            float fTempDepth = m_pfDepths[low];
            m_pfDepths[low] = m_pfDepths[high];
            m_pfDepths[high] = fTempDepth;
        }

        if (high == r)
        {
            r = high - 1;
        }
        else
        {
            SortObjectsByDepth(l, high);
            l = high + 1;
        }
    }
}

// @f4 0x142af03f0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBackToFrontAccumulator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBackToFrontAccumulator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBackToFrontAccumulator = result;
}

// @f4 0x142af0410  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiBackToFrontAccumulator;

void init_ISQRT_FACTOR_NiBackToFrontAccumulator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBackToFrontAccumulator = result;
}
