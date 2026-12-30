// Functions of Havok/common/base/math/matrix/hkMatrixfNm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "shared/ByteBuffer.h"
#include "shared/HashSlot.h"
#include "shared/ValueBuffer.h"
#include "havok_base.h"
#include "fields/hkMatrixfNm.h"

// @f4 0x1418c8ef0  Havok/common/base/math/matrix/hkMatrixfNm.cpp:171
namespace ns_hkMatrixfNm_setIdentity {
// (1, 1, 1, 1).
extern const __m128 g_vectorfConstants_3_m128_f32_0;

typedef float hkReal;




class hkMatrixfNm;


// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void setIdentity();

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Sets the matrix to identity (ones on the diagonal, zero elsewhere, padding included).
// src: PC_PDB_2019 0x1418c8ef0
void hkMatrixfNm::setIdentity()
{
    hkVector4f one;
    one.m_quad = g_vectorfConstants_3_m128_f32_0;
    const int numVecRows = (m_numRows + 3) >> 2;
    const int numCols = m_numCols;
    hkVector4f* dst = m_elements.begin();
    for (int i = 0; i < numCols; i++)
    {
        const int diagonalVec = i >> 2;
        for (int j = 0; j < numVecRows; j++)
        {
            if (j == diagonalVec)
            {
                hkVector4f v = one;
                v.zeroComponent(i & 3);
                dst->setSub(one, v);
            }
            else
            {
                dst->setZero();
            }
            dst++;
        }
    }
}
}   // namespace ns_hkMatrixfNm_setIdentity

// @f4 0x1418c8fd0  Havok/common/base/math/matrix/hkMatrixfNm.cpp:201
namespace ns_hkMatrixfNm_isIdentity {
// (1, 1, 1, 1).
extern const __m128 g_vectorfConstants_3_m128_f32_0;

typedef float hkReal;





class hkMatrixfNm;


// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    hkBool isIdentity(hkReal threshold) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// True when the matrix is square and every element is within threshold of the identity's.
// src: PC_PDB_2019 0x1418c8fd0
hkBool hkMatrixfNm::isIdentity(hkReal epsilon) const
{
    const int numCols = m_numCols;
    if (numCols <= 0 || numCols != m_numRows)
    {
        return false;
    }
    __m128 eps = _mm_load_ss(&epsilon);
    eps = _mm_shuffle_ps(eps, eps, 0);
    hkVector4f one;
    one.m_quad = g_vectorfConstants_3_m128_f32_0;
    hkVector4f zero;
    zero.setZero();
    const hkVector4f* elem = m_elements.begin();
    const int numVecRows = (m_numRows + 3) >> 2;
    for (int i = 0; i < numCols; i++)
    {
        const int diagonalVec = i >> 2;
        for (int j = 0; j < numVecRows; j++)
        {
            hkVector4f expected;
            if (j == diagonalVec)
            {
                hkVector4f v = one;
                v.zeroComponent(i & 3);
                expected.setSub(one, v);
            }
            else
            {
                expected = zero;
            }
            __m128 diff = _mm_sub_ps(expected.m_quad, elem->m_quad);
            diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
            if (_mm_movemask_ps(_mm_cmple_ps(diff, eps)) != 0xf)
            {
                return false;
            }
            elem++;
        }
    }
    return true;
}
}   // namespace ns_hkMatrixfNm_isIdentity

// @f4 0x1418c9110  Havok/common/base/math/matrix/hkMatrixfNm.cpp:52
extern void hkMatrixfNm_setSize_2(void);

void hkMatrixfNm_setSize(int64_t self,int numRows,int numCols)
{
  if ((numCols == ((fields::hkMatrixfNm *)self)->m_numCols) && (numRows == ((fields::hkMatrixfNm *)self)->m_numRows)) {
    return;
  }
  hkMatrixfNm_setSize_2();
  return;
}

// @f4 0x1418c9230  Havok/common/base/math/matrix/hkMatrixfNm.cpp:817
namespace ns_hkMatrixfNm_isSymmetric {
typedef float hkReal;


namespace hkMath
{
    // Clears the sign bit.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkReal fabs(const hkReal r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}




class hkMatrixfNm;


// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    hkBool isSymmetric(hkReal threshold) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// True when the matrix is square and each element differs from its transposed partner by at most threshold.
// src: PC_PDB_2019 0x1418c9230
hkBool hkMatrixfNm::isSymmetric(hkReal threshold) const
{
    if (m_numCols != m_numRows)
    {
        return false;
    }
    const int stride = (m_numRows + 3) & ~3;
    const hkReal* base = reinterpret_cast<const hkReal*>(m_elements.begin());
    const hkReal* column = base + 1;
    const hkReal* row = base + stride;
    for (int i = 1; i < m_numCols; i++)
    {
        const hkReal* a = column;
        const hkReal* b = row;
        for (int j = i; j < m_numCols; j++)
        {
            if (hkMath::fabs(*a - *b) > threshold)
            {
                return false;
            }
            a++;
            b += stride;
        }
        column += stride + 1;
        row += stride + 1;
    }
    return true;
}
}   // namespace ns_hkMatrixfNm_isSymmetric

// @f4 0x1418c9310  Havok/common/base/math/matrix/hkMatrixfNm.cpp:132
namespace ns_hkMatrixfNm_set {
// src: PC_PDB_2019 0x1418c9310
extern "C" void hkArrayUtil_reserve(void* result, void* alloc, void* array, int want, int itemSize);
extern "C" void hkMatrixfNm_setValues(int rows, int cols, const float* v, void* vectors);
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
class hkVector4f;
class hkMatrixfNm {
public:
    hkVector4f* vectors;
    int vecCount;
    int capFlags;
    int numRows;
    int numCols;
    void set(int numRows, int numCols, const float* v);
};
void hkMatrixfNm::set(int rows, int cols, const float* v) {
    if (cols != numCols || rows != numRows) {
        int cap = capFlags & 0x3fffffff;
        int need = ((rows + 3) >> 2) * cols;
        if (cap < need) {
            int doubled = cap + cap;
            int want = need < doubled ? doubled : need;
            int result;
            hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, want, 0x10);
        }
        vecCount = need;
        numRows = rows;
        numCols = cols;
    }
    hkMatrixfNm_setValues(rows, cols, v, vectors);
}
}   // namespace ns_hkMatrixfNm_set

// @f4 0x1418c93b0  Havok/common/base/math/matrix/hkMatrixfNm.cpp:248
namespace ns_hkMatrixfNm_setTranspose {

struct hkArrayVec4
{
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm
{
public:
    void setSize(int numRows, int numCols);
    void setTranspose(const hkMatrixfNm& rhs);

    hkArrayVec4 m_elements;
    int m_numRows;
    int m_numCols;
};

// src: PC_PDB_2019 0x1418c93b0
void hkMatrixfNm::setTranspose(const hkMatrixfNm& rhs)
{
    setSize(rhs.m_numCols, rhs.m_numRows);
    float* dst = (float*)m_elements.m_data;
    int dstStride = (m_numRows + 3) & ~3;
    int srcStride = (rhs.m_numRows + 3) & ~3;
    for (int c = 0; c < m_numCols; c++)
    {
        const float* src = (const float*)rhs.m_elements.m_data + c;
        for (int r = 0; r < m_numRows; r++)
        {
            dst[r] = *src;
            src += srcStride;
        }
        dst += dstStride;
    }
}
}   // namespace ns_hkMatrixfNm_setTranspose

// @f4 0x1418c9480  Havok/common/base/math/matrix/hkMatrixfNm.cpp:274
namespace ns_hkMatrixfNm_add {
typedef float hkReal;




class hkMatrixfNm;


// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void add(const hkMatrixfNm& a);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Adds a (of the same size) to this matrix.
// src: PC_PDB_2019 0x1418c9480
void hkMatrixfNm::add(const hkMatrixfNm& rhs)
{
    hkVector4f* dst = m_elements.begin();
    hkVector4f* end = m_elements.begin() + m_elements.getSize();
    const hkVector4f* src = rhs.m_elements.begin();
    for (; dst != end; dst++, src++)
    {
        dst->add(*src);
    }
}
}   // namespace ns_hkMatrixfNm_add

// @f4 0x1418c94c0  Havok/common/base/math/matrix/hkMatrixfNm.cpp:31
void hkMatrixfNm_add(void*, void*);
void hkMatrixfNm_operator_assign(void*, void*, void*);

void hkMatrixfNm_setAdd(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1 != apArg2)
    {
        hkMatrixfNm_operator_assign(apArg1, apArg2, apArg3);
    }
    hkMatrixfNm_add(apArg1, apArg3);
}

// @f4 0x1418c9500  Havok/common/base/math/matrix/hkMatrixfNm.cpp:288
namespace ns_hkMatrixfNm_sub {
typedef float hkReal;




class hkMatrixfNm;


// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void sub(const hkMatrixfNm& a);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Subtracts a (of the same size) from this matrix.
// src: PC_PDB_2019 0x1418c9500
void hkMatrixfNm::sub(const hkMatrixfNm& rhs)
{
    hkVector4f* dst = m_elements.begin();
    hkVector4f* end = m_elements.begin() + m_elements.getSize();
    const hkVector4f* src = rhs.m_elements.begin();
    for (; dst != end; dst++, src++)
    {
        dst->sub(*src);
    }
}
}   // namespace ns_hkMatrixfNm_sub

// @f4 0x1418c9540  Havok/common/base/math/matrix/hkMatrixfNm.cpp:42
void hkMatrixfNm_sub(void*, void*);
void hkMatrixfNm_operator_assign(void*, void*, void*);

void hkMatrixfNm_setSub(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1 != apArg2)
    {
        hkMatrixfNm_operator_assign(apArg1, apArg2, apArg3);
    }
    hkMatrixfNm_sub(apArg1, apArg3);
}

// @f4 0x1418c9640  Havok/common/base/math/matrix/hkMatrixfNm.cpp:392
namespace ns_hkMatrixfNm_getColumn {
typedef float hkReal;




class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void getColumn(int col, hkVectorNf& colOut) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Copies column col into colOut, resizing it to the number of rows.
// src: PC_PDB_2019 0x1418c9640
void hkMatrixfNm::getColumn(int col, hkVectorNf& colOut) const
{
    if (colOut.m_size != m_numRows)
    {
        colOut._setSize(m_numRows);
    }
    const int numVecs = (m_numRows + 3) >> 2;
    const hkVector4f* src = m_elements.begin() + numVecs * col;
    hkVector4f* dst = colOut.m_elements;
    for (int i = 0; i < numVecs; i++)
    {
        dst[i] = src[i];
    }
}
}   // namespace ns_hkMatrixfNm_getColumn

// @f4 0x1418c96d0  Havok/common/base/math/matrix/hkMatrixfNm.cpp:375
namespace ns_hkMatrixfNm_getRow {
typedef float hkReal;




class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSizeAndZeroLast(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void getRow(int row, hkVectorNf& rowOut) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Copies row (one value per column) into rowOut, resizing it to the number of columns.
// src: PC_PDB_2019 0x1418c96d0
void hkMatrixfNm::getRow(int row, hkVectorNf& rowOut) const
{
    if (m_numCols != rowOut.m_size)
    {
        rowOut._setSizeAndZeroLast(m_numCols);
    }
    const hkReal* src = reinterpret_cast<const hkReal*>(m_elements.begin()) + row;
    hkReal* dst = reinterpret_cast<hkReal*>(rowOut.m_elements);
    const int stride = (m_numRows + 3) & ~3;
    for (int i = 0; i < m_numCols; i++)
    {
        *dst++ = *src;
        src += stride;
    }
}
}   // namespace ns_hkMatrixfNm_getRow

// @f4 0x1418c9780  Havok/common/base/math/matrix/hkMatrixfNm.cpp:111
namespace ns_hkMatrixfNm_setOuterProduct {
// Lane masks (four 32-bit words each), indexed by their lane bit pattern.
extern const unsigned int hkVector4fComparison_maskToComparison_hkMatrixfNm[64];

typedef float hkReal;




class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void setSize(int numRows, int numCols);

    void setOuterProduct(const hkVectorNf& a, const hkVectorNf& b);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Sets this to the outer product a * b^T (a.size rows, b.size columns).
// src: PC_PDB_2019 0x1418c9780
void hkMatrixfNm::setOuterProduct(const hkVectorNf& a, const hkVectorNf& b)
{
    setSize(a.m_size, b.m_size);
    const int numVecs = (a.m_size + 3) >> 2;
    hkVector4f* dst = m_elements.begin();
    for (int j = 0; j < b.m_size; j++)
    {
        hkVector4f bj;
        bj.setBroadcast(b.m_elements[j >> 2], j & 3);
        const hkVector4f* src = a.m_elements;
        const hkVector4f* end = dst + numVecs;
        for (; dst < end; dst++, src++)
        {
            dst->setMul(bj, *src);
        }
    }
}
}   // namespace ns_hkMatrixfNm_setOuterProduct

// @f4 0x1418c9860  Havok/common/base/math/matrix/hkMatrixfNm.cpp:422
namespace ns_hkMatrixfNm_multiply {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setZero() { m_quad = _mm_setzero_ps(); }

    // this += a * b
    void addMul(const __m128 a, const hkVector4f& b) { m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a, b.m_quad)); }

    __m128 m_quad;
};



class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSizeAndZeroLast(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void multiply(const hkVectorNf& v, hkVectorNf& out) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Broadcasts lane I of v.
template<int I>
static inline __m128 broadcast(const hkVector4f& v)
{
    return _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
}

// out = this * v (out is resized to the number of rows).
// src: PC_PDB_2019 0x1418c9860
void hkMatrixfNm::multiply(const hkVectorNf& in, hkVectorNf& out) const
{
    if (m_numRows != out.m_size)
    {
        out._setSizeAndZeroLast(m_numRows);
    }
    const int numCols = m_numCols;
    const int numRowVecs = (m_numRows + 3) >> 2;
    const int numColBlocks = numCols >> 2;
    const int remainder = numCols & 3;
    hkVector4f* dst = out.m_elements;
    for (int i = 0; i < numRowVecs; i++)
    {
        const hkVector4f* col = m_elements.begin() + i;
        const hkVector4f* src = in.m_elements;
        hkVector4f total;
        total.setZero();
        for (int j = 0; j < numColBlocks; j++)
        {
            const hkVector4f b = *src++;
            total.addMul(broadcast<0>(b), *col);
            col += numRowVecs;
            total.addMul(broadcast<1>(b), *col);
            col += numRowVecs;
            total.addMul(broadcast<2>(b), *col);
            col += numRowVecs;
            total.addMul(broadcast<3>(b), *col);
            col += numRowVecs;
        }
        switch (remainder)
        {
        case 3:
            total.addMul(broadcast<2>(*src), col[numRowVecs * 2]);
        case 2:
            total.addMul(broadcast<1>(*src), col[numRowVecs]);
        case 1:
            total.addMul(broadcast<0>(*src), col[0]);
        default:
            break;
        }
        *dst++ = total;
    }
}
}   // namespace ns_hkMatrixfNm_multiply

// @f4 0x1418ca320  Havok/common/base/math/matrix/hkMatrixfNm.cpp:508
namespace ns_hkMatrixfNm_setMul {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setZero() { m_quad = _mm_setzero_ps(); }

    // this += a * b
    void addMul(const __m128 a, const hkVector4f& b) { m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a, b.m_quad)); }

    __m128 m_quad;
};



class hkMatrixfNm;


// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void setSize(int numRows, int numCols);

    void setMul(const hkMatrixfNm& a, const hkMatrixfNm& b);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Broadcasts lane I of v.
template<int I>
static inline __m128 broadcast(const hkVector4f& v)
{
    return _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
}

// Sets this to a * b (a.numRows x b.numCols).
// src: PC_PDB_2019 0x1418ca320
void hkMatrixfNm::setMul(const hkMatrixfNm& a, const hkMatrixfNm& b)
{
    setSize(a.m_numRows, b.m_numCols);
    const int innerSize = b.m_numRows;
    const int numRowVecs = (a.m_numRows + 3) >> 2;
    hkVector4f* dst = m_elements.begin();
    const hkVector4f* bColumn = b.m_elements.begin();
    const int numBlocks = innerSize >> 2;
    const int remainder = innerSize & 3;
    const int bColumnStride = (innerSize + 3) >> 2;
    for (int c = 0; c < b.m_numCols; c++)
    {
        for (int i = 0; i < numRowVecs; i++)
        {
            const hkVector4f* col = a.m_elements.begin() + i;
            const hkVector4f* src = bColumn;
            hkVector4f total;
            total.setZero();
            for (int j = 0; j < numBlocks; j++)
            {
                const hkVector4f bv = *src++;
                total.addMul(broadcast<0>(bv), *col);
                col += numRowVecs;
                total.addMul(broadcast<1>(bv), *col);
                col += numRowVecs;
                total.addMul(broadcast<2>(bv), *col);
                col += numRowVecs;
                total.addMul(broadcast<3>(bv), *col);
                col += numRowVecs;
            }
            if (remainder)
            {
                const hkVector4f bv = *src;
                switch (remainder)
                {
                case 3:
                    total.addMul(broadcast<2>(bv), col[numRowVecs * 2]);
                case 2:
                    total.addMul(broadcast<1>(bv), col[numRowVecs]);
                case 1:
                    total.addMul(broadcast<0>(bv), col[0]);
                default:
                    break;
                }
            }
            *dst++ = total;
        }
        bColumn += bColumnStride;
    }
}
}   // namespace ns_hkMatrixfNm_setMul

// @f4 0x1418ca6f0  Havok/common/base/math/matrix/hkMatrixfNm.cpp:23
namespace ns_hkMatrixfNm_ctor {
// The heap allocator singleton used by hkArray; its virtual table holds the
// allocate and deallocate entry points at the offsets the game calls through.
struct AllocatorVTable
{
    void* reserved[3];
    void* (*allocate)(void* allocator, int* bytesInOut);
    void (*deallocate)(void* allocator, void* block, int bytes);
};
struct Allocator
{
    AllocatorVTable* vtable;
};
extern Allocator hkContainerHeapAllocator_s_alloc;

// hkArray's 16-byte element, copied with one aligned vector move.
typedef __m128 hkVector4f;

// hkArray with the capacity/flag word used by the Havok container.
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray()
    {
        m_data = nullptr;
        m_size = 0;
        m_capacityAndFlags = 0x80000000;
    }

    __forceinline hkArray& operator=(const hkArray& rhs)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < rhs.m_size)
        {
            if (m_capacityAndFlags >= 0)
            {
                int oldBytes = (m_capacityAndFlags & 0x3fffffff) * 16;
                hkContainerHeapAllocator_s_alloc.vtable->deallocate(&hkContainerHeapAllocator_s_alloc, m_data, oldBytes);
            }
            int bytes = rhs.m_size * 16;
            void* block = hkContainerHeapAllocator_s_alloc.vtable->allocate(&hkContainerHeapAllocator_s_alloc, &bytes);
            m_data = static_cast<T*>(block);
            m_capacityAndFlags = bytes / 16;
        }
        int n = rhs.m_size;
        m_size = n;
        T* dst = m_data;
        T* src = rhs.m_data;
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
        return *this;
    }
};

class hkMatrixfNm
{
public:
    hkArray<hkVector4f> m_elements;
    int m_numRows;
    int m_numCols;

    hkMatrixfNm(const hkMatrixfNm& rhs);
};

// src: PC_PDB_2019 0x1418ca6f0
hkMatrixfNm::hkMatrixfNm(const hkMatrixfNm& rhs)
{
    m_numCols = rhs.m_numCols;
    m_numRows = rhs.m_numRows;
    m_elements = rhs.m_elements;
}
}   // namespace ns_hkMatrixfNm_ctor

// @f4 0x1418ca7d0  Havok/common/base/math/matrix/hkMatrixfNm.cpp:60
namespace ns_hkMatrixfNm_ctor_float {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};
template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    __forceinline void reserve(int n) {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    __forceinline void setSize(int n) {
        reserve(n);
        m_size = n;
    }
    T* begin() { return m_data; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkMatrixfNm {
public:
    hkMatrixfNm(int numRows, int numCols, const float* values);
protected:
    static void _setValues(int numRows, int numCols, const float* values, hkVector4f* vecsOut);
public:
    hkArray<hkVector4f> m_elements;   // 00
    int m_numRows;                    // 10
    int m_numCols;                    // 14
};

// src: PC_PDB_2019 0x1418ca7d0
hkMatrixfNm::hkMatrixfNm(int numRows, int numCols, const float* values) {
    m_numCols = numCols;
    m_numRows = numRows;
    if (numRows > 0 && numCols > 0) {
        const int numEle = ((numRows + 3) >> 2) * numCols;
        m_elements.setSize(numEle);
        _setValues(numRows, numCols, values, m_elements.begin());
    }
}
}   // namespace ns_hkMatrixfNm_ctor_float

// @f4 0x1418ca890  Havok/common/base/math/matrix/hkMatrixfNm.cpp:146
namespace ns_hkMatrixfNm_setSize_2 {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* begin() { return m_data; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n) { this->_setSize(Allocator::get(this), n); }
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
protected:
    void _setSize(int numRows, int numCols);

public:
    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Resizes the storage for numRows x numCols and zeroes the last (padded) vector of each column.
// src: PC_PDB_2019 0x1418ca890
void hkMatrixfNm::_setSize(int numRows, int numCols)
{
    const int numVecRows = (numRows + 3) >> 2;
    const int size = numVecRows * numCols;
    if (size > 0)
    {
        m_elements.setSize(size);
        // (the original tests the column count here, not the row count)
        if (numCols & 3)
        {
            hkVector4f* end = m_elements.begin() + size;
            for (hkVector4f* v = m_elements.begin() + numVecRows - 1; v < end; v += numVecRows)
            {
                v->setZero();
            }
        }
    }
    m_numCols = numCols;
    m_numRows = numRows;
}
}   // namespace ns_hkMatrixfNm_setSize_2

// @f4 0x1418ca960  Havok/common/base/math/matrix/hkMatrixfNm.cpp:74
namespace ns_hkMatrixfNm_setValues {
typedef float hkReal;
typedef unsigned __int64 hkUlong;

// Lane-mask bits that keep the first n lanes, indexed by n (0..3).
extern const int hkMatrixfNm_s_zeroMask[4];
// The 16 lane masks (four 32-bit words each), indexed by their bit pattern.
extern const unsigned int hkVector4fComparison_maskToComparison_hkMatrixfNm[64];

// Byte copy (the symbol map names this address hkString::memSet).
void hkString_memCpy(void* dst, const void* src, int numBytes);


class hkMatrixfNm
{
protected:
    static void _setValues(int numRows, int numCols, const hkReal* v, hkVector4f* dst);
};

// Copies a column-major numRows x numCols block of reals into padded column vectors, zeroing the padding.
// src: PC_PDB_2019 0x1418ca960
void hkMatrixfNm::_setValues(int numRows, int numCols, const hkReal* v, hkVector4f* dst)
{
    const int numVecRows = (numRows + 3) >> 2;
    if ((numRows & 3) == 0)
    {
        hkString_memCpy(dst, v, numVecRows * numCols * static_cast<int>(sizeof(hkVector4f)));
        return;
    }

    const __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(&hkVector4fComparison_maskToComparison_hkMatrixfNm[hkMatrixfNm_s_zeroMask[numRows & 3] * 4]));
    for (int c = 0; c < numCols; c++)
    {
        hkVector4f* end = dst + numVecRows;
        if ((hkUlong(v) & 0xf) == 0)
        {
            const hkVector4f* src = reinterpret_cast<const hkVector4f*>(v);
            while (dst != end)
            {
                *dst++ = *src++;
            }
        }
        else
        {
            const hkReal* src = v;
            while (dst != end)
            {
                dst->m_quad = _mm_loadu_ps(src);
                dst++;
                src += 4;
            }
        }
        dst[-1].m_quad = _mm_and_ps(dst[-1].m_quad, mask);
        v += numRows;
    }
}
}   // namespace ns_hkMatrixfNm_setValues

// @f4 0x1418cab40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_float_hkContainerHeapAllocator_dtor_hkMatrixfNm {
// src: PC_PDB_2019 0x140060630 (twin 0x1418cab40)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_dtor_hkMatrixfNm

// @f4 0x1418cabb0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_unsigned_char_4_hkContainerHeapAllocator_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkInplaceArray_unsigned_char_4_hkContainerHeapAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_unsigned_char_4_hkContainerHeapAllocator_dtor

// @f4 0x1418cac10  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_float_32_hkContainerHeapAllocator_dtor_hkMatrixfNm {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() { releaseMemory(); }
    void releaseMemory() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    ~hkInplaceArray();
    T m_storage[N];
};

// src: PC_PDB_2019 0x1418cac10
template <>
hkInplaceArray<float*, 32, hkContainerHeapAllocator>::~hkInplaceArray() {
}
}   // namespace ns_hkInplaceArray_float_32_hkContainerHeapAllocator_dtor_hkMatrixfNm

// @f4 0x1418cad60  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_float_clearAndDeallocate_hkMatrixfNm {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_float_clearAndDeallocate_hkMatrixfNm(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_float_clearAndDeallocate_hkMatrixfNm

// @f4 0x1418cadc0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_float_reserve_hkMatrixfNm {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_float_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_float_reserve_hkMatrixfNm

// @f4 0x1418cae10  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_float_setSize_hkMatrixfNm {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418cae10
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_float_setSize_hkMatrixfNm

// @f4 0x1418cae80  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_float_hkContainerHeapAllocator_clearAndDeallocate_hkMatrixfNm {
// src: PC_PDB_2019 0x1418cae80
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(T* p, int numElem) { bufFree(p, numElem * int(sizeof(T))); }
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


namespace hkArrayUtil {
template <typename T>
inline void destruct(T* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}
}

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate() { this->_clearAndDeallocate(Allocator::get()); }
};

template void hkArray<float*, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_clearAndDeallocate_hkMatrixfNm

// @f4 0x1418cafa0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_float_hkContainerHeapAllocator_setSize_hkMatrixfNm {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418cafa0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_setSize_hkMatrixfNm
