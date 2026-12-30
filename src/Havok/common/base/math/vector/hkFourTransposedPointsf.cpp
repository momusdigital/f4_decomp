// Functions of Havok/common/base/math/vector/hkFourTransposedPointsf in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include "havok_base.h"

// @f4 0x1418023f0  Havok/common/base/math/vector/hkFourTransposedPointsf.cpp:17
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkFourTransposedPointsf_setTransformedInverseDir {
// hkFourTransposedPointsf::setTransformedInverseDir  // src: PC_PDB_2019 0x1418023f0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/Vector/hkFourTransposedPointsf.h and .inl).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.h (the members this file uses); a private
// stand-in until include/ has the class
class hkFourTransposedPointsf
{
public:
    void setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v);
    __forceinline void _setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v);
    __forceinline void dot3(hkVector4fParameter a, hkVector4f& dotOut) const;

    hkVector4f m_vertices[3];
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.inl
// The dot3 of each of the four points with a.
inline void hkFourTransposedPointsf::dot3(hkVector4fParameter a, hkVector4f& dotOut) const
{
    hkVector4f ax; ax.setBroadcast<0>(a);
    hkVector4f ay; ay.setBroadcast<1>(a);
    hkVector4f az; az.setBroadcast<2>(a);

    ax.mul(m_vertices[0]);
    ay.mul(m_vertices[1]);
    az.mul(m_vertices[2]);

    dotOut.setAdd(ax, ay);
    dotOut.add(az);
}

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.inl
// Sets this = Transpose(m) * v.
inline void hkFourTransposedPointsf::_setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v)
{
    hkVector4f vDots0; v.dot3(m.getColumn<0>(), vDots0);
    hkVector4f vDots1; v.dot3(m.getColumn<1>(), vDots1);
    hkVector4f vDots2; v.dot3(m.getColumn<2>(), vDots2);

    m_vertices[0] = vDots0;
    m_vertices[1] = vDots1;
    m_vertices[2] = vDots2;
}

void hkFourTransposedPointsf::setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v)
{
    _setTransformedInverseDir(m, v);
}
}   // namespace ns_hkFourTransposedPointsf_setTransformedInverseDir
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418024d0  Havok/common/base/math/vector/hkFourTransposedPointsf.cpp:25
namespace ns_hkFourTransposedPointsf_setTransformedInversePos {
void hkFourTransposedPointsf_setTransformedInverseDir(void* object, void* origin, void* offset);

struct hkFourTransposedPointsf
{
    __declspec(align(16)) float components[4];
};

struct hkTransformf
{
    uint8_t unk000[0x30];
    __declspec(align(16)) float position[4];
};

void hkFourTransposedPointsf_setTransformedInversePos(hkFourTransposedPointsf* object, hkTransformf* m, const hkFourTransposedPointsf& v)
{
    __m128 origin = *(__m128*)m->position;
    __m128 a = _mm_shuffle_ps(origin, origin, 0);
    __m128 b = _mm_shuffle_ps(origin, origin, 0x55);
    __m128 c = _mm_shuffle_ps(origin, origin, 0xaa);

    __declspec(align(16)) float result[3][4];
    *(__m128*)result[0] = _mm_sub_ps(*(__m128*)v.components, a);
    *(__m128*)result[1] = _mm_sub_ps(*(__m128*)&v.components[4], b);
    *(__m128*)result[2] = _mm_sub_ps(*(__m128*)&v.components[8], c);

    hkFourTransposedPointsf_setTransformedInverseDir(object, m, result);
}
}   // namespace ns_hkFourTransposedPointsf_setTransformedInversePos

// @f4 0x141802600  Havok/common/base/math/vector/hkFourTransposedPointsf.cpp:41
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkFourTransposedPointsf_copyVertexData {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif


class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};

// src: PC_PDB_2019 0x141802600
void hkFourTransposedPointsf_copyVertexData(const hkVector4f* src, int numVerts, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& pointsOut)
{
    int vertexCount = numVerts;
    const int numTransposed = (vertexCount + 3) >> 2;
    const int numFull = numVerts >> 2;
    const int oldSize = pointsOut.getSize();
    pointsOut.expandBy(numTransposed);
    hkFourTransposedPointsf* __restrict out = pointsOut.begin() + oldSize;
    for (int i = 0; i < numFull; ++i)
    {
        hkVector4f v0 = src[0];
        hkVector4f v1 = src[1];
        hkVector4f v2 = src[2];
        hkVector4f v3 = src[3];
        _MM_TRANSPOSE4_PS(v0.m_quad, v1.m_quad, v2.m_quad, v3.m_quad);
        out[i].m_vertices[0] = v0;
        out[i].m_vertices[1] = v1;
        out[i].m_vertices[2] = v2;
        src += 4;
    }
    const int remainder = numVerts - numFull * 4;
    hkVector4f verts[4];
    if (remainder)
    {
        for (int i = 0; i < remainder; ++i)
            verts[i] = src[i];
        for (ptrdiff_t i = remainder; i < 4; ++i)
            verts[i] = src[remainder - 1];
        hkVector4f v0 = verts[0];
        hkVector4f v1 = verts[1];
        hkVector4f v2 = verts[2];
        hkVector4f v3 = verts[3];
        _MM_TRANSPOSE4_PS(v0.m_quad, v1.m_quad, v2.m_quad, v3.m_quad);
        out[numFull].m_vertices[0] = v0;
        out[numFull].m_vertices[1] = v1;
        out[numFull].m_vertices[2] = v2;
    }
}
}   // namespace ns_hkFourTransposedPointsf_copyVertexData
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418028e0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkFourTransposedPointsf_expandBy {




template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x1418028e0
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkFourTransposedPointsf
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

template hkFourTransposedPointsf* hkArrayBase<hkFourTransposedPointsf>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkFourTransposedPointsf_expandBy

// @f4 0x141802950  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkFourTransposedPointsf_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141802950
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkFourTransposedPointsf_reserve

// @f4 0x141802a60  Havok/common/base/math/vector/hkFourTransposedPointsf.inl:504
namespace ns_hkFourTransposedPointsf_setTransformedInverseDir_2 {
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3]; // Three coordinate vectors holding four points.
    void _setTransformedInverseDir(hkMatrix3f const&, hkFourTransposedPointsf const&);
};

// src: PC_PDB_2019 0x141802a60
void hkFourTransposedPointsf::_setTransformedInverseDir(hkMatrix3f const& m, hkFourTransposedPointsf const& v)
{
    hkVector4f xX, xY, xZ;
    xX.setMul(v.m_vertices[0], m.getColumn<0>().getComponent<0>());
    xY.setMul(v.m_vertices[1], m.getColumn<0>().getComponent<1>());
    xZ.setMul(v.m_vertices[2], m.getColumn<0>().getComponent<2>());

    hkVector4f yX, yY, yZ;
    yX.setMul(v.m_vertices[0], m.getColumn<1>().getComponent<0>());
    yY.setMul(v.m_vertices[1], m.getColumn<1>().getComponent<1>());
    yZ.setMul(v.m_vertices[2], m.getColumn<1>().getComponent<2>());

    hkVector4f zX, zY, zZ;
    zX.setMul(v.m_vertices[0], m.getColumn<2>().getComponent<0>());
    zY.setMul(v.m_vertices[1], m.getColumn<2>().getComponent<1>());
    zZ.setMul(v.m_vertices[2], m.getColumn<2>().getComponent<2>());

    xX.add(xY);
    m_vertices[0].setAdd(xX, xZ);
    yX.add(yY);
    m_vertices[1].setAdd(yX, yZ);
    zX.add(zY);
    m_vertices[2].setAdd(zX, zZ);
}
}   // namespace ns_hkFourTransposedPointsf_setTransformedInverseDir_2

// @f4 0x141802b30  Havok/common/base/math/vector/hkFourTransposedPointsf.inl:518
namespace ns_hkFourTransposedPointsf_setTransformedInversePos_2 {
void hkFourTransposedPointsf_setTransformedInverseDir(void* object, void* origin, void* offset);

struct hkFourTransposedPointsf
{
    __declspec(align(16)) float components[4];
};

struct Actor
{
    uint8_t unk000[0x30];
    __declspec(align(16)) float position[4];
};

void hkFourTransposedPointsf_setTransformedInversePos_2(hkFourTransposedPointsf* object, Actor* m, const hkFourTransposedPointsf& v)
{
    __m128 origin = *(__m128*)m->position;
    __m128 a = _mm_shuffle_ps(origin, origin, 0);
    __m128 b = _mm_shuffle_ps(origin, origin, 0x55);
    __m128 c = _mm_shuffle_ps(origin, origin, 0xaa);

    __declspec(align(16)) float tmp[3][4];
    *(__m128*)tmp[0] = _mm_sub_ps(*(__m128*)v.components, a);
    *(__m128*)tmp[1] = _mm_sub_ps(*(__m128*)&v.components[4], b);
    *(__m128*)tmp[2] = _mm_sub_ps(*(__m128*)&v.components[8], c);

    hkFourTransposedPointsf_setTransformedInverseDir(object, m, tmp);
}
}   // namespace ns_hkFourTransposedPointsf_setTransformedInversePos_2

// @f4 0x141802b80  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkFourTransposedPointsf_hkContainerHeapAllocator_expandBy {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkFourTransposedPointsf
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141802b80
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkFourTransposedPointsf* hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkFourTransposedPointsf_hkContainerHeapAllocator_expandBy

// @f4 0x141802c70  Havok/common/base/math/vector/hkFourTransposedPointsf.inl:13
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PC_PDB_2019 0x141802c70
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Common/Base/Math/Vector/hkFourTransposedPointsf.inl (set);
// HK_TRANSPOSE4f from Common/Base/Math/Types/Sse/hkSseMathTypes.h expands to _MM_TRANSPOSE4_PS.
// ref: Ghidra decompile of the Havok 2014 prebuilt hkcdInternal (release), used for logic only.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkFourTransposedPointsf
{
public:
    void set(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4fParameter vD);

public:
    hkVector4f m_vertices[3];
};

void hkFourTransposedPointsf::set(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4fParameter vD)
{
    hkVector4f v0 = vA;
    hkVector4f v1 = vB;
    hkVector4f v2 = vC;
    hkVector4f v3 = vD;

    _MM_TRANSPOSE4_PS(v0.m_quad, v1.m_quad, v2.m_quad, v3.m_quad);

    m_vertices[0] = v0;
    m_vertices[1] = v1;
    m_vertices[2] = v2;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
