#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>

// The game's global delete: frees through the engine's memory manager.
inline void operator delete(void* memory)
{
    MemoryManager::Instance().Deallocate(memory, false);
}

void fr2Assert(const char* file, int line);

// FaceGen row-major matrix (layout from PC_PDB_2019).
template <class T>
class FR2MatrixVTC
{
public:
    FR2MatrixVTC(unsigned int rows = 0, unsigned int cols = 0)
        : nrows(rows), ncols(cols)
    {
        data.resize(numElems());
    }
    FR2MatrixVTC(const FR2MatrixVTC& other);
    ~FR2MatrixVTC() {}

    bool empty() const { return (nrows == 0) || (ncols == 0); }
    unsigned int numElems() const { return nrows * ncols; }
    unsigned int numRows() const { return nrows; }
    unsigned int numCols() const { return ncols; }

    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

// Stacks matL's rows below matU's rows.
// src: PC_PDB_2019 0x142932860
template <class T>
FR2MatrixVTC<T> concatCols(const FR2MatrixVTC<T>& matU, const FR2MatrixVTC<T>& matL)
{
    bool emptyU = matU.empty();
    bool emptyL = matL.empty();
    if (emptyU) {
        if (emptyL)
            return FR2MatrixVTC<T>();
        return matL;
    }
    if (emptyL)
        return matU;
    if (matU.numCols() != matL.numCols())
        fr2Assert("g:\\_f4\\code\\gamesln\\facegen\\matrixVT.hpp", 1284);

    FR2MatrixVTC<T> retval(matU.numRows() + matL.numRows(), matU.numCols());
    const size_t upperBytes = matU.numElems() * sizeof(T);
    const auto upper = reinterpret_cast<const char*>(matU.data.data());
    T* dst = retval.data.data();
    const auto upperEnd = upper + upperBytes;
    memcpy(dst, upper, upperEnd - upper);

    const unsigned int lowerRows = matL.nrows;
    T* lower = dst + size_t(matU.nrows) * retval.ncols;
    memcpy(lower, matL.data.data(), lowerRows * matL.ncols * sizeof(T));
    return retval;
}

template FR2MatrixVTC<float> concatCols<float>(const FR2MatrixVTC<float>&, const FR2MatrixVTC<float>&);
