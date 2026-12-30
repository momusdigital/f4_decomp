// permuter: matched under flags: /O2 /GS- /MD /EHsc /GR /fp:fast
// src: PC_PDB_2019 0x142932f40
#include "MemoryManager.h"
#include <vector>
#include <string.h>

extern __declspec(thread) unsigned int etMemContextS;

void fr2Assert(const char* __restrict file, int line);

inline void operator delete(void* memory)
{
    if (memory != 0)
        MemoryManager::Instance().Deallocate(memory, false);
}

struct FR2AllocTagScope {
    unsigned int prev;
    FR2AllocTagScope(unsigned int tag)
    {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    ~FR2AllocTagScope()
    {
        etMemContextS = prev;
    }
};

template <class T>
class FR2MatrixVTC {
public:
    std::vector<T> m_data;
    unsigned int numRows;
    unsigned int numCols;

    FR2MatrixVTC() : m_data(), numRows(0), numCols(0) {}

    FR2MatrixVTC(unsigned int rows, unsigned int cols)
        : m_data(), numRows(rows), numCols(cols)
    {
        m_data.resize(numRows * numCols);
    }

    FR2MatrixVTC(const FR2MatrixVTC& other)
        : m_data(), numRows(other.numRows), numCols(other.numCols)
    {
        FR2AllocTagScope tag(0x4d);
        m_data.resize(numRows * numCols);
        if (m_data.size() != 0 && other.m_data.size() != 0)
            memcpy(&m_data[0], &other.m_data[0], numCols * numRows * sizeof(T));
    }

    ~FR2MatrixVTC() {}

    T* rowPtr(unsigned int row) { return &m_data[(size_t)row * numCols]; }
    const T* rowPtr(unsigned int row) const { return &m_data[(size_t)row * numCols]; }

    FR2MatrixVTC<T> operator*(const FR2MatrixVTC<T>& m) const;
};

template <class T>
FR2MatrixVTC<T> FR2MatrixVTC<T>::operator*(const FR2MatrixVTC<T>& m) const
{
    if (numCols != m.numRows)
        fr2Assert("g:\\_f4\\code\\gamesln\\facegen\\matrixVT.hpp", 0x11a);
    FR2MatrixVTC<T> newMat(numRows, m.numCols);
    for (unsigned int ii = 0; ii < numRows; ++ii) {
        for (unsigned int jj = 0; jj < m.numCols; ++jj) {
            T* out = newMat.rowPtr(ii);
            out[jj] = 0;
            unsigned int kk = 0;
            if (kk < numCols) {
                do {
                    const T* rA = rowPtr(ii);
                    const T* rB = m.rowPtr(kk);
                    // Q14: const-ref alias orders commutative mulss to match rB[jj] * rA[kk]
                    const T& a = rA[kk];
                    T& cell = out[jj];
                    cell += *(rB + jj) * a;
                    ++kk;
                } while (kk < numCols);
            }
        }
    }
    return newMat;
}

template class FR2MatrixVTC<float>;
