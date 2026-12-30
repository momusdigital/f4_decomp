// Functions of Havok/common/base/math/vector/hkVectorNf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "havok_base.h"
#include "fields/hkVectorNf.h"

// @f4 0x1419b8b90  Havok/common/base/math/vector/hkVectorNf.cpp:435
namespace ns_hkVectorNf_setSub {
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


class hkVectorNf
{
public:
    void setSub(const hkVectorNf& a, const hkVectorNf& b);

protected:
    void _setSizeAndZeroLast(int size);

public:

    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Sets this to a - b (both of the same size), resizing to match.
// src: PC_PDB_2019 0x1419b8b90
void hkVectorNf::setSub(const hkVectorNf& a, const hkVectorNf& b)
{
    if (a.m_size != m_size)
    {
        _setSizeAndZeroLast(a.m_size);
    }
    hkVector4f* dst = m_elements;
    const hkVector4f* srcA = a.m_elements;
    const hkVector4f* srcB = b.m_elements;
    const hkVector4f* end = m_elements + ((m_size + 3) >> 2);
    for (; dst < end; dst++, srcA++, srcB++)
    {
        dst->setSub(*srcA, *srcB);
    }
}
}   // namespace ns_hkVectorNf_setSub

// @f4 0x1419b8c20  Havok/common/base/math/vector/hkVectorNf.cpp:452
namespace ns_hkVectorNf_setAdd {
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


class hkVectorNf
{
public:
    void setAdd(const hkVectorNf& a, const hkVectorNf& b);

protected:
    void _setSizeAndZeroLast(int size);

public:

    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Sets this to a + b (both of the same size), resizing to match.
// src: PC_PDB_2019 0x1419b8c20
void hkVectorNf::setAdd(const hkVectorNf& a, const hkVectorNf& b)
{
    if (a.m_size != m_size)
    {
        _setSizeAndZeroLast(a.m_size);
    }
    hkVector4f* dst = m_elements;
    const hkVector4f* srcA = a.m_elements;
    const hkVector4f* srcB = b.m_elements;
    const hkVector4f* end = m_elements + ((m_size + 3) >> 2);
    for (; dst < end; dst++, srcA++, srcB++)
    {
        dst->setAdd(*srcA, *srcB);
    }
}
}   // namespace ns_hkVectorNf_setAdd

// @f4 0x1419b8d00  Havok/common/base/math/vector/hkVectorNf.cpp:421
namespace ns_hkVectorNf_sub {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    float components[4];
};

struct hkVectorNf
{
    hkVector4f* values;
    int32_t count;

    void sub(const hkVectorNf& other);
};

void hkVectorNf::sub(const hkVectorNf& a)
{
    hkVector4f* current = values;
    const hkVector4f* source = a.values;
    int32_t total = count + 3;
    hkVector4f* end = current + ((int64_t)total >> 2);
    while (current < end)
    {
        __m128 value = _mm_load_ps(current->components);
        value = _mm_sub_ps(value, _mm_load_ps(source->components));
        _mm_store_ps(current->components, value);
        ++current;
        ++source;
    }
}
}   // namespace ns_hkVectorNf_sub

// @f4 0x1419b8d50  Havok/common/base/math/vector/hkVectorNf.cpp:480
namespace ns_hkVectorNf_setMul {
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


class hkVectorNf
{
public:
    void setMul(const hkSimdFloat32& s, const hkVectorNf& v);

protected:
    void _setSizeAndZeroLast(int size);

public:

    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Sets this to v scaled by s, resizing to match.
// src: PC_PDB_2019 0x1419b8d50
void hkVectorNf::setMul(const hkSimdFloat32& s, const hkVectorNf& v)
{
    if (v.m_size != m_size)
    {
        _setSizeAndZeroLast(v.m_size);
    }
    hkVector4f* dst = m_elements;
    const hkVector4f* end = m_elements + ((m_size + 3) >> 2);
    const hkVector4f* src = v.m_elements;
    for (; dst < end; dst++, src++)
    {
        dst->setMul(*src, s);
    }
}
}   // namespace ns_hkVectorNf_setMul

// @f4 0x1419b8dd0  Havok/common/base/math/vector/hkVectorNf.cpp:469
// addr: 0x1419b8dd0
// src: reasoned name

struct Struct
{
    float* data;
    uint32_t count;
};

void hkVectorNf_mul(Struct* array, const float* factors)
{
    float* begin = array->data;
    float* end = begin + ((int64_t)(int32_t)(array->count + 3) >> 2) * 4;
    for (float* p = begin; p < end; p += 4)
    {
        _mm_store_ps(p, _mm_mul_ps(_mm_load_ps(p), _mm_load_ps(factors)));
    }
}

// @f4 0x1419b8e10  Havok/common/base/math/vector/hkVectorNf.cpp:254
namespace ns_hkVectorNf_dot {


class hkVectorNf
{
public:
    hkSimdFloat32 dot(const hkVectorNf& rhs) const;

    hkVector4f* m_elements;     // 0x00
    int m_size;                 // 0x08
    int m_flags;                // 0x0c
};

// src: PC_PDB_2019 0x1419b8e10
hkSimdFloat32 hkVectorNf::dot(const hkVectorNf& rhs) const
{
    const hkVector4f* a = m_elements;
    const hkVector4f* b = rhs.m_elements;
    const int numVec = (m_size + 3) >> 2;
    __m128 sum = _mm_mul_ps(b[0].m_quad, a[0].m_quad);
    for (int i = 1; i < numVec; i++)
    {
        sum = _mm_add_ps(sum, _mm_mul_ps(b[i].m_quad, a[i].m_quad));
    }
    __m128 t = _mm_add_ps(_mm_shuffle_ps(sum, sum, 0x4e), sum);
    hkSimdFloat32 r;
    r.m_real = _mm_add_ps(_mm_shuffle_ps(t, t, 0xb1), t);
    return r;
}
}   // namespace ns_hkVectorNf_dot

// @f4 0x1419b8e80  Havok/common/base/math/vector/hkVectorNf.cpp:287
namespace ns_hkVectorNf_equals {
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


class hkVectorNf
{
public:
    hkBool equals(const hkVectorNf& v, hkReal epsilon) const;

    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// True when v has the same (non-zero) size and every element lies within epsilon of this one.
// src: PC_PDB_2019 0x1419b8e80
hkBool hkVectorNf::equals(const hkVectorNf& rhs, hkReal epsilon) const
{
    if (m_size <= 0 || m_size != rhs.m_size)
    {
        return false;
    }
    const int numVecs = (m_size + 3) >> 2;
    const hkVector4f* a = m_elements;
    const hkVector4f* b = rhs.m_elements;
    __m128 eps = _mm_load_ss(&epsilon);
    eps = _mm_shuffle_ps(eps, eps, 0);
    for (int i = 0; i < numVecs; i++)
    {
        __m128 diff = _mm_sub_ps(a[i].m_quad, b[i].m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if (_mm_movemask_ps(_mm_cmple_ps(diff, eps)) != 0xf)
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkVectorNf_equals

// @f4 0x1419b8f00  Havok/common/base/math/vector/hkVectorNf.cpp:311
namespace ns_hkVectorNf_equalsStrided {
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


class hkVectorNf
{
public:
    hkBool equalsStrided(const hkReal* ele, int size, int stride, hkReal epsilon) const;

    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// True when the vector has size elements and each lies within epsilon of the matching strided input value.
// src: PC_PDB_2019 0x1419b8f00
hkBool hkVectorNf::equalsStrided(const hkReal* ele, int size, int stride, hkReal epsilon) const
{
    if (size != m_size)
    {
        return false;
    }
    const hkReal* v = reinterpret_cast<const hkReal*>(m_elements);
    for (int i = 0; i < size; i++)
    {
        if (hkMath::fabs(v[i] - *ele) > epsilon)
        {
            return false;
        }
        ele += stride;
    }
    return true;
}
}   // namespace ns_hkVectorNf_equalsStrided

// @f4 0x1419b8f70  Havok/common/base/math/vector/hkVectorNf.cpp:228
struct Vector4Array
{
    __m128* data;
    int32_t count;
};

__m128* hkVectorNf_lengthSquared(Vector4Array* array, __m128* out)
{
    __m128* begin = array->data;
    __m128* end = begin + ((array->count + 3) >> 2);

    __m128 sum = _mm_mul_ps(*begin, *begin);
    ++begin;

    while (begin != end)
    {
        __m128 v = *begin;
        ++begin;
        sum = _mm_add_ps(sum, _mm_mul_ps(v, v));
    }

    __m128 half = _mm_shuffle_ps(sum, sum, 0x4e);
    half = _mm_add_ps(half, sum);
    __m128 quarter = _mm_shuffle_ps(half, half, 0xb1);
    quarter = _mm_add_ps(quarter, half);

    *out = quarter;
    return out;
}

// @f4 0x1419b9160  Havok/common/base/math/vector/hkVectorNf.cpp:56
namespace ns_hkVectorNf_set {
struct hkVectorNf;

class hkVector4f;
struct hkVectorNf
{
    hkVector4f* m_elements; // +0x0
    void set(void* apArg2, int apArg3);
};

void hkVectorNf_setValues(void*, void*, int);
void hkVectorNf_setSize(void*, int, int);

void hkVectorNf::set(void* v, int size)
{
    hkVectorNf_setSize(this, size, size);
    if (size > 0)
    {
        hkVectorNf_setValues(m_elements, v, size);
    }
}
}   // namespace ns_hkVectorNf_set

// @f4 0x1419b91b0  Havok/common/base/math/vector/hkVectorNf.cpp:107
namespace ns_hkVectorNf_setSizeAndZero {
void hkVectorNf_setZero(void*);
void hkVectorNf_setSize(void*);

void hkVectorNf_setSizeAndZero(void* apArg1)
{
    hkVectorNf_setSize(apArg1);
    hkVectorNf_setZero(apArg1);
}
}   // namespace ns_hkVectorNf_setSizeAndZero

// @f4 0x1419b91e0  Havok/common/base/math/vector/hkVectorNf.cpp:113
namespace ns_hkVectorNf_setZero {
struct hkVectorNf
{
    uint8_t* m_elements;
    uint32_t m_size;
    void setZero();
};

void hkVectorNf::setZero()
{
    uint8_t* begin = m_elements;
    int count = m_size + 3;
    uint8_t* end = begin + ((int64_t)count >> 2) * 16;
    if (begin != end)
    {
        __m128 zero = _mm_setzero_ps();
        do
        {
            _mm_store_ps((float*)begin, zero);
            begin += 16;
        } while (begin != end);
    }
}
}   // namespace ns_hkVectorNf_setZero

// @f4 0x1419b9220  Havok/common/base/math/vector/hkVectorNf.cpp:127
namespace ns_hkVectorNf_negate {
class hkVectorNf {
public:
    void negate();
    hkVector4f* m_elements;   // 00
    int m_size;               // 08
    int m_flags;              // 0c
};

// src: PC_PDB_2019 0x1419b9220
void hkVectorNf::negate() {
    hkVector4f* v = m_elements;
    hkVector4f* end = v + ((m_size + 3) >> 2);
    if (v != end) {
        const __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
        for (; v != end; v++)
            v->m_quad = _mm_xor_ps(v->m_quad, signMask);
    }
}
}   // namespace ns_hkVectorNf_negate

// @f4 0x1419b9360  Havok/common/base/math/vector/hkVectorNf.cpp:23
namespace ns_hkVectorNf_ctor_int {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkVectorNf {
public:
    enum { IS_ALLOCATED = 0x80000000 };
    hkVectorNf(int size);
    hkVector4f* m_elements;   // 00
    int m_size;               // 08
    int m_flags;              // 0c
};

// src: PC_PDB_2019 0x1419b9360
hkVectorNf::hkVectorNf(int size) : m_size(size), m_flags(0) {
    if (size > 0) {
        const int numVecs = (size + 3) >> 2;
        m_elements = static_cast<hkVector4f*>(hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), numVecs * static_cast<int>(sizeof(hkVector4f)), 16));
        m_elements[numVecs - 1].setZero();
        m_flags = IS_ALLOCATED;
    }
}
}   // namespace ns_hkVectorNf_ctor_int

// @f4 0x1419b9460  Havok/common/base/math/vector/hkVectorNf.cpp:191
namespace ns_hkVectorNf_ctor {

class hkVectorNf {
public:
    hkVector4f* m_elements;
    int m_size;
    int m_flags;

    hkVectorNf(hkVectorNf const& rhs);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

void* hkMemoryRouter_alignedAlloc(void* allocator, int size, int alignment);

// src: PC_PDB_2019 0x1419b9460
hkVectorNf::hkVectorNf(hkVectorNf const& rhs)
{
    int size = rhs.m_size;
    m_flags = 0;
    m_size = size;

    int count = rhs.m_size;
    if (count == 0)
        return;

    int chunks = (count + 3) >> 2;

    void* tls = reinterpret_cast<void* (*)(uint32_t)>(imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    void* allocator = *reinterpret_cast<void**>(static_cast<uint8_t*>(tls) + 0x58);
    hkVector4f* buffer = reinterpret_cast<hkVector4f*>(hkMemoryRouter_alignedAlloc(allocator, chunks << 4, 0x10));

    m_elements = buffer;

    __m128* src = reinterpret_cast<__m128*>(rhs.m_elements);
    __m128* dst = reinterpret_cast<__m128*>(buffer);
    __m128* end = dst + chunks;

    while (dst != end) {
        __m128 v = *src;
        __m128* cur = dst;
        ++dst;
        *cur = v;
        ++src;
    }

    m_flags = 0x80000000;
}
}   // namespace ns_hkVectorNf_ctor

// @f4 0x1419b9510  Havok/common/base/math/vector/hkVectorNf.cpp:213
namespace ns_hkVectorNf_operator_assign {
struct DestArray {
    __m128* data;
};

struct SourceArray {
    __m128* data;
    int count;
};

void hkVectorNf_setSize(DestArray* dest, int count);

void hkVectorNf_operator_assign(DestArray* dest, SourceArray* rhs)
{
    hkVectorNf_setSize(dest, rhs->count);

    __m128* out = dest->data;
    int count = rhs->count;
    __m128* in = rhs->data;
    __m128* end = out + ((int64_t)(count + 3) >> 2);

    while (out != end)
    {
        __m128 value = *in;
        __m128* current = out;
        ++out;
        *current = value;
        ++in;
    }
}
}   // namespace ns_hkVectorNf_operator_assign

// @f4 0x1419b9580  Havok/common/base/math/vector/hkVectorNf.cpp:361
namespace ns_hkVectorNf_alias {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkVectorNf_alias(uint64_t *self,uint64_t vecs,int size)
{
  uint64_t value1;
  int64_t value2;

  if ((*(uint32_t *)&((fields::hkVectorNf *)self)->m_flags & 0x80000000) != 0) {
    value1 = *self;
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  }
  *self = vecs;
  *(uint32_t *)(self + 1) = size;
  *(uint32_t *)&((fields::hkVectorNf *)self)->m_flags = 0;
  return;
}
}   // namespace ns_hkVectorNf_alias

// @f4 0x1419b95f0  Havok/common/base/math/vector/hkVectorNf.cpp:383
namespace ns_hkVectorNf_unalias {
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern "C" void* hkMemoryRouter_alignedAlloc(void* allocator, int bytes, int alignment);

struct TLSData
{
    char gap[0x58];
    void* allocator;
};

struct hkVectorNf
{
    __m128* m_elements;
    int m_size;
    int m_flags;
    void unalias();
};

// src: PC_PDB_2019 0x1419b95f0
void hkVectorNf::unalias()
{
    if (m_flags & 0x80000000)
        return;
    int count = m_size;
    if (count <= 0)
        return;
    int vectors = (count + 3) >> 2;
    __m128* oldElements = m_elements;
    TLSData* tls = (TLSData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    __m128* fresh = (__m128*)hkMemoryRouter_alignedAlloc(tls->allocator, vectors << 4, 0x10);
    for (int i = 0; i < vectors; ++i)
        fresh[i] = oldElements[i];
    m_flags |= 0x80000000;
    m_elements = fresh;
}
}   // namespace ns_hkVectorNf_unalias

// @f4 0x1419b9690  Havok/common/base/math/vector/hkVectorNf.cpp:518
namespace ns_hkVectorNf_calcUnitAxes {
// src: PC_PDB_2019 0x1419b9690 (declaration types; members are read and written at byte offsets)

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) uint64_t __stdcall TlsGetValue(uint32_t);
uint64_t hkVectorNf_dot(uint8_t*, uint8_t*, uint64_t);
void hkMemoryRouter_alignedFree(uint8_t*, uint8_t*);
void hkVectorNf_setSub(uint8_t*, uint8_t*, uint8_t*);
void hkVectorNf_sub(uint8_t*, uint8_t*);
void hkVectorNf_setMul(uint8_t*, uint8_t*, uint8_t*);
void hkVectorNf_normalize(uint8_t*, uint8_t*);

void hkVectorNf_calcUnitAxes(uint8_t* a, uint8_t* b, uint8_t* c, uint8_t* e1, uint8_t* e2)
{
    uint64_t t[2];
    uint64_t l18[2];
    uint64_t dot;
    uint32_t t1;
    uint64_t r2;
    hkVectorNf_setSub(e1, b, a);
    hkVectorNf_normalize(e1, ((uint8_t*)t));
    hkVectorNf_setSub(e2, c, a);
    *(uint64_t*)(t) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)t + 0x8) = (uint64_t)0;
    dot = hkVectorNf_dot(e1, ((uint8_t*)l18), (uint64_t)e2);
    hkVectorNf_setMul(((uint8_t*)t), (uint8_t*)dot, e1);
    hkVectorNf_sub(e2, ((uint8_t*)t));
    hkVectorNf_normalize(e2, ((uint8_t*)l18));
    if (((*(uint32_t*)((uint8_t*)t + 0xc) & 0x80000000u) != 0)) {
        t1 = hkMemoryRouter_s_memoryRouter;
        r2 = TlsGetValue(t1);
        hkMemoryRouter_alignedFree((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x58), (uint8_t*)*(uint64_t*)(t));
    }
}
}   // namespace ns_hkVectorNf_calcUnitAxes

// @f4 0x1419b9760  Havok/common/base/math/vector/hkVectorNf.cpp:535
namespace ns_hkVectorNf_calcPlaneDistanceSquared {
// src: PC_PDB_2019 0x1419b9760 (Havok/Common/Base/Math/Vector/hkVectorNf.cpp)
// hkVectorNf::calcPlaneDistanceSquared: squared distance of p from the plane through planePoint spanned by the
// orthonormal e1, e2 (|u|^2 - (u.e1)^2 - (u.e2)^2 with u = p - planePoint).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)


// src: PC_PDB_2019 (hkVectorNf)
class hkVectorNf
{
public:
    enum
    {
        IS_ALLOCATED = 0x80000000
    };

    hkVectorNf() : m_elements(0), m_size(0), m_flags(0) {}
    ~hkVectorNf()
    {
        if (m_flags & IS_ALLOCATED)
            hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), m_elements);
    }

    void setSub(const hkVectorNf& a, const hkVectorNf& b);
    hkSimdFloat32 dot(const hkVectorNf& v) const;
    hkSimdFloat32 lengthSquared() const;

    static hkSimdFloat32 calcPlaneDistanceSquared(const hkVectorNf& p, hkVectorNf& e1, hkVectorNf& e2,
                                                  const hkVectorNf& planePoint) throw();

    hkVector4f* m_elements;
    int m_size;
    int m_flags;
};

hkSimdFloat32 hkVectorNf::calcPlaneDistanceSquared(const hkVectorNf& p, hkVectorNf& e1, hkVectorNf& e2,
                                                   const hkVectorNf& planePoint) throw()
{
    hkVectorNf u;
    u.setSub(p, planePoint);

    hkSimdFloat32 t0 = u.dot(e1);
    hkSimdFloat32 t1 = u.dot(e2);

    hkSimdFloat32 distanceSquared;
    distanceSquared.setSubMul(u.lengthSquared(), t0, t0);
    distanceSquared.setSubMul(distanceSquared, t1, t1);
    return distanceSquared;
}
}   // namespace ns_hkVectorNf_calcPlaneDistanceSquared

// @f4 0x1419b9830  Havok/common/base/math/vector/hkVectorNf.cpp:65
namespace ns_hkVectorNf_setValues {

extern const int hkVectorNf_s_zeroMask[];     // table of mask indices by (size & 3)
extern const unsigned int hkVector4fComparison_maskToComparison_hkVectorNf[];     // table of 4-float masks

class hkVectorNf
{
public:
    static void _setValues(hkVector4f* dst, const float* v, int size);
};

// src: PC_PDB_2019 0x1419b9830
void hkVectorNf::_setValues(hkVector4f* dst, const float* v, int size)
{
    int numVecs = (size + 3) >> 2;
    hkVector4f* end = dst + numVecs;
    if (((uintptr_t)v & 0xf) == 0)
    {
        for (hkVector4f* p = dst; p != end; ++p, v += 4)
            p->m_quad = _mm_load_ps(v);
    }
    else
    {
        for (hkVector4f* p = dst; p != end; ++p, v += 4)
            p->m_quad = _mm_loadu_ps(v);
    }
    const __m128 mask = *(const __m128*)&hkVector4fComparison_maskToComparison_hkVectorNf[hkVectorNf_s_zeroMask[size & 3] << 2];
    end[-1].m_quad = _mm_and_ps(mask, end[-1].m_quad);
}
}   // namespace ns_hkVectorNf_setValues

// @f4 0x1419b98c0  Havok/common/base/math/vector/hkVectorNf.cpp:141
namespace ns_hkVectorNf_setSize {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkMemoryRouter_alignedAlloc(uint64_t, uint32_t, uint64_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkVectorNf_setSize(uint64_t *self,int size)
{
  int value1;
  int64_t value2;
  uint64_t value3;
  int value4;

  value4 = (size + 3) >> 2;
  value1 = (*(int *)(self + 1) + 3) >> 2;
  if (value1 == value4) {
finish:
    *(int *)(self + 1) = size;
    return;
  }
  if ((*(uint32_t *)&((fields::hkVectorNf *)self)->m_flags & 0x80000000) == 0) {
    if (value4 <= value1) goto finish;
  }
  else {
    if (value1 != 0) {
      value3 = *self;
      value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
      hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value3));
      *(uint32_t *)&((fields::hkVectorNf *)self)->m_flags = 0;
    }
    if (value4 == 0) goto done;
  }
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value3 = hkMemoryRouter_alignedAlloc((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint32_t)(value4 << 4), (uint64_t)(0x10));
  *(uint32_t *)&((fields::hkVectorNf *)self)->m_flags = 0x80000000;
  *self = value3;
done:
  *(int *)(self + 1) = size;
  return;
}
}   // namespace ns_hkVectorNf_setSize

// @f4 0x1419b9980  Havok/common/base/math/vector/hkVectorNf.cpp:94
namespace ns_hkVectorNf_setSizeAndZeroLast {
// Lane-mask bits that keep the first n lanes, indexed by n (0..3).
extern const int hkVectorNf_s_zeroMask[4];
// The 16 lane masks (four 32-bit words each), indexed by their bit pattern.
extern const unsigned int hkVector4fComparison_maskToComparison_hkVectorNf[64];


class hkVectorNf
{
protected:
    void _setSize(int size);

    void _setSizeAndZeroLast(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Resizes to size elements and clears the unused lanes of the last vector.
// src: PC_PDB_2019 0x1419b9980
void hkVectorNf::_setSizeAndZeroLast(int size)
{
    _setSize(size);
    if (size & 3)
    {
        hkVector4f& last = m_elements[((m_size + 3) >> 2) - 1];
        last.m_quad = _mm_and_ps(_mm_load_ps(reinterpret_cast<const float*>(&hkVector4fComparison_maskToComparison_hkVectorNf[hkVectorNf_s_zeroMask[size & 3] * 4])), last.m_quad);
    }
}
}   // namespace ns_hkVectorNf_setSizeAndZeroLast

// @f4 0x1419b9a00  Havok/common/base/math/vector/hkVectorNf.inl:10
namespace ns_hkVectorNf_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkVectorNf_dtor(uint64_t *self)
{
  uint64_t value1;
  int64_t value2;

  if ((*(uint32_t *)&((fields::hkVectorNf *)self)->m_flags & 0x80000000) == 0) {
    return;
  }
  value1 = *self;
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkVectorNf_dtor
