// Functions of bsmain/BSMultiBoundSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "types/NiPlane.h"
#include "types/NiFrustumPlanes.h"
#include "types/BSMultiBoundShape.h"

// @f4 0x141cc7430  bsmain/BSMultiBoundSphere.cpp:125
namespace ns_BSMultiBoundSphere_IsEqual {


// src: RTTI (.?AVBSMultiBoundSphere@@); fields from these functions
class BSMultiBoundSphere {
public:
    virtual ~BSMultiBoundSphere();

    void* unk08;
    void* unk10;
    NiPoint3 center;  // 18
    float radius;     // 24
};

// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

bool BSMultiBoundShape_IsEqual(BSMultiBoundSphere* sphere, BSMultiBoundSphere* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSMultiBoundSphere) and RTTI. Equal when the base
// part is equal and the centre and radius match.
bool IsEqual(BSMultiBoundSphere* sphere, BSMultiBoundSphere* apObject)
{
    bool equal = BSMultiBoundShape_IsEqual(sphere, apObject);
    if (equal) {
        equal = SamePoint(sphere->center, apObject->center);
        equal &= sphere->radius == apObject->radius;
    }
    return equal;
}
}   // namespace ns_BSMultiBoundSphere_IsEqual

// @f4 0x141cc7580  bsmain/BSMultiBoundSphere.cpp:185
namespace ns_BSMultiBoundSphere_CheckBound_NiBound {
struct Sphere
{
    float x;      // 0x00
    float y;      // 0x04
    float z;      // 0x08
    float radius; // 0x0C
};

struct BSMultiBoundSphere
{
    uint32_t BSMultiBoundSphere_CheckBound_NiBound(const Sphere& sphere) const;

    uint8_t          unk00[0x18];
    Sphere sphere; // 0x18
};

// Classifies the sphere against this bound: 0 outside, 1 intersecting, 2 inside.
uint32_t BSMultiBoundSphere::BSMultiBoundSphere_CheckBound_NiBound(const Sphere& aTargetBound) const
{
    float dx = sphere.x - aTargetBound.x;
    float dy = sphere.y - aTargetBound.y;
    float dz = sphere.z - aTargetBound.z;
    float distance = sqrtf(dx * dx + dy * dy + dz * dz);
    if (distance - (sphere.radius - aTargetBound.radius) <= 0.0f)
    {
        return BSMultiBoundShape::BS_INTERSECT_CONTAINSTARGET;
    }
    return distance - (aTargetBound.radius + sphere.radius) <= 0.0f ? 1 : 0;
}
}   // namespace ns_BSMultiBoundSphere_CheckBound_NiBound

// @f4 0x141cc7600  bsmain/BSMultiBoundSphere.cpp:209
namespace ns_BSMultiBoundSphere_CheckBound_BSMultiBound {
// Reference: saved FO3 multi-bound sphere containment source (read-only).
struct BoundPoint {float x,y,z;BoundPoint(){}BoundPoint(float a,float b,float c):x(a),y(b),z(c){}BoundPoint Subtract(const BoundPoint& b)const{return BoundPoint(x-b.x,y-b.y,z-b.z);}float SquaredLength()const{return x*x+y*y+z*z;}float Length()const{return(float)sqrt(SquaredLength());}};
struct Shape {
virtual void slot0();
virtual void DeleteThis();
virtual void GetRTTI();
virtual void slot3();
virtual void slot4();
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
virtual int GetShapeType();unsigned int field8,fieldc,field10,field14;};
struct OBB:Shape {void BSMultiBoundOBB_GetVertices(BoundPoint*);};
struct AABB:Shape {void BSMultiBoundAABB_GetVertices(BoundPoint*);};
struct BSMultiBound {virtual void slot0();unsigned int field8,fieldc,field10,field14;Shape* shape;Shape* GetShape()const{return shape;}};
struct Sphere:Shape {BoundPoint center;float radius;int BSMultiBoundSphere_CheckBound_BSMultiBound(BSMultiBound*);};
int Sphere::BSMultiBoundSphere_CheckBound_BSMultiBound(BSMultiBound* aTargetBound){
 int type=aTargetBound->GetShape()->GetShapeType();
 if(type==2){OBB* box=static_cast<OBB*>(aTargetBound->GetShape());BoundPoint kboxpoints[8];box->BSMultiBoundOBB_GetVertices(kboxpoints);float squared=radius*radius;for(int i=0;i<8;++i){BoundPoint diff=center.Subtract(kboxpoints[i]);if(diff.SquaredLength()>squared)return BSMultiBoundShape::BS_INTERSECT_NONE;}return BSMultiBoundShape::BS_INTERSECT_CONTAINSTARGET;}
 else if(type==1){AABB* box=static_cast<AABB*>(aTargetBound->GetShape());BoundPoint kboxpoints[8];box->BSMultiBoundAABB_GetVertices(kboxpoints);float squared=radius*radius;for(int i=0;i<8;++i){BoundPoint diff=center.Subtract(kboxpoints[i]);if(diff.SquaredLength()>squared)return BSMultiBoundShape::BS_INTERSECT_NONE;}return BSMultiBoundShape::BS_INTERSECT_CONTAINSTARGET;}
 else if(type==3){Sphere* sphere=static_cast<Sphere*>(aTargetBound->GetShape());BoundPoint diff=center.Subtract(sphere->center);float distance=diff.Length();if(distance+sphere->radius-radius<=0.0f)return BSMultiBoundShape::BS_INTERSECT_CONTAINSTARGET;}
 return BSMultiBoundShape::BS_INTERSECT_NONE;
}
}   // namespace ns_BSMultiBoundSphere_CheckBound_BSMultiBound

// @f4 0x141cc77a0  bsmain/BSMultiBoundSphere.cpp:287
namespace ns_BSMultiBoundSphere_WithinFrustum {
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

// src: RTTI (.?AVBSMultiBoundSphere@@); fields from these functions
class BSMultiBoundSphere {
public:
    virtual ~BSMultiBoundSphere();

    void* unk08;
    void* unk10;
    NiPoint3 center;  // 18
    float radius;     // 24
};

// src: RTTI (slot 44 of BSMultiBoundSphere's vtable) and a reasoned name. True unless the sphere lies entirely behind
// one of the active frustum planes.
bool WithinFrustum(const BSMultiBoundSphere* sphere, const NiFrustumPlanes& aPlanes)
{
    NiPoint3 center = sphere->center;
    float radius = sphere->radius;
    for (uint32_t i = 0; i < 6; ++i) {
        if (aPlanes.activePlanes & (1 << i)) {
            const NiPlane& plane = aPlanes.planes[i];
            float distance = center.x * plane.normal.x + center.y * plane.normal.y +
                             center.z * plane.normal.z - plane.constant;
            if (distance <= -radius) {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_BSMultiBoundSphere_WithinFrustum

// @f4 0x141cc7840  bsmain/BSMultiBoundSphere.cpp:317
namespace ns_BSMultiBoundSphere_CompletelyWithinFrustum {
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

// src: RTTI (.?AVBSMultiBoundSphere@@); fields from these functions
class BSMultiBoundSphere {
public:
    virtual ~BSMultiBoundSphere();

    void* unk08;
    void* unk10;
    NiPoint3 center;  // 18
    float radius;     // 24
};

// src: RTTI (slot 45 of BSMultiBoundSphere's vtable) and a reasoned name. True when the whole sphere lies in front of
// every active frustum plane.
bool CompletelyWithinFrustum(const BSMultiBoundSphere* sphere, const NiFrustumPlanes& aPlanes)
{
    NiPoint3 center = sphere->center;
    float radius = sphere->radius;
    for (uint32_t i = 0; i < 6; ++i) {
        if (aPlanes.activePlanes & (1 << i)) {
            const NiPlane& plane = aPlanes.planes[i];
            float distance = center.x * plane.normal.x + center.y * plane.normal.y +
                             center.z * plane.normal.z - plane.constant;
            if (distance <= -radius || distance < radius) {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_BSMultiBoundSphere_CompletelyWithinFrustum

// @f4 0x141cc7910  bsmain/BSMultiBoundSphere.cpp:379
namespace ns_BSMultiBoundSphere_GetPointWithin {

struct Sphere {
    uint8_t pad0[0x18];
    float center_x;
    float center_y;
    float center_z;
    float radius;
};

bool BSMultiBoundSphere_GetPointWithin(Sphere* sphere, const NiPoint3& aPoint)
{
    float dx = aPoint.x - sphere->center_x;
    float dy = aPoint.y - sphere->center_y;
    float dz = aPoint.z - sphere->center_z;

    float distance_squared = dx * dx + dy * dy + dz * dz;
    float distance = sqrtf(distance_squared);

    return distance < sphere->radius;
}
}   // namespace ns_BSMultiBoundSphere_GetPointWithin
