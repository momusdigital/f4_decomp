// Functions of Havok/common/visualize/shape/hkDisplaySemiCircle in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkGeometry.h"

// @f4 0x141aa9fa0  Havok/common/visualize/shape/hkDisplaySemiCircle.cpp:26
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplaySemiCircle_ctor_hkVector4f {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern const hkVector4f g_vectorfConstants_31_m128_f32_0;

class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkDisplayGeometry() : m_geometry(0), m_type(5)
    {
        m_transform.getColumn(0) = g_vectorfConstants_29_m128_f32_0;
        m_transform.getColumn(1) = g_vectorfConstants_30_m128_f32_0;
        m_transform.getColumn(2) = g_vectorfConstants_31_m128_f32_0;
        m_transform.getTranslation().setZero();
    }
    virtual ~hkDisplayGeometry();

    hkGeometry* m_geometry;
    hkTransformf m_transform;
    int m_type;
};

class hkDisplaySemiCircle : public hkDisplayGeometry
{
public:
    hkDisplaySemiCircle(const hkVector4f& center, const hkVector4f& normal, const hkVector4f& startPerp,
                        float thetaMin, float thetaMax, float radius, int numSegments);
    virtual ~hkDisplaySemiCircle();

    hkVector4f m_normal;
    hkVector4f m_perp;
    hkVector4f m_center;
    float m_thetaMin;
    float m_thetaMax;
    float m_radius;
    int m_numSegments;
};

// src: PC_PDB_2019 0x141aa9fa0
hkDisplaySemiCircle::hkDisplaySemiCircle(const hkVector4f& center, const hkVector4f& normal,
                                         const hkVector4f& startPerp, float thetaMin, float thetaMax,
                                         float radius, int numSegments)
    : m_normal(normal), m_perp(startPerp), m_center(center), m_thetaMin(thetaMin), m_thetaMax(thetaMax),
      m_radius(radius), m_numSegments(numSegments)
{
}
}   // namespace ns_hkDisplaySemiCircle_ctor_hkVector4f
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aaa050  Havok/common/visualize/shape/hkDisplaySemiCircle.cpp:35
namespace ns_hkDisplaySemiCircle_ctor {
// src: PC_PDB_2019 0x141aaa050 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char hkDisplayGeometry_vftable[];
extern char hkDisplaySemiCircle_vftable[];

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;

class hkDisplaySemiCircle
{
public:
    hkDisplaySemiCircle();

    void* vtable00;
    uint32_t m_memSizeAndRefCount;   // 08
    uint8_t pad0C[0x4];
    uint64_t m_geometry;   // 10
    uint8_t pad18[0x8];
    __m128 unk20;   // 20
    __m128 unk30;   // 30
    __m128 unk40;   // 40
    __m128 unk50;   // 50
    uint32_t m_type;   // 60
    uint8_t pad64[0xc];
    struct { __m128 unk00; } m_normal;   // 70 hkVector4f
    struct { __m128 unk00; } m_perp;   // 80 hkVector4f
    struct { __m128 unk00; } m_center;   // 90 hkVector4f
    float m_thetaMin;   // A0
    float m_thetaMax;   // A4
    float m_radius;   // A8
    int m_numSegments;   // AC
};

hkDisplaySemiCircle::hkDisplaySemiCircle()
{
    m_memSizeAndRefCount = (uint32_t)0xffff0001;
    m_type = (uint32_t)0x5;
    m_geometry = 0;
    ((void**)this)[0] = hkDisplayGeometry_vftable;
    unk20 = g_vectorfConstants_29_m128_f32_0;
    unk30 = g_vectorfConstants_30_m128_f32_0;
    unk40 = g_vectorfConstants_31_m128_f32_0;
    unk50 = _mm_setzero_ps();
    m_normal.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = hkDisplaySemiCircle_vftable;
    m_thetaMin = 0.0f;
    m_thetaMax = 0.0f;
    m_radius = 0.0f;
    m_numSegments = 0;
    m_center.unk00 = _mm_setzero_ps();
    m_perp.unk00 = _mm_setzero_ps();
}
}   // namespace ns_hkDisplaySemiCircle_ctor

// @f4 0x141aaa3b0  Havok/common/visualize/shape/hkDisplaySemiCircle.cpp:127
namespace ns_hkDisplaySemiCircle_getNormal {
// src: PC_PDB_2019 0x141aaa3b0
//
// Returns the semi-circle's normal vector.


class hkDisplaySemiCircle {
public:
    unsigned char pad_0000[0x70];
    hkVector4f m_normal;   // +0x70

    hkVector4f getNormal() const;
};

hkVector4f hkDisplaySemiCircle::getNormal() const
{
    return m_normal;
}
}   // namespace ns_hkDisplaySemiCircle_getNormal

// @f4 0x141aaa3d0  Havok/common/visualize/shape/hkDisplaySemiCircle.cpp:158
// src: PDB 1.10.155 (names and layouts of this function and its classes)


class hkDisplaySemiCircle
{
    uint8_t unknown000[0x70];
    uint8_t unknown070[0x20];
    hkVector4f center;
    uint8_t unknown0a0[0x10];
public:
    hkVector4f getCenter();
};

hkVector4f hkDisplaySemiCircle::getCenter()
{
    return center;
}

// @f4 0x141aaa3f0  Havok/common/visualize/shape/hkDisplaySemiCircle.cpp:132
// A 16-byte vector, 16-byte aligned like the engine's SSE values.
struct Vec16
{
    __m128 Value;
};

// An object that keeps a vector in its tail.
class VecHolder
{
public:
    Vec16* hkDisplaySemiCircle_getPerp(Vec16* out);

private:
    unsigned char Header[0x80];     // 0x00
    Vec16 Value;                    // 0x80
};

// src: PC_PDB_2019 0x141aaa3f0
Vec16* VecHolder::hkDisplaySemiCircle_getPerp(Vec16* out)
{
    *out = Value;
    return out;
}

// @f4 0x141aaa410  Havok/common/visualize/shape/hkDisplaySemiCircle.cpp:137
namespace ns_hkDisplaySemiCircle_getThetaMin {
struct hkDisplaySemiCircle;

struct hkDisplaySemiCircle
{
    uint8_t pad0[0xa0];
    float m_thetaMin; // +0xa0
    float getThetaMin();
};


float hkDisplaySemiCircle::getThetaMin()
{
    return m_thetaMin;
}
}   // namespace ns_hkDisplaySemiCircle_getThetaMin

// @f4 0x141aaa420  Havok/common/visualize/shape/hkDisplaySemiCircle.cpp:142
namespace ns_hkDisplaySemiCircle_getThetaMax {
struct hkDisplaySemiCircle;

struct hkDisplaySemiCircle
{
    uint8_t pad0[0xa4];
    float m_thetaMax; // +0xa4
    float getThetaMax();
};


float hkDisplaySemiCircle::getThetaMax()
{
    return m_thetaMax;
}
}   // namespace ns_hkDisplaySemiCircle_getThetaMax

// @f4 0x141aaa430  Havok/common/visualize/shape/hkDisplaySemiCircle.cpp:147
namespace ns_hkDisplaySemiCircle_getRadius {
struct hkDisplaySemiCircle;

struct hkDisplaySemiCircle
{
    uint8_t pad0[0xa8];
    float m_radius; // +0xa8
    float getRadius();
};


float hkDisplaySemiCircle::getRadius()
{
    return m_radius;
}
}   // namespace ns_hkDisplaySemiCircle_getRadius

// @f4 0x141aaa440  Havok/common/visualize/shape/hkDisplaySemiCircle.cpp:152
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned int unka8;
    int value;
};
int hkDisplaySemiCircle_getNumSegments(const Record* record)
{
    return record->value;
}

// @f4 0x141aaa5d0  Havok/common/visualize/shape/hkDisplaySemiCircle.h:16
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDisplaySemiCircle_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141aaa620
namespace ns_hkDisplaySemiCircle_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayGeometry_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplaySemiCircle_scalar_deleting_dtor
