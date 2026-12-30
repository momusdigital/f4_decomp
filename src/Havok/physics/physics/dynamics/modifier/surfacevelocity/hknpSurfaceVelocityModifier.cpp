// Functions of Havok/physics/physics/dynamics/modifier/surfacevelocity/hknpSurfaceVelocityModifier in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "hknpCollisionTypes.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include "types/hknpSurfaceVelocity.h"

// @f4 0x14177f8d0  Havok/physics/physics/dynamics/modifier/surfacevelocity/hknpSurfaceVelocityModifier.cpp:67
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpSurfaceVelocityModifier_vftable[];

Object* hknpSurfaceVelocityModifier_ctor(Object* apArg1)
{
    apArg1->m0 = hknpSurfaceVelocityModifier_vftable;
    return apArg1;
}

// @f4 0x14177f8f0  Havok/physics/physics/dynamics/modifier/surfacevelocity/hknpSurfaceVelocityModifier.cpp:113
extern void computeSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpContactJacobianUtil_setSurfaceVelocity(uint32_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpSurfaceVelocityModifier_postContactJacobianSetup(uint64_t self,int64_t tl,uint64_t solverInfo,uint64_t cdBodyA, uint64_t cdBodyB,uint64_t cacheConst,uint64_t manifold,uint64_t jac)
{
  uint8_t buffer28 [16];
  uint8_t buffer18 [16];

  computeSurfaceVelocity((uint64_t)(tl), (uint64_t)(solverInfo), (uint64_t)(cdBodyA), (uint64_t)(cdBodyB), (uint64_t)(manifold), (uint64_t)(buffer18), (uint64_t)(buffer28));
  hknpContactJacobianUtil_setSurfaceVelocity((uint32_t)(*(uint32_t *)(tl + 0x40)), (uint64_t)(jac), (uint64_t)(solverInfo), (uint64_t)(buffer18), (uint64_t)(buffer28));
  return;
}

// @f4 0x14177f970  Havok/physics/physics/dynamics/modifier/surfacevelocity/hknpSurfaceVelocityModifier.cpp:125
extern void hknpStreamContactJacobianUtil_setSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpStreamContactJacobianUtil_calculateContactPointsPosition(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void computeSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpSurfaceVelocityModifier_postContactJacobianReused(uint64_t self,uint64_t tl,uint64_t solverInfo,int64_t cdBodyA, int64_t cdBodyB,uint64_t cache,uint64_t jac)
{
  uint8_t buffer128 [16];
  uint8_t buffer118 [16];
  uint8_t buffer108 [256];

  hknpStreamContactJacobianUtil_calculateContactPointsPosition((uint64_t)(solverInfo), (uint64_t)(jac), (uint64_t)(*(uint64_t *)(cdBodyA + 0x10)), (uint64_t)(*(uint64_t *)(cdBodyB + 0x10)), (uint64_t)(buffer108));
  computeSurfaceVelocity((uint64_t)(tl), (uint64_t)(solverInfo), (uint64_t)(cdBodyA), (uint64_t)(cdBodyB), (uint64_t)(buffer108), (uint64_t)(buffer128), (uint64_t)(buffer118));
  hknpStreamContactJacobianUtil_setSurfaceVelocity((uint64_t)(solverInfo), (uint64_t)(jac), (uint64_t)(buffer128), (uint64_t)(buffer118));
  return;
}

// @f4 0x14177fa30  Havok/physics/physics/dynamics/modifier/surfacevelocity/hknpSurfaceVelocityModifier.cpp:77
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_computeSurfaceVelocity {
#define HK_DISABLE_MATH_CONSTRUCTORS



class hknpMaterial
{
public:
    hkStringPtr name;
    hkUint32 isExclusive;
    hkUint32 flags;
    hkUint8 triggerType;
    hkUFloat8 triggerManifoldTolerance;
    hkHalf dynamicFriction;
    hkHalf staticFriction;
    hkHalf restitution;
    hkUint8 frictionCombinePolicy;
    hkUint8 restitutionCombinePolicy;
    hkHalf weldingTolerance;
    float maxContactImpulse;
    float fractionOfClippedImpulseToApply;
    hkUint8 massChangerCategory;
    hkHalf massChangerHeavyObjectFactor;
    hkHalf softContactForceFactor;
    hkHalf softContactDampFactor;
    hkUFloat8 softContactSeperationVelocity;
    hkRefPtr<hknpSurfaceVelocity> surfaceVelocity;
};

class hknpBody
{
public:
    hkTransformf transform;
};

struct hknpCdBodyBase
{
    const hknpBody* body;
    const hknpBodyQuality* uiUnknown08; // meaning unknown
    const hknpMotion* motion;
    const hknpShape* uiUnknown18; // meaning unknown
    const hknpMaterial* material;
};

struct hkcdManifold4
{
    int numPoints;
    hkVector4f normal;
    hkVector4f uiUnknown20; // meaning unknown
    hkVector4f distances;
    hkVector4f positions[4];
};

// src: PC_PDB_2019 0x14177fa30
void computeSurfaceVelocity(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo,
    const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, const hkcdManifold4& manifold,
    hkVector4f& linVel4, hkVector4f& angVel4)
{
    hkVector4f pivot = manifold.positions[0];
    for (int i = 1; !(manifold.numPoints <= i); ++ i)
    {
        pivot.add(manifold.positions[i]);
    }
    pivot.mul(hkVector4f::getConstant(hkVectorConstant(HK_QUADREAL_INV_0 + manifold.numPoints)));
    linVel4.setZero();
    angVel4.setZero();
    if (nullptr !=(cdBodyB.material->surfaceVelocity))
    {
        cdBodyB.material->surfaceVelocity->calcSurfaceVelocity(pivot, manifold.normal, cdBodyB.body->transform, & linVel4, & angVel4);
        linVel4.setNeg < 4 >(linVel4);
        angVel4.setNeg < 4 >(angVel4);
    }
    if (cdBodyA.material->surfaceVelocity)
    {
        hkVector4f l, a;
        cdBodyA.material->surfaceVelocity->calcSurfaceVelocity(pivot, manifold.normal, cdBodyA.body->transform, & l, & a);
        linVel4.add(l);
        hkVector4f tv = angVel4;
        angVel4 = a;
        angVel4.add(tv);
    }
}
}   // namespace ns_computeSurfaceVelocity
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14177fb60  Havok/physics/physics/dynamics/modifier/surfacevelocity/hknpSurfaceVelocityModifier.h:20
namespace ns_hknpSurfaceVelocityModifier_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpSurfaceVelocityModifier_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hknpSurfaceVelocityModifier_operator_delete

// @f4 0x14177fba0
namespace ns_hknpSurfaceVelocityModifier_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpSurfaceVelocityModifier_scalar_deleting_dtor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace ns_hknpSurfaceVelocityModifier_scalar_deleting_dtor

// @f4 0x14177fbe0  Havok/physics/physics/dynamics/modifier/surfacevelocity/hknpSurfaceVelocityModifier.h:29
struct Obj
{
    int hknpSurfaceVelocityModifier_getEnabledFunctions();
};

int Obj::hknpSurfaceVelocityModifier_getEnabledFunctions()
{
    return 0xc;
}
