// Functions of Havok/common/visualize/shape/hkDisplayCone in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkGeometry.h"

// @f4 0x141aa9820  Havok/common/visualize/shape/hkDisplayCone.cpp:21
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplayCone_ctor_float {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometry;

enum hkDisplayGeometryType
{
    HK_DISPLAY_SPHERE,
    HK_DISPLAY_BOX,
    HK_DISPLAY_CAPSULE,
    HK_DISPLAY_CYLINDER,
    HK_DISPLAY_CONE
};

class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkDisplayGeometry(hkDisplayGeometryType type) : m_type(type), m_geometry(0)
    {
        m_transform.setIdentity();
    }
    virtual ~hkDisplayGeometry();

protected:
    hkGeometry* m_geometry;             // 0x10
    hkTransformf m_transform;           // 0x20
    hkDisplayGeometryType m_type;       // 0x60
};

class hkDisplayCone : public hkDisplayGeometry
{
public:
    hkDisplayCone(hkReal coneAngle, hkReal coneHeight, int numSegments, const hkVector4f& coneAxis, const hkVector4f& startPos);
    virtual ~hkDisplayCone();

protected:
    hkVector4f m_startPos;              // 0x70
    hkVector4f m_coneAxis;              // 0x80
    int m_numSegments;                  // 0x90
    hkReal m_coneAngle;                 // 0x94
    hkReal m_coneHeight;                // 0x98
};

// src: PC_PDB_2019 0x141aa9820
hkDisplayCone::hkDisplayCone(hkReal coneAngle, hkReal coneHeight, int numSegments, const hkVector4f& coneAxis, const hkVector4f& startPos)
    : hkDisplayGeometry(HK_DISPLAY_CONE),
      m_startPos(startPos),
      m_coneAxis(coneAxis),
      m_numSegments(numSegments),
      m_coneAngle(coneAngle),
      m_coneHeight(coneHeight)
{
}
}   // namespace ns_hkDisplayCone_ctor_float
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aa98c0  Havok/common/visualize/shape/hkDisplayCone.cpp:30
namespace ns_hkDisplayCone_ctor {
// src: PC_PDB_2019 0x141aa98c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char hkDisplayGeometry_vftable[];
extern char hkDisplayCone_vftable[];

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;

class hkDisplayCone
{
public:
    hkDisplayCone();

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
    struct { __m128 unk00; } m_startPos;   // 70 hkVector4f
    struct { __m128 unk00; } m_coneAxis;   // 80 hkVector4f
    int m_numSegments;   // 90
    float m_coneAngle;   // 94
    float m_coneHeight;   // 98
};

hkDisplayCone::hkDisplayCone()
{
    m_memSizeAndRefCount = (uint32_t)0xffff0001;
    m_type = (uint32_t)0x4;
    m_geometry = 0;
    ((void**)this)[0] = hkDisplayGeometry_vftable;
    unk20 = g_vectorfConstants_29_m128_f32_0;
    unk30 = g_vectorfConstants_30_m128_f32_0;
    unk40 = g_vectorfConstants_31_m128_f32_0;
    unk50 = _mm_setzero_ps();
    m_startPos.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = hkDisplayCone_vftable;
    m_numSegments = 0;
    m_coneAngle = 0.0f;
    m_coneHeight = 0.0f;
    m_coneAxis.unk00 = _mm_setzero_ps();
}
}   // namespace ns_hkDisplayCone_ctor

// @f4 0x141aa9940  Havok/common/visualize/shape/hkDisplayCone.cpp:42
namespace ns_hkDisplayCone_setParameters {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 components;
};

struct hkDisplayCone
{
    uint8_t unknown000[0x70];
    hkVector4f unknown070;
    hkVector4f unknown080;
    int32_t m_numSegments;
    float m_coneAngle;
    float m_coneHeight;
    void setParameters(float first, float second, int value, const hkVector4f& firstVector, const hkVector4f& secondVector);
};

void hkDisplayCone::setParameters(float coneAngle, float coneHeight, int numSegments,
                   const hkVector4f& coneAxis, const hkVector4f& startPos)
{
    m_coneAngle = coneAngle;
    unknown070.components = startPos.components;
    unknown080.components = coneAxis.components;
    m_coneHeight = coneHeight;
    m_numSegments = numSegments;
}
}   // namespace ns_hkDisplayCone_setParameters

// @f4 0x141aa9980  Havok/common/visualize/shape/hkDisplayCone.cpp:84
namespace ns_hkDisplayCone_buildGeometry {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkGeometry() {}
    virtual ~hkGeometry() {}

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

struct hkDisplayGeometry : public hkReferencedObject {
    hkGeometry* m_geometry;
    char pad_18[0x58];
};

class hkDisplayCone : public hkDisplayGeometry {
public:
    hkVector4f m_position;
    char pad_80[0x10];
    int m_numSegments;

protected:
    void generateConeVertices(hkArray<hkVector4f, hkContainerHeapAllocator>& verts);

public:
    void buildGeometry();
};

void hkDisplayCone::buildGeometry() {
    m_geometry = new hkGeometry();
    generateConeVertices(m_geometry->m_vertices);
    m_geometry->m_vertices.pushBack(m_position);
    m_geometry->m_triangles.setSize(m_numSegments);

    int i = 0;
    for (; i < m_numSegments - 1; ++i) {
        hkGeometry::Triangle& t = m_geometry->m_triangles[i];
        t.m_a = m_numSegments;
        t.m_b = i + 1;
        t.m_c = i;
        t.m_material = -1;
    }

    hkGeometry::Triangle& last = m_geometry->m_triangles[i];
    last.m_a = m_numSegments;
    last.m_b = 0;
    last.m_c = i;
    last.m_material = -1;
}
}   // namespace ns_hkDisplayCone_buildGeometry

// @f4 0x141aa9c80  Havok/common/visualize/shape/hkDisplayCone.cpp:126
namespace ns_hkDisplayCone_getPosition {
// src: PC_PDB_2019 0x141aa9c80
// hkDisplayCone::getPosition
// Returns the start position of the display cone as a four-float vector.


class hkDisplayCone
{
public:
    hkVector4f getPosition();

private:
    // The hkDisplayGeometry part of the object precedes the cone fields; this accessor
    // reads only the start position.
    unsigned char m_inheritedState[0x70];
    hkVector4f m_startPos;   // 0x70
};

hkVector4f hkDisplayCone::getPosition()
{
    return m_startPos;
}
}   // namespace ns_hkDisplayCone_getPosition

// @f4 0x141aa9ca0  Havok/common/visualize/shape/hkDisplayCone.cpp:132
// src: PC_PDB_2019 0x141aa9ca0
//
// hkDisplayCone::getAxis: hands back the cone's axis vector. The display
// geometry the cone is built on is not modelled here, so the vector is read at
// the offset the layout gives it.


class hkDisplayCone
{
public:
	hkVector4f getAxis();
};

hkVector4f hkDisplayCone::getAxis()
{
	return *(const hkVector4f*)(this + 0x80);
}

// @f4 0x141aa9cc0  Havok/common/visualize/shape/hkDisplayCone.cpp:137
namespace ns_hkDisplayCone_getHeight {
struct hkDisplayCone;

struct hkDisplayCone
{
    uint8_t pad0[0x98];
    float m_coneHeight; // +0x98
    float getHeight();
};


float hkDisplayCone::getHeight()
{
    return m_coneHeight;
}
}   // namespace ns_hkDisplayCone_getHeight

// @f4 0x141aa9cd0  Havok/common/visualize/shape/hkDisplayCone.cpp:142
namespace ns_hkDisplayCone_getAngle {
struct hkDisplayCone;

struct hkDisplayCone
{
    uint8_t pad0[0x94];
    float m_coneAngle; // +0x94
    float getAngle();
};


float hkDisplayCone::getAngle()
{
    return m_coneAngle;
}
}   // namespace ns_hkDisplayCone_getAngle

// @f4 0x141aa9ce0  Havok/common/visualize/shape/hkDisplayCone.cpp:147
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
    int value;
};
int hkDisplayCone_getNumSegments(const Record* record)
{
    return record->value;
}

// @f4 0x141aa9cf0  Havok/common/visualize/shape/hkDisplayCone.cpp:52
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplayCone_generateConeVertices {
// src: rebuilt from the listing and PDB layouts (Havok 2014 hkDisplayCone.h:50 declaration; body not in the SDK)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkDisplayCone::generateConeVertices (0x141aa9cf0, 490 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?generateConeVertices@hkDisplayCone@@IEAAXAEAV?$hkArray@VhkVector4f@@UhkContainerHeapAllocator@@@@@Z
// signature:  protected: void __cdecl hkDisplayCone::generateConeVertices(class hkArray<class hkVector4f,struct hkContainerHeapAllocator> &)
// params:     hkArray<hkVector4f,hkContainerHeapAllocator> & conePoints
// locals:     rotationFromNormal, rotationAboutAxis, offsetDirection, perpVector  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1414d7140 hkArrayUtil::_reserve
// callee:     0x14169a0a0 hkQuaternionf::setAxisAngle
// callee:     0x1416541e0 hkVector4f::setRotatedDir
//   note:     hkArrayUtil::_reserve is a member of the shared hkArrayUtil: public: static struct hkResult __cdecl hkArrayUtil::_reserve(class hkMemoryAllocator &,void *,int,int)
//   note:     hkQuaternionf::setAxisAngle is a member of the shared hkQuaternionf: public: void __cdecl hkQuaternionf::setAxisAngle(class hkVector4f const &,float)
//   note:     hkVector4f::setRotatedDir is a member of the shared hkVector4f: public: void __cdecl hkVector4f::setRotatedDir(class hkQuaternionf const &,class hkVector4f const &)
// lines:      24 statement groups from the dev PDB line table (1.10.155 rva 0x1aa9ce0, relocations only)
//   +0x00..+0x17 hkdisplaycone.cpp:52  6 ins
//   +0x18..+0x2a hkdisplaycone.cpp:58  4 ins
//   +0x2b..+0x30 hkdisplaycone.cpp:52  2 ins
//   +0x31..+0x5e hkdisplaycone.cpp:58  12 ins  calls ?_reserve@hkArrayUtil@@SA?AUhkResult@@AEAVhkMemoryAllocator@
//   +0x5f..+0x6f hkdisplaycone.cpp:62  3 ins
//   +0x70..+0x79 hkdisplaycone.cpp:65  2 ins
//   +0x7a..+0xd7 hkdisplaycone.cpp:62  27 ins
//   +0xd8..+0x11f hkdisplaycone.cpp:63  20 ins
//   +0x120..+0x127 hkdisplaycone.cpp:65  1 ins
//   +0x128..+0x132 hkdisplaycone.cpp:63  3 ins
//   +0x133..+0x13f hkdisplaycone.cpp:65  2 ins  calls ?setAxisAngle@hkQuaternionf@@QEAAXAEBVhkVector4f@@M@Z
//   +0x140..+0x15f hkdisplaycone.cpp:67  6 ins  calls ?setAxisAngle@hkQuaternionf@@QEAAXAEBVhkVector4f@@M@Z
//   +0x160..+0x175 hkdisplaycone.cpp:71  4 ins  calls ?setRotatedDir@hkVector4f@@QEAAXAEBVhkQuaternionf@@AEBV1@@Z
//   +0x176..+0x17f hkdisplaycone.cpp:73  3 ins
//   +0x180..+0x181 hkdisplaycone.cpp:58  1 ins
//   +0x182..+0x188 hkdisplaycone.cpp:75  2 ins
//   +0x189..+0x197 hkdisplaycone.cpp:78  3 ins
//   +0x198..+0x19b hkdisplaycone.cpp:75  1 ins
//   +0x19c..+0x1a3 hkdisplaycone.cpp:76  1 ins
//   +0x1a4..+0x1a6 hkdisplaycone.cpp:77  1 ins
//   +0x1a7..+0x1aa hkdisplaycone.cpp:76  1 ins
//   +0x1ab..+0x1b7 hkdisplaycone.cpp:77  3 ins
//   +0x1b8..+0x1ca hkdisplaycone.cpp:78  5 ins  calls ?setRotatedDir@hkVector4f@@QEAAXAEBVhkQuaternionf@@AEBV1@@Z
//   +0x1cb..+0x1e9 hkdisplaycone.cpp:80  8 ins
//   statement order: 52 58 52 58 62 65 62 63 65 63 65 67 71 73 58 75 78 75 76 77 76 77 78 80
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkDisplayCone.obj  (module hkDisplayCone.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Visualize/Shape/hkDisplayCone.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Visualize/hkVisualize.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/common/visualize/shape/hkdisplaycone.h:14
// types:      4 defined here, 0 forward-declared, 1 enums
// enums:      hkDisplayGeometryType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDisplayCone;
class hkDisplayGeometry;
enum hkDisplayGeometryType {};   // enumerators are not in the PDB facts
// Havok/common/visualize/shape/hkdisplaygeometry.h:19  (size 0x70)
class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkGeometry* m_geometry;   // 0x10
    hkTransformf m_transform;   // 0x20
    hkDisplayGeometryType m_type;   // 0x60
};
// Havok/common/visualize/shape/hkdisplaycone.h:14  (size 0xa0)
class hkDisplayCone : public hkDisplayGeometry
{
public:
protected:
    void generateConeVertices(hkArray<hkVector4f,hkContainerHeapAllocator> & conePoints);   // the target
public:
    hkVector4f m_startPos;   // 0x70
    hkVector4f m_coneAxis;   // 0x80
    int m_numSegments;   // 0x90
    float m_coneAngle;   // 0x94
    float m_coneHeight;   // 0x98
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.

void hkDisplayCone::generateConeVertices(hkArray<hkVector4f,hkContainerHeapAllocator>& conePoints)
{
    conePoints.setSize(m_numSegments);
    hkVector4f perpVector;
    hkVector4Util::calculatePerpendicularVector(m_coneAxis, perpVector);
    perpVector.normalize<3>();
    hkQuaternionf rotationFromNormal; rotationFromNormal.setAxisAngle(perpVector, m_coneAngle);
    hkQuaternionf rotationAboutAxis; rotationAboutAxis.setAxisAngle(m_coneAxis, 6.2831855f / (float)m_numSegments);
    hkVector4f offsetDirection; offsetDirection.setRotatedDir(rotationFromNormal, m_coneAxis);
    for (int i = 0; i < m_numSegments; i++)
    {
        conePoints[i] = m_startPos;
        conePoints[i].addMul(hkSimdFloat32::fromFloat(m_coneHeight), offsetDirection);
        offsetDirection.setRotatedDir(rotationAboutAxis, offsetDirection);
    }
}
}   // namespace ns_hkDisplayCone_generateConeVertices
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aa9ef0  Havok/common/visualize/shape/hkDisplayCone.h:17
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDisplayCone_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141aa9f40
namespace ns_hkDisplayCone_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplayCone_scalar_deleting_dtor
