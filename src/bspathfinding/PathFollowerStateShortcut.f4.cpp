// Functions of bspathfinding/PathFollowerStateShortcut in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "shared/IPathFollowerState.h"
#include "hknpCollisionTypes.h"

// @f4 0x1425693f0  bspathfinding/PathFollowerStateShortcut.cpp:52
struct Ref {
 virtual void Delete(unsigned); virtual void slot1(); virtual void getClassType(); virtual void Release();
 union { long refs; struct { unsigned short count, flags; }; };
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop() { if(flags) { long old,next; do { old=refs; next=(old&0xffff0000)|((old-1)&0xffff); } while(_InterlockedCompareExchange(&refs,next,old)!=old); if((unsigned short)next==0) Release(); } }
};

extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern void* PathFollowerStateShortcut_vftable[];
struct Object {void** vtable;void* unknown;Ref* ref;void IPathFollowerState_dtor();void PathFollowerStateShortcut_dtor();};
void Object::PathFollowerStateShortcut_dtor(){vtable=PathFollowerStateShortcut_vftable;{Context context(0x32);if(ref)ref->Drop();ref=0;}if(ref)ref->Drop();ref=0;IPathFollowerState_dtor();}

// @f4 0x142569b40  bspathfinding/PathFollowerStateShortcut.cpp:75
// This unit's copy of the internal-linkage header constant fBS2HkScaleSC (1 / Havok scale), set at startup.
extern const float fBS2HkScaleSC_PathFollowerStateShortcut;


class hknpSphereShape : public hknpShape
{
public:
    static hknpSphereShape* __cdecl createSphereShape(const hkVector4f& center, float radius);
};



struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQuery
{
    hkUint64 uiUnknown00;  // meaning unknown
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;   // 20
    hkcdRay m_ray;                      // 30
    hkPadSpu<float> m_accuracy;           // 60
    hkPadSpu<float> m_startTolerance;     // 64
    hkPadSpu<float> m_hitTolerance;       // 68
    hkPadSpu<const hknpBody*> m_body;     // 70
};

struct bhkCollisionQueryResultHandle
{
    bhkCollisionQueryResultHandle();

    hkUint64 uiUnknown00;   // meaning unknown
};

class bhkCollisionQueryRequest
{
public:
    bhkCollisionQueryRequest(const hknpShapeCastQuery& arQuery, const hkRotationf& arRotation, unsigned char aucType);

    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    hkUint64 CustomCollideLayers;
    hkRefPtr<const hknpShape> spShape;
    unsigned int uiFilter;
    unsigned int uiFlags;
    unsigned int uiResultIdx;
};

namespace bhkCollisionQuery
{
bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest& arRequest);
}

class PathFollowerStateShortcut : public IPathFollowerState
{
private:
    void SubmitTrace(const NiPoint3& arOrigin, const NiPoint3& arTarget, float afRadius, unsigned int auiCollisionFilter);

    bhkCollisionQueryResultHandle hCastResult;   // 08
    hkRefPtr<hknpSphereShape> spCastShape;       // 10
};

// src: PC_PDB_2019 0x142569b40
void PathFollowerStateShortcut::SubmitTrace(const NiPoint3& arOrigin, const NiPoint3& arTarget, float afRadius,
                                            unsigned int auiCollisionFilter)
{
    if (!spCastShape) {
        const float fRadius = fBS2HkScaleSC_PathFollowerStateShortcut * afRadius;  // Q14: A local selects the original reference-count registers.
        spCastShape.setAndDontIncrementRefCount(hknpSphereShape::createSphereShape(hkVector4f::getZero(), fRadius));
    }
    const float fScale = fBS2HkScaleSC_PathFollowerStateShortcut;  // one load of the scale for the convex radius and both endpoints, as the original
    spCastShape->m_convexRadius = afRadius * fScale;

    hkVector4f from;
    from(0) = arOrigin.x * fScale;
    from(1) = arOrigin.y * fScale;
    from(2) = arOrigin.z * fScale;
    from(3) = 0.0f;
    hkVector4f to;
    to(0) = arTarget.x * fScale;
    to(1) = arTarget.y * fScale;
    to(2) = arTarget.z * fScale;
    to(3) = 0.0f;

    hknpShapeCastQuery query;
    query.m_filterData.m_userData = 0;
    query.uiUnknown00 = 0;
    query.m_filterData.m_materialId.m_value = hknpMaterialId::InvalidValue;
    query.m_levelOfDetail = 0;
    query.m_shape = spCastShape;
    query.m_body = 0;
    query.m_accuracy = 0.001f;
    query.m_startTolerance = 0.0f;
    query.m_hitTolerance = 0.0f;

    hkVector4f direction;
    direction.setSub(to, from);
    direction.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    query.m_ray.m_origin = from;
    query.m_ray.m_direction = direction;
    query.m_ray.m_invDirection = inverse;

    query.m_filterData.m_collisionFilterInfo = auiCollisionFilter;

    hkRotationf rot;
    rot.setIdentity();
    bhkCollisionQueryRequest req(query, rot, 1);
    hCastResult = bhkCollisionQuery::RequestQuery(req);
}
