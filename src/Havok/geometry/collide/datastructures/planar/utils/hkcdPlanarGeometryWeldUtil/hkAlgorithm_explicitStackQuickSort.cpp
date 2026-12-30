// src: PC_PDB_2019 0x141ffdd00
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141ffdd00
namespace hkAlgorithm
{
    template <typename T, typename Less>
    void _explicitStackQuickSort(T* base, int numMem, Less cmpLess)
    {
        if (numMem <= 1)
        {
            return;
        }

        T* lbStack[64];
        T* ubStack[64];
        lbStack[0] = base;
        ubStack[0] = base + (numMem - 1);
        int stackPos = 0;

        while (stackPos >= 0)
        {
            T* lb = lbStack[stackPos];
            T* ub = ubStack[stackPos];

            while (true)
            {
                T* i = lb;
                T* j = ub;
                T pivot = lb[(ub - lb) >> 1];

                do
                {
                    while (cmpLess(*i, pivot))
                    {
                        ++i;
                    }
                    while (cmpLess(pivot, *j))
                    {
                        --j;
                    }
                    if (j >= i)
                    {
                        if (j != i)
                        {
                            T swap = *j;
                            *j = *i;
                            *i = swap;
                        }
                        --j;
                        ++i;
                    }
                }
                while (i <= j);

                if (lb < j)
                {
                    if (i < ub)
                    {
                        if ((ub - i) > (j - lb))
                        {
                            lbStack[stackPos] = i;
                            ubStack[stackPos] = ub;
                            ++stackPos;
                            ub = j;
                        }
                        else
                        {
                            lbStack[stackPos] = lb;
                            ubStack[stackPos] = j;
                            ++stackPos;
                            lb = i;
                        }
                        continue;
                    }
                    ub = j;
                }
                else if (i < ub)
                {
                    lb = i;
                }
                else
                {
                    --stackPos;
                    break;
                }
            }
        }
    }

    template void _explicitStackQuickSort<hkIntVector, int (__cdecl*)(const hkIntVector&, const hkIntVector&)>(
        hkIntVector*, int, int (__cdecl*)(const hkIntVector&, const hkIntVector&));
}
