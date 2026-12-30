#include "MemoryManager.h"
#include <string>
#include <vector>

inline void operator delete(void *memory) throw() {
    MemoryManager::Instance().Deallocate(memory, false);
}

#include <cstdio>
class FutBinaryFileC {
  public:
    explicit FutBinaryFileC(const std::string &fileId);
    virtual ~FutBinaryFileC() { close(); }
    virtual bool openForRead(const std::string &);
    virtual bool openForOverwrite(const std::string &);
    virtual bool openForUpdate(const std::string &);
    virtual bool openForAppend(const std::string &);
    virtual bool writeHeader(const void *, unsigned, unsigned);
    virtual bool readHeader(void *, unsigned, unsigned);
    virtual bool read(void *, unsigned, unsigned);
    virtual bool write(const void *, unsigned, unsigned);
    virtual bool seek(long);
    virtual void close();
    std::string m_fname;
    std::string fileId;
    FILE *fptr;
};
template <class T> struct FR2MatrixVTC {
  public:
    std::vector<T> data;
    unsigned nrows, ncols;
};
struct FanFgResidualS {
    float resOffset, resScale;
    FR2MatrixVTC<float> resMode[2][2];

    float sampleValue(int row, int col, unsigned index) const {
        return resMode[row][col].data.begin()[index];
    }
};
struct FanFgFileDataS {
    unsigned egmKey, egtKey;
    FR2MatrixVTC<float> coord[2][2];
    std::vector<FanFgResidualS> residualCtrls;
    std::vector<unsigned char> detailTexJpeg;
};

extern bool writeCoordData(FutBinaryFileC *, unsigned, unsigned, unsigned, unsigned,
                           const FR2MatrixVTC<float> *, const FR2MatrixVTC<float> *,
                           const FR2MatrixVTC<float> *, const FR2MatrixVTC<float> *);
extern void fr2Assert(const char *file, int line);
// This call consumes the samples after quantization and the JPEG bytes in the output file.
extern bool FutBinaryFileC_write(FutBinaryFileC *, const void *, unsigned, unsigned);
enum FutErrorCodeE { FutInvalidData = 6 };
extern void futSetLastError(FutErrorCodeE, std::string);

static inline short quantize(float value) {
    double scaled = value * 1000.0 + 0.5;
    int integer = static_cast<int>(scaled);
    if (scaled <= 0 && double(integer) != scaled)
        --integer;
    return static_cast<short>(integer);
}

// src: PC_PDB_2019 0x142930730
bool fanWriteFgFile(const std::string &fname, const FanFgFileDataS &fgData) {
    FutBinaryFileC bfile("FRFG0001");
    if (!bfile.openForOverwrite(fname))
        return false;
    unsigned residuals = static_cast<unsigned>(fgData.residualCtrls.size());
    bool detailTexture = fgData.detailTexJpeg.size() != 0;
    if (!writeCoordData(&bfile, fgData.egmKey, fgData.egtKey, residuals, detailTexture ? 1 : 0,
                        &fgData.coord[0][0], &fgData.coord[0][1], &fgData.coord[1][0],
                        &fgData.coord[1][1]))
        return false;
    std::vector<short> tmpVect;
    if (residuals) {
        for (unsigned i = 0; i < residuals; ++i) {
            for (int row = 0; row < 2; ++row) {
                for (int col = 0; col < 2; ++col) {
                    unsigned count = fgData.residualCtrls[i].resMode[row][col].ncols;
                    if (count != fgData.coord[row][col].nrows)
                        fr2Assert("FanFgFile.cpp", 679);
                    if (count != fgData.coord[row][col].nrows) {
                        futSetLastError(FutInvalidData, fname);
                        return false;
                    }
                    tmpVect.resize(count);
                    for (unsigned j = 0; j < count; ++j) {
                        short &dest = tmpVect[j];
                        const float sample = fgData.residualCtrls[i].sampleValue(row, col, j);
                        dest = quantize(sample);
                    }
                    if (!FutBinaryFileC_write(&bfile, tmpVect.data(), sizeof(short), count))
                        return false;
                }
            }
            if (!FutBinaryFileC_write(&bfile, &fgData.residualCtrls[i].resOffset, sizeof(float), 1))
                return false;
        }
    }
    if (detailTexture) {
        unsigned bufferSize = static_cast<unsigned>(fgData.detailTexJpeg.size());
        if (!FutBinaryFileC_write(&bfile, &bufferSize, sizeof(bufferSize), 1))
            return false;
        if (!FutBinaryFileC_write(&bfile, fgData.detailTexJpeg.data(), 1, bufferSize))
            return false;
    }
    return true;
}
