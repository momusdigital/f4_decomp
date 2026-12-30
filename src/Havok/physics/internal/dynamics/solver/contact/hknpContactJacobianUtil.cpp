// Functions of Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x141894570  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:47
namespace ns_hknpContactJacobianUtil_getBodyIdA {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};


Object2* hknpContactJacobianUtil_getBodyIdA(Object2* apArg1, void* solverType, Object* jac)
{
    apArg1->m0 = jac->m8;
    return apArg1;
}
}   // namespace ns_hknpContactJacobianUtil_getBodyIdA

// @f4 0x141894580  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:59
namespace ns_hknpContactJacobianUtil_getBodyIdB {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
};


Object2* hknpContactJacobianUtil_getBodyIdB(Object2* apArg1, void* solverType, Object* jac)
{
    apArg1->m0 = jac->mc;
    return apArg1;
}
}   // namespace ns_hknpContactJacobianUtil_getBodyIdB

// @f4 0x141894590  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:71
namespace ns_hknpContactJacobianUtil_getShapeKeyA {
namespace hknpContactSolverType {
enum Enum {
    kNone = 0,
    kSimple = 1
};
}

struct hknpContactJacobian {
    void* unk00;
    void* unk08;
    uint32_t field10;
};

extern "C" void* hknpStreamContactJacobianUtil_getJacModHdr(const hknpContactJacobian* jac);
extern "C" void* hknpStreamContactJacobianUtil_getJacModMfoldData(void* jm);

namespace hknpContactJacobianUtil {

// src: PC_PDB_2019 0x141894590
unsigned int getShapeKeyA(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jac)
{
    if (solverType == hknpContactSolverType::kSimple) return jac->field10;
    void* jm = hknpStreamContactJacobianUtil_getJacModHdr(jac);
    return *(unsigned int*)hknpStreamContactJacobianUtil_getJacModMfoldData(jm);
}

}
}   // namespace ns_hknpContactJacobianUtil_getShapeKeyA

// @f4 0x1418945c0  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:87
extern uint64_t hknpStreamContactJacobianUtil_getJacModHdr(uint64_t);
extern uint64_t hknpStreamContactJacobianUtil_getJacModMfoldData(uint64_t);

uint32_t hknpContactJacobianUtil_getShapeKeyB(int solverType,int64_t jac)
{
  uint64_t jacModHdr;
  int64_t jacModMfoldData;

  if (solverType == 1) {
    return *(uint32_t *)(jac + 0x14);
  }
  jacModHdr = hknpStreamContactJacobianUtil_getJacModHdr((uint64_t)(jac));
  jacModMfoldData = hknpStreamContactJacobianUtil_getJacModMfoldData((uint64_t)(jacModHdr));
  return *(uint32_t *)(jacModMfoldData + 4);
}

// @f4 0x1418945f0  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:321
bool hknpStreamContactJacobianUtil_getCellIndexA(void*, void*);

bool hknpContactJacobianUtil_getCellIndexA(int mode, void* first, void* second) {
    if (mode == 1)
        return *(bool*)((char*)second + 0x18);
    return hknpStreamContactJacobianUtil_getCellIndexA(first, second);
}

// @f4 0x141894610  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:334
namespace ns_hknpContactJacobianUtil_getCellIndexB {
// src: PC_PDB_2019 0x141894610

class hknpWorld;

struct hknpStreamContactJacobian
{
    unsigned char pad00[0x19];
    unsigned char m_cellIndexB;   // 0x19
};

class hknpContactSolverType
{
public:
    enum Enum
    {
        SOLVER_TYPE_0,
        SOLVER_TYPE_1
    };
};

extern unsigned char hknpStreamContactJacobianUtil_getCellIndexB(const hknpWorld* world,
                                   const hknpStreamContactJacobian* jac);

class hknpContactJacobianUtil
{
public:
    static unsigned char getCellIndexB(hknpContactSolverType::Enum solverType,
                                       const hknpWorld* world,
                                       const hknpStreamContactJacobian* jac);
};

unsigned char hknpContactJacobianUtil::getCellIndexB(hknpContactSolverType::Enum solverType,
                                                     const hknpWorld* world,
                                                     const hknpStreamContactJacobian* jac)
{
    if (solverType == hknpContactSolverType::SOLVER_TYPE_1)
        return jac->m_cellIndexB;

    return hknpStreamContactJacobianUtil_getCellIndexB(world, jac);
}
}   // namespace ns_hknpContactJacobianUtil_getCellIndexB

// @f4 0x141894630  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:248
namespace ns_hknpContactJacobianUtil_getNumContactPoints {
struct Object;

struct Object
{
    uint8_t pad0[0x2];
    unsigned char m2; // +0x2
    uint8_t pad3[0x19];
    unsigned char m1c; // +0x1c
};


int hknpContactJacobianUtil_getNumContactPoints(int solverType, Object* jac)
{
    if (solverType == hknpContactSolverType::MX)
    {
        return jac->m1c;
    }
    return jac->m2;
}
}   // namespace ns_hknpContactJacobianUtil_getNumContactPoints

// @f4 0x141894650  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:103
namespace ns_hknpContactJacobianUtil_getManifoldType {
struct Object;

struct Object
{
    uint8_t pad0[0x5];
    unsigned char m5; // +0x5
    uint8_t pad6[0x14];
    unsigned char m1a; // +0x1a
};


int hknpContactJacobianUtil_getManifoldType(int solverType, Object* jac)
{
    if (solverType == hknpContactSolverType::MX)
    {
        return jac->m1a;
    }
    return jac->m5;
}
}   // namespace ns_hknpContactJacobianUtil_getManifoldType

// @f4 0x141894670  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:347
struct hknpStreamContactJacobian;
struct hknpContactJacobian;

struct hknpStreamContactJacobianUtil
{
	static int getTotalSize(const hknpStreamContactJacobian* jac);
};

// src: PC_PDB_2019 0x141894670
int hknpContactJacobianUtil_getTotalSize(int solverType, const hknpContactJacobian* jac)
{
	if (solverType == 1)
		return 0x150;
	return hknpStreamContactJacobianUtil::getTotalSize((const hknpStreamContactJacobian*)jac);
}

// @f4 0x141894690  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:260
extern void hknpStreamContactJacobianUtil_disableContact(uint64_t);
extern void hknpMxContactJacobianUtil_disableContacts(uint64_t, uint64_t);

void hknpContactJacobianUtil_disableContacts(int solverType,uint64_t jac)
{
  if (solverType == 1) {
    hknpMxContactJacobianUtil_disableContacts((uint64_t)(jac), (uint64_t)(0));
    return;
  }
  hknpStreamContactJacobianUtil_disableContact((uint64_t)(jac));
  return;
}

// @f4 0x1418946b0  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:296
namespace ns_hknpContactJacobianUtil_setMaxImpulse {
// src: PC_PDB_2019 0x1418946b0
// hknpContactJacobianUtil::setMaxImpulse

struct hknpContactSolverType
{
    enum Enum
    {
        SOLVER_STREAM = 0,
        SOLVER_MX = 1
    };
};

struct hknpContactJacobian
{
};

template <int N>
struct hknpMxContactJacobianBase : hknpContactJacobian
{
};

struct hknpStreamContactJacobian : hknpContactJacobian
{
};

namespace hknpMxContactJacobianUtil
{
void setMaxImpulse(hknpMxContactJacobianBase<1>* jac, int bodyIndex, float impulse);
}

class hknpStreamContactJacobianUtil
{
public:
    static void setMaxImpulse(hknpStreamContactJacobian* jac, float impulse);
};

namespace hknpContactJacobianUtil
{
void setMaxImpulse(hknpContactSolverType::Enum solverType, hknpContactJacobian* jac, float impulse);
}

void hknpContactJacobianUtil::setMaxImpulse(hknpContactSolverType::Enum solverType, hknpContactJacobian* jac, float impulse)
{
    if (solverType == hknpContactSolverType::SOLVER_MX)
        hknpMxContactJacobianUtil::setMaxImpulse(static_cast<hknpMxContactJacobianBase<1>*>(jac), 0, impulse);
    else
        hknpStreamContactJacobianUtil::setMaxImpulse(static_cast<hknpStreamContactJacobian*>(jac), impulse);
}
}   // namespace ns_hknpContactJacobianUtil_setMaxImpulse

// @f4 0x1418946e0  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:172
struct ScaleTarget
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    float unkE0;
    float unkE4;
    float unkE8;
    uint32_t unkEC;
    float unkF0;
    float unkF4;
    float unkF8;
};

void hknpStreamContactJacobianUtil_scaleFriction(ScaleTarget* target, float scaleA, float scaleB);

void hknpContactJacobianUtil_scaleFriction(int mode, ScaleTarget* target, float scaleA, float scaleB)
{
    if (mode == 1)
    {
        target->unkF0 *= scaleB;
        target->unkF4 *= scaleB;
        target->unkF8 *= scaleB;
        target->unkE0 *= scaleA;
        target->unkE4 *= scaleA;
        target->unkE8 *= scaleA;
    }
    else
    {
        hknpStreamContactJacobianUtil_scaleFriction(target, scaleA, scaleB);
    }
}

// @f4 0x141894770  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:206
extern "C" void hknpMxContactJacobianUtil_scaleEffectiveMass(void* object, int32_t mode, float* value);
extern "C" void hknpStreamContactJacobianUtil_scaleEffectiveMass(void* object, float value);

void hknpContactJacobianUtil_scaleEffectiveMass(int32_t mode, void* object, float value)
{
    if (mode == 1)
    {
        __declspec(align(16)) float values[4];
        __m128 v = _mm_set1_ps(value);
        _mm_store_ps(values, v);
        hknpMxContactJacobianUtil_scaleEffectiveMass(object, 0, values);
    }
    else
    {
        hknpStreamContactJacobianUtil_scaleEffectiveMass(object, value);
    }
}

// @f4 0x1418947c0  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:219
extern "C" void hknpMxContactJacobianUtil_scalePenetrations(void* object, int32_t mode, float* value);
extern "C" void hknpStreamContactJacobianUtil_scalePenetrations(void* object, float value);

void hknpContactJacobianUtil_scalePenetrations(int32_t mode, void* object, float value)
{
    if (mode == 1)
    {
        __declspec(align(16)) float values[4];
        __m128 v = _mm_set1_ps(value);
        _mm_store_ps(values, v);
        hknpMxContactJacobianUtil_scalePenetrations(object, 0, values);
    }
    else
    {
        hknpStreamContactJacobianUtil_scalePenetrations(object, value);
    }
}

// @f4 0x141894810  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:308
namespace ns_hknpContactJacobianUtil_scaleAngularPart {

struct hknpContactJacobian;
struct hknpMxContactJacobianBase;
struct hknpStreamContactJacobian;

namespace hknpContactSolverType
{
    enum Enum
    {
        STREAM = 0,
        MX = 1
    };
}

struct hknpContactJacobianUtil
{
    static void scaleAngularPart(hknpContactSolverType::Enum solverType, hknpContactJacobian* jac, hknpBodyId bodyId, float effMassFactor, float frictionFactor);
};

void hknpMxContactJacobianUtil_scaleAngularPart(hknpMxContactJacobianBase* jac, int index, hknpBodyId bodyId, const hkVector4f& effMassFactorVect, float frictionFactor);
void hknpStreamContactJacobianUtil_scaleAngularPart(hknpStreamContactJacobian* jac, hknpBodyId bodyId, float effMassFactor, float frictionFactor);

// src: PC_PDB_2019 0x141894810
void hknpContactJacobianUtil::scaleAngularPart(hknpContactSolverType::Enum solverType, hknpContactJacobian* jac, hknpBodyId bodyId, float effMassFactor, float frictionFactor)
{
    if (solverType == hknpContactSolverType::MX)
    {
        hkVector4f effMassFactorVect;
        effMassFactorVect.setAll(effMassFactor);
        float friction = frictionFactor;
        hknpMxContactJacobianUtil_scaleAngularPart((hknpMxContactJacobianBase*)jac, 0, bodyId, effMassFactorVect, friction);
    }
    else
    {
        float effMass = effMassFactor;
        hknpStreamContactJacobianUtil_scaleAngularPart((hknpStreamContactJacobian*)jac, bodyId, effMass, frictionFactor);
    }
}
}   // namespace ns_hknpContactJacobianUtil_scaleAngularPart

// @f4 0x141894870  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:23
void* hknpStreamContactJacobianUtil_getPointEffMass(void* base, int index);

void* hknpContactJacobianUtil_accessPointEffectiveMass(int type, void* base, int index)
{
    if (type == 1)
        return (uint8_t*)base + 0x70 + ((int64_t)index << 5);

    return hknpStreamContactJacobianUtil_getPointEffMass(base, index);
}

// @f4 0x1418948a0  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:35
void* hknpStreamContactJacobianUtil_getPointRhs(void* base, int index);

void* hknpContactJacobianUtil_accessPointRhs(int kind, void* base, int index)
{
    if (kind == 1)
        return (char*)base + ((int64_t)index << 5) + 0x74;

    return hknpStreamContactJacobianUtil_getPointRhs(base, index);
}

// @f4 0x1418948d0  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:284
namespace ns_hknpContactJacobianUtil_setManifoldCollisionCache {
struct hknpManifoldCollisionCache;
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    void* m38; // +0x38
};


void hknpContactJacobianUtil_setManifoldCollisionCache(int solverType, Object* jac, hknpManifoldCollisionCache* cache)
{
    if (solverType == hknpContactSolverType::MX)
    {
        jac->m28 = cache;
        return;
    }
    jac->m38 = cache;
}
}   // namespace ns_hknpContactJacobianUtil_setManifoldCollisionCache

// @f4 0x1418948f0  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:144
struct FlagObject
{
    uint8_t unk00[0x30];
    uint8_t flags;
};

void hknpStreamContactJacobianUtil_enableSticky(FlagObject* object, uint8_t value);

void hknpContactJacobianUtil_enableStickiness(int mode, FlagObject* object, uint8_t value)
{
    if (mode == 1)
    {
        if (value)
            object->flags &= 0xFE;
        else
            object->flags |= 1;
        return;
    }

    hknpStreamContactJacobianUtil_enableSticky(object, value);
}

// @f4 0x141894920  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:158
namespace ns_hknpContactJacobianUtil_setSurfaceVelocity {
// addr: 0x141894920
// src: public Havok Physics names (callee symbols hknpMxContactJacobianUtil::setSurfaceVelocity and hknpStreamContactJacobianUtil::setSurfaceVelocity)

struct hknpSolverInfo;
struct hknpManifoldCollisionCache;
struct hknpStreamContactJacobian;
class hkVector4f;

template <int N>
struct hknpMxContactJacobianBase;

// Leading part of the Mx contact jacobian, up to its collision cache pointer.
struct MxJacobianHeader
{
    char pad00[0x28];
    hknpManifoldCollisionCache* m_collisionCache;
};

namespace hknpMxContactJacobianUtil
{
    void setSurfaceVelocity(const hknpSolverInfo& solverInfo, hknpManifoldCollisionCache* __restrict cache, hknpMxContactJacobianBase<1>* __restrict jacobian, int index, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
}

// hknpStreamContactJacobianUtil::setSurfaceVelocity (static member)
void hknpStreamContactJacobianUtil_setSurfaceVelocity(const hknpSolverInfo& solverInfo, hknpStreamContactJacobian* jacobian, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);

// Sets the surface velocity on a contact jacobian of either layout.
void hknpContactJacobianUtil_setSurfaceVelocity(int solverType, void* jac, const hknpSolverInfo& solverInfo, const hkVector4f& linVel, const hkVector4f& angVel)
{
    if (solverType == hknpContactSolverType::MX)
    {
        MxJacobianHeader* header = (MxJacobianHeader*)jac;
        hknpMxContactJacobianUtil::setSurfaceVelocity(solverInfo, header->m_collisionCache, (hknpMxContactJacobianBase<1>*)jac, 0, linVel, angVel);
    }
    else
    {
        hknpStreamContactJacobianUtil_setSurfaceVelocity(solverInfo, (hknpStreamContactJacobian*)jac, linVel, angVel);
    }
}
}   // namespace ns_hknpContactJacobianUtil_setSurfaceVelocity

// @f4 0x141894970  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:234
void hknpMxContactJacobianUtil_calculateContactPointsPosition(void* first, void* second, void* third, void* fourth, void* fifth);
void hknpStreamContactJacobianUtil_calculateContactPointsPosition(void* first, void* second, void* third, void* fourth, void* fifth);

void hknpContactJacobianUtil_calculateContactPointsPosition(int mode, void* jac, void* solverInfo, void* motionA, void* motionB, void* manifoldOut)
{
    if (mode == 1) {
        hknpMxContactJacobianUtil_calculateContactPointsPosition(solverInfo, jac, motionA, motionB, manifoldOut);
        return;
    }
    hknpStreamContactJacobianUtil_calculateContactPointsPosition(solverInfo, jac, motionA, motionB, manifoldOut);
}

// @f4 0x1418949b0  Havok/physics/internal/dynamics/solver/contact/hknpContactJacobianUtil.cpp:116
namespace ns_hknpContactJacobianUtil_getProjVelDiff {
// src: PC_PDB_2019 0x1418949b0 (function and parameter names, local names)
namespace hknpContactSolverType { enum Enum { STREAM = 0, NORMAL = 1 }; }


namespace hknpContactJacobianTypes
{
    // src: PDB 1.10.155 (ContactPointData<1>: m_angular at 0x00, m_effectiveMass at 0x10 and m_rhs at 0x14, the size 0x20; the padding is written out here)
    template <int kPointCount>
    struct ContactPointData
    {
        hkHalf m_angular[kPointCount][8];
        float m_effectiveMass[kPointCount];
        float m_rhs[kPointCount];
        uint8_t unknown018[8];
    };
}

// ours: a stand-in for hknpContactJacobian, which the PDB declares without a record; the four contact points' data at 0x60 with a 0x20 stride is read from the instructions and unproven beyond the offsets and stride the loads use
struct hknpContactJacobian
{
    uint8_t unknown000[0x60];
    hknpContactJacobianTypes::ContactPointData<1> m_contactPointData[4];
    uint8_t unknown0e0[0x70];
};

struct hknpStreamContactJacobian;

// src: PC_PDB_2019 (hknpStreamContactJacobianUtil::getProjVelDiff 0x1416b2ae0)
class hknpStreamContactJacobianUtil
{
public:
    static void getProjVelDiff(const hknpStreamContactJacobian* jac, int numPoints, const hknpMotion& motionA, const hknpMotion& motionB, hkSimdFloat32* velocities);
};

// src: PDB 1.10.155 (the static member function getProjVelDiff with its parameters; the PDB has no record of the class itself)
class hknpContactJacobianUtil
{
public:
    static void getProjVelDiff(hknpContactSolverType::Enum solverType, hknpContactJacobian const* jac, hknpMotion const& motionA, hknpMotion const& motionB, hkVector4f const& normal, hkSimdFloat32* velocities);
};

// hknpContactJacobianUtil::getNumContactPoints (src: PC_PDB_2019 0x141894630)
int hknpContactJacobianUtil_getNumContactPoints(hknpContactSolverType::Enum solverType, hknpContactJacobian const* jac);

// ours: each contact point packs its two angular vectors as eight half floats in one 16-byte slot; the pair type and its unpack helper below are written here
struct AngularPair
{
    hkVector4f lo;
    hkVector4f hi;
};

static inline AngularPair unpackManifoldAngular(const hknpContactJacobianTypes::ContactPointData<1>& point)
{
    AngularPair out;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(point.m_angular[0], &out.lo, &out.hi);
    return out;
}

// src: PC_PDB_2019 0x1418949b0
void hknpContactJacobianUtil::getProjVelDiff(hknpContactSolverType::Enum solverType, hknpContactJacobian const* jac, hknpMotion const& motionA, hknpMotion const& motionB, hkVector4f const& normal, hkSimdFloat32* velocities)
{
    const hknpMotion* pMotionB = &motionB; // Q14: pointer to the second motion, kept for the bytes (the PDB lists no such local); 479 B with it, 468 B without (the last two angular products fold their memory operand into the multiply)
    int numPoints = hknpContactJacobianUtil_getNumContactPoints(solverType, jac);
    if (solverType == hknpContactSolverType::NORMAL)
    {
        hkVector4f linDiff;
        linDiff.setSub(motionA.m_linearVelocity, pMotionB->m_linearVelocity);
        hkVector4f linDiffProjected;
        linDiffProjected.setMul(linDiff, normal);

        const AngularPair normalAng = unpackManifoldAngular(jac->m_contactPointData[0]);
        const AngularPair tangentAng = unpackManifoldAngular(jac->m_contactPointData[1]);
        const AngularPair bitangentAng = unpackManifoldAngular(jac->m_contactPointData[2]);
        const AngularPair rollingAng = unpackManifoldAngular(jac->m_contactPointData[3]);

        hkVector4f vel;
        vel.setAddMul(linDiffProjected, normalAng.lo, motionA.m_angularVelocity);
        vel.addMul(normalAng.hi, pMotionB->m_angularVelocity);
        velocities[0] = vel.horizontalAdd<3>();

        vel.setAddMul(linDiffProjected, tangentAng.lo, motionA.m_angularVelocity);
        vel.addMul(tangentAng.hi, pMotionB->m_angularVelocity);
        velocities[1] = vel.horizontalAdd<3>();

        vel.setAddMul(linDiffProjected, bitangentAng.lo, motionA.m_angularVelocity);
        vel.addMul(bitangentAng.hi, pMotionB->m_angularVelocity);
        velocities[2] = vel.horizontalAdd<3>();

        vel.setAddMul(linDiffProjected, rollingAng.lo, motionA.m_angularVelocity);
        vel.addMul(rollingAng.hi, pMotionB->m_angularVelocity);
        velocities[3] = vel.horizontalAdd<3>();
    }
    else
    {
        hknpStreamContactJacobianUtil::getProjVelDiff(reinterpret_cast<const hknpStreamContactJacobian*>(jac), numPoints, motionA, motionB, velocities);
    }
}
}   // namespace ns_hknpContactJacobianUtil_getProjVelDiff
