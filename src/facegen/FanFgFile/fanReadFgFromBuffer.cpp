#include "MemoryManager.h"
#include <string>
#include <vector>

inline void operator delete(void* memory) throw() {
    MemoryManager::Instance().Deallocate(memory, false);
}

template<class T> class FR2MatrixVTC {
public:
    std::vector<T> data;
    unsigned nrows, ncols;
    void resize(int rows, int cols) {
        nrows = rows;
        ncols = cols;
        data.resize(rows * cols);
    }
    T& operator()(size_t row, size_t col) {
        const size_t index = row * ncols + col;
        return (&data.begin()[0])[index];
    }
    float lengthSqr() const;
};
struct FanFgResidualS {
    float resOffset, resScale;
    FR2MatrixVTC<float> resMode[2][2];
};
struct FanFgFileDataS {
    unsigned egmKey, egtKey;
    FR2MatrixVTC<float> coord[2][2];
    std::vector<FanFgResidualS> residualCtrls;
    std::vector<unsigned char> detailTexJpeg;
};

enum FutErrorCodeE { FutReadError = 1, FutInvalidId = 2 };
extern void futSetLastError(FutErrorCodeE err, std::string txt);
typedef std::vector<char>::const_iterator BufferIterator;
// @f4-second-body 0x142931af0
bool readBuffer(void* out, unsigned unitSize, unsigned numUnits,
                   BufferIterator& itr, BufferIterator eof) {
    if (static_cast<unsigned>(eof - itr) < unitSize * numUnits) {
        futSetLastError(FutReadError, "string buffer");
        return false;
    }
    char* dst = static_cast<char*>(out);
    for (unsigned i = 0; i < numUnits; ++i)
        for (unsigned j = 0; j < unitSize; ++j)
        {
            *dst++ = *itr;
            ++itr;
        }
    return true;
}

// src: PC_PDB_2019 0x14292fa90
bool fanReadFgFromBuffer(const std::vector<char>& buffer, FanFgFileDataS& fgData) {
    BufferIterator itr = buffer.begin();
    BufferIterator eof = buffer.end();
    std::vector<char> fid;
    fid.resize(9);
    memset(fid.data(), 0, 9);
    if (!readBuffer(fid.data(), 1, 8, itr, eof))
        return false;
    if (strcmp(fid.data(), "FRFG0001") != 0) {
        futSetLastError(FutInvalidId, "string buffer");
        return false;
    }

    unsigned numGs, numGa, numTs, numTa, numResiduals, detailTexture;
    if (!readBuffer(&fgData.egmKey, 4, 1, itr, eof))
        return false;
    if (!readBuffer(&fgData.egtKey, 4, 1, itr, eof))
        return false;
    if (!readBuffer(&numGs, 4, 1, itr, eof))
        return false;
    if (!readBuffer(&numGa, 4, 1, itr, eof))
        return false;
    if (!readBuffer(&numTs, 4, 1, itr, eof))
        return false;
    if (!readBuffer(&numTa, 4, 1, itr, eof))
        return false;
    if (!readBuffer(&numResiduals, 4, 1, itr, eof))
        return false;
    if (!readBuffer(&detailTexture, 4, 1, itr, eof))
        return false;
    fgData.coord[0][0].resize(numGs, 1);
    fgData.coord[0][1].resize(numGa, 1);
    fgData.coord[1][0].resize(numTs, 1);
    fgData.coord[1][1].resize(numTa, 1);

    std::vector<short> tmpVect;
    if (numGs) {
        tmpVect.resize(numGs);
        if (!readBuffer(tmpVect.data(), 2, numGs, itr, eof))
            return false;
        for (unsigned j = 0; j < numGs; ++j)
            fgData.coord[0][0](j, 0) = static_cast<float>(tmpVect.begin()[j] * 0.001);
    }
    if (numGa) {
        tmpVect.resize(numGa);
        if (!readBuffer(tmpVect.data(), 2, numGa, itr, eof))
            return false;
        for (unsigned j = 0; j < numGa; ++j)
            fgData.coord[0][1](j, 0) = static_cast<float>(tmpVect.begin()[j] * 0.001);
    }
    if (numTs) {
        tmpVect.resize(numTs);
        if (!readBuffer(tmpVect.data(), 2, numTs, itr, eof))
            return false;
        for (unsigned j = 0; j < numTs; ++j)
            fgData.coord[1][0](j, 0) = static_cast<float>(tmpVect.begin()[j] * 0.001);
    }
    if (numTa) {
        tmpVect.resize(numTa);
        if (!readBuffer(tmpVect.data(), 2, numTa, itr, eof))
            return false;
        for (unsigned j = 0; j < numTa; ++j)
            fgData.coord[1][1](j, 0) = static_cast<float>(tmpVect.begin()[j] * 0.001);
    }

    fgData.residualCtrls.clear();
    if (numResiduals) {
        fgData.residualCtrls.resize(numResiduals);
        for (unsigned i = 0; i < numResiduals; ++i) {
            float sum = 0;
            for (int row = 0; row < 2; ++row) {
                for (int col = 0; col < 2; ++col) {
                    unsigned count = fgData.coord[row][col].nrows;
                    FR2MatrixVTC<float>& mode = fgData.residualCtrls[i].resMode[row][col];
                    mode.resize(1, count);
                    tmpVect.resize(count);
                    if (!readBuffer(tmpVect.data(), 2, count, itr, eof))
                        return false;
                    for (unsigned j = 0; j < count; ++j)
                        (&fgData.residualCtrls[i].resMode[row][col].data.begin()[0])[j] = static_cast<float>(tmpVect[j] * 0.001);
                    sum += fgData.residualCtrls.data()[i].resMode[row][col].lengthSqr();
                }
            }
            fgData.residualCtrls[i].resScale = 1.0f / sum;
            if (!readBuffer(&fgData.residualCtrls[i].resOffset, 4, 1, itr, eof))
                return false;
        }
    }
    fgData.detailTexJpeg.clear();
    if (detailTexture == 1) {
        unsigned bufSz;
        if (!readBuffer(&bufSz, 4, 1, itr, eof))
            return false;
        fgData.detailTexJpeg.resize(bufSz);
        if (!readBuffer(fgData.detailTexJpeg.data(), 1, bufSz, itr, eof))
            return false;
    }
    return true;
}
