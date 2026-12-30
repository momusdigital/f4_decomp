// Functions of Scaleform/render/Render_MatrixPool in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14233faf0  Scaleform/render/Render_MatrixPool.cpp:315
namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4& operator=(const Matrix2x4& matrix)
    {
        M[0][0] = matrix.M[0][0];
        M[0][1] = matrix.M[0][1];
        M[0][2] = matrix.M[0][2];
        M[0][3] = matrix.M[0][3];
        M[1][0] = matrix.M[1][0];
        M[1][1] = matrix.M[1][1];
        M[1][2] = matrix.M[1][2];
        M[1][3] = matrix.M[1][3];
        return *this;
    }
};

template <class T> class Matrix3x4 {
public:
    __declspec(align(16)) T M[3][4];

    explicit Matrix3x4(const Matrix2x4<T>& matrix)
    {
        M[0][0] = matrix.M[0][0];
        M[0][1] = matrix.M[0][1];
        M[0][2] = matrix.M[0][2];
        M[0][3] = matrix.M[0][3];
        M[1][0] = matrix.M[1][0];
        M[1][1] = matrix.M[1][1];
        M[1][2] = matrix.M[1][2];
        M[1][3] = matrix.M[1][3];
        _mm_store_ps(M[2], _mm_setr_ps(0, 0, 1, 0));
    }
};

namespace MatrixPoolImpl {
class MatrixPool;
struct HandlePageTable {
    void* pHeap;
    MatrixPool* pPool;
};
struct HandlePage {
    char LinkState[0x20];
    HandlePageTable* pTable;
};
struct DataHeader {
    char AllocationState[0xf];
    unsigned char Format;
};
struct EntryHandle {
    DataHeader* pHeader;

    MatrixPool* GetPool() const
    {
        const uintptr_t PageMask = ~uintptr_t(2048 - 1);
        return reinterpret_cast<const HandlePage*>(reinterpret_cast<uintptr_t>(this) & PageMask)->pTable->pPool;
    }
};
struct MatrixElementOffsets {
    unsigned char Matrix;
    unsigned char OptionalElements[4];
};
extern "C" const MatrixElementOffsets Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[16];
extern "C" const Matrix3x4<float> Scaleform_Render_Matrix3x4_float_Identity;

class MatrixPool {
    friend class HMatrix;
    bool reallocMatrixData(EntryHandle* handle, unsigned format);
};

class HMatrix {
    enum { HasMatrix3D = 0x10, OptionalElementsMask = 0xf };
    EntryHandle* pHandle;

    Matrix2x4<float>& GetMatrixStorage() const
    {
        DataHeader* header = pHandle->pHeader;
        const int offset = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[header->Format & OptionalElementsMask].Matrix << 4;
        return *reinterpret_cast<Matrix2x4<float>*>(reinterpret_cast<char*>(header + 1) + offset);
    }

public:
    void SetMatrix2D(const Matrix2x4<float>& matrix);
};

// src: PC_PDB_2019 0x14233faf0
void HMatrix::SetMatrix2D(const Matrix2x4<float>& m)
{
    EntryHandle* handle = pHandle;
    unsigned char format = handle->pHeader->Format;
    if (format & HasMatrix3D) {
        Matrix3x4<float> matrix3D(m);
        if (memcmp(&matrix3D, &Scaleform_Render_Matrix3x4_float_Identity, sizeof(matrix3D)) == 0)
            return;
        handle->GetPool()->reallocMatrixData(handle, format & ~HasMatrix3D);
    }
    GetMatrixStorage() = m;
}
}
}
}
