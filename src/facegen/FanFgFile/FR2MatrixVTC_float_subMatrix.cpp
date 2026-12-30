#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

// src: PC_PDB_2019 0x140003110
inline void __cdecl operator delete(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

#include <vector>

void fr2Assert(const char* file, unsigned int line);

enum MEM_CONTEXT
{
};

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }

    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <class T>
class FR2MatrixVTC
{
public:
    FR2MatrixVTC(unsigned int rows, unsigned int cols)
        : nrows(rows), ncols(cols)
    {
        data.resize(rows * cols);
    }

    // @f4-second-body 0x140692d30
    FR2MatrixVTC(const FR2MatrixVTC& from)
        : nrows(from.nrows), ncols(from.ncols)
    {
        AutoMemContext context(static_cast<MEM_CONTEXT>(77), false, 0, 0);
        const unsigned int& rows = nrows; // Q14: load the row count before the column count.
        data.resize(rows * ncols);
        if (data.size() && from.data.size())
            memcpy(data.data(), from.data.data(), sizeof(T) * (rows * ncols));
    }

    ~FR2MatrixVTC() {}

    FR2MatrixVTC subMatrix(unsigned int firstRow, unsigned int firstCol, unsigned int numRowsSub, unsigned int numColsSub) const;

    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

// src: PC_PDB_2019 0x1429345c0
template <>
FR2MatrixVTC<float> FR2MatrixVTC<float>::subMatrix(unsigned int firstRow, unsigned int firstCol, unsigned int numRowsSub, unsigned int numColsSub) const
{
    if (firstCol + numColsSub > ncols || firstRow + numRowsSub > nrows)
        fr2Assert("g:\\_f4\\code\\gamesln\\facegen\\matrixVT.hpp", 1069);

    FR2MatrixVTC<float> retval(numRowsSub, numColsSub);
    if (numRowsSub && numColsSub)
    {
        for (unsigned int row = 0; row < retval.nrows; ++row)
        {
            const float* srcRow = &data[static_cast<size_t>(firstRow + row) * ncols];
            const float* srcCol = &srcRow[firstCol]; // Q14: form the source column offset before the destination stride.
            memcpy(&retval.data[static_cast<size_t>(row) * retval.ncols], srcCol, sizeof(float) * retval.ncols);
        }
    }
    return retval;
}
