// Functions of bsmain/BSGeometryConstructor in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <math.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "shared/BSShapeConstructor.h"
#include "shared/NiColorA.h"
#include "shared/NiColor.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/BSNiTriShapeConstructor.h"
#include "types/NiNode.h"
#include "types/BSNiLinesConstructor.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"

// @f4 0x141ce2760  bsmain/BSGeometryConstructor.cpp:181
namespace ns_BSGeometryConstructor_AddWireCapsule {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator+(const NiPoint3& r) const { return NiPoint3(x + r.x, y + r.y, z + r.z); }
    NiPoint3 operator-(const NiPoint3& r) const { return NiPoint3(x - r.x, y - r.y, z - r.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }

    float GetDistance(const NiPoint3& r) const
    {
        float dx = x - r.x;
        float dy = y - r.y;
        float dz = z - r.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    float w;
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
};



class BSUtilities
{
public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& arVector, NiMatrix3& arMatrix);
};

class BSCapsuleConstructor : public BSShapeConstructor
{
public:
    float fRadius;
    float fHeight;
    unsigned int uiSegments;

    BSCapsuleConstructor(float afRadius, float afHeight, unsigned int auiSegments)
        : fRadius(afRadius), fHeight(afHeight), uiSegments(auiSegments) {}
};

class BSGeometryConstructor
{
public:
    void AddWireShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arMatrix) throw();
    void AddWireCapsule(float afRadius, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor);
};

// src: PC_PDB_2019 0x141ce2760
void BSGeometryConstructor::AddWireCapsule(float afRadius, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor)
{
    NiMatrix3 orientation;
    BSUtilities::GetRotationZToVectorTranspose(arPoint2 - arPoint1, orientation);

    BSCapsuleConstructor capsuleConstructor(afRadius, arPoint1.GetDistance(arPoint2) + afRadius * 2.0f, 20);
    AddWireShape(capsuleConstructor, (arPoint1 + arPoint2) * 0.5f, arColor, orientation);
}
}   // namespace ns_BSGeometryConstructor_AddWireCapsule

// @f4 0x141ce3770  bsmain/BSGeometryConstructor.cpp:567
namespace ns_BSGeometryConstructor_AddAxisArrows {
class NiColorA {
public:
    float r, g, b, a;
    NiColorA(float ar, float ag, float ab, float aa) : r(ar), g(ag), b(ab), a(aa) {}
    NiColorA(const NiColor& c, float aa) : r(c.r), g(c.g), b(c.b), a(aa) {}
};
class BSNiLinesConstructor {
public:
    char data[40];
    void AddLine(const NiPoint3& arStart, const NiPoint3& arEnd, const NiColorA& arStartColor, const NiColorA& arEndColor);
};
class BSGeometryConstructor {
public:
    BSNiTriShapeConstructor TriShapeConstructor;
    BSNiLinesConstructor LinesConstructor;
    NiNode* spParentNode;
    void AddAxisArrows(const NiPoint3& arStart, float afScale);
protected:
    __forceinline void AddSegment(NiPoint3* v, const NiColorA& clr);
    void TransformVertices(NiPoint3* apVertexArray, unsigned int auiVertexCount, const NiPoint3& arCenter, const NiMatrix3& arOrientation);
};

extern NiColor NiColor_BLUE;
extern NiColor NiColor_GREEN;
extern NiColorA NiColorA_RED;
extern NiPoint3 NiPoint3_ZERO;
extern NiMatrix3 NiMatrix3_IDENTITY;
extern unsigned int S4_BSGeometryConstructor;
extern float fLETTERSIZE;

__forceinline void BSGeometryConstructor::AddSegment(NiPoint3* v, const NiColorA& clr)
{
    TransformVertices(v, 2, NiPoint3_ZERO, NiMatrix3_IDENTITY);
    LinesConstructor.AddLine(v[0], v[1], clr, clr);
}

// src: PC_PDB_2019 0x141ce3770
void BSGeometryConstructor::AddAxisArrows(const NiPoint3& arStart, float afScale)
{
    if ((S4_BSGeometryConstructor & 1) == 0) {
        S4_BSGeometryConstructor |= 1;
        fLETTERSIZE = 0.50001f;
    }
    float len = afScale * 3.0f;
    float h = fLETTERSIZE * afScale;
    NiPoint3 v[2];
    float h2;
    float x, y, z;

    // Z axis and its Z
    {
        x = arStart.x; y = arStart.y; z = arStart.z;
        NiColorA clr(NiColor_BLUE, 1.0f);
        NiPoint3 A, B;
        A.x = x; A.y = y; A.z = z;
        B.x = x; B.y = y; B.z = z + len;
        v[0].x = A.x; v[0].y = A.y; v[0].z = A.z;
        v[1].x = B.x; v[1].y = B.y; v[1].z = B.z;
        AddSegment(v, clr);
        B.z += h;
        A.z = B.z;
        A.x -= h;
        B.x += h;
        v[0].x = A.x; v[0].y = A.y; v[0].z = A.z;
        v[1].x = B.x; v[1].y = B.y; v[1].z = B.z;
        AddSegment(v, clr);
        h2 = h * 2.0f;
        B.z += h2;
        v[0].x = A.x; v[0].y = A.y; v[0].z = A.z;
        v[1].x = B.x; v[1].y = B.y; v[1].z = B.z;
        AddSegment(v, clr);
        A.x = B.x;
        A.z = B.z;
        B.x -= h2;
        v[0].x = A.x; v[0].y = A.y; v[0].z = A.z;
        v[1].x = B.x; v[1].y = B.y; v[1].z = B.z;
        AddSegment(v, clr);
    }

    // X axis and its X
    {
        x = arStart.x; y = arStart.y; z = arStart.z;
        NiColorA clr(NiColorA_RED.r, NiColorA_RED.g, NiColorA_RED.b, NiColorA_RED.a);
        float xe = x + len;
        v[0].x = x; v[0].y = y; v[0].z = z;
        v[1].x = xe; v[1].y = y; v[1].z = z;
        AddSegment(v, clr);
        xe += h;
        z -= h;
        NiPoint3 p;
        p.x = xe + h; p.y = y; p.z = h2 + z;
        v[0].x = p.x; v[0].y = p.y; v[0].z = p.z;
        v[1].x = xe; v[1].y = y; v[1].z = z;
        AddSegment(v, clr);
        p.z -= h2;
        v[0].x = p.x; v[0].y = p.y; v[0].z = p.z;
        v[1].x = xe; v[1].y = y; v[1].z = h2 + z;
        AddSegment(v, clr);
    }

    // Y axis and its Y
    {
        y = arStart.y; x = arStart.x; z = arStart.z;
        NiColorA clr(NiColor_GREEN, 0.0f);
        float ye = y + len;
        v[0].x = x; v[0].y = y; v[0].z = z;
        v[1].x = x; v[1].y = ye; v[1].z = z;
        AddSegment(v, clr);
        z -= h;
        ye += h;
        float xs = x;
        float zm = z + h;
        v[0].x = x; v[0].y = ye; v[0].z = zm;
        v[1].x = x; v[1].y = ye; v[1].z = z;
        AddSegment(v, clr);
        float zk = zm;
        zk += h;
        x += h * -0.5f;
        v[0].x = xs; v[0].y = ye; v[0].z = zm;
        v[1].x = x; v[1].y = ye; v[1].z = zk;
        AddSegment(v, clr);
        x += h;
        v[0].x = xs; v[0].y = ye; v[0].z = zm;
        v[1].x = x; v[1].y = ye; v[1].z = zk;
        AddSegment(v, clr);
    }
}
}   // namespace ns_BSGeometryConstructor_AddAxisArrows

// @f4 0x141ce3ed0  bsmain/BSGeometryConstructor.cpp:495
namespace ns_BSGeometryConstructor_TransformVertices_uint {
// src: PDB 1.10.155
class NiPoint3
{
public:
    float x;
    float y;
    float z;
    NiPoint3& operator+=(const NiPoint3& p){x+=p.x;y+=p.y;z+=p.z;return *this;}
};

// src: PDB 1.10.155
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};


class NiNode;



// src: PDB 1.10.155
class NiAVObject
{
public:
    unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50,unk58;
    NiPoint3 m_kLocalTranslate;   // m_kLocal.m_Translate
};

// src: PDB 1.10.155
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155
class BSGeometryConstructor
{
protected:
    void TransformVertices(NiPoint3 *apVertexArray, unsigned int auiVertexCount,
                           const NiPoint3 &arCenter, const NiMatrix3 &arOrientation);

    BSNiTriShapeConstructor TriShapeConstructor;
    BSNiLinesConstructor LinesConstructor;
    NiNode *spParentNode;
};

extern "C" const float real_38d1b717;          // 0.0001f
extern "C" const float NiPoint3_ZERO;          // NiPoint3::ZERO.x
extern "C" const float NiPoint3_ZERO_y;          // NiPoint3::ZERO.y
extern "C" const float NiPoint3_ZERO_z;          // NiPoint3::ZERO.z
extern "C" const NiMatrix3 NiMatrix3_IDENTITY;      // NiMatrix3::IDENTITY

static inline NiPoint3 MakePoint(float x, float y, float z)
{
    NiPoint3 r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}

// Rotate one vertex by the orientation matrix.
static inline NiPoint3 RotatePoint(const NiPoint3 &v, const NiMatrix3 &m)
{
    NiPoint3 r;
    r.x = v.y * m.m_pEntry[1].x + v.x * m.m_pEntry[0].x + v.z * m.m_pEntry[2].x;
    r.y = v.x * m.m_pEntry[0].y + v.y * m.m_pEntry[1].y + v.z * m.m_pEntry[2].y;
    r.z = v.x * m.m_pEntry[0].z + v.y * m.m_pEntry[1].z + v.z * m.m_pEntry[2].z;
    return r;
}

// src: PC_PDB_2019 0x141ce3ed0
void BSGeometryConstructor::TransformVertices(NiPoint3 *apVertexArray, unsigned int auiVertexCount,
                                              const NiPoint3 &arCenter, const NiMatrix3 &arOrientation)
{
    NiNode *parent = spParentNode;

    if (NiPoint3_ZERO == parent->m_kLocalTranslate.x &&
        NiPoint3_ZERO_y == parent->m_kLocalTranslate.y &&
        NiPoint3_ZERO_z == parent->m_kLocalTranslate.z)
    {
        parent->m_kLocalTranslate = MakePoint(
            apVertexArray->x + arCenter.x,
            apVertexArray->y + arCenter.y,
            apVertexArray->z + arCenter.z + real_38d1b717);
    }

    if (&arOrientation != &NiMatrix3_IDENTITY)
    {
        for (unsigned int i = 0; i < auiVertexCount; ++i)
        {
            apVertexArray[i] = RotatePoint(apVertexArray[i], arOrientation);
        }
    }

    NiPoint3 offset=MakePoint(arCenter.x-parent->m_kLocalTranslate.x,arCenter.y-parent->m_kLocalTranslate.y,arCenter.z-parent->m_kLocalTranslate.z);
    for(unsigned int i=0;i<auiVertexCount;++i)apVertexArray[i]+=offset;
}
}   // namespace ns_BSGeometryConstructor_TransformVertices_uint

// @f4 0x141ce43b0  bsmain/BSGeometryConstructor.cpp:529
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSGeometryConstructor_TransformVertices_BSScrapArray {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const NiMatrix3 NiMatrix3_IDENTITY;

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};







class BSGeometryConstructor
{
    BSNiTriShapeConstructor TriShapeConstructor;
    BSNiLinesConstructor LinesConstructor;
    NiPointer<NiNode> spParentNode;

protected:
    void TransformVertices(BSScrapArray<NiPoint3>& arVertexArray, const NiPoint3& arCenter,
                           const NiMatrix3& arOrientation);
};

// src: PC_PDB_2019 0x141ce43b0
void BSGeometryConstructor::TransformVertices(BSScrapArray<NiPoint3>& arVertexArray, const NiPoint3& arCenter,
                                             const NiMatrix3& arOrientation)
{
    NiNode* pParentNode = spParentNode.m_pObject;
    if (NiPoint3::ZERO == pParentNode->m_kLocal.m_Translate)
    {
        NiPoint3 kTranslate = static_cast<NiPoint3*>(arVertexArray.QBuffer())[0] + arCenter;
        kTranslate.z += 0.0001f;
        pParentNode->m_kLocal.m_Translate = kTranslate;
    }

    if (&arOrientation != &NiMatrix3_IDENTITY)
    {
        for (uint32_t i = 0; i < arVertexArray.size; ++i)
        {
            NiPoint3& kVertex = static_cast<NiPoint3*>(arVertexArray.QBuffer())[i];
            const float fZX = kVertex.z * arOrientation.m_pEntry[2].v.x;  // Q14: Schedule scalar products.
            const float fXY = kVertex.x * arOrientation.m_pEntry[0].v.y;  // Q14: Schedule scalar products.
            const float fXZ = kVertex.x * arOrientation.m_pEntry[0].v.z;  // Q14: Schedule scalar products.
            const float fYX = kVertex.y * arOrientation.m_pEntry[1].v.x;  // Q14: Schedule scalar products.
            const float fYY = kVertex.y * arOrientation.m_pEntry[1].v.y;  // Q14: Schedule scalar products.
            const float fResultX = (kVertex.x * arOrientation.m_pEntry[0].v.x + fYX) + fZX;  // Q14: Preserve scalar scheduling.
            const float fResultY = (fXY + fYY) + kVertex.z * arOrientation.m_pEntry[2].v.y;  // Q14: Preserve scalar scheduling.
            const float fResultZ = (kVertex.y * arOrientation.m_pEntry[1].v.z + fXZ) + kVertex.z * arOrientation.m_pEntry[2].v.z;  // Q14: Preserve scalar scheduling.
            kVertex = NiPoint3(fResultX, fResultY, fResultZ);  // Q14: Preserve scalar scheduling.
        }
    }

    const NiPoint3 kCenterOffset = arCenter - pParentNode->m_kLocal.m_Translate;
    for (uint32_t i = 0; i < arVertexArray.size; ++i)
        static_cast<NiPoint3*>(arVertexArray.QBuffer())[i] += kCenterOffset;
}
}   // namespace ns_BSGeometryConstructor_TransformVertices_BSScrapArray
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
