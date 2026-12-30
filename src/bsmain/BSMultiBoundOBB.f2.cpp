// Functions of bsmain/BSMultiBoundOBB in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include "NiRefObject.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiObject.h"
#include "types/BSMultiBoundShape.h"

// @f4 0x141cacf10  bsmain/BSMultiBoundOBB.cpp:239
namespace ns_BSMultiBoundOBB_CheckBound_NiBound {
struct BoundPoint
{
    float x, y, z;
    BoundPoint(const BoundPoint& p) : x(p.x), y(p.y), z(p.z) {}
};

struct NiMatrix3
{
    float x, y, z, w;
    NiMatrix3(const NiMatrix3& a) : x(a.x), y(a.y), z(a.z), w(a.w) {}
};

struct NiBound
{
    BoundPoint center;
    float m_fRadius;
};

struct BSMultiBoundOBB
{
    unsigned char shapeBase[32];
    BoundPoint center;
    float centerW;
    float halfExtent[4];
    NiMatrix3 axis[3];
    int CheckBound(const NiBound& sphere) const;
};

int BSMultiBoundOBB::CheckBound(const NiBound& aTargetBound) const
{
    bool contained = true;
    bool overlaps = true;
    const BoundPoint& boxCenter = this->center;
    const float radius = aTargetBound.m_fRadius;
    const BoundPoint sphereCenter = aTargetBound.center;
    const float& extentX = this->halfExtent[0];
    {
        const NiMatrix3 normal = this->axis[0];
        const float projected = sphereCenter.x * normal.x + normal.y * sphereCenter.y + sphereCenter.z * normal.z;
        const float plane = boxCenter.x * normal.x + normal.y * boxCenter.y + boxCenter.z * normal.z;
        const float distance = fabsf(projected - plane);
        if (contained)
            contained &= !(distance - (extentX - radius) > 0.0f);
        overlaps &= !(distance - (extentX + radius) > 0.0f);
    }
    const float& extentY = this->halfExtent[1];
    if (contained || overlaps) {
        const NiMatrix3 normal = this->axis[1];
        const float projected = sphereCenter.x * normal.x + sphereCenter.y * normal.y + sphereCenter.z * normal.z;
        const float plane = boxCenter.x * normal.x + boxCenter.y * normal.y + boxCenter.z * normal.z;
        const float distance = fabsf(projected - plane);
        if (contained)
            contained &= !(distance - (extentY - radius) > 0.0f);
        overlaps &= !(distance - (extentY + radius) > 0.0f);

        const float& extentZ = this->halfExtent[2];
        if (contained || overlaps) {
            const NiMatrix3 normal = this->axis[2];
            const float projected = sphereCenter.x * normal.x + sphereCenter.y * normal.y + sphereCenter.z * normal.z;
            const float plane = boxCenter.x * normal.x + boxCenter.y * normal.y + boxCenter.z * normal.z;
            const float distance = fabsf(projected - plane);
            if (contained)
                contained &= !(distance - (extentZ - radius) > 0.0f);
            overlaps &= !(distance - (extentZ + radius) > 0.0f);
            if (contained)
                return BSMultiBoundShape::BS_INTERSECT_CONTAINSTARGET;
        }
    }
    return overlaps ? 1 : 0;
}
}   // namespace ns_BSMultiBoundOBB_CheckBound_NiBound

// @f4 0x141cad180  bsmain/BSMultiBoundOBB.cpp:304
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSMultiBoundOBB_CheckBound_BSMultiBound {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141cad180. Layouts from Mathisto edec9b8.
// Virtual slot order inferred from local calls and packet nm_e703945432cc46759af9.
class NiBound {
public:
    NiBound() : m_kCenter(NiPoint3::ZERO), m_iRadiusAsInt(0) {}
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};

class NiPlane {
public:
    NiPlane();
    void Set(const NiPoint4& row, const NiPoint3& center) {
        m_kNormal = NiPoint3(row.v.x, row.v.y, row.v.z);
        m_fConstant = m_kNormal.Dot(center);
    }
    float Distance(const NiPoint3& point) const {
        return m_kNormal.Dot(point) - m_fConstant;
    }
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class BSMultiBound;
class BSMultiBoundShape : public NiRefObject {
public:
    enum BSMBIntersectResult { partial, outside, inside };
    virtual void GetRTTI();
    virtual void unk018();
    virtual void unk020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual int GetType() const;
    virtual void QMultiBoundRadius();
    virtual BSMBIntersectResult CheckBound(const NiBound&) const;
    virtual BSMBIntersectResult CheckBound(const BSMultiBound&) const;
    virtual void WithinFrustum();
    virtual void CompletelyWithinFrustum();
    virtual void GetBound(NiBound&) const;
    unsigned int kCullResult;
};

class BSMultiBound : public NiRefObject {
public:
    unsigned int uiBoundFrameCount;
    BSMultiBoundShape* spShape;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    void GetVertices(NiPoint3*) const;
    __declspec(align(16)) NiPoint3A Center;
    NiPoint3A HalfExtents;
};
class BSMultiBoundOBB : public BSMultiBoundAABB {
public:
    using BSMultiBoundShape::CheckBound;
    virtual BSMBIntersectResult CheckBound(const BSMultiBound&) const;
    void GetVertices(NiPoint3*) const;
    NiMatrix3 Axis;
};
static_assert(sizeof(BSMultiBoundOBB) == 112, "OBB size");

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundOBB::CheckBound(const BSMultiBound& aTargetBound) const
{
    int type = aTargetBound.spShape->GetType();
    if (type == 2) {
        NiPoint3 kOBBPoint[8];
        static_cast<const BSMultiBoundOBB*>(aTargetBound.spShape)->GetVertices(kOBBPoint);
        NiPlane kobbplane[3];
        kobbplane[0].Set(Axis.m_pEntry[0], Center);
        kobbplane[1].Set(Axis.m_pEntry[1], Center);
        kobbplane[2].Set(Axis.m_pEntry[2], Center);
        for (int i = 0; i < 8; ++i) {
            const NiPoint3& p(kOBBPoint[i]);
            if (fabsf(kobbplane[0].Distance(p)) - HalfExtents.x > 0.0f)
                return partial;
            if (fabsf(kobbplane[1].Distance(p)) - HalfExtents.y > 0.0f)
                return partial;
            if (fabsf(kobbplane[2].Distance(p)) - HalfExtents.z > 0.0f)
                return partial;
        }
        return inside;
    }
    if (type == 1) {
        NiPoint3 kAABBPoint[8];
        static_cast<const BSMultiBoundAABB*>(aTargetBound.spShape)->GetVertices(kAABBPoint);
        NiPlane kobbplane[3];
        kobbplane[0].Set(Axis.m_pEntry[0], Center);
        kobbplane[1].Set(Axis.m_pEntry[1], Center);
        kobbplane[2].Set(Axis.m_pEntry[2], Center);
        for (int i = 0; i < 8; ++i) {
            const NiPoint3& p(kAABBPoint[i]);
            if (fabsf(kobbplane[0].Distance(p)) - HalfExtents.x > 0.0f)
                return partial;
            if (fabsf(kobbplane[1].Distance(p)) - HalfExtents.y > 0.0f)
                return partial;
            const NiPoint3& n = kobbplane[2].m_kNormal;
            NiPoint3 d = p;
            d.y *= n.y;
            d.x *= n.x;
            d.z *= n.z;
            if (fabsf(d.x + d.y + d.z - kobbplane[2].m_fConstant) - HalfExtents.z > 0.0f)
                return partial;
        }
        return inside;
    }
    if (type == 3) {
        BSMultiBoundShape* shape = aTargetBound.spShape;
        NiBound kbound;
        shape->GetBound(kbound);
        return CheckBound(kbound);
    }
    return partial;
}
}   // namespace ns_BSMultiBoundOBB_CheckBound_BSMultiBound
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141cad6d0  bsmain/BSMultiBoundOBB.cpp:448
namespace ns_BSMultiBoundOBB_CompletelyWithinFrustum {
// src: modding community (NiPlane: normal and constant)
struct NiPlane {
    NiPoint3 normal;
    float constant;
};

// src: modding community (Gamebryo NiFrustumPlanes: six culling planes and a bit mask of the active ones)
struct NiFrustumPlanes {
    NiPlane planes[6];      // 00
    uint32_t activePlanes;  // 60
};

// src: reasoned. The dot product of two points (the engine's NiPoint3 operator*, inlined).
inline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

class BSMultiBoundOBB;

void BSMultiBoundOBB_GetVertices(BSMultiBoundOBB* box, NiPoint3* corners);  // the box's eight corners

// src: RTTI (slot 45 of BSMultiBoundOBB's vtable) and a reasoned name. True when all eight corners of the box lie in
// front of every active frustum plane.
bool CompletelyWithinFrustum(BSMultiBoundOBB* box, const NiFrustumPlanes& aPlanes)
{
    NiPoint3 kboxpoints[8];
    BSMultiBoundOBB_GetVertices(box, kboxpoints);
    for (int i = 0; i < 6; ++i) {
        if (aPlanes.activePlanes & (1 << i)) {
            const NiPlane& plane = aPlanes.planes[i];
            for (int j = 0; j < 8; ++j) {
                if (Dot(plane.normal, kboxpoints[j]) - plane.constant < 0.0f) {
                    return false;
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSMultiBoundOBB_CompletelyWithinFrustum

// @f4 0x141cad880  bsmain/BSMultiBoundOBB.cpp:557
namespace ns_BSMultiBoundOBB_GetPointWithin {

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    NiPlane();

};


class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    NiPoint3A Center;        // name guessed
    NiPoint3A HalfExtents;   // name guessed
};

class BSMultiBoundOBB : public BSMultiBoundAABB
{
public:
    virtual bool GetPointWithin(const NiPoint3& aPoint) const;

    NiMatrix3 Axis;
};

// src: PC_PDB_2019 0x141cad880
bool BSMultiBoundOBB::GetPointWithin(const NiPoint3& aPoint) const
{
    NiPlane kobbplane[3];
    for (int i = 0; i < 3; ++i)
    {
        kobbplane[i].m_kNormal = NiPoint3(Axis.m_pEntry[i].x, Axis.m_pEntry[i].y, Axis.m_pEntry[i].z);
        kobbplane[i].m_fConstant = kobbplane[i].m_kNormal * Center;
    }

    if (fabsf(kobbplane[0].m_kNormal * aPoint - kobbplane[0].m_fConstant) - HalfExtents.x > 0.01f)
        return false;
    if (fabsf(kobbplane[1].m_kNormal * aPoint - kobbplane[1].m_fConstant) - HalfExtents.y > 0.01f)
        return false;
    if (fabsf(kobbplane[2].m_kNormal * aPoint - kobbplane[2].m_fConstant) - HalfExtents.z > 0.01f)
        return false;
    return true;
}
}   // namespace ns_BSMultiBoundOBB_GetPointWithin
