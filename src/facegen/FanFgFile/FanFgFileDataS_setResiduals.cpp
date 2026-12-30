#include "f4_common.h"
#include <vector>
#include <new>
#include "MemoryManager.h"

void operator delete(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

void fr2Assert(const char* file, unsigned int line); // fr2Assert

template <class T> class FR2MatrixVTC {
public:
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;

    unsigned int numRows() const { return nrows; }
    unsigned int numCols() const { return ncols; }
    unsigned int numElems() const { return nrows * ncols; }
    void resize(unsigned int r, unsigned int c)
    {
        nrows = r;
        ncols = c;
        data.resize(r * c);
    }
    T& rc(size_t row, size_t col) { return data[row * ncols + col]; }
    const T& rc(size_t row, size_t col) const { return data[row * ncols + col]; }

    FR2MatrixVTC subMatrix(unsigned int r, unsigned int c, unsigned int nr, unsigned int nc) const;
    FR2MatrixVTC operator*(const FR2MatrixVTC& rhs) const;
    FR2MatrixVTC& operator=(const FR2MatrixVTC& rhs)
    {
        if (this != &rhs) {
            const FR2MatrixVTC* __restrict src = &rhs; // Q14: restrict source pointer
            nrows = src->nrows;
            ncols = src->ncols;
            data.resize(nrows * ncols);
            memcpy(&data.front(), &src->data.front(), numElems() * sizeof(T));
        }
        return *this;
    }
};

template <class T> FR2MatrixVTC<T> concatCols(const FR2MatrixVTC<T>& a, const FR2MatrixVTC<T>& b);

struct FanFgResidualS {
    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[2][2];
};

class FanFgFileDataS {
public:
    unsigned int egmKey;
    unsigned int egtKey;
    FR2MatrixVTC<float> coord[2][2];
    std::vector<FanFgResidualS> residualCtrls;
    std::vector<unsigned char> detailTexJpeg;

    void setResiduals(const FR2MatrixVTC<float>& mat);
};

// src: PC_PDB_2019 0x14292ece0
void FanFgFileDataS::setResiduals(const FR2MatrixVTC<float>& mat)
{
    unsigned int numCtrls = mat.numRows();
    if (!(mat.numCols() > 0))
        fr2Assert("FanFgFile.cpp", 0x2c);
    if (!(numCtrls > 0))
        fr2Assert("FanFgFile.cpp", 0x2d);

    FR2MatrixVTC<float> posCV = concatCols(concatCols(coord[0][0], coord[0][1]), concatCols(coord[1][0], coord[1][1]));
    if (posCV.numRows() != mat.numCols())
        fr2Assert("FanFgFile.cpp", 0x35);

    FR2MatrixVTC<float> offsetCV = mat * posCV;

    unsigned int w0 = coord[0][0].numRows();
    unsigned int w1 = coord[0][1].numRows();
    unsigned int w2 = coord[1][0].numRows();
    unsigned int w3 = coord[1][1].numRows();

    residualCtrls.resize(numCtrls);
    unsigned int r = 0;
    for (unsigned int i = 0; i < numCtrls; ++i, ++r) {
        residualCtrls[i].resMode[0][0] = mat.subMatrix(i, 0, 1, w0);
        residualCtrls[i].resMode[0][1] = mat.subMatrix(i, w0, 1, w1);
        residualCtrls[i].resMode[1][0] = mat.subMatrix(i, w0 + w1, 1, w2);
        residualCtrls[i].resMode[1][1] = mat.subMatrix(i, w0 + w1 + w2, 1, w3);
        const float& v = offsetCV.rc(r, 0);
        residualCtrls[i].resOffset = v;
    }
}
