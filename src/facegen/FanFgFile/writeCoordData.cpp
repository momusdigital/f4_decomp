#include "f4_common.h"
#include <vector>
#include "MemoryManager.h"
#include "types/FutBinaryFileC.h"


// src: PDB 1.10.155
template <class T>
struct FR2MatrixVTC {
    std::vector<T> data;
    unsigned nrows;
    unsigned ncols;
};

extern "C" {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
}


template <>
inline void std::allocator<short>::deallocate(short* ptr, size_t) {
    MemoryManager::Instance().Deallocate(ptr, false);
}

__forceinline short encodeCoord(float coord) {
    double scaled = coord * 1000.0 + 0.5;
    int rounded = static_cast<int>(scaled);
    if (scaled <= 0.0 && static_cast<double>(rounded) != scaled)
        --rounded;
    return static_cast<short>(rounded);
}

__forceinline bool writeCoords(FutBinaryFileC* file, std::vector<short>& buffer,
                               const FR2MatrixVTC<float>& coords, const unsigned& count) {
    if (count == 0)
        return true;
    buffer.resize(count);
    short* values = buffer.data();
    for (unsigned row = 0; row < count; ++row) {
        size_t offset = row * size_t(coords.ncols);
        values[row] = encodeCoord(coords.data[offset]);
    }
    return file->write(values, sizeof(short), count);
}

// src: PC_PDB_2019 0x142931ba0
bool writeCoordData(FutBinaryFileC& bfile, unsigned egmKey, unsigned egtKey,
                    unsigned numResiduals, unsigned detailTexture,
                    const FR2MatrixVTC<float>* coordGs, const FR2MatrixVTC<float>* coordGa,
                    const FR2MatrixVTC<float>* coordTs, const FR2MatrixVTC<float>* coordTa) {
    unsigned numGs = coordGs->nrows;
    unsigned numGa = coordGa->nrows;
    unsigned numTs = coordTs->nrows;
    unsigned numTa = coordTa->nrows;
    if (!bfile.write(&egmKey, sizeof(egmKey), 1))
        return false;
    if (!bfile.write(&egtKey, sizeof(egtKey), 1))
        return false;
    if (!bfile.write(&numGs, sizeof(numGs), 1))
        return false;
    if (!bfile.write(&numGa, sizeof(numGa), 1))
        return false;
    if (!bfile.write(&numTs, sizeof(numTs), 1))
        return false;
    if (!bfile.write(&numTa, sizeof(numTa), 1))
        return false;
    if (!bfile.write(&numResiduals, sizeof(numResiduals), 1))
        return false;
    if (!bfile.write(&detailTexture, sizeof(detailTexture), 1))
        return false;

    std::vector<short> tmpVect;
    return writeCoords(&bfile, tmpVect, *coordGs, numGs) &&
           writeCoords(&bfile, tmpVect, *coordGa, numGa) &&
           writeCoords(&bfile, tmpVect, *coordTs, numTs) &&
           writeCoords(&bfile, tmpVect, *coordTa, numTa);
}
