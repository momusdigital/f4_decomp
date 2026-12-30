// Functions of bsmain/BSOcclusionBox in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include "types/BSMultiBoundShape.h"
#include "types/NiRTTI.h"
#include "types/BSOcclusionShape.h"
#include "types/BSOcclusionBox.h"

// @f4 0x141cc7bd0  bsmain/BSOcclusionBox.cpp:62
namespace ns_BSOcclusionBox_ctor {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
};

class NiPlane
{
public:
    NiPlane();
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class __declspec(align(16)) NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), uiUnknown64(0x3f) {}
    NiPlane m_akPlanes[6]; // One plane per frustum face.
    unsigned int m_uiActivePlanes; // Name inferred from DisablePlane.
    unsigned int uiUnknown64; // meaning unknown
};


class BSOcclusionShape : public NiObject
{
public:
    BSOcclusionShape();
    NiPoint3A position; // Name inferred from the shape constructors.
    NiMatrix3 rotation; // Name inferred from SetRotation.
    unsigned int uiUnknown50; // meaning unknown
    bool bUnknown54; // meaning unknown
};


class BSOcclusionBox : public BSOcclusionShape
{
public:
    BSOcclusionBox();
    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
    NiPoint3A kCachedVertices[8];
    BSMultiBoundShape* pMBShape;
    bool bDisabledPlanes[12];
    int iSecondaryFacePlanes[6]; // One secondary plane index per face.
    unsigned int uiHullIndex[8]; // One index per possible hull vertex.
    unsigned int uiHullLength;
};

// src: PC_PDB_2019 0x141cc7bd0
BSOcclusionBox::BSOcclusionBox()
    : kHalfExtents(50.0f, 50.0f, 50.0f), pMBShape(0), uiHullLength(0)
{
    for (unsigned int i = 0; i < 6; ++i)
        iSecondaryFacePlanes[i] = -1;
}
}   // namespace ns_BSOcclusionBox_ctor

// @f4 0x141cc7ca0  bsmain/BSOcclusionBox.cpp:74
namespace ns_BSOcclusionBox_ctor_NiPoint3 {
class NiPlane { public: NiPlane(); float v[4]; };

class NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiOriginalActivePlanes(0x3f) {}
    NiPlane m_akPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiOriginalActivePlanes;
    unsigned int pad[2];
};

class BSOcclusionShape
{
public:
    BSOcclusionShape(const NiPoint3& arCenter, const NiMatrix3& arRotation);
    virtual ~BSOcclusionShape();
    char pad[0x58];
};

class BSOcclusionBox : public BSOcclusionShape
{
public:
    BSOcclusionBox(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, const NiMatrix3& arRotation);
    virtual ~BSOcclusionBox();

    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
    NiPoint3A kCachedVertices[8];
    BSMultiBoundShape* pMBShape;
    bool bDisabledPlanes[12];
    int iSecondaryFacePlanes[6];
    unsigned int uiHullIndex[8];
    unsigned int uiHullLength;
};

// src: PC_PDB_2019 0x141cc7ca0
BSOcclusionBox::BSOcclusionBox(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, const NiMatrix3& arRotation)
    : BSOcclusionShape(arCenter, arRotation), kHalfExtents(arHalfExtents)
{
    pMBShape = 0;
    uiHullLength = 0;
    for (int i = 0; i < 6; ++i)
        iSecondaryFacePlanes[i] = -1;
}
}   // namespace ns_BSOcclusionBox_ctor_NiPoint3

// @f4 0x141cc7d70  bsmain/BSOcclusionBox.cpp:123
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#define NIPOINT3A_SPECIAL_MEMBERS

static inline bool operator==(const NiPoint4& lhs, const NiPoint4& rhs) {
    enum { allTrue = 0x80, allFalse = 0x20 };
    const int mask = _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(lhs.m_pt), _mm_load_ps(rhs.m_pt)));
    const unsigned conditions = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
    return (conditions & allTrue) != 0;
}

static inline bool operator==(const NiMatrix3& lhs, const NiMatrix3& rhs) {
    return lhs.m_pEntry[0] == rhs.m_pEntry[0] && lhs.m_pEntry[1] == rhs.m_pEntry[1] && lhs.m_pEntry[2] == rhs.m_pEntry[2];
}

static inline void SetRow(NiPoint4& dest, float x, float y, float z, float w) {
    dest.v.x = x;
    dest.v.y = y;
    dest.v.z = z;
    dest.v.w = w;
}

static inline void CopyRow(NiPoint4& dest, const NiPoint4& src) {
    float x = src.v.x;
    float y = src.v.y;
    float z = src.v.z;
    float w = src.v.w;
    SetRow(dest, x, y, z, w);
}

static inline void CopyRotation(NiMatrix3& dest, const NiMatrix3& src) {
    const NiPoint4& first = src.m_pEntry[0];
    SetRow(dest.m_pEntry[0], first.v.x, first.v.y, first.v.z, first.v.w);
    CopyRow(dest.m_pEntry[1], src.m_pEntry[1]);
    CopyRow(dest.m_pEntry[2], src.m_pEntry[2]);
}

extern NiMatrix3 NiMatrix3_IDENTITY;
extern const __m128 DirectX_g_XMIdentityR0;
extern const __m128 DirectX_g_XMIdentityR1;
extern const __m128 DirectX_g_XMIdentityR2;


extern NiRTTI BSMultiBoundAABB_ms_RTTI;
extern NiRTTI BSMultiBoundOBB_ms_RTTI;


class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    BSMultiBoundAABB(const NiPoint3& akCenter, const NiPoint3& akExtents);
    __declspec(align(16)) NiPoint3A Center;
    NiPoint3A HalfExtents;
};

class BSMultiBoundOBB : public BSMultiBoundAABB {
public:
    BSMultiBoundOBB(const NiPoint3& akCenter, const NiPoint3& akExtents, const NiMatrix3& akRotation);
    NiMatrix3 Axis;
};



static __forceinline __m128 Rotate(const NiMatrix3& m, const __m128& v) {
    return _mm_add_ps(
        _mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(v, v, 0), _mm_load_ps(m.m_pEntry[0].m_pt)),
            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), _mm_load_ps(m.m_pEntry[1].m_pt))),
        _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), _mm_load_ps(m.m_pEntry[2].m_pt)));
}

// src: PC_PDB_2019 0x141cc7d70
void BSOcclusionBox::UpdateVertices() {
    if (!bDirtyVertices)
        return;
    __m128 vx = _mm_mul_ps(kHalfExtents, DirectX_g_XMIdentityR0);
    __m128 vy = _mm_mul_ps(kHalfExtents, DirectX_g_XMIdentityR1);
    __m128 vz = _mm_mul_ps(kHalfExtents, DirectX_g_XMIdentityR2);
    __m128 X = Rotate(kRotation, vx);
    __m128 Y = Rotate(kRotation, vy);
    __m128 Z = Rotate(kRotation, vz);

    // Use all four lanes of the aligned center for the first corner.
    const NiPoint4 center = *reinterpret_cast<const NiPoint4*>(&kCenter);
    kCachedVertices[7] = _mm_sub_ps(_mm_add_ps(_mm_sub_ps(_mm_load_ps(center.m_pt), X), Y), Z);
    kCachedVertices[6] = _mm_sub_ps(_mm_sub_ps(_mm_sub_ps(kCenter, X), Y), Z);
    kCachedVertices[5] = _mm_sub_ps(_mm_sub_ps(_mm_add_ps(kCenter, X), Y), Z);
    kCachedVertices[4] = _mm_sub_ps(_mm_add_ps(_mm_add_ps(kCenter, X), Y), Z);
    kCachedVertices[3] = _mm_add_ps(_mm_add_ps(_mm_sub_ps(kCenter, X), Y), Z);
    kCachedVertices[2] = _mm_add_ps(_mm_sub_ps(_mm_sub_ps(kCenter, X), Y), Z);
    kCachedVertices[1] = _mm_add_ps(_mm_sub_ps(_mm_add_ps(kCenter, X), Y), Z);
    kCachedVertices[0] = _mm_add_ps(_mm_add_ps(_mm_add_ps(kCenter, X), Y), Z);

    if (kRotation == NiMatrix3_IDENTITY) {
        if (pMBShape && pMBShape->GetRTTI() == &BSMultiBoundAABB_ms_RTTI) {
            pMBShape->SetCenter(kCenter);
            BSMultiBoundAABB* shape = static_cast<BSMultiBoundAABB*>(pMBShape);
            shape->HalfExtents.x = kHalfExtents.x;
            shape->HalfExtents.y = kHalfExtents.y;
            shape->HalfExtents.z = kHalfExtents.z;
        } else {
            delete pMBShape;
            void* p = MemoryManager::Instance().Allocate(sizeof(BSMultiBoundAABB), 16, true);
            BSMultiBoundAABB* shape = new (p) BSMultiBoundAABB(kCenter, kHalfExtents);
            pMBShape = shape;
        }
    } else {
        if (pMBShape && pMBShape->GetRTTI() == &BSMultiBoundOBB_ms_RTTI) {
            pMBShape->SetCenter(kCenter);
            BSMultiBoundOBB* shape = static_cast<BSMultiBoundOBB*>(pMBShape);
            shape->HalfExtents.x = kHalfExtents.x;
            shape->HalfExtents.y = kHalfExtents.y;
            shape->HalfExtents.z = kHalfExtents.z;
            CopyRotation(static_cast<BSMultiBoundOBB*>(pMBShape)->Axis, kRotation);
        } else {
            delete pMBShape;
            void* p = MemoryManager::Instance().Allocate(sizeof(BSMultiBoundOBB), 16, true);
            BSMultiBoundOBB* shape = new (p) BSMultiBoundOBB(kCenter, kHalfExtents, kRotation);
            pMBShape = shape;
        }
    }
    bDirtyVertices = false;
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
