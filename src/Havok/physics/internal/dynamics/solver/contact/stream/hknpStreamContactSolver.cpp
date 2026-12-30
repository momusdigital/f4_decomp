// Functions of Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "hknpSolverInfo.h"
#include "hknpCollisionTypes.h"
#include "shared/Stats.h"
#include "fields/hknpCsContactJacWriter.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpStreamContactJacobianUtil.h"

// @f4 0x1416b2a20  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:313
extern int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

void *hknpStreamContactJacobianUtil_getJacModHdr(void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint8_t third = bytes[3];
  uint8_t second = bytes[2];
  int offset = StreamContactSolver_sizeoOfJacFriction_frictionDataSize[third] + ((second + 2) << 5);
  return static_cast<char *>(object) + offset;
}

// @f4 0x1416b2a50  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:346
namespace ns_hknpStreamContactJacobianUtil_getJacModSurfaceVel {
// Stand-in (Q5 flagged until include/ has the class).
struct JacModHdr {
    uint32_t f00;       // +0x00
    uint8_t f04;        // +0x04

    JacModHdr* hknpStreamContactJacobianUtil_getJacModSurfaceVel();
};

JacModHdr* JacModHdr::hknpStreamContactJacobianUtil_getJacModSurfaceVel()
{
    return (JacModHdr*)((char*)this + (f04 ? 0x10 : 0));
}
}   // namespace ns_hknpStreamContactJacobianUtil_getJacModSurfaceVel

// @f4 0x1416b2a70  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:335
// Reasoned: the address of a part chosen by two flags in the byte at 0x04 (16 bytes each).
struct hknpStreamContactJacobianUtil_getJacModInertiaFactor_Object
{
    void* hknpStreamContactJacobianUtil_getJacModInertiaFactor();

    uint32_t unk00;
    uint8_t  flags; // 0x04
};

void* hknpStreamContactJacobianUtil_getJacModInertiaFactor_Object::hknpStreamContactJacobianUtil_getJacModInertiaFactor()
{
    uint8_t f = flags;
    int32_t offset = (f ? 0x10 : 0) + (int32_t)(((uint64_t)f << 3) & 0x10);
    return (char*)this + offset;
}

// @f4 0x1416b2aa0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:324
namespace ns_hknpStreamContactJacobianUtil_getJacModMfoldData {
namespace hknpStreamContactSolverTypes {
struct __declspec(align(16)) JacModHdr {
    hkUint32 m_enabledModifiers;
    unsigned char m_modifierFlags;
};
static_assert(sizeof(JacModHdr) == 16, "Jacobian modifier header stride");

struct JacModMfoldData;
}

class hknpStreamContactJacobianUtil {
public:
    static hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(
        const hknpStreamContactSolverTypes::JacModHdr* header);
};

// src: PC_PDB_2019 0x1416b2aa0
hknpStreamContactSolverTypes::JacModMfoldData* hknpStreamContactJacobianUtil::getJacModMfoldData(
    const hknpStreamContactSolverTypes::JacModHdr* jmh)
{
    const unsigned char flags = jmh->m_modifierFlags;
    const hk_size_t blockSize = sizeof(hknpStreamContactSolverTypes::JacModHdr);
    const int headerBytes = flags ? static_cast<int>(blockSize) : 0;
    const int surfaceVelocityBytes = static_cast<int>(hkUlong(flags) << 3) & static_cast<int>(blockSize);
    const int otherModifierBytes = static_cast<int>(hkUlong(flags) << 4) & static_cast<int>(blockSize);
    const int offset = surfaceVelocityBytes + otherModifierBytes + headerBytes;
    return reinterpret_cast<hknpStreamContactSolverTypes::JacModMfoldData*>(
        reinterpret_cast<unsigned char*>(const_cast<hknpStreamContactSolverTypes::JacModHdr*>(jmh)) + offset);
}
}   // namespace ns_hknpStreamContactJacobianUtil_getJacModMfoldData

// @f4 0x1416b2b50  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:373
// src: reasoned; the address of the +0xc part of 32-byte record i + 2. Name unknown.
void* hknpStreamContactJacobianUtil_getPointEffMass(char* object, int index)
{
    return object + 0xc + ((index + 2) << 5);
}

// @f4 0x1416b2b70  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:383
// src: reasoned - constant getter
int hknpStreamContactJacobianUtil_getPointEffMassStride()
{
    return 0x20;
}

// @f4 0x1416b2b80  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:390
// src: reasoned; the address of the +0x1c part of 32-byte record i + 2. Name unknown.
void* hknpStreamContactJacobianUtil_getPointRhs(char* object, int index)
{
    return object + 0x1c + ((index + 2) << 5);
}

// @f4 0x1416b2ba0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:400

struct hknpStreamContactJacobian;
struct Object2;

struct hknpStreamContactJacobian
{
    uint8_t pad0[0x2];
    unsigned char m_numPoints; // +0x2
    unsigned char m_frictionType; // +0x3
};

struct Object2
{
    uint8_t pad0[0xc];
    float mc; // +0xc
    uint8_t pad10[0xc];
    float m1c; // +0x1c
    uint8_t pad20[0x1c];
    float m3c; // +0x3c
    uint8_t pad40[0xc];
    float m4c; // +0x4c
    uint8_t pad50[0x1c];
    float m6c; // +0x6c
    uint8_t pad70[0xc];
    float m7c; // +0x7c
};


void hknpStreamContactJacobianUtil::scaleFriction(hknpStreamContactJacobian* apArg1, float apArg2, float apArg3)
{
    if (3 <= apArg1->m_frictionType)
    {
        Object2* sub = (Object2*)((uint8_t*)apArg1 + ((__int64)((apArg1->m_numPoints + 2) << 5)));
        float value4 = sub->m4c * apArg2;
        sub->m1c = apArg2 * sub->m1c;
        sub->m4c = value4;
        (&sub->m6c)[0] = (apArg2 * sub->m6c);
        {
            float value6 = apArg3 * (&sub->m3c)[0];
            sub->mc = sub->mc * apArg3;
            (&sub->m3c)[0] = value6;
            sub->m7c = apArg3 * (&sub->m7c)[0];
        }
    }
}


// @f4 0x1416b2c10  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:418
namespace ns_hknpStreamContactJacobianUtil_disableContact {
struct hknpStreamContactJacobian {
    uint32_t unk00;
    uint8_t m_modTypes;
    uint8_t m_manifoldType;
};

void hknpStreamContactJacobianUtil_disableContact(hknpStreamContactJacobian* jh) {
    jh->m_manifoldType = 3;
}
}   // namespace ns_hknpStreamContactJacobianUtil_disableContact

// @f4 0x1416b2c20  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:426
// src: reasoned layout from this setter
struct State {
    unsigned char bit0 : 1;   // 00
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char dirty : 1;
    unsigned char unk01[5];
    unsigned char marker;     // 06
    unsigned char unk07[0x11];
    float value;              // 18
};

// src: reasoned; stores the value, clears bit 3 and sets the marker byte to 0xff. Name unknown.
void hknpStreamContactJacobianUtil_setMaxImpulse(State* state, float value)
{
    state->dirty = 0;
    state->value = value;
    state->marker = 0xff;
}

// @f4 0x1416b2c40  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:436
namespace ns_hknpStreamContactJacobianUtil_scaleEffectiveMass {

struct hknpStreamContactJacobian
{
    struct JacAng
    {
        hkVector4f m_angular[2];    // effective mass in m_angular[0](3)
    };

    uint8_t m_type;
    uint8_t m_flags;
    uint8_t m_numPoints;
    char pad03[0x3d];
    JacAng m_jacAng[1];             // 0x40
};

struct hknpStreamContactJacobianUtil
{
    static void scaleEffectiveMass(hknpStreamContactJacobian* jh, float factor);
};

// src: PC_PDB_2019 0x1416b2c40
void hknpStreamContactJacobianUtil::scaleEffectiveMass(hknpStreamContactJacobian* jh, float factor)
{
    hknpStreamContactJacobian::JacAng* ja = jh->m_jacAng;
    const int numPoints = jh->m_numPoints;
    for (int i = 0; i < numPoints; i++)
    {
        ja->m_angular[0](3) *= factor;
        ja++;
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_scaleEffectiveMass

// @f4 0x1416b2ce0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:448
namespace ns_hknpStreamContactJacobianUtil_scalePenetrations {
struct Slot
{
    char pad00[0x1c];
    float timer;            // 0x1c
};

struct Owner
{
    char pad00[2];
    uint8_t count;          // 0x02
    char pad03[0x40 - 3];
    Slot slots[1];   // 0x40

    void hknpStreamContactJacobianUtil_scalePenetrations(float scale);
};

void Owner::hknpStreamContactJacobianUtil_scalePenetrations(float factor)
{
    Slot* ja = slots;
    int n = count;
    for (int i = 0; i < n; ++i, ++ja)
    {
        if (ja->timer > 0.0f)
            ja->timer *= factor;
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_scalePenetrations

// @f4 0x1416b2d90  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:461
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpStreamContactJacobianUtil_scaleAngularPart {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpStreamContactJacobianUtil::scaleAngularPart (0x1416b2d90, 206 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?scaleAngularPart@hknpStreamContactJacobianUtil@@SAXPEAUhknpStreamContactJacobian@@UhknpBodyId@@MM@Z
// signature:  public: static void __cdecl hknpStreamContactJacobianUtil::scaleAngularPart(struct hknpStreamContactJacobian *,struct hknpBodyId,float,float)
// params:     hknpStreamContactJacobian * jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor
// locals:     ff, emfVector, bodyIndex, emf, ffVector, jf  (names only: the PDB facts carry no local types)
// inlined:    load, operator==, mul, getJacFriction
//   inlined callee candidates (same object file, by name): hkEnum<enum hknpManifoldBase::ManifoldType,unsigned char>::operator==
// lines:      20 statement groups from the dev PDB line table (1.10.155 rva 0x16b2d80, identical)
//   +0x00..+0x03 hknpstreamcontactjacobianutil.h:461  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x04..+0x08 hknpstreamcontactjacobianutil.h:465  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x09..+0x2e hknpstreamcontactjacobianutil.h:471  8 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x2f..+0x32 hknpstreamcontactjacobianutil.h:468  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x33..+0x36 hknpstreamcontactjacobianutil.h:471  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x37..+0x4f hknpstreamcontactjacobianutil.h:465  6 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x50..+0x52 hknpstreamcontactjacobianutil.h:473  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x53..+0x56 hknpstreamcontactjacobianutil.h:471  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x57..+0x5d hknpstreamcontactjacobianutil.h:473  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x5e..+0x62 hknpstreamcontactjacobianutil.h:471  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x63..+0x80 hknpstreamcontactjacobianutil.h:479  5 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x81..+0x84 hknpstreamcontactjacobianutil.h:477  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x85..+0x86 hknpstreamcontactjacobianutil.h:479  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x87..+0x8f hknpstreamcontactjacobianutil.h:481  3 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x90..+0x93 hknpstreamcontactjacobianutil.h:482  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x94..+0x96 hknpstreamcontactjacobianutil.h:481  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x97..+0xa4 hknpstreamcontactjacobianutil.h:482  4 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0xa5..+0xb6 hknpstreamcontactjacobianutil.h:483  5 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0xb7..+0xc8 hknpstreamcontactjacobianutil.h:484  5 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0xc9..+0xcd hknpstreamcontactjacobianutil.h:486  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   statement order: 461 465 471 468 471 465 473 471 473 471 479 477 479 481 482 481 482 483 484 486
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpStreamContactSolver.obj  (module hknpStreamContactSolver.obj, compiler 17.0.61219.0, build_diff identical, tier high)
// source:     Havok/Physics/Internal/Dynamics/Solver/Contact/Stream/hknpStreamContactSolver.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h:204
// types:      14 defined here, 2 forward-declared, 3 enums; UNRESOLVED: hknpCollisionCache::<unnamed-type-m_scratch> (anonymous or compiler-generated type); hknpManifoldCollisionCache::<unnamed-type-m_scratch2> (anonymous or compiler-generated type)
// enums:      hknpBodyQuality::FlagsEnum, hknpCollisionCacheType::Enum, hknpManifoldSolverInfo::FlagsEnum (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkBlockStreamBase {
    struct Block;
}
namespace hkcdGsk {
    struct Cache;
}
struct hknpBodyIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpStreamContactJacobian;
struct hknpStreamContactJacobianUtil;
// havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h:204  (size 0x1)
struct hknpStreamContactJacobianUtil
{
    static void scaleAngularPart(hknpStreamContactJacobian * jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor);   // the target
};
// havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h:25  (size 0x40)
struct hknpStreamContactJacobian
{
    unsigned char m_type;   // 0x0
    unsigned char m_flags;   // 0x1
    unsigned char m_numPoints;   // 0x2
    unsigned char m_frictionType;   // 0x3
    unsigned char m_modTypes;   // 0x4
    unsigned char m_manifoldType;   // 0x5
    unsigned char m_clipImpulseFraction;   // 0x6
    unsigned char m_padding0;   // 0x7
    hknpBodyId m_bodyA;   // 0x8
    hknpBodyId m_bodyB;   // 0xc
    unsigned int m_solverVelIdA;   // 0x10
    unsigned int m_solverVelIdB;   // 0x14
    float m_clipMaxImpulse;   // 0x18
    unsigned int m_padding1;   // 0x1c
    hkVector4f m_normal;   // 0x20
    hkPackedUnitVector<3> m_contactPlaneNormal;   // 0x30
    unsigned short m_padding2;   // 0x36
    hknpManifoldCollisionCache* m_manifoldCache;   // 0x38
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:17  (size 0x1)
struct hknpBodyIdBaseDiscriminant
{
};
namespace hkcdGsk {
    // havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h:21  (size 0x5)
    struct Cache
    {
        unsigned char m_vertexIds[4];   // 0x0
        unsigned char m_dimAb;   // 0x4
    };
}

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpStreamContactJacobianUtil hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hknpStreamContactJacobian hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 64 ? 1 : -1];
typedef char hkl_off1_m_type[offsetof(hkl_t1, m_type) == 0 ? 1 : -1];
typedef char hkl_off1_m_flags[offsetof(hkl_t1, m_flags) == 1 ? 1 : -1];
typedef char hkl_off1_m_numPoints[offsetof(hkl_t1, m_numPoints) == 2 ? 1 : -1];
typedef char hkl_off1_m_frictionType[offsetof(hkl_t1, m_frictionType) == 3 ? 1 : -1];
typedef char hkl_off1_m_modTypes[offsetof(hkl_t1, m_modTypes) == 4 ? 1 : -1];
typedef char hkl_off1_m_manifoldType[offsetof(hkl_t1, m_manifoldType) == 5 ? 1 : -1];
typedef char hkl_off1_m_clipImpulseFraction[offsetof(hkl_t1, m_clipImpulseFraction) == 6 ? 1 : -1];
typedef char hkl_off1_m_padding0[offsetof(hkl_t1, m_padding0) == 7 ? 1 : -1];
typedef char hkl_off1_m_bodyA[offsetof(hkl_t1, m_bodyA) == 8 ? 1 : -1];
typedef char hkl_off1_m_bodyB[offsetof(hkl_t1, m_bodyB) == 12 ? 1 : -1];
typedef char hkl_off1_m_solverVelIdA[offsetof(hkl_t1, m_solverVelIdA) == 16 ? 1 : -1];
typedef char hkl_off1_m_solverVelIdB[offsetof(hkl_t1, m_solverVelIdB) == 20 ? 1 : -1];
typedef char hkl_off1_m_clipMaxImpulse[offsetof(hkl_t1, m_clipMaxImpulse) == 24 ? 1 : -1];
typedef char hkl_off1_m_padding1[offsetof(hkl_t1, m_padding1) == 28 ? 1 : -1];
typedef char hkl_off1_m_normal[offsetof(hkl_t1, m_normal) == 32 ? 1 : -1];
typedef char hkl_off1_m_contactPlaneNormal[offsetof(hkl_t1, m_contactPlaneNormal) == 48 ? 1 : -1];
typedef char hkl_off1_m_padding2[offsetof(hkl_t1, m_padding2) == 54 ? 1 : -1];
typedef char hkl_off1_m_manifoldCache[offsetof(hkl_t1, m_manifoldCache) == 56 ? 1 : -1];
typedef hknpBodyId hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 4 ? 1 : -1];
typedef hknpBodyIdBaseDiscriminant hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hknpManifoldCollisionCache hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 80 ? 1 : -1];
typedef char hkl_off4_m_manifoldSolverInfo[offsetof(hkl_t4, m_manifoldSolverInfo) == 32 ? 1 : -1];
typedef char hkl_off4_m_collisionFlags[offsetof(hkl_t4, m_collisionFlags) == 36 ? 1 : -1];
typedef char hkl_off4_m_contactJacobianBlock[offsetof(hkl_t4, m_contactJacobianBlock) == 40 ? 1 : -1];
typedef char hkl_off4_m_contactJacobianOffset[offsetof(hkl_t4, m_contactJacobianOffset) == 48 ? 1 : -1];
typedef char hkl_off4_m_friction[offsetof(hkl_t4, m_friction) == 50 ? 1 : -1];
typedef char hkl_off4_m_staticFrictionExtra[offsetof(hkl_t4, m_staticFrictionExtra) == 52 ? 1 : -1];
typedef char hkl_off4_m_restitution[offsetof(hkl_t4, m_restitution) == 54 ? 1 : -1];
typedef char hkl_off4_m_maxImpulse[offsetof(hkl_t4, m_maxImpulse) == 56 ? 1 : -1];
typedef char hkl_off4_m_fractionOfClippedImpulseToApply[offsetof(hkl_t4, m_fractionOfClippedImpulseToApply) == 58 ? 1 : -1];
typedef char hkl_off4_m_numContactPoints[offsetof(hkl_t4, m_numContactPoints) == 59 ? 1 : -1];
typedef char hkl_off4_m_scratch2[offsetof(hkl_t4, m_scratch2) == 60 ? 1 : -1];
typedef char hkl_off4_m_integratedFrictionRhs[offsetof(hkl_t4, m_integratedFrictionRhs) == 64 ? 1 : -1];
typedef hknpGskCollisionCache hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 32 ? 1 : -1];
typedef char hkl_off5_m_gskCache[offsetof(hkl_t5, m_gskCache) == 16 ? 1 : -1];
typedef char hkl_off5_m_propertyKeysUsed[offsetof(hkl_t5, m_propertyKeysUsed) == 21 ? 1 : -1];
typedef char hkl_off5_m_shapeBmaterialId[offsetof(hkl_t5, m_shapeBmaterialId) == 22 ? 1 : -1];
typedef char hkl_off5_m_propertyOffsets[offsetof(hkl_t5, m_propertyOffsets) == 24 ? 1 : -1];
typedef char hkl_off5_m_separatingNormal[offsetof(hkl_t5, m_separatingNormal) == 28 ? 1 : -1];
typedef hknpCollisionCache hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 16 ? 1 : -1];
typedef char hkl_off6_m_bodyA[offsetof(hkl_t6, m_bodyA) == 0 ? 1 : -1];
typedef char hkl_off6_m_bodyB[offsetof(hkl_t6, m_bodyB) == 4 ? 1 : -1];
typedef char hkl_off6_m_type[offsetof(hkl_t6, m_type) == 8 ? 1 : -1];
typedef char hkl_off6_m_sizeDiv16[offsetof(hkl_t6, m_sizeDiv16) == 9 ? 1 : -1];
typedef char hkl_off6_m_scratch[offsetof(hkl_t6, m_scratch) == 10 ? 1 : -1];
typedef char hkl_off6_m_linearTim[offsetof(hkl_t6, m_linearTim) == 12 ? 1 : -1];
typedef char hkl_off6_m_qualityFlagsOrTriggerFlags[offsetof(hkl_t6, m_qualityFlagsOrTriggerFlags) == 14 ? 1 : -1];
typedef hknpCollisionCacheType hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 1 ? 1 : -1];
typedef hknpBodyQuality hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_priority[offsetof(hkl_t8, m_priority) == 0 ? 1 : -1];
typedef char hkl_off8_m_supportedFlags[offsetof(hkl_t8, m_supportedFlags) == 4 ? 1 : -1];
typedef char hkl_off8_m_requestedFlags[offsetof(hkl_t8, m_requestedFlags) == 8 ? 1 : -1];
typedef char hkl_off8_m_contactCachingRelativeMovementThreshold[offsetof(hkl_t8, m_contactCachingRelativeMovementThreshold) == 12 ? 1 : -1];
typedef hkcdGsk::Cache hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 5 ? 1 : -1];
typedef char hkl_off9_m_vertexIds[offsetof(hkl_t9, m_vertexIds) == 0 ? 1 : -1];
typedef char hkl_off9_m_dimAb[offsetof(hkl_t9, m_dimAb) == 4 ? 1 : -1];
typedef hknpMaterialId hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 2 ? 1 : -1];
typedef hkPackedUnitVector8 hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 4 ? 1 : -1];
typedef char hkl_off11_m_packed[offsetof(hkl_t11, m_packed) == 0 ? 1 : -1];
typedef hknpManifoldSolverInfo hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 4 ? 1 : -1];
typedef char hkl_off12_m_frictionRhsMultiplier[offsetof(hkl_t12, m_frictionRhsMultiplier) == 0 ? 1 : -1];
typedef char hkl_off12_m_manifoldIndex[offsetof(hkl_t12, m_manifoldIndex) == 2 ? 1 : -1];
typedef char hkl_off12_m_flags[offsetof(hkl_t12, m_flags) == 3 ? 1 : -1];
typedef hknpCollisionFlags hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 4 ? 1 : -1];

struct hkl_JacPoint { hkVector4f m_ang[2]; };

// src: reconstructed from the PDB line map (hknpstreamcontactjacobianutil.h / hknpstreamcontactsolver.cpp); no SDK body for hknp in the 2014 tree
void hknpStreamContactJacobianUtil::scaleAngularPart(hknpStreamContactJacobian* jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor)
{
    const int bodyIndex = (bodyId == jh->m_bodyA) ? 0 : 1;
    const int numPoints = jh->m_numPoints;

    __declspec(align(16)) float emfVector[4] = { effMassFactor, effMassFactor, effMassFactor, 1.0f };
    hkVector4f emf; emf.load<4>(emfVector);
    hkl_JacPoint* pt = (hkl_JacPoint*)(jh + 1);
    for (int i = 0; i < numPoints; i++, pt++)
    {
        pt->m_ang[bodyIndex].mul(emf);
    }

    __declspec(align(16)) float ffVector[4] = { frictionFactor, frictionFactor, frictionFactor, 1.0f };
    hkVector4f ff; ff.load<4>(ffVector);
    if (jh->m_frictionType >= 3)
    {
        hkVector4f* jf = (hkVector4f*)((char*)jh + ((numPoints + 2) << 5));
        jf[(__int64)bodyIndex + 1].mul(ff);
        jf[(__int64)bodyIndex + 4].mul(ff);
        jf[(__int64)bodyIndex + 6].mul(ff);
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_scaleAngularPart
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416b2e70  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:489
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpStreamContactJacobianUtil_setSurfaceVelocity {
// permuter: matched under flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
// src: rebuilt from the listing, PDB layouts and PDB line map; inlined hkVector4f/hkSimdFloat32/hkVector4UtilImpl members are the SDK's (prelude); no stream bodies in 2014 SDK
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkcdGsk {
	struct Cache;
}
struct hknpStreamContactJacobian;
namespace hkcdGsk {
	struct Cache
	{
		unsigned char m_vertexIds[4];
		unsigned char m_dimAb;
	};
}
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};
	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};
};
struct hknpStreamContactJacobianUtil
{
	static hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh);
	static hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr);
	static void setSurfaceVelocity(const hknpSolverInfo& solverInfo, hknpStreamContactJacobian* jh, const hkVector4f& linVel4, const hkVector4f& angVel4);
};
void hknpStreamContactJacobianUtil::setSurfaceVelocity(const hknpSolverInfo& si, hknpStreamContactJacobian* jh, const hkVector4f& linVel, const hkVector4f& angVel4)
{
	const hkVector4f normal = jh->m_normal;
	const hkSimdFloat32 angVel = normal.dot<3>(angVel4);

	hknpManifoldCollisionCache* cache = jh->m_manifoldCache;
	if (cache)
	{
		hkVector4f vel;
		vel.setXYZ_W(linVel, angVel);
		hkSimdFloat32 dRhs1;
		dRhs1.setFromHalf(cache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
		hkVector4f rhs4 = cache->m_integratedFrictionRhs;
		rhs4.addMul(dRhs1 * si.m_deltaTime, vel);
		rhs4.store<4>((hkFloat32*)&cache->m_integratedFrictionRhs);
	}

	if (jh->m_frictionType >= 3)
	{
		hkVector4f dir0, dir1;
		hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(normal, dir0, dir1);
		const hkSimdFloat32 linVel0 = dir0.dot<3>(linVel);
		const hkSimdFloat32 linVel1 = dir1.dot<3>(linVel);

		hknpStreamContactSolverTypes::JacModSurfaceVel* jms = getJacModSurfaceVel(getJacModHdr(jh));
		{
			const hkSimdFloat32 rhsFactor = -hkSimdFloat32::getConstant<HK_QUADREAL_1>();
			if (jh->m_flags & 8)
			{
				jms->m_deltaRhs.set(rhsFactor * linVel0, rhsFactor * linVel1, rhsFactor * angVel, jms->m_deltaRhs.getComponent<3>());
				jh->m_flags &= ~8;
			}
			else
			{
				hkVector4f dRhs = jms->m_deltaRhs;
				hkSimdFloat32 dRhs0 = dRhs.getComponent<0>();
				hkSimdFloat32 frictionRhsMultiplier = dRhs.getComponent<1>();
				hkSimdFloat32 dRhs2 = dRhs.getComponent<2>();
				dRhs0.addMul(rhsFactor, linVel0);
				frictionRhsMultiplier.addMul(rhsFactor, linVel1);
				dRhs2.addMul(rhsFactor, angVel);
				dRhs.setComponent<0>(dRhs0);
				dRhs.setComponent<1>(frictionRhsMultiplier);
				dRhs.setComponent<2>(dRhs2);
				dRhs.store<4>((hkFloat32*)&jms->m_deltaRhs);
			}
		}

		if (cache)
		{
			hkVector4f* jf = (hkVector4f*)((char*)jh + ((jh->m_numPoints + 2) << 5));
			hkSimdFloat32 dRhs0 = jf[0].getComponent<3>();
			hkSimdFloat32 frictionRhsMultiplier;
			frictionRhsMultiplier = jf[3].getComponent<3>();
			hkSimdFloat32 dRhs1;
			hkSimdFloat32 dRhs2;
			dRhs2 = jf[7].getComponent<3>();
			dRhs1.setFromHalf(cache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
			const hkSimdFloat32 rhsFactor = si.m_frictionRhsFactor * si.m_deltaTime * dRhs1;
			dRhs0.addMul(rhsFactor, linVel0);
			frictionRhsMultiplier.addMul(rhsFactor, linVel1);
			dRhs2.addMul(rhsFactor, angVel);
			jf[0].setComponent<3>(dRhs0);
			jf[3].setComponent<3>(frictionRhsMultiplier);
			jf[7].setComponent<3>(dRhs2);
		}
	}
}
}   // namespace ns_hknpStreamContactJacobianUtil_setSurfaceVelocity
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416b3140  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:575
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt1Mask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[1] |= 0x4;
    } else {
        fields[1] &= ~0x4;
    }
}

// @f4 0x1416b34a0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:663
namespace ns_hknpStreamContactJacobianUtil_calcDistances {

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};


struct hknpStreamContactJacobianUtil
{
    static void calcDistances(hknpStreamContactJacobian const* jh, hknpSolverInfo const& si, float* __restrict distancesOut);
};

// src: PC_PDB_2019 0x1416b34a0
void hknpStreamContactJacobianUtil::calcDistances(hknpStreamContactJacobian const* jh, hknpSolverInfo const& si, float* __restrict distancesOut)
{
    hkSimdFloat32 f = -(hkSimdFloat32::fromFloat(si.m_dampDivTau) * si.m_subStepDeltaTime);
    int numPoints = hkMath::min2(jh->m_numPoints, (hkUint8)4);
    const hkVector4f* jac = reinterpret_cast<const hkVector4f*>(jh + 1);
    for (int i = 0; i < numPoints; ++i)
    {
        hkSimdFloat32 rhs = jac[1].getComponent<3>();
        (rhs * f).store<1>(distancesOut);
        ++distancesOut;
        jac += 2;
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_calcDistances

// @f4 0x1416b3510  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:677
namespace ns_hknpStreamContactJacobianUtil_setDistances {
// src: PC_PDB_2019 0x1416b3510


struct hknpJacobianAngular
{
    hkVector4f m_angular0;
    float m_angular1[3];
    float m_distance;
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    uint32_t m_bodyA;
    uint32_t m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    uint16_t m_contactPlaneNormal[3];
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;

    hknpJacobianAngular* getJacAng()
    {
        return reinterpret_cast<hknpJacobianAngular*>(this + 1);
    }
};

struct hknpStreamContactJacobianUtil
{
    static void setDistances(const hknpSolverInfo& si, const float* distances, hknpStreamContactJacobian* __restrict jh);
};

void hknpStreamContactJacobianUtil::setDistances(const hknpSolverInfo& si, const float* distances, hknpStreamContactJacobian* __restrict jh)
{
    const float f = -si.m_rhsFactor.getReal();
    hknpJacobianAngular* ja = jh->getJacAng();
    const int numPoints = hkMath::min2<unsigned char>(jh->m_numPoints, 4);
    for (int i = 0; i < numPoints; ++i, ++ja)
    {
        ja->m_distance = f * distances[i];
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_setDistances

// @f4 0x1416b35e0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:357
uint32_t hknpStreamContactJacobianUtil_getCellIndexA(uint64_t world, uint64_t jh)
{
    const int32_t value1 = *reinterpret_cast<const int32_t*>(jh + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(world + 0x20);
    const int32_t value3 = *reinterpret_cast<const int32_t*>(value2 + ((static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8) + static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8)) * 8) + 0x68);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(world + 0xe0);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(value3)) << 7) + value4 + 0x3e);
    return static_cast<uint32_t>(value5);
}

// @f4 0x1416b3610  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:362
uint32_t hknpStreamContactJacobianUtil_getCellIndexB(uint64_t world, uint64_t jh)
{
    const int32_t value1 = *reinterpret_cast<const int32_t*>(jh + 0xc);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(world + 0x20);
    const int32_t value3 = *reinterpret_cast<const int32_t*>(value2 + ((static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8) + static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8)) * 8) + 0x68);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(world + 0xe0);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(value3)) << 7) + value4 + 0x3e);
    return static_cast<uint32_t>(value5);
}

// @f4 0x1416b3640  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:367
namespace ns_hknpStreamContactJacobianUtil_getTotalSize {
extern const uint32_t StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

struct hknpBodyId;
class hkVector4f;
class hkPackedUnitVector3;
struct hknpManifoldCollisionCache;

struct hknpStreamContactJacobian
{
    uint8_t m_type;
    uint8_t m_flags;
    uint8_t m_numPoints;
    uint8_t m_frictionType;
    uint8_t m_modTypes;
    uint8_t m_manifoldType;
    uint8_t m_clipImpulseFraction;
    uint8_t m_padding0;
    hknpBodyId* m_bodyA;
    hknpBodyId* m_bodyB;
    uint32_t m_solverVelIdA;
    uint32_t m_solverVelIdB;
    float m_clipMaxImpulse;
    uint32_t m_padding1;
    hkVector4f* m_normal;
    hkPackedUnitVector3* m_contactPlaneNormal;
    uint16_t m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpStreamContactJacobianUtil
{
    static int getTotalSize(hknpStreamContactJacobian const* jac);
};

// src: PC_PDB_2019 0x1416b3640
int hknpStreamContactJacobianUtil::getTotalSize(hknpStreamContactJacobian const* jac)
{
    uint8_t flags = jac->m_modTypes;
    uint8_t type = jac->m_frictionType;
    uint64_t base = StreamContactSolver_sizeoOfJacFriction_frictionDataSize[type];
    uint32_t extra;

    if (flags != 0)
    {
        uint64_t part1 = ((uint64_t)flags << 3) & 0x10;
        uint64_t part2 = ((uint64_t)flags << 4) & 0x10;
        uint32_t part3 = (flags & 0x1c) ? 0x10 : 0;
        extra = (uint32_t)(part1 + part2 + part3 + 0x10);
    }
    else
    {
        extra = 0;
    }

    uint32_t points = jac->m_numPoints;
    return ((points + 2u) << 5) + (uint32_t)base + extra;
}
}   // namespace ns_hknpStreamContactJacobianUtil_getTotalSize

// @f4 0x1416b36c0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2790
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpStreamContactSolver_buildJacobianCacheless {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: reasoned names from contact configuration use
extern const float real_42c80000; // Linear recovery velocity
extern const float real_bd4ccccd; // Exponential recovery velocity

class hknpCsContactJacWriter;
struct hknpStreamContactJacobian;

// src: PDB 1.10.155
struct hknpCollisionFlags
{
	int m_storage;
};


// src: PDB 1.10.155
class hknpBodyQuality;
class hknpShape;
struct hknpCdBodyBase
{
	public:
		const hknpBody* m_body;          // 0x00
		const hknpBodyQuality* m_quality;           // 0x08
		const hknpMotion* m_motion;      // 0x10
		const hknpShape* m_rootShape;         // 0x18
		const hknpMaterial* m_material;  // 0x20
		unsigned int m_shapeKey;         // 0x28
};

// src: PDB 1.10.155
class hknpStreamContactSolverTypes
{
	public:
		struct BuildConfig
		{
			public:
				hkVector4f m_comA;                        // 0x00
				hkVector4f m_comB;                        // 0x10
				hkRotationf m_orientA;                    // 0x20
				hkRotationf m_orientB;                    // 0x50
				hkSimdFloat32 m_linearRecoveryVel;        // 0x80
				hkSimdFloat32 m_exponentialRecoveryVel;   // 0x90
				hkHalf m_maxImpulse;                      // 0xa0
				unsigned char m_clipImpulseFraction;      // 0xa2
				hkHalf m_friction;                        // 0xa4
				hkHalf m_staticFrictionExtra;             // 0xa6
				hkHalf m_frictionRhsMultiplier;           // 0xa8
				hknpCollisionFlags m_bodyFlags;           // 0xac
				unsigned short m_qualityFlags;            // 0xb0
				const hknpModifierManager* m_modManager;  // 0xb8
				const void* m_tc;                         // 0xc0
		};

		struct MergeFriction
		{
			public:
				bool m_enable;            // 0x00
				int m_numSamples;         // 0x04
				float m_sumImpulses;      // 0x08
				hkVector4f m_applNormal;  // 0x10
				hkVector4f m_applPoint;   // 0x20
				hkVector4f m_M2;          // 0x30
		};

		struct BuildState
		{
			public:
				MergeFriction m_mergeFrict;
		};

		struct ConstraintState
		{
			public:
				hkVector4f m_invInertiaA;              // 0x00
				hkVector4f m_invInertiaB;              // 0x10
				hkVector4f* m_integratedFrictionRhs;   // 0x20
				float* m_distanceOffsets;              // 0x28
				float* m_prevFrameRhss;                // 0x30
				float* m_appliedImpulses;              // 0x38
		};
};

// src: PDB 1.10.155
class hknpStreamContactSolver
{
	public:
		static hknpStreamContactJacobian* buildJacobianCacheless( hknpManifold const& manifold, hknpSolverInfo const& solverInfo,
																  hknpModifierManager const* modifierManager, float frictionIn,
																  float maxImpulseIn, float clipImpulseFractionIn,
																  hknpCollisionFlags bodyFlagsIn, unsigned short bodyQualityFlagsIn,
																  hknpBody const* __restrict bodyA, hknpMotion const* motionA,
																  hknpMaterial const* childMaterialA, hknpBody const* __restrict bodyB,
																  hknpMotion const* motionB, hknpMaterial const* childMaterialB,
																  hknpCsContactJacWriter* writer );
};

namespace StreamContactSolver
{
	hknpStreamContactJacobian* buildContact( hknpSolverInfo const& solverInfo, hknpManifold const* manifold,
											 hknpStreamContactSolverTypes::BuildConfig const& bcfg,
											 hknpStreamContactSolverTypes::BuildState& bs,
											 hknpStreamContactSolverTypes::ConstraintState& cs,
											 hknpCdBodyBase const& cdBodyA, hknpCdBodyBase const& cdBodyB,
											 hknpCsContactJacWriter* writer );
}

// src: PC_PDB_2019 0x1416b36c0
hknpStreamContactJacobian* hknpStreamContactSolver::buildJacobianCacheless( hknpManifold const& manifold,
																		   hknpSolverInfo const& solverInfo,
																		   hknpModifierManager const* modifierManager,
																		   float frictionIn,
																		   float maxImpulseIn,
																		   float clipImpulseFractionIn,
																		   hknpCollisionFlags bodyFlagsIn,
																		   unsigned short bodyQualityFlagsIn,
																		   hknpBody const* __restrict bodyA,
																		   hknpMotion const* motionA,
																		   hknpMaterial const* childMaterialA,
																		   hknpBody const* __restrict bodyB,
																		   hknpMotion const* motionB,
																		   hknpMaterial const* childMaterialB,
																		   hknpCsContactJacWriter* writer )
{
	hknpStreamContactSolverTypes::BuildConfig bcfg;
	hknpStreamContactSolverTypes::BuildState bs;
	hknpStreamContactSolverTypes::ConstraintState cs;
	hknpCdBodyBase cdBodyA;
	hknpCdBodyBase cdBodyB;
	hkVector4f integratedFrictionRhs;

	// Nothing is cached on this path, so the per point data the builder reads
	// back (distance offsets, previous right hand sides, applied impulses) is zero.
	hkVector4f zeroedPointData[4];
	hkVector4f prevImpulses[4];

	bs.m_mergeFrict.m_enable = false;

	prevImpulses[0] = hkVector4f::getZero();
	prevImpulses[1] = hkVector4f::getZero();
	prevImpulses[2] = hkVector4f::getZero();
	prevImpulses[3] = hkVector4f::getZero();
	zeroedPointData[0] = hkVector4f::getZero();
	zeroedPointData[1] = hkVector4f::getZero();
	zeroedPointData[2] = hkVector4f::getZero();
	zeroedPointData[3] = hkVector4f::getZero();

	// Contact frame of both bodies.
	union FloatBits
	{
		float m_float;
		int m_int;
	} frictionBits, maxImpulseBits;

	maxImpulseBits.m_float = maxImpulseIn;
	frictionBits.m_float = frictionIn;
	hkHalf friction;
	friction.setStorage( (hkHalf::Storage)( frictionBits.m_int >> 16 ) );
	hkVector4Util::convertQuaternionToRotation( motionA->m_orientation, bcfg.m_orientA );

	integratedFrictionRhs.setZero();
	bcfg.m_comA = motionA->m_centerOfMassAndMassFactor;
	bcfg.m_comB = motionB->m_centerOfMassAndMassFactor;
	hkVector4Util::convertQuaternionToRotation( motionB->m_orientation, bcfg.m_orientB );

	switch ( manifold.m_manifoldType )
	{
		case 0:   // TYPE_NORMAL
			bcfg.m_maxImpulse.setStorage( (hkHalf::Storage)( maxImpulseBits.m_int >> 16 ) );
			bcfg.m_clipImpulseFraction = (unsigned char)( clipImpulseFractionIn * 0.003921569f );
			bcfg.m_friction = friction;
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags = bodyFlagsIn;
			bcfg.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case 1:   // TYPE_TRIGGER
			bcfg.m_maxImpulse.setZero();
			bcfg.m_clipImpulseFraction = 0xff;
			bcfg.m_friction.setZero();
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags = bodyFlagsIn;
			bcfg.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case 2:   // TYPE_TOI
			bcfg.m_maxImpulse.setZero();
			bcfg.m_clipImpulseFraction = 0xff;
			bcfg.m_friction = friction;
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags = bodyFlagsIn;
			bcfg.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case 3:   // TYPE_DISABLED
			bcfg.m_maxImpulse.setZero();
			bcfg.m_clipImpulseFraction = 0xff;
			bcfg.m_friction.setZero();
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags.m_storage = 0;
			bcfg.m_qualityFlags = 0;
			break;
	}

	bcfg.m_comA.add( manifold.m_comAOffset );
	bcfg.m_comB.add( manifold.m_comBOffset );

	bcfg.m_linearRecoveryVel = hkSimdFloat32::fromFloat( real_42c80000 );
	bcfg.m_exponentialRecoveryVel = hkSimdFloat32::fromFloat( real_bd4ccccd );

	cs.m_integratedFrictionRhs = &integratedFrictionRhs;
	cs.m_distanceOffsets = (float*)&zeroedPointData[0];
	cs.m_prevFrameRhss = (float*)&zeroedPointData[0];
	cs.m_appliedImpulses = (float*)prevImpulses;

	cs.m_invInertiaA.load<4>( motionA->m_inverseInertia );
	cs.m_invInertiaB.load<4>( motionB->m_inverseInertia );

	bcfg.m_modManager = modifierManager;
	bcfg.m_tc = nullptr;

	// Gravity impulse of the step, scaled by the inverse mass of the pair, so a
	// fresh contact starts where the free motion would have taken it.
	hkVector4f invMassSum;
	invMassSum.setAdd( cs.m_invInertiaB, cs.m_invInertiaA );

	hkSimdFloat32 invMassTotal;
	invMassTotal.setReciprocal< HK_ACC_12_BIT, HK_DIV_SET_ZERO >( invMassSum.getComponent<3>() );

	hkSimdFloat32 nomGrav;
	nomGrav.load<1>( &solverInfo.m_nominalGravityLength );
	nomGrav.mul( solverInfo.m_subStepDeltaTime );
	invMassTotal.mul( nomGrav );
	invMassTotal.store<1>( cs.m_appliedImpulses );

	cdBodyA.m_body = bodyA;
	cdBodyA.m_motion = motionA;
	cdBodyA.m_rootShape = nullptr;
	cdBodyA.m_quality = nullptr;
	cdBodyA.m_material = childMaterialA;
	cdBodyA.m_shapeKey = (unsigned int)-1;

	cdBodyB.m_body = bodyB;
	cdBodyB.m_motion = motionB;
	cdBodyB.m_material = childMaterialB;
	cdBodyB.m_rootShape = nullptr;
	cdBodyB.m_quality = nullptr;
	cdBodyB.m_shapeKey = (unsigned int)-1;

	return StreamContactSolver::buildContact( solverInfo, &manifold, bcfg, bs, cs, cdBodyA, cdBodyB, writer );
}
}   // namespace ns_hknpStreamContactSolver_buildJacobianCacheless
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416b6800  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2672
namespace ns_hknpStreamContactSolver_buildJacobian {
struct hknpCsContactJacWriter
{
    uint8_t unknown000[0x8];
    uint64_t m_currentBlock;
};

struct hknpManifoldCollisionCache
{
    uint8_t unknown000[0x28];
    uint64_t m_contactJacobianBlock;
    uint16_t m_contactJacobianOffset;
};

struct hknpManifold
{
    uint8_t unknown000[0xa8];
    hknpManifoldCollisionCache* m_collisionCache;
};

uint16_t StreamContactSolver_buildContact(void* object, hknpManifold* source, void* context, void* data, uint64_t first, uint64_t second, uint64_t third, hknpCsContactJacWriter* entry);

void hknpStreamContactSolver_buildJacobian(void* solverInfo, hknpManifold* manifold, void* buildCfg, void* buildState, uint64_t constraintState, uint64_t cdBodyA, uint64_t cdBodyB, hknpCsContactJacWriter* writer)
{
    uint16_t result = StreamContactSolver_buildContact(solverInfo, manifold, buildCfg, buildState, constraintState, cdBodyA, cdBodyB, writer);
    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    uint64_t value = writer->m_currentBlock;
    manifoldCache->m_contactJacobianOffset = static_cast<uint16_t>(result - static_cast<uint16_t>(value));
    manifoldCache->m_contactJacobianBlock = value;
}
}   // namespace ns_hknpStreamContactSolver_buildJacobian

// @f4 0x1416b6870  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2687
extern void hknpStreamContactSolver_buildJacobian(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpStreamContactSolver_buildJacobianV(uint64_t self,uint64_t solverInfo,uint64_t manifold,uint64_t buildCfg, uint64_t constraintState,uint64_t cdBodyA,uint64_t cdBodyB,uint64_t writer)
{
  uint8_t buffer48 [64];

  buffer48[0] = 0;
  hknpStreamContactSolver_buildJacobian((uint64_t)(solverInfo), (uint64_t)(manifold), (uint64_t)(buildCfg), (uint64_t)(buffer48), (uint64_t)(constraintState), (uint64_t)(cdBodyA), (uint64_t)(cdBodyB), (uint64_t)(writer));
  return;
}

// @f4 0x1416b68e0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:3023
namespace ns_hknpStreamContactSolver_cloneJacobianIntoStream {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpStreamContactJacobian;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
class hknpCsContactJacWriter;

namespace hkBlockStreamBase
{
    struct Block;
}

struct JacobianData
{
    uint8_t unknown000[2];
    uint8_t unknown002;
    uint8_t unknown003;
    uint8_t unknown004;
};

hknpStreamContactJacobian* hknpStreamContactSolver_copyJacobianIntoStream(void const*, hknpManifoldCollisionCache*, int, unsigned char, unsigned char, hknpCsUint8Reader*, hknpCsContactJacWriter*, hkBlockStreamBase::Block**);

hknpStreamContactJacobian* hknpStreamContactSolver_cloneJacobianIntoStream(
    void const* jacobian,
    hknpManifoldCollisionCache* collisionCacheInMainMemory,
    hknpCsUint8Reader* jacReader,
    hknpCsContactJacWriter* jacWriter,
    hkBlockStreamBase::Block** startOfBlockOut)
{
    return hknpStreamContactSolver_copyJacobianIntoStream(
        jacobian, collisionCacheInMainMemory,
        static_cast<JacobianData const*>(jacobian)->unknown002,
        static_cast<JacobianData const*>(jacobian)->unknown003,
        static_cast<JacobianData const*>(jacobian)->unknown004,
        jacReader, jacWriter, startOfBlockOut);
}
}   // namespace ns_hknpStreamContactSolver_cloneJacobianIntoStream

// @f4 0x1416b6920  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:3036
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpStreamContactSolver_copyJacobianIntoStream {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpManifoldCollisionCache;
class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;
extern const unsigned StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

namespace hkBlockStreamBase {
class Stream;
struct Block {
    unsigned m_numElementsAndBytesUsed;
    int m_blockIndexInStream;
    Block* m_next;
    hkBlockStreamAllocator* m_allocator;
    Stream* m_blockStream;
    hkUint8 m_data[4064];
};
class Reader {
protected:
    const Block* m_currentBlock;
    const char* m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks;
    int m_numElementsToReadInThisBlock;
    const void* advanceToNewBlock();

public:
    void advance(int sizeOf) {
        if (--m_numElementsToReadInThisBlock > 0)
            m_currentByteLocation += sizeOf;
        else
            advanceToNewBlock();
    }
};
class Writer {
protected:
    Stream* m_blockStream;
    Block* m_currentBlock;
    int m_currentByteLocation;
    int m_currentBlockNumElems;
    hkThreadLocalBlockStreamAllocator* m_tlAllocator;
    hkBool m_finalized;
    int m_accessSize;
    void* allocateAndAccessNewBlock();

public:
    void* reserve(int sizeOf) {
        if (m_currentByteLocation + sizeOf <= int(sizeof(m_currentBlock->m_data)))
            return m_currentBlock->m_data + m_currentByteLocation;
        return allocateAndAccessNewBlock();
    }
    Block* getCurrentBlock() const { return m_currentBlock; }
    void advance(int sizeOf) {
        m_currentByteLocation += sizeOf;
        ++m_currentBlockNumElems;
    }
};
} // namespace hkBlockStreamBase

class hknpCsUint8Reader : public hkBlockStreamBase::Reader {};
class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    struct SolveStateInfo {
        int totalBytes, maxNumPoints;
        void add(int numPoints) {
            totalBytes += 4 * (numPoints + 1);
            maxNumPoints = hkMath::max2(maxNumPoints, numPoints);
        }
    };
    SolveStateInfo m_solveStateInfo;
};

namespace hknpStreamContactSolverTypes {
struct JacModHdr {
    unsigned m_bodyFlags;
    hkUint8 m_modTypes;
    hkUint8 m_pad1[11];
    int surfaceVelocityOffset() const { return m_modTypes ? 16 : 0; }
    int inertiaFactorOffset() const {
        return surfaceVelocityOffset() + int((hkUlong(m_modTypes) << 3) & 16);
    }
    int manifoldDataOffset() const { return inertiaFactorOffset() + int((hkUlong(m_modTypes) << 4) & 16); }
    const hkQuadReal* getJacModSurfaceVel() const {
        return hkAddByteOffset(reinterpret_cast<const hkQuadReal*>(this), surfaceVelocityOffset());
    }
    hkQuadReal* getJacModSurfaceVel() {
        return hkAddByteOffset(reinterpret_cast<hkQuadReal*>(this), surfaceVelocityOffset());
    }
    const hkQuadReal* getJacModInertiaFactor() const {
        return hkAddByteOffset(reinterpret_cast<const hkQuadReal*>(this), inertiaFactorOffset());
    }
    hkQuadReal* getJacModInertiaFactor() {
        return hkAddByteOffset(reinterpret_cast<hkQuadReal*>(this), inertiaFactorOffset());
    }
    const hkQuadReal* getJacModMfoldData() const {
        return hkAddByteOffset(reinterpret_cast<const hkQuadReal*>(this), manifoldDataOffset());
    }
    hkQuadReal* getJacModMfoldData() {
        return hkAddByteOffset(reinterpret_cast<hkQuadReal*>(this), manifoldDataOffset());
    }
};
} // namespace hknpStreamContactSolverTypes

struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes;
    hkUint8 m_manifoldType, m_clipImpulseFraction, m_padding0;
    unsigned m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
    typedef hknpStreamContactSolverTypes::JacModHdr JacModHdr;
    static int sizeoOfJacModData(hkUint8 modTypes) {
        return modTypes ? int(sizeof(JacModHdr) + ((modTypes & 1) ? sizeof(hkVector4f) : 0) +
                              ((modTypes & 2) ? sizeof(hkVector4f) : 0) +
                              ((modTypes & 28) ? sizeof(hkVector4f) : 0))
                        : 0;
    }
    static int baseSize(int numPoints) { return (numPoints + 2) * 32; }
    static int sizeOf(int numPoints, hkUint8 frictionType, hkUint8 modTypes) {
        hkLong frictionSize = StreamContactSolver_sizeoOfJacFriction_frictionDataSize[frictionType];
        int modSize = sizeoOfJacModData(modTypes);
        int contactSize = baseSize(numPoints);
        return int(contactSize + frictionSize + modSize);
    }
    const hkQuadReal* getJacAng() const { return reinterpret_cast<const hkQuadReal*>(this + 1); }
    hkQuadReal* getJacAng() { return reinterpret_cast<hkQuadReal*>(this + 1); }
    const hkQuadReal* getJacFriction() const {
        return reinterpret_cast<const hkQuadReal*>(hkAddByteOffset(this, baseSize(m_numPoints)));
    }
    hkQuadReal* getJacFriction() {
        return reinterpret_cast<hkQuadReal*>(hkAddByteOffset(this, baseSize(m_numPoints)));
    }
    const JacModHdr* getJacModHdr() const {
        return hkAddByteOffset(reinterpret_cast<const JacModHdr*>(this),
                               baseSize(m_numPoints) + int(StreamContactSolver_sizeoOfJacFriction_frictionDataSize[m_frictionType]));
    }
    JacModHdr* getJacModHdr() {
        return hkAddByteOffset<JacModHdr>(reinterpret_cast<JacModHdr*>(this),
                                          baseSize(m_numPoints) + int(StreamContactSolver_sizeoOfJacFriction_frictionDataSize[m_frictionType]));
    }
};

class hknpStreamContactSolver {
public:
    static hknpStreamContactJacobian* copyJacobianIntoStream(const void*, hknpManifoldCollisionCache*, int,
                                                             hkUint8, hkUint8,
                                                             hknpCsUint8Reader* __restrict,
                                                             hknpCsContactJacWriter* __restrict,
                                                             hkBlockStreamBase::Block**);
};

// src: PC_PDB_2019 0x1416b6920
hknpStreamContactJacobian* hknpStreamContactSolver::copyJacobianIntoStream(
    const void* jacobian, hknpManifoldCollisionCache* collisionCacheInMainMemory, int numPoints,
    hkUint8 frictionType, hkUint8 modTypes, hknpCsUint8Reader* __restrict jacReader,
    hknpCsContactJacWriter* __restrict jacWriter, hkBlockStreamBase::Block** startOfBlockOut) {
    const hknpStreamContactJacobian* oldJh = static_cast<const hknpStreamContactJacobian*>(jacobian);
    const int sizeBytesNew = hknpStreamContactJacobian::sizeOf(numPoints, frictionType, modTypes);
    const int sizeBytesOld =
        hknpStreamContactJacobian::sizeOf(oldJh->m_numPoints, oldJh->m_frictionType, oldJh->m_modTypes);
    // The writer reserves a separate record for the new Jacobian.
    hknpStreamContactJacobian* __restrict newJh =
        static_cast<hknpStreamContactJacobian*>(jacWriter->reserve(sizeBytesNew));
    jacWriter->m_solveStateInfo.add(numPoints);

    if (oldJh->m_numPoints == numPoints && oldJh->m_frictionType == frictionType &&
        oldJh->m_modTypes == modTypes) {
        hkString::memCpy16NonEmpty(newJh, oldJh, sizeBytesNew >> 4);
    } else {
        hkString::memCpy16NonEmpty(newJh, oldJh, 4);
        newJh->m_numPoints = static_cast<hkUint8>(numPoints);
        newJh->m_frictionType = frictionType;
        newJh->m_modTypes = modTypes;
        hkString::memCpy16NonEmpty(newJh->getJacAng(), oldJh->getJacAng(),
                                   int(hkUlong(oldJh->m_numPoints) * 32 / sizeof(hkVector4f)));
        if (oldJh->m_frictionType && frictionType) {
            hkString::memCpy16NonEmpty(newJh->getJacFriction(), oldJh->getJacFriction(), 9);
        }

        const hkUint8 oldModTypes = oldJh->m_modTypes;
        if (oldModTypes && modTypes) {
            typedef hknpStreamContactJacobian::JacModHdr Header;
            hkString::memCpy16NonEmpty(newJh->getJacModHdr(), oldJh->getJacModHdr(), 1);

            // Each header describes the offsets of its own modifier blocks.
            const Header* oldJmh = oldJh->getJacModHdr();
            Header* newJmh = newJh->getJacModHdr();
            newJmh->m_modTypes = modTypes;
            const hkUint8 common = oldModTypes & modTypes;
            if (common & 2)
                hkString::memCpy16NonEmpty(newJmh->getJacModSurfaceVel(), oldJmh->getJacModSurfaceVel(), 1);
            if (common & 1)
                hkString::memCpy16NonEmpty(newJmh->getJacModInertiaFactor(),
                                           oldJmh->getJacModInertiaFactor(), 1);
            if (common & 28)
                hkString::memCpy16NonEmpty(newJmh->getJacModMfoldData(), oldJmh->getJacModMfoldData(), 1);
        }
    }

    newJh->m_manifoldCache = collisionCacheInMainMemory;
    if (startOfBlockOut)
        *startOfBlockOut = jacWriter->getCurrentBlock();
    jacWriter->advance(sizeBytesNew);
    if (jacReader)
        jacReader->advance(sizeBytesOld);
    return newJh;
}
}   // namespace ns_hknpStreamContactSolver_copyJacobianIntoStream
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416b86b0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2835
namespace ns_hknpStreamContactSolver_createInjectors {
extern uint8_t* hkContainerHeapAllocator_s_alloc;

struct AllocatorVtable {
    void* slot0;
    void* slot1;
    void* slot2;
    void* (*unk18)(void* self, uint32_t* size);
};

struct Object {
    AllocatorVtable* vtable;
};

void hknpStreamContactSolver_createInjectors(uint64_t unused, int numInjectors, uint8_t** injectors)
{
    uint32_t size = (uint32_t)(numInjectors * 9) << 5;
    Object* allocator = (Object*)&hkContainerHeapAllocator_s_alloc;
    uint8_t* block = (uint8_t*)allocator->vtable->unk18(allocator, &size);

    for (int i = 0; i < numInjectors; ++i) {
        injectors[i] = block;
        block += 0x120;
    }
}
}   // namespace ns_hknpStreamContactSolver_createInjectors

// @f4 0x1416b8720  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2852
namespace ns_hknpStreamContactSolver_destroyInjectors {
class hknpStreamContactSolver;
// addr: 0x1416b8720
// src: reasoned; frees contact jacobian injector buffer and clears pointer array

struct hkMemoryAllocator {
    virtual void dtor();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hknpStreamContactSolver_destroyInjectors(hknpStreamContactSolver* solver, void** injectors, int numInjectors)
{
    (void)solver;
    hkMemoryAllocator* alloc = &hkContainerHeapAllocator_s_alloc;
    alloc->bufFree(injectors[0], numInjectors * 288);
    for (int i = 0; i < numInjectors; ++i) {
        injectors[i] = 0;
    }
}
}   // namespace ns_hknpStreamContactSolver_destroyInjectors

// @f4 0x1416b8770  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2867
namespace ns_hknpStreamContactSolver_bindInjectors {
// Stand-ins for the solver's contact types. Only the writer pointer stored at
// the head of an injector is touched by bindInjectors.
struct hknpCsContactJacWriter;

struct hknpCsContactJacInjector
{
	hknpCsContactJacWriter* m_writer;
};

class hknpStreamContactSolver
{
public:
	virtual void bindInjectors(hknpCsContactJacInjector** injectors, hknpCsContactJacWriter** writers, int numInjectors);
};

// src: PC_PDB_2019 0x1416b8770
void hknpStreamContactSolver::bindInjectors(hknpCsContactJacInjector** injectors, hknpCsContactJacWriter** writers, int numInjectors)
{
	for (int i = 0; i < numInjectors; ++i)
	{
		injectors[i]->m_writer = writers[i];
	}
}
}   // namespace ns_hknpStreamContactSolver_bindInjectors

// @f4 0x1416b87a0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2876
// src: PC_PDB_2019 (hknpStreamContactSolver), 16 bytes
class hknpStreamContactSolver {
public:
    virtual void flushInjectors(void** injectors, int numInjectors);
};

// src: PC_PDB_2019 0x1416b87a0
void hknpStreamContactSolver::flushInjectors(void** injectors, int numInjectors)
{
}

// @f4 0x1416b87b0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2880
namespace ns_hknpStreamContactSolver_initInjector {


struct hknpCsContactJacInjector
{
};

// Injector used by the stream solver: the two motions' centres of mass and orientations.
struct hknpStreamContactJacInjector : public hknpCsContactJacInjector
{
    hkVector4f vectorUnknown00;   // meaning unknown
    hkVector4f centerOfMassA;
    hkVector4f centerOfMassB;
    hkRotationf rotationA;
    hkRotationf rotationB;

    __forceinline void initMotion(const hknpMotion* motionA, const hknpMotion* motionB)
    {
        centerOfMassA = motionA->m_centerOfMassAndMassFactor;
        centerOfMassB = motionB->m_centerOfMassAndMassFactor;
        hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionA->m_orientation, rotationA);
        hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionB->m_orientation, rotationB);
    }
};

class hknpContactConstraintSolver
{
};

class hknpStreamContactSolver : public hknpContactConstraintSolver
{
public:
    virtual void initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA, const hknpBody* bodyA,
                              const hknpMotion* motionB, const hknpBody* bodyB);
};

// src: PC_PDB_2019 0x1416b87b0
void hknpStreamContactSolver::initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA,
                                           const hknpBody* bodyA, const hknpMotion* motionB, const hknpBody* bodyB)
{
    static_cast<hknpStreamContactJacInjector*>(injector)->initMotion(motionA, motionB);
}
}   // namespace ns_hknpStreamContactSolver_initInjector

// @f4 0x1416b88e0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2887
// The virtual setter has no observable effect in this build; its body is empty.
void hknpStreamContactSolver_setMergeFriction()
{
}

// @f4 0x1416b88f0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2898
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpStreamContactSolver_injectJacobian {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCsContactJacWriter;
struct hknpStreamContactJacobian;
struct hknpCollisionFlags {
  unsigned m_storage;
};
class hknpMotion {
public:
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
};
class hknpMaterial {
public:
  void *m_name;
  unsigned m_isExclusive;
  hknpCollisionFlags m_flags;
  unsigned char m_triggerType, m_triggerManifoldTolerance;
  hkHalf m_dynamicFriction, m_staticFriction, m_restitution;
  enum CombinePolicy { GeometricMean, Minimum, Maximum };
  hkEnum<CombinePolicy, unsigned char> m_frictionCombinePolicy,
      m_restitutionCombinePolicy;
  hkHalf m_weldingTolerance;
  float m_maxContactImpulse, m_fractionOfClippedImpulseToApply;
  static __forceinline hkSimdFloat32
  getCombinedDynamicFriction(const hknpMaterial &matA,
                             const hknpMaterial &matB) {
    hknpMaterial::CombinePolicy policy = hkMath::max2(
        matA.m_frictionCombinePolicy, matB.m_frictionCombinePolicy);
    hkSimdFloat32 friction, fa, fb;
    {
      __m128 bits = _mm_castsi128_ps(_mm_cvtsi32_si128(
          static_cast<unsigned>(matA.m_dynamicFriction.getStorage()) << 16));
      fa = hkSimdFloat32::convert(_mm_shuffle_ps(bits, bits, 0));
    }
    {
      __m128 bits = _mm_castsi128_ps(_mm_cvtsi32_si128(
          static_cast<unsigned>(matB.m_dynamicFriction.getStorage()) << 16));
      fb = hkSimdFloat32::convert(_mm_shuffle_ps(bits, bits, 0));
    }
    if (!policy)
      friction = (fa * fb).sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    else if (policy == 1)
      friction.setMin(fa, fb);
    else
      friction.setMax(fa, fb);
    return friction;
  }
};
class hknpShape;
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const hknpBodyQuality* m_quality;
  const hknpMotion *m_motion;
  const hknpShape* m_rootShape;
  const hknpMaterial *m_material;
};
class hknpMotionProperties;
class hknpSimulationThreadContext {
public:
  void *m_world, *m_qualities;
  unsigned m_numQualities;
  hknpMaterial* m_materials;
  unsigned m_numMaterials;
  hknpMotionProperties* m_motionProperties;
  hknpModifierManager *m_modifierManager;
};
struct hknpManifoldCollisionCache {
  unsigned m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16, m_scratch, m_propertyBufferOffset;
  unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
  unsigned char m_gskCache[5], m_propertyKeysUsed;
  unsigned short m_shapeBmaterialId;
  unsigned m_propertyOffsets, m_separatingNormal;
  hkHalf m_frictionRhsMultiplier;
  unsigned char m_manifoldIndex, m_flags;
  hknpCollisionFlags m_collisionFlags;
  void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
  hkHalf m_friction, m_staticFrictionExtra, m_restitution, m_maxImpulse;
  unsigned char m_fractionOfClippedImpulseToApply, m_numContactPoints;
  unsigned m_scratch2;
  hkVector4f m_integratedFrictionRhs;
  float *appliedImpulses() {
    int used = m_propertyKeysUsed & 1;
    int size = (m_propertyBufferOffset + used * 4) * 16 +
               (1 - used) * (((m_propertyOffsets & 15) * 4 + 15) & ~15);
    return reinterpret_cast<float *>(hkAddByteOffset(this, size));
  }
  int pointStride() const { return (m_numContactPoints + 3) & ~3; }
};
struct hknpManifold {
  hkVector4f m_contactData[8], m_gskPosition;
  unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface,
      m_isNewManifold;
  int m_numVerticesOfQuad;
  const hknpMaterial *m_materialB;
  unsigned m_shapeKeyA, m_shapeKeyB;
  hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
  hkVector4f m_comAOffset, m_comBOffset;
};
namespace hknpStreamContactSolverTypes {
struct BuildConfig {
  hkVector4f m_comA, m_comB;
  hkRotationf m_orientA, m_orientB;
  hkSimdFloat32 m_linearRecoveryVel, m_exponentialRecoveryVel;
  hkHalf m_maxImpulse;
  unsigned char m_clipImpulseFraction;
  hkHalf m_friction, m_staticFrictionExtra, m_frictionRhsMultiplier;
  hknpCollisionFlags m_bodyFlags;
  unsigned short m_qualityFlags;
  const hknpModifierManager *m_modManager;
  const hknpSimulationThreadContext *m_tc;
};
struct BuildState {
  hkVector4f m_mergeFrict[4];
};
struct ConstraintState {
  hkVector4f m_invInertiaA, m_invInertiaB;
  hkVector4f *m_integratedFrictionRhs;
  float *m_distanceOffsets, *m_prevFrameRhss, *m_appliedImpulses;
  __forceinline void initMass(const hknpMotion &motionA,
                              const hknpMotion &motionB) {
    m_invInertiaA.load<4>(motionA.m_inverseInertia);
    m_invInertiaB.load<4>(motionB.m_inverseInertia);
  }
};
} // namespace hknpStreamContactSolverTypes
struct hknpCsContactJacInjector {
  hknpCsContactJacWriter *m_writer;
  hknpStreamContactSolverTypes::BuildConfig m_buildConfig;
  hknpStreamContactSolverTypes::BuildState m_buildState;
};
extern const float StreamContactSolver_kLinearRhs_ExpRecoveryVel, StreamContactSolver_kLinearRhs_LinRecoveryVel, real_437f0000;
class hknpStreamContactSolver {
public:
  static void buildJacobian(const hknpSolverInfo &, const hknpManifold *,
                            const hknpStreamContactSolverTypes::BuildConfig &,
                            hknpStreamContactSolverTypes::BuildState &,
                            hknpStreamContactSolverTypes::ConstraintState &,
                            const hknpCdBodyBase &, const hknpCdBodyBase &,
                            hknpCsContactJacWriter *);
  static hknpStreamContactJacobian *buildJacobianCacheless(
      const hknpManifold &, const hknpSolverInfo &, const hknpModifierManager *,
      float, float, float, hknpCollisionFlags, unsigned short,
      const hknpBody *__restrict, const hknpMotion *, const hknpMaterial *,
      const hknpBody *__restrict, const hknpMotion *, const hknpMaterial *,
      hknpCsContactJacWriter *);
  virtual void injectJacobian(hknpCsContactJacInjector *, unsigned,
                              const hknpSimulationThreadContext *,
                              const hknpSolverInfo &,
                              const hknpManifoldCollisionCache *,
                              const hknpManifold *, const hknpCdBodyBase &,
                              const hknpCdBodyBase &);
};
// src: PC_PDB_2019 0x1416b88f0
void hknpStreamContactSolver::injectJacobian(
    hknpCsContactJacInjector *injector, unsigned hintUsingSameBodiesFlag,
    const hknpSimulationThreadContext *tc, const hknpSolverInfo &solverInfo,
    const hknpManifoldCollisionCache *manifoldCache,
    const hknpManifold *manifold, const hknpCdBodyBase &cdBodyA,
    const hknpCdBodyBase &cdBodyB) {
  hknpCsContactJacInjector &jacInjector = *injector;
  if (manifold->m_collisionCache) {
    hknpStreamContactSolverTypes::BuildConfig &cfg = jacInjector.m_buildConfig;
    const hknpModifierManager *manager = tc->m_modifierManager;
    unsigned short quality = manifoldCache->m_qualityFlagsOrTriggerFlags;
    hknpCollisionFlags flags = manifoldCache->m_collisionFlags;
    float exponentialRecovery = StreamContactSolver_kLinearRhs_ExpRecoveryVel;
    float linearRecovery = StreamContactSolver_kLinearRhs_LinRecoveryVel;
    switch (int(manifold->m_manifoldType)) {
    case 0:
      cfg.m_maxImpulse = manifoldCache->m_maxImpulse;
      cfg.m_clipImpulseFraction =
          manifoldCache->m_fractionOfClippedImpulseToApply;
      cfg.m_friction = manifoldCache->m_friction;
      cfg.m_staticFrictionExtra = manifoldCache->m_staticFrictionExtra;
      cfg.m_frictionRhsMultiplier = manifoldCache->m_frictionRhsMultiplier;
      cfg.m_bodyFlags = flags;
      cfg.m_qualityFlags = quality;
      break;
    case 1:
      cfg.m_maxImpulse.setZero();
      cfg.m_clipImpulseFraction = 255;
      cfg.m_friction.setZero();
      cfg.m_staticFrictionExtra.setZero();
      cfg.m_frictionRhsMultiplier.setZero();
      cfg.m_bodyFlags = flags;
      cfg.m_qualityFlags = quality;
      break;
    case 2:
      cfg.m_maxImpulse.setZero();
      cfg.m_clipImpulseFraction = 255;
      cfg.m_friction = manifoldCache->m_friction;
      cfg.m_staticFrictionExtra = manifoldCache->m_staticFrictionExtra;
      cfg.m_frictionRhsMultiplier = manifoldCache->m_frictionRhsMultiplier;
      cfg.m_bodyFlags = flags;
      cfg.m_qualityFlags = quality;
      break;
    case 3:
      cfg.m_maxImpulse.setZero();
      cfg.m_clipImpulseFraction = 255;
      cfg.m_friction.setZero();
      cfg.m_staticFrictionExtra.setZero();
      cfg.m_frictionRhsMultiplier.setZero();
      cfg.m_bodyFlags.m_storage = 0;
      cfg.m_qualityFlags = 0;
      break;
    }
    cfg.m_comA.add(manifold->m_comAOffset);
    cfg.m_comB.add(manifold->m_comBOffset);
    cfg.m_tc = tc;
    cfg.m_modManager = manager;
    cfg.m_linearRecoveryVel =
        hkSimdFloat32::convert(_mm_set1_ps(linearRecovery));
    cfg.m_exponentialRecoveryVel =
        hkSimdFloat32::convert(_mm_set1_ps(exponentialRecovery));
    hknpStreamContactSolverTypes::ConstraintState cs;
    hknpManifoldCollisionCache *cache = manifold->m_collisionCache;
    cs.initMass(*cdBodyA.m_motion, *cdBodyB.m_motion);
    cs.m_integratedFrictionRhs = &cache->m_integratedFrictionRhs;
    cs.m_distanceOffsets =
        hkAddByteOffset(cache->appliedImpulses(), cache->pointStride() * 4);
    cs.m_prevFrameRhss =
        hkAddByteOffset(cache->appliedImpulses(), cache->pointStride() * 8);
    cs.m_appliedImpulses = cache->appliedImpulses();
    buildJacobian(solverInfo, manifold, cfg, jacInjector.m_buildState, cs,
                  cdBodyA, cdBodyB, jacInjector.m_writer);
  } else {
    const hknpMaterial *b = cdBodyB.m_material, *a = cdBodyA.m_material;
    float friction = hknpMaterial::getCombinedDynamicFriction(*a, *b).getReal();
    float maxImpulse =
        hkMath::min2(a->m_maxContactImpulse, b->m_maxContactImpulse);
    float fraction = hkMath::min2(a->m_fractionOfClippedImpulseToApply,
                                  a->m_fractionOfClippedImpulseToApply);
    unsigned char quantized =
        static_cast<unsigned char>(fraction * real_437f0000);
    hknpCollisionFlags flags = {0};
    buildJacobianCacheless(*manifold, solverInfo, tc->m_modifierManager,
                           friction, maxImpulse, float(quantized), flags, 0,
                           cdBodyA.m_body, cdBodyA.m_motion, a, cdBodyB.m_body,
                           cdBodyB.m_motion, b, jacInjector.m_writer);
  }
}
}   // namespace ns_hknpStreamContactSolver_injectJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416b8d60  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2621
namespace ns_hknpStreamContactSolver_initConstants {
// src: PC_PDB_2019 0x1416b8d60
// hknpStreamContactSolver::initConstants

extern "C" float StreamContactSolver_kLinearRhs_LinRecoveryVel;
extern "C" float StreamContactSolver_kLinearRhs_ExpRecoveryVel;

class hknpStreamContactSolver
{
public:
    virtual void reservedSlot();
    virtual void initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity);
};

void hknpStreamContactSolver::initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity)
{
    StreamContactSolver_kLinearRhs_LinRecoveryVel = linearErrorRecoveryVelocity;
    StreamContactSolver_kLinearRhs_ExpRecoveryVel = -exponentialErrorRecoveryVelocity;
}
}   // namespace ns_hknpStreamContactSolver_initConstants

// @f4 0x1416b8d80  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2939
namespace ns_hknpStreamContactSolver_hintUsingSameBodies {
struct hknpCsContactJacInjector;

class hknpStreamContactSolver
{
public:
    virtual void resetHintUsingSameBodies(hknpCsContactJacInjector* injector);
};

// src: PC_PDB_2019 0x1416b8d80
void hknpStreamContactSolver::resetHintUsingSameBodies(hknpCsContactJacInjector* injector)
{
}
}   // namespace ns_hknpStreamContactSolver_hintUsingSameBodies

// @f4 0x1416b8d90  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2943
namespace ns_hknpStreamContactSolver_resetHintUsingSameBodies {
struct hknpCsContactJacInjector;

struct hknpStreamContactSolver
{
    virtual void hknpStreamContactSolver_resetHintUsingSameBodies(hknpCsContactJacInjector* injector);
};

void hknpStreamContactSolver::hknpStreamContactSolver_resetHintUsingSameBodies(hknpCsContactJacInjector*)
{
}
}   // namespace ns_hknpStreamContactSolver_resetHintUsingSameBodies

// @f4 0x1416b8da0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2997
namespace ns_hknpStreamContactSolver_moveCrossGridRanges {
namespace hkBlockStreamBase {
class Range {
public:
  void *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
};
class Reader {
public:
  const void *m_currentBlock;
  const void *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
  void setToRange(const Range *);
};
class Writer {
public:
  void *m_blockStream;
  struct Block {
    char header[32];
    char data[4064];
  } *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  void *m_tlAllocator;
  hkBool m_finalized;
  int m_accessSize;

protected:
  void *allocateAndAccessNewBlock();

public:
  void *reserve(int bytes) {
    return m_currentByteLocation + bytes <= 4064
               ? m_currentBlock->data + m_currentByteLocation
               : allocateAndAccessNewBlock();
  }
};
} // namespace hkBlockStreamBase
class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {};
class __declspec(align(16)) hknpCsContactJacRange
    : public hkBlockStreamBase::Range {
public:
  hknpCsContactJacRange *m_next;
  char m_solverAndState[56];
};
class hknpCsContactJacGrid : public hkArray<hknpCsContactJacRange> {};
struct ContactJacobian {
  int solverData[2];
  int m_bodyId[2];
};
struct hknpBody {
  char m_transformAndFlags[104];
  int m_motionId;
  char m_bodyData[36];
};
class hknpWorld {
public:
  char m_header[32];
  hknpBody *m_bodies;
  char m_managerState[184];
  hknpMotion *m_motions;
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
};
extern unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];
class hknpStreamContactSolver {
public:
  virtual void
  moveCrossGridRanges(hknpSimulationThreadContext *,
                      const hkArrayBase<const hknpCsContactJacRange *> &,
                      hknpCsContactJacWriter *, hknpCsContactJacGrid *,
                      hknpCsContactJacWriter *, hknpCsContactJacGrid *);
};
// src: PC_PDB_2019 0x1416b8da0
void hknpStreamContactSolver::moveCrossGridRanges(
    hknpSimulationThreadContext *tc,
    const hkArrayBase<const hknpCsContactJacRange *> &crossGridJacobianRanges,
    hknpCsContactJacWriter *fixedWriter, hknpCsContactJacGrid *fixedGrid,
    hknpCsContactJacWriter *movingWriter, hknpCsContactJacGrid *movingGrid) {
  for (int i = 0; i < crossGridJacobianRanges.getSize(); ++i) {
    const hknpCsContactJacRange *range = crossGridJacobianRanges[i];
    if (!range->m_numElements)
      continue;
    hkBlockStreamBase::Reader jacReader;
    jacReader.setToRange(range);
    const ContactJacobian *j =
        static_cast<const ContactJacobian *>(jacReader.m_currentByteLocation);
    hknpWorld *world = tc->m_world;
    int a = world->m_motions[world->m_bodies[j->m_bodyId[0]].m_motionId]
                .m_cellIndex;
    int b = world->m_motions[world->m_bodies[j->m_bodyId[1]].m_motionId]
                .m_cellIndex;
    hknpCsContactJacWriter *jacWriter;
    hknpCsContactJacGrid *jacGrid;
    int linkIdx;
    jacWriter = fixedWriter;
    jacGrid = fixedGrid;
    if (a == 255)
      linkIdx = b;
    else if (b == 255)
      linkIdx = a;
    else {
      jacWriter = movingWriter;
      jacGrid = movingGrid;
      unsigned cellA = (unsigned(a) + 1) & 0xff;
      unsigned cellB = (unsigned(b) + 1) & 0xff;
      linkIdx = hknpSpaceSplitter_s_cellPairToLinkIdlookup[cellB][cellA];
    }
    if (range->m_numElements) {
      hknpCsContactJacRange &head = (*jacGrid)[linkIdx];
      if (!head.m_numElements)
        head = *range;
      else {
        hknpCsContactJacRange *copy = static_cast<hknpCsContactJacRange *>(
            jacWriter->reserve(sizeof(*range)));
        *copy = *range;
        if (!head.m_numElements)
          head = *copy;
        else {
          copy->m_next = head.m_next;
          head.m_next = copy;
        }
        jacWriter->m_currentByteLocation += sizeof(*range);
        ++jacWriter->m_currentBlockNumElems;
      }
    }
  }
}
}   // namespace ns_hknpStreamContactSolver_moveCrossGridRanges

// @f4 0x1416b8fc0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:3398
namespace ns_hknpStreamContactSolver_copyCrossGridJacobians {
namespace hkBlockStreamBase {
struct Block {
  char header[32];
  char data[4064];
};
class Writer;
class Range {
public:
  void *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
  void setEndPoint(const Writer *__restrict);
};
class Reader {
public:
  const void *m_currentBlock;
  const void *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
  void setToRange(const Range *);
};
class Writer {
public:
  struct Stream {
    void *allocator;
    int m_numTotalElements;
  };
  Stream *m_blockStream;
  Block *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  void *m_tlAllocator;
  hkBool m_finalized;
  int m_accessSize;

protected:
  void *allocateAndAccessNewBlock();

public:
  void *reserve(int bytes) {
    return m_currentByteLocation + bytes <= 4064
               ? m_currentBlock->data + m_currentByteLocation
               : allocateAndAccessNewBlock();
  }
};
} // namespace hkBlockStreamBase
class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
  struct SolveStateInfo {
    int totalBytes, maxNumPoints;
  } m_solveStateInfo;
};
class __declspec(align(16)) hknpCsContactJacRange
    : public hkBlockStreamBase::Range {
public:
  hknpCsContactJacRange *m_next;
  char rangeState[8];
  unsigned char m_solverId;
  char solverPadding[15];
  hkBlockStreamBase::Range m_tempsRange;
  hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
  hknpCsContactJacRange() {
    m_numElements = 0;
    m_next = 0;
    m_solverId = 0;
    m_tempsRange.m_numElements = 0;
    m_solveStateInfo.totalBytes = 0;
    m_solveStateInfo.maxNumPoints = 0;
  }
};
class hknpCsContactJacGrid : public hkArray<hknpCsContactJacRange> {};
struct hknpManifoldCollisionCache {
  char m_solverInfo[40];
  void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
};
struct ContactJacobian {
  int solverData[2];
  int m_bodyId[2];
  char m_contactData[40];
  hknpManifoldCollisionCache *m_manifoldCache;
};
struct hknpBody {
  char m_transformAndFlags[104];
  int m_motionId;
  char m_bodyData[36];
};
class hknpWorld {
public:
  char m_header[32];
  hknpBody *m_bodies;
  char m_managerState[184];
  hknpMotion *m_motions;
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
};
extern unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];
class hknpCsUint8Reader : public hkBlockStreamBase::Reader {};
struct hknpStreamContactJacobian;

class hknpStreamContactSolver {
public:
  static hknpStreamContactJacobian *
  cloneJacobianIntoStream(const void *, hknpManifoldCollisionCache *,
                          hknpCsUint8Reader *, hknpCsContactJacWriter *,
                          hkBlockStreamBase::Block **);
  virtual void
  copyCrossGridJacobians(hknpSimulationThreadContext *,
                         const hkArrayBase<const hkBlockStreamBase::Range *> &,
                         hknpCsContactJacWriter *, hknpCsContactJacGrid *,
                         hknpCsContactJacWriter *, hknpCsContactJacGrid *);
};
// src: PC_PDB_2019 0x1416b8fc0
void hknpStreamContactSolver::copyCrossGridJacobians(
    hknpSimulationThreadContext *tc,
    const hkArrayBase<const hkBlockStreamBase::Range *>
        &crossGridJacobianRanges,
    hknpCsContactJacWriter *fixedWriter, hknpCsContactJacGrid *fixedGrid,
    hknpCsContactJacWriter *movingWriter, hknpCsContactJacGrid *movingGrid) {
  const int numRanges = crossGridJacobianRanges.getSize();
  for (int i = 0; i < numRanges; ++i) {
    const hkBlockStreamBase::Range *range = crossGridJacobianRanges[i];
    if (!range->m_numElements)
      continue;
    hknpCsUint8Reader jacReader;
    jacReader.setToRange(range);
    const ContactJacobian *jacobian =
        static_cast<const ContactJacobian *>(jacReader.m_currentByteLocation);
    do {
      hknpWorld *world = tc->m_world;
      int a =
          world->m_motions[world->m_bodies[jacobian->m_bodyId[0]].m_motionId]
              .m_cellIndex;
      int b =
          world->m_motions[world->m_bodies[jacobian->m_bodyId[1]].m_motionId]
              .m_cellIndex;
      hknpCsContactJacWriter *jacWriter;
      hknpCsContactJacGrid *jacGrid;
      int linkIdx;
      jacWriter = fixedWriter;
      jacGrid = fixedGrid;
      if (a == 255)
        linkIdx = b;
      else if (b == 255)
        linkIdx = a;
      else {
        jacWriter = movingWriter;
        jacGrid = movingGrid;
        unsigned cellA = (unsigned(a) + 1) & 0xff;
        unsigned cellB = (unsigned(b) + 1) & 0xff;
        linkIdx = hknpSpaceSplitter_s_cellPairToLinkIdlookup[cellB][cellA];
      }
      hknpCsContactJacRange rangeCopy;
      hkBlockStreamBase::Block *currentBlock = jacWriter->m_currentBlock;
      unsigned short startByteLocation =
          (unsigned short)jacWriter->m_currentByteLocation;
      unsigned short startBlockNumElements =
          (unsigned short)jacWriter->m_currentBlockNumElems;
      int numElements = -(jacWriter->m_blockStream->m_numTotalElements +
                          jacWriter->m_currentBlockNumElems);
      rangeCopy.m_startBlock = currentBlock;
      rangeCopy.m_startByteLocation = startByteLocation;
      rangeCopy.m_startBlockNumElements = startBlockNumElements;
      rangeCopy.m_numElements = numElements;
      (&jacWriter->m_solveStateInfo.totalBytes)[0] = 0;
      (&jacWriter->m_solveStateInfo.maxNumPoints)[0] = 0;
      hknpManifoldCollisionCache *manifoldCache = jacobian->m_manifoldCache;
      hkBlockStreamBase::Block *jacobianBlock;
      hknpStreamContactJacobian *dest = cloneJacobianIntoStream(
          jacobian, manifoldCache, &jacReader, jacWriter, &jacobianBlock);
      if (manifoldCache) {
        hkBlockStreamBase::Block *block = jacWriter->m_currentBlock;
        manifoldCache->m_contactJacobianBlock = block;
        manifoldCache->m_contactJacobianOffset =
            static_cast<unsigned short>((char *)dest - (char *)block);
      }
      rangeCopy.setEndPoint(jacWriter);
      rangeCopy.m_solveStateInfo = jacWriter->m_solveStateInfo;
      if (rangeCopy.m_numElements) {

        hknpCsContactJacRange &head = (*jacGrid)[linkIdx];
        if (!head.m_numElements)
          head = rangeCopy;
        else {
          hknpCsContactJacRange *copy = static_cast<hknpCsContactJacRange *>(
              jacWriter->reserve(sizeof(rangeCopy)));
          *copy = rangeCopy;
          if (!head.m_numElements)
            head = *copy;
          else {
            copy->m_next = head.m_next;
            head.m_next = copy;
          }
          jacWriter->m_currentByteLocation += sizeof(rangeCopy);
          ++jacWriter->m_currentBlockNumElems;
        }
      }
      jacobian =
          static_cast<const ContactJacobian *>(jacReader.m_currentByteLocation);
    } while (jacobian);
  }
}
}   // namespace ns_hknpStreamContactSolver_copyCrossGridJacobians

// @f4 0x1416b9290  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2630
namespace ns_hknpStreamContactSolver_allocateTemps {
// src: PC_PDB_2019 0x1416b9290

namespace hkBlockStreamBase {
    class Stream {
    public:
        uint64_t unk00;
        int32_t m_numTotalElements;
    };

    class Block;

    class Writer {
    public:
        void batchReserveAndAdvance(int32_t numElements, int32_t elementSize);

        Stream* m_blockStream;
        Block* m_currentBlock;
        int32_t m_currentByteLocation;
        int32_t m_currentBlockNum;
        uint64_t unk18;
        uint64_t unk20;
    };

    class Range {
    public:
        void setEndPoint(const Writer* __restrict writer);
        void setStartPoint(const Writer* __restrict writer) {
            Block* blk = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockIdx = static_cast<uint16_t>(writer->m_currentBlockNum);
            int32_t num = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNum);
            m_startBlock = blk;
            m_startByteLocation = byteLoc;
            m_startBlockIndex = blockIdx;
            m_numElements = num;
        }

        Block* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockIndex;
        int32_t m_numElements;
    };

    class LinkedRange : public Range {
    public:
        LinkedRange* m_next;
        uint64_t unk18;
    };
}

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
    uint8_t m_solverId;
    uint8_t pad21;
    uint16_t pad22;
    uint32_t pad24;
    uint64_t pad28;
};

class hknpCsContactJacRange : public hknpCsJacRange {
public:
    hkBlockStreamBase::Range m_tempRange;
    int32_t m_numTempBytes;
    int32_t m_maxElemSize;
};

namespace StreamContactSolver {
    inline void allocateTemps(hknpCsContactJacRange* jacRange, hknpCsUint8Writer* writer) {
        int32_t elemSize = jacRange->m_maxElemSize * 4 + 4;
        int32_t totalSize = jacRange->m_numTempBytes + writer->m_currentByteLocation;
        int32_t extra = 0;
        int32_t numBlocks = totalSize / 4064;
        while (numBlocks > 0) {
            totalSize += numBlocks * (elemSize - 4064);
            extra += numBlocks * elemSize;
            numBlocks = totalSize / 4064;
        }
        jacRange->m_tempRange.setStartPoint(writer);
        writer->batchReserveAndAdvance((jacRange->m_numTempBytes + extra) / 4, 4);
        jacRange->m_tempRange.setEndPoint(writer);
    }
}

class hknpStreamContactSolverBase {
public:
    virtual ~hknpStreamContactSolverBase();
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);

    uint64_t unk08;
};

class hknpStreamContactSolver : public hknpStreamContactSolverBase {
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);
};

hknpCsJacRange* hknpStreamContactSolver::allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers) {
    hknpCsUint8Writer* writer = writers[0];
    uint8_t solverId = jacRange->m_solverId;
    do {
        if (&StreamContactSolver::allocateTemps) {
            StreamContactSolver::allocateTemps(static_cast<hknpCsContactJacRange*>(jacRange), writer);
        }
        jacRange = static_cast<hknpCsJacRange*>(jacRange->m_next);
    } while (jacRange && jacRange->m_solverId == solverId);
    return jacRange;
}
}   // namespace ns_hknpStreamContactSolver_allocateTemps

// @f4 0x1416b93c0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2645
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hknpStreamContactSolver_solveJacobians {
// src: PC_PDB_2019 0x1416cbe50 (types, fields and inline sites)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50, hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// Q14: Inline the stream, size and solver helpers into the contact specialization.
// Our names include byteOffset, the mode labels, applied, row, angularA, angularB, vector intermediates,
// exec and the mode parameters of the inline helpers. The target has no
// recorded locals. Our local names include firstRange, stats, jac, state,
// bytesLeft, wordsLeft, numPoints, manifoldType, solve, cache, modTypes,
// frictionType, xyz, contiguous, local, angVelA, impulseApplied, vel, radius, a,
// temps, stateBytes, stateWords, clipped, impulses and the loop indices.
// Q14: This switch never uses the paired template arm from 0x1416cf310 and 0x1416cefb0. Dropping it breaks the match.

extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50); PC_PDB_2019 0x1416d1880 (public advanceAndAccessNext)
namespace hkBlockStreamBase {
struct Block;
// Q14: Align ranges to 16 so the linked range includes its full storage.
__declspec(align(16)) class Range {
public:
  Block *m_startBlock;
  hkUint16 m_startByteLocation;
  hkUint16 m_startBlockNumElements;
  int m_numElements;
};
class LinkedRange : public Range {
public:
  LinkedRange *m_next;
};

class Reader {
public:
  void setToRange(const Range *range);
  __forceinline const void *access() const { return m_currentByteLocation; }

protected:
  const void *advanceToNewBlock();

public:
  __forceinline const void *advanceAndAccessNext(int thisElemSize) {
    m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
    if (m_numElementsToReadInThisBlock > 0) {
      // Q14: Update the cursor directly. Return the new block directly on the slow path.
      m_currentByteLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
      return m_currentByteLocation;
    } else {
      return advanceToNewBlock();
    }
  }

  const hkBlockStreamBase::Block *m_currentBlock;
  const char *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks;
  int m_numElementsToReadInThisBlock;
};
class Modifier : public Reader {
public:
  __forceinline void setToRange(const Range *range) { Reader::setToRange(range); }
  __forceinline void *access() { return const_cast<void *>(Reader::access()); }
  // Blocks are 4 KB; the block header is part of that size.
  __forceinline int getBlockBytesLeft() const {
    return int(hkAddByteOffsetConst(reinterpret_cast<const char *>(m_currentBlock), 0x1000) -
               m_currentByteLocation);
  }
  __forceinline void *batchAdvanceAndAccessNext(unsigned int count, int thisElemSize) {
    const char *nextLocation = hkAddByteOffsetConst(m_currentByteLocation, count * thisElemSize);
    m_currentByteLocation = nextLocation;
    m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - count;
    if (m_numElementsToReadInThisBlock > 0)
      return const_cast<char *>(nextLocation);
    return advanceToNewBlock();
  }

protected:
  void *advanceToNewBlock();

public:
  void *m_allocator;
};
} // namespace hkBlockStreamBase

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
template <typename T> class hkBlockStream {
public:
  class Modifier : public hkBlockStreamBase::Modifier {};
  class Reader : public hkBlockStreamBase::Reader {
  public:
    template <typename T2> __forceinline const T2 *advanceAndAccessNext(int thisElemSize) {
      return (const T2 *)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
    }
  };
};

// src: PC_PDB_2019
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader {};

// src: PC_PDB_2019
struct hknpSolverStep {
  hkPadSpu<int> m_currentStep;
  hkSimdFloat32 m_intregratePositionFactor;
  hkPadSpu<int> m_flags;

  __forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpBodyIdBaseDiscriminant {};

// src: PC_PDB_2019 hkcdGsk::Cache
namespace hkcdGsk {
struct Cache {
  hkUint8 m_vertexIds[4];
  hkUint8 m_dimAb;
};
} // namespace hkcdGsk
struct hknpManifoldCollisionCache {
  hknpBodyId m_bodyA, m_bodyB;
  hkUint8 m_type, m_sizeDiv16;
  // src: PC_PDB_2019 hknpCollisionCache::m_scratch
  union {
    struct {
      hkUint8 m_edgeWeldingInfo, m_propertiesStartOffset;
    } m_gsk;
    struct {
      hkUint8 m_state;
    } m_trigger;
    hkUint16 m_data16;
  } m_scratch;
  hkUint16 m_linearTim, m_qualityFlagsOrTriggerFlags;
  hkcdGsk::Cache m_gskCache;
  hkUint8 m_propertyKeysUsed;
  hkUint16 m_shapeBmaterialId;
  hkUint32 m_propertyOffsets;
  hkUint32 m_separatingNormal;
  hknpManifoldSolverInfo m_manifoldSolverInfo;

  // The normal impulses are stored after the property blocks of the cache.
  __forceinline float *getImpulsesApplied() {
    const int keysUsed = m_propertyKeysUsed & 1;
    const int propertyBytes = (int((m_propertyOffsets & 0xf) * 4) + 15) & ~15;
    const int offset =
        propertyBytes * (1 - keysUsed) + (m_scratch.m_gsk.m_propertiesStartOffset + keysUsed * 4) * 16;
    return hkAddByteOffset(reinterpret_cast<float *>(this), offset);
  }
};

// src: PC_PDB_2019
struct hknpStreamContactJacobian {
  unsigned char m_type;
  unsigned char m_flags;
  unsigned char m_numPoints;
  unsigned char m_frictionType;
  unsigned char m_modTypes;
  unsigned char m_manifoldType;
  unsigned char m_clipImpulseFraction;
  unsigned char m_padding0;
  hknpBodyId m_bodyA;
  hknpBodyId m_bodyB;
  unsigned int m_solverVelIdA;
  unsigned int m_solverVelIdB;
  float m_clipMaxImpulse;
  unsigned int m_padding1;
  hkVector4f m_normal;
  hkPackedUnitVector<3> m_contactPlaneNormal;
  unsigned short m_padding2;
  hknpManifoldCollisionCache *m_manifoldCache;
  hknpStreamContactJacobian &operator=(const hknpStreamContactJacobian &);
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes {
  struct JacModHdr {
    unsigned int m_bodyFlags;
    unsigned char m_modTypes;
    unsigned char m_pad1[11];
  };

  struct JacModSurfaceVel {
    hkVector4f m_deltaRhs;
  };

  struct JacModInertiaFactor {
    hkHalf m_inertiaFactorA[4];
    hkHalf m_inertiaFactorB[4];
  };

  struct JacModMfoldData {
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    unsigned int m_pad[2];
  };
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpSolverVelocity {
private:
  float m_linearVelocity[3];
  float m_angularVelocity[3];
  hkHalf m_invInertiaTensor[3];
  hkHalf m_invMassIntertia;

  __forceinline const hkVector4f *vector1() const { return (const hkVector4f *)this + 1; }

public:
  __forceinline const hkVector4f *linearVelocity() const { return (const hkVector4f *)this; }
  __forceinline hkVector4f *linearVelocity() {
    // Q14: Take the address of the linear components before viewing the packed vector.
    float *xyz = m_linearVelocity;
    return reinterpret_cast<hkVector4f *>(xyz);
  }

  __forceinline void getAngularVelocity(hkVector4f &angVelOut) const {
    angVelOut.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
    angVelOut.zeroComponent<3>();
  }

  __forceinline void getInvInertias(hkVector4f &invInertiasOut) const {
    hkHalf8Util::unpackSecond(*vector1(), invInertiasOut);
  }

  __forceinline void setVelocity(const hkVector4f &linVel, const hkVector4f &angVel) {
    hkVector4f angPerm;
    angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
    linearVelocity()->setXYZ_W(linVel, angPerm);
    angPerm.store<2>(&m_angularVelocity[1]);
  }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian {
public:
  hkVector4f m_angular[2];

  __forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getRhsSr, getUserValueSr renames)
class hkp1Lin2AngJacobian {
public:
  hkVector4f m_linear0;
  hkVector4f m_angular[2];

  __forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
  __forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
  hkUint8 m_solverId;
};
class hknpCsJacAndTempsRange : public hknpCsJacRange {
public:
  hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
  int m_totalBytes, m_maxNumPoints;
};
class hknpSolverStepInfo;
struct hknpIdxRange {
  int m_start, m_numElements;
};

// src: PDB 1.10.155 (0x1419996f0), hknpCollisionFlags
struct hknpCollisionFlags : public hkFlags<void, int> {
  hknpCollisionFlags(const int &other) : hkFlags<void, int>(other) {}
  hknpCollisionFlags() {}
  operator int() const { return get(); }
};
class hknpSimulationThreadContext;
namespace StreamContactSolver {
struct ImpulseClipper;
}
class hknpContactJacobian;
class hknpModifier {
public:
  struct ContactSolverCallbackInput {
    const hknpStreamContactJacobian *m_contactJacobian;
    const hknpStreamContactJacobian *m_contactJacobianInMainMemory;
    hknpManifoldCollisionCache *m_collisionCache;
    int m_manifoldIndex;
    hkUint32 m_wasImpulseClipped;
  };
  struct ManifoldCreatedCallbackInput;
  // src: PDB 1.10.155, virtual slots 1 to 6 (0x1419996f0)
  virtual ~hknpModifier();
  virtual int getEnabledFunctions() = 0;
  virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &tl,
                                       const hknpModifierSharedData &sharedData, const hknpCdBody &cdBodyA,
                                       const hknpCdBody &cdBodyB,
                                       hknpModifier::ManifoldCreatedCallbackInput *input);
  virtual void manifoldProcessCallback(const hknpSimulationThreadContext &tl,
                                       const hknpModifierSharedData &sharedData, const hknpCdBody &cdBodyA,
                                       const hknpCdBody &cdBodyB, hknpManifold *manifold);
  virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &tl,
                                         const hknpModifierSharedData &sharedData,
                                         const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB,
                                         hknpManifoldCollisionCache *cache,
                                         hknpCollisionCacheDestructReason::Enum reason);
  virtual void postContactJacobianSetup(const hknpSimulationThreadContext &tl,
                                        const hknpSolverInfo &solverInfo, const hknpCdBodyBase &cdBodyA,
                                        const hknpCdBodyBase &cdBodyB,
                                        const hknpManifoldCollisionCache *cache, const hknpManifold *manifold,
                                        hknpContactJacobian *jacobian, int mxJacIdx);
  virtual void postContactJacobianReused(const hknpSimulationThreadContext &tl,
                                         const hknpSolverInfo &solverInfo, const hknpCdBodyBase &cdBodyA,
                                         const hknpCdBodyBase &cdBodyB, hknpManifoldCollisionCache *cache,
                                         hknpStreamContactJacobian *jac);
  virtual void postContactSolve(const hknpSimulationThreadContext &tc,
                                const hknpModifier::ContactSolverCallbackInput &input,
                                const hkVector4f &contactImpulses, float frictionFactor);
  virtual void postContactImpulseClipped(const hknpSimulationThreadContext &tc,
                                         const hknpModifier::ContactSolverCallbackInput &input,
                                         const float &sumContactImpulseUnclipped,
                                         const float &sumContactImpulseClipped);
};
class hknpModifierManager {
public:
  enum FunctionType { FUNCTION_POST_CONTACT_SOLVE = 4, FUNCTION_POST_CONTACT_IMPULSE_CLIPPED = 5 };
  struct ModifierEntry {
    hknpCollisionFlags m_enablingFlags;
    hknpModifier *m_modifier;
  };
  struct ModifierEntries {
    int m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
  };
  __forceinline hkUint32 isFunctionRegistered(int function, hknpCollisionFlags flags) const {
    return m_modifiersPerFunction[function].m_allEnablingFlags & flags.get();
  }
  ModifierEntries m_modifiersPerFunction[10];
};
struct hkCommand {
  hkUint16 m_sizePaddedTo16;
  hkUint8 m_filterBits;
  hkUint8 m_primaryType;
  hkUint16 m_secondaryType;
};
struct hknpBinaryBodyEvent : hkCommand {
  hknpBodyId m_bodyIds[2];
};
struct hknpContactSolverEvent : hknpBinaryBodyEvent {
  const hknpStreamContactJacobian *m_contactJacobian;
  hkUint8 m_manifoldIndex;
  hkUint8 m_contactSolverType;
};
struct hknpMotionWeldTOICommand : hknpContactSolverEvent {
  hknpMotionWeldTOICommand(hknpBodyId bodyA, hknpBodyId bodyB);
};
// src: PC_PDB_2019 hkSecondaryCommandDispatcher inherits the four base slots.
class hkSecondaryCommandDispatcher : public hkReferencedObject {
public:
  virtual void exec(const hkCommand &command);
};
class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher {};
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
class Stream {
public:
  hkBlockStreamAllocator *m_allocator;
  int m_numTotalElements;
  Stream *m_blockStreamPpu;
  hkBool m_partiallyFreed, m_zeroNewBlocks, m_isLocked, m_spuWronglySentConsumedBlockStreamBack;
  hkInplaceArrayAligned16<Block *, 24, hkContainerHeapAllocator> m_blocks;
};
} // namespace hkBlockStreamBase
template <> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream {};
// src: PC_PDB_2019 hknpSimulationThreadContext
class hknpWorld;
class hknpBodyQuality;
class hknpMaterial;
class hknpMotionProperties;
class hknpShapeTagCodec;
class hknpDeactivationThreadData;
class hknpDeactivationStepInfo;
class hknpSpaceSplitterData;
class hknpSimulationThreadContext {
public:
  hknpWorld* m_world;
  const hknpBodyQuality* m_qualities;
  hkPadSpu<unsigned int> m_numQualities;
  const hknpMaterial* m_materials;
  hkPadSpu<unsigned int> m_numMaterials;
  const hknpMotionProperties* m_motionProperties;
  hkPadSpu<hknpModifierManager *> m_modifierManager;
  const hknpShapeTagCodec* m_shapeTagCodec;
  int m_contactSolverType;
  hknpInplaceTriangleShape m_triangleShapePrototype0, m_triangleShapePrototype1;
  void *m_triangleShapePrototypes[2];
  hknpDeactivationThreadData* m_deactivationData;
  hknpSolverStepInfo *m_solverStepInfo;
  hknpDeactivationStepInfo* m_deactivationStepInfo;
  void *m_cellIdxToGlobalSolverId;
  hknpSpaceSplitterData* m_spaceSplitterData;
  bool m_useHeapMemoryForJacobians;
  void *m_tempAllocator, *m_heapAllocator, *m_jacobianAllocator;
  void *m_jacInjectors[3];
  hkBlockStream<hkCommand> m_commandBlockStream;
  hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
  __forceinline void execCommand(const hkCommand &command) const { m_commandWriter->exec(command); }
};

static_assert(offsetof(hknpSimulationThreadContext, m_commandWriter) == 0x3a0, "command writer");

// src: PC_PDB_2019 0x1416ca400
namespace StreamContactSolver {
enum FrictionType {
  JH_NO_FRICTION = 0,
  JH_FRICTION_3D = 3,
  JH_FRICTION_3D_ITER = 4,
  JH_NUM_FRICTION_TYPES = 5
};

enum ModifierType {
  MODIFIER_NONE = 0x0,
  MODIFIER_MASSCHANGER = 0x1,
  MODIFIER_SURFACEVEL = 0x2,
  MODIFIER_FUNC_BEGIN = 0x4,
  MODIFIER_FUNC_POSTSOLVE = 0x4,
  MODIFIER_FUNC_CLIPPED = 0x8,
  MODIFIER_FUNC_TOI = 0x10,
  MODIFIER_MFOLD_DATA = 0x1c
};

enum JacHeaderFlags {
  JH_NO_FLAGS = 0x0,
  JH_IS_LINK_FLIPPED = 0x1,
  JH_CONVERGE = 0x2,
  JH_ENABLE_STICKY = 0x4,
  JH_SURFACE_VELOCITY_DIRTY = 0x8
};

struct JacAngular {
  hkVector4f m_angular[2];

  __forceinline hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
  __forceinline hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
};

struct Jac3dFriction {
  hkp1Lin2AngJacobian m_jacDir0;
  hkp1Lin2AngJacobian m_jacDir1;
  hkp2AngJacobian m_jacAng;
  float m_invJac01;
  float m_maxImpulse;
  float m_contactRadius;
  float m_iterativeFriction;
};

struct PairVelocities {
  hkVector4f m_angVelA;
  hkVector4f m_angVelB;
  hkVector4f m_linVelA;
  hkVector4f m_linVelB;
};

struct VelocityAccumulator : public PairVelocities {
  hkVector4f m_invMassA;
  hkVector4f m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;

  template <int ONE_BODY>
  __forceinline void read(const hknpStreamContactJacobian *header, hknpSolverVelocity **sv) {
    // Q14: Resolve both pointers before unpacking each quantity for A and B.
    // Q14: Clear the pointer and all three vectors for a fixed B.
    const int flipped = header->m_flags & JH_IS_LINK_FLIPPED;
    m_velA = &sv[flipped][header->m_solverVelIdA];
    m_velB = ONE_BODY ? 0 : &sv[1 - flipped][header->m_solverVelIdB];
    // Q14: Unpack the two resolved velocity pointers in a second read overload.
    read<ONE_BODY>(m_velA, m_velB);
  }

  template <int ONE_BODY> __forceinline void read(hknpSolverVelocity *velA, hknpSolverVelocity *velB) {
    velA->getAngularVelocity(m_angVelA);
    if (ONE_BODY)
      m_angVelB.setZero();
    else
      velB->getAngularVelocity(m_angVelB);
    m_linVelA = *velA->linearVelocity();
    if (ONE_BODY)
      m_linVelB.setZero();
    else
      m_linVelB = *velB->linearVelocity();
    velA->getInvInertias(m_invMassA);
    if (ONE_BODY)
      m_invMassB.setZero();
    else
      velB->getInvInertias(m_invMassB);
    m_iterSumImpulses.setZero();
  }

  template <int ONE_BODY> __forceinline void write(hknpSolverVelocity *velA, hknpSolverVelocity *velB) {
    // Q14: Bind the angular velocity and destination for A by reference.
    const hkVector4f &angVelA = m_angVelA;
    hknpSolverVelocity &a = *velA;
    a.setVelocity(m_linVelA, angVelA);
    if (!ONE_BODY) {
      velB->setVelocity(m_linVelB, m_angVelB);
    }
  }

  // Q14: Forward the stored velocity pointers to the two-argument writer.
  template <int ONE_BODY> __forceinline void write() { write<ONE_BODY>(m_velA, m_velB); }
};

struct SolveStateHdr {
  float frictionFraction;
  float firstNormalImpulse;

  __forceinline float *normalImpulse(int idx) { return &firstNormalImpulse + idx; }
  __forceinline const float *normalImpulse(int idx) const { return &firstNormalImpulse + idx; }
  static __forceinline int sizeOfSolveState(int numPoints) { return (numPoints + 1) * int(sizeof(float)); }
  __forceinline void init(int numPoints) { hkString::memSet4(this, 0, sizeOfSolveState(numPoints) / 4); }
  template <int WRITE_FRICTION> __forceinline void write(hknpManifoldCollisionCache *cache, int numPoints) {
    // Q14: Copy the impulses with an int index and float pointers.
    float *normalImpulses = cache->getImpulsesApplied();
    const float *pimp = &firstNormalImpulse;
    for (int i = 0; i < numPoints; i++)
      normalImpulses[i] = pimp[i];
    if (WRITE_FRICTION)
      cache->m_manifoldSolverInfo.m_frictionRhsMultiplier.setReal<false>(frictionFraction);
  }
};

struct ConvergeState {
  hkSimdFloat32 maxDv;

  __forceinline void reset() { maxDv.setZero(); }
  __forceinline void update(const hkSimdFloat32 &dv) { maxDv.setMax(maxDv, dv); }
};

struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold;
  hkSimdFloat32 maxImpulseToAppply;
  float sumUnclipped;
  float sumClipped;
  unsigned int wasClipped;
  bool hasModifier;
  bool enableSticky;

  template <int CLIP> __forceinline void init(const hknpStreamContactJacobian *header) {
    if (CLIP) {
      // Q14: The clipped cases record the callback bit even when the solve ignores it.
      hasModifier = (header->m_modTypes & MODIFIER_FUNC_CLIPPED) != 0;
      sumClipped = 0.0f;
      wasClipped = 0;
      sumUnclipped = 0.0f;
      maxImpulseThreshold.load<1, HK_IO_NATIVE_ALIGNED>(&header->m_clipMaxImpulse);
      hkSimdFloat32 fraction;
      fraction.setFromUint8(header->m_clipImpulseFraction);
      fraction.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
      maxImpulseToAppply.setMul(fraction, maxImpulseThreshold);
    }
    enableSticky = (header->m_flags & JH_ENABLE_STICKY) != 0;
  }

  __forceinline void clipBelow(const hkSimdFloat32 &impulseApplied, hkSimdFloat32 &impulse) const {
    hkSimdFloat32 minImp;
    // Q14: Set the lower bound in separate sticky and zero branches.
    if (enableSticky) {
      minImp = -impulseApplied;
    } else {
      minImp.setZero();
    }
    impulse.setMax(minImp, impulse);
  }

  __forceinline void clipAbove(hkSimdFloat32 &impulse) {
    wasClipped |= impulse.isGreater(maxImpulseThreshold);
    hkSimdFloat32 suc;
    suc.load<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
    hkSimdFloat32 sc;
    sc.load<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
    suc.add(impulse);
    // Q14: Name the comparison mask before selecting the clipped impulse.
    const hkVector4fComparison clipped = impulse.greater(maxImpulseThreshold);
    impulse.setSelect(clipped, maxImpulseToAppply, impulse);
    sc.add(impulse);
    suc.store<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
    sc.store<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
  }

  template <int CLIP> __forceinline void clip(const hkSimdFloat32 &impulseApplied, hkSimdFloat32 &impulse) {
    clipBelow(impulseApplied, impulse);
    if (CLIP) {
      clipAbove(impulse);
    }
  }
};

struct Stats {
  int iter;
  unsigned int id;
  unsigned int solveJacCallCount;
  unsigned int manifoldCount;
  unsigned int contactPointCount;
  unsigned int contactPairPointCount;
  unsigned int solveSingleNoEarlyOutCount;
  unsigned int contiguousManifoldCount;
  unsigned int staticManifoldCount;
  unsigned int staticContactPointCount;
};

template <typename T> __forceinline T *byteOffset(const void *base, int offset) {
  return (T *)((char *)base + offset);
}

__forceinline int sizeoOfJacFriction(int frictionType) { return StreamContactSolver_sizeoOfJacFriction_frictionDataSize[frictionType]; }

__forceinline int sizeoOfUpToJacAng(int pointIdx) {
  return (int)sizeof(hknpStreamContactJacobian) + pointIdx * (int)sizeof(JacAngular);
}

__forceinline int sizeoOfUpToFriction(int numPoints) { return sizeoOfUpToJacAng(numPoints); }

__forceinline int sizeoOfUpToFriction(const hknpStreamContactJacobian *jh) {
  // Q14: Use the end of the angular rows as the start of friction.
  return sizeoOfUpToJacAng(jh->m_numPoints);
}

__forceinline int sizeoOfJacModData(unsigned char modTypes) {
  // Q14: Keep the nonempty branch first, as in getTotalSize (0x1416b3640).
  if (modTypes) {
    return static_cast<int>(
        sizeof(hknpStreamContactSolverTypes::JacModHdr) +
        ((modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0) +
        ((modTypes & MODIFIER_MASSCHANGER) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0) +
        ((modTypes & MODIFIER_MFOLD_DATA) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0));
  }
  return 0;
}

__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType) {
  return sizeoOfUpToFriction(numPoints) + sizeoOfJacFriction(frictionType);
}

__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian *jh) {
  return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
}

// Q14: Pass the point count and both type bytes directly to the size helper.
__forceinline int sizeOf(int numPoints, unsigned char frictionType, unsigned char modTypes) {
  return sizeoOfUpToModHdr(numPoints, frictionType) + sizeoOfJacModData(modTypes);
}

__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
}

__forceinline int sizeoOfUpToInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return sizeoOfUpToSurfaceVel(hdr) + (int)((hdr->m_modTypes & MODIFIER_SURFACEVEL)
                                                ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel)
                                                : 0);
}

__forceinline hknpStreamContactSolverTypes::JacModHdr *getJacModHdr(const hknpStreamContactJacobian *jh) {
  return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
}

__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel *
getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return (hknpStreamContactSolverTypes::JacModSurfaceVel *)((char *)hdr + sizeoOfUpToSurfaceVel(hdr));
}

__forceinline hknpStreamContactSolverTypes::JacModInertiaFactor *
getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return byteOffset<hknpStreamContactSolverTypes::JacModInertiaFactor>(hdr, sizeoOfUpToInertiaFactor(hdr));
}

__forceinline void modify(const hknpStreamContactJacobian *header, VelocityAccumulator *accum) {
  if (header->m_modTypes & MODIFIER_MASSCHANGER) {
    const hknpStreamContactSolverTypes::JacModHdr *jmh = getJacModHdr(header);
    const hknpStreamContactSolverTypes::JacModInertiaFactor *jmif = getJacModInertiaFactor(jmh);
    // Q14: Load both scales before either multiply and scale the zero B vector in cases 1 and 9.
    hkVector4f inertiaFactorA;
    inertiaFactorA.load<4>(jmif->m_inertiaFactorA);
    hkVector4f inertiaFactorB;
    inertiaFactorB.load<4>(jmif->m_inertiaFactorB);
    accum->m_invMassA.mul(inertiaFactorA);
    accum->m_invMassB.mul(inertiaFactorB);
  }
}

template <int ONE_BODY>
__forceinline hkSimdFloat32 calcNormalVelDiff(const hkVector4f &normal, const JacAngular *aj,
                                              const hkVector4f &linVelA, const hkVector4f &angVelA,
                                              const hkVector4f &linVelB, const hkVector4f &angVelB) {
  hkVector4f c;
  if (ONE_BODY) {
    c = linVelA;
  } else {
    c.setSub(linVelA, linVelB);
  }
  // Q14: Multiply the linear term separately and add it after the angular terms.
  c.mul(normal);
  hkVector4f a;
  a.setMul(aj->m_angular[0], angVelA);
  if (!ONE_BODY) {
    // Q14: Accumulate the second angular product directly in the normal projection.
    a.addMul(aj->m_angular[1], angVelB);
  }
  a.add(c);
  // Q14: Return the named horizontal sum as in calcNormalVelDiff at 0x1416cbe50.
  hkSimdFloat32 vel = a.horizontalAdd<3>();
  return vel;
}

template <int ONE_BODY>
__forceinline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian *header, const JacAngular *aj,
                                              VelocityAccumulator &accum) {
  // Q14: Subtract the projection directly from the target velocity.
  return aj->getRhs() - calcNormalVelDiff<ONE_BODY>(header->m_normal, aj, accum.m_linVelA, accum.m_angVelA,
                                                    accum.m_linVelB, accum.m_angVelB);
}

template <int CLIP>
__forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                       float *impulseAppliedPtr, const hkSimdFloat32 &prevImpulse) {
  clipper.clip<CLIP>(prevImpulse, impulse);
  // Q14: Store the updated impulse through a named scalar in both overloads.
  const hkSimdFloat32 impulseApplied = prevImpulse + impulse;
  impulseApplied.store<1>(impulseAppliedPtr);
}

template <int CLIP>
__forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                       float *impulseAppliedPtr) {
  hkSimdFloat32 prevImpulse;
  prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(impulseAppliedPtr);
  clipAndStoreImpulse<CLIP>(clipper, impulse, impulseAppliedPtr, prevImpulse);
}

// src: PC_PDB_2019 0x1416cd8f0 (inline name) and 0x1416ce6e0 (angular row)
// Q14: Pass both angular vectors by reference and broadcast each linear scale.
template <int ONE_BODY>
__forceinline void applyImpulseBroadscast(const hkSimdFloat32 &impulse, const hkVector4f &normal,
                                          const hkVector4f &angularA, const hkVector4f &angularB,
                                          VelocityAccumulator &accum) {
  hkVector4f impA;
  impA.setMul(impulse, accum.m_invMassA);
  hkVector4f impB;
  if (!ONE_BODY) {
    impB.setMul(impulse, accum.m_invMassB);
  }
  hkVector4f linA;
  linA.setBroadcast<3>(impA);
  accum.m_linVelA.addMul(normal, linA);
  if (!ONE_BODY) {
    hkVector4f linB;
    linB.setBroadcast<3>(impB);
    accum.m_linVelB.subMul(normal, linB);
  }
  // Q14: Bind the angular velocity of A by reference just before updating it.
  hkVector4f &angVelA = accum.m_angVelA;
  angVelA.addMul(impA, angularA);
  if (!ONE_BODY) {
    accum.m_angVelB.addMul(impB, angularB);
  }
  // Q14: Assign the sum directly to the accumulator.
  accum.m_iterSumImpulses = accum.m_iterSumImpulses + impulse;
}

template <int ONE_BODY, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solveNormal(const hknpStreamContactJacobian *header, const JacAngular *aj, int pi,
                               VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                               ConvergeState &converge, Stats &stats) {
  (void)stats;
  hkSimdFloat32 dv = calcNormalVelDiff<ONE_BODY>(header, aj, accum);
  // Q14: Resolve the impulse slot before updating convergence and testing for an early exit.
  float *applied = state->normalImpulse(pi);
  if (CONVERGE)
    converge.update(dv);
  hkSimdFloat32 prevImpulse;
  prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(applied);
  if (EARLY_OUT) {
    hkSimdFloat32 checkdv;
    checkdv.setMax(prevImpulse, dv);
    if (checkdv.isLessEqualZero())
      return;
  }
  // Q14: Reuse the loaded impulse during unclipped convergence. Use the general load path otherwise.
  // Q14: Both arms compute the same values and both run. The match needs the split; either arm alone breaks it.
  // Q14: Bind the angular row by reference after storing each impulse.
  if (CONVERGE && !CLIP) {
    hkSimdFloat32 impulse = dv * aj->getEffMass();
    clipAndStoreImpulse<false>(clipper, impulse, applied, prevImpulse);
    const JacAngular &row = *aj;
    applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, row.m_angular[0], row.m_angular[1], accum);
  } else {
    hkSimdFloat32 impulse = dv * aj->getEffMass();
    clipAndStoreImpulse<CLIP>(clipper, impulse, applied);
    const JacAngular &row = *aj;
    applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, row.m_angular[0], row.m_angular[1], accum);
  }
}

template <int ONE_BODY, int CONTIGUOUS, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solveNormals(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *header,
                                VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                ConvergeState &converge, Stats &stats) {
  (void)reader;
  const hknpStreamContactJacobian &contact = *header;
  const JacAngular *aj = reinterpret_cast<const JacAngular *>(&contact + 1);
  // Q14: Bind the header by reference. Advance the angular row and point index in the loop update.
  for (int pi = 0; pi < contact.m_numPoints; ++aj, ++pi) {
    solveNormal<ONE_BODY, EARLY_OUT, CLIP, CONVERGE>(&contact, aj, pi, accum, clipper, state, converge, stats);
  }
}

// src: PC_PDB_2019 0x1416cf310, 0x1416cefb0, 0x1416cfb80
template <int ONE_BODY>
__forceinline hkSimdFloat32 calcPairDependency(const hkVector4f &angA0, const hkVector4f &angA1,
                                               const hkVector4f &invMassA, const hkVector4f &angB0,
                                               const hkVector4f &angB1, const hkVector4f &invMassB) {
  hkVector4f va;
  va.setMul(angA0, angA1);
  va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 dep = va.dot<4>(invMassA);
  if (!ONE_BODY) {
    va.setMul(angB0, angB1);
    va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    dep.add(va.dot<4>(invMassB));
  }
  return dep;
}

template <int ONE_BODY, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                                   VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                   ConvergeState &converge, Stats &stats) {
  (void)stats;
  hkSimdFloat32 dv0 = calcNormalVelDiff<ONE_BODY>(header, &aj0[0], accum);
  if (CONVERGE) {
    converge.update(dv0);
  }
  hkSimdFloat32 dv1 = calcNormalVelDiff<ONE_BODY>(header, &aj0[1], accum);
  if (CONVERGE) {
    converge.update(dv1);
  }
  hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
  clipAndStoreImpulse<CLIP>(clipper, impulse0, state->normalImpulse(pi));
  applyImpulseBroadscast<ONE_BODY>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);
  dv1.subMul(calcPairDependency<ONE_BODY>(aj0[0].m_angular[0], aj0[1].m_angular[0], accum.m_invMassA,
                                          aj0[0].m_angular[1], aj0[1].m_angular[1], accum.m_invMassB),
             impulse0);
  hkSimdFloat32 checkdv1;
  checkdv1.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi + 1));
  checkdv1.setMax(checkdv1, dv1);
  if (checkdv1.isLessEqualZero()) {
    return;
  }
  hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
  clipAndStoreImpulse<CLIP>(clipper, impulse1, state->normalImpulse(pi + 1));
  applyImpulseBroadscast<ONE_BODY>(impulse1, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
}

template <int ONE_BODY, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solvePairNormals(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *header,
                                    VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                    ConvergeState &converge, Stats &stats) {
  (void)reader;
  const JacAngular *aj0 = (const JacAngular *)(header + 1);
  for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2) {
    solvePairNormal<ONE_BODY, EARLY_OUT, CLIP, CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
  }
}

template <int CONTIGUOUS, int ONE_BODY, int USE_PAIR, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solveContactNormals(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *header,
                                       VelocityAccumulator &accum, ImpulseClipper &clipper,
                                       SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
  if (USE_PAIR) {
    solvePairNormals<ONE_BODY, EARLY_OUT, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
  } else {
    solveNormals<ONE_BODY, CONTIGUOUS, EARLY_OUT, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
  }
}

template <int CONTIGUOUS, int ONE_BODY, int USE_PAIR, int EARLY_OUT, int CLIP>
__forceinline void solveContactNormalsConverge(hknpCsUint8Reader &reader,
                                               const hknpStreamContactJacobian *header,
                                               VelocityAccumulator &accum, ImpulseClipper &clipper,
                                               SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
  converge.reset();
  int z = 0;
  do {
    solveContactNormals<CONTIGUOUS, ONE_BODY, USE_PAIR, EARLY_OUT, CLIP, true>(reader, header, accum, clipper, state, converge,
                                                              stats);
    ++z;
  } while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}

template <int ONE_BODY>
__forceinline void applyImpulse(const hkSimdFloat32 &impulse, const hkVector4f &linear,
                                const hkVector4f *angular, PairVelocities &vel,
                                const hkVector4f &invMassA, const hkVector4f &invMassB) {
  // Q14: Use a PairVelocities reference and index the angular rows in both friction impulse helpers.
  hkVector4f linfA;
  linfA.setMul(linear, invMassA.getComponent<3>());
  hkVector4f linfB;
  if (!ONE_BODY) {
    linfB.setMul(linear, invMassB.getComponent<3>());
  }
  hkVector4f angfA;
  angfA.setMul(angular[0], invMassA);
  hkVector4f angfB;
  if (!ONE_BODY) {
    angfB.setMul(angular[1], invMassB);
  }
  vel.m_linVelA.addMul(linfA, impulse);
  if (!ONE_BODY) {
    vel.m_linVelB.subMul(linfB, impulse);
  }
  vel.m_angVelA.addMul(angfA, impulse);
  if (!ONE_BODY) {
    vel.m_angVelB.addMul(angfB, impulse);
  }
}

template <int ONE_BODY>
__forceinline void applyAngularImpulse(const hkSimdFloat32 &impulse, const hkVector4f *angular,
                                       PairVelocities &vel, const hkVector4f &invMassA,
                                       const hkVector4f &invMassB) {
  hkVector4f angfA;
  angfA.setMul(angular[0], invMassA);
  hkVector4f angfB;
  if (!ONE_BODY) {
    angfB.setMul(angular[1], invMassB);
  }
  vel.m_angVelA.addMul(angfA, impulse);
  if (!ONE_BODY) {
    vel.m_angVelB.addMul(angfB, impulse);
  }
}

// Q14: Return each friction projection difference directly.
template <int ONE_BODY>
__forceinline hkSimdFloat32 getLinProjVel(const hkp1Lin2AngJacobian &jac, const hkVector4f &velAminusB,
                                          const hkVector4f &angVelA, const hkVector4f &angVelB,
                                          const hkSimdFloat32 &rhs) {
  hkVector4f a;
  a.setMul(angVelA, jac.m_angular[0]);
  // Q14: Use addMul for the second angular term and the linear term in the friction projections.
  if (!ONE_BODY) {
    a.addMul(angVelB, jac.m_angular[1]);
  }
  a.addMul(velAminusB, jac.m_linear0);
  return rhs - a.horizontalAdd<3>();
}

template <int ONE_BODY>
__forceinline hkSimdFloat32 getAngProjVel(const hkp2AngJacobian &jac, const hkVector4f &angVelA,
                                          const hkVector4f &angVelB, const hkSimdFloat32 &rhs) {
  hkVector4f a;
  a.setMul(angVelA, jac.m_angular[0]);
  if (!ONE_BODY) {
    a.addMul(angVelB, jac.m_angular[1]);
  }
  return rhs - a.horizontalAdd<3>();
}

template <int ONE_BODY>
__forceinline void calc3dFrictionVelDiffs(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                                          const Jac3dFriction *jf, VelocityAccumulator &accum,
                                          hkSimdFloat32 &dv0, hkSimdFloat32 &dv1, hkSimdFloat32 &dva) {
  // Q14: Form the two-body velocity difference with setSub.
  hkVector4f velAminusB;
  if (ONE_BODY) {
    velAminusB = accum.m_linVelA;
  } else {
    velAminusB.setSub(accum.m_linVelA, accum.m_linVelB);
  }
  // Q14: Bind both angular velocities before the surface-velocity test.
  const hkVector4f &angVelA = accum.m_angVelA;
  const hkVector4f &angVelB = accum.m_angVelB;
  if (jh->m_modTypes & MODIFIER_SURFACEVEL) {
    const hkVector4f &surface = getJacModSurfaceVel(getJacModHdr(jh))->m_deltaRhs;
    // Q14: Bind the surface vector before projecting its three components.
    // Q14: Initialize both tangent targets with the sum and product operators. Keep setAddMul for spin.
    const hkSimdFloat32 rhs0 =
        jf->m_jacDir0.getRhsSr() + surface.getComponent<0>() * step.m_intregratePositionFactor;
    dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, angVelA, angVelB, rhs0);
    const hkSimdFloat32 rhs1 =
        jf->m_jacDir1.getRhsSr() + surface.getComponent<1>() * step.m_intregratePositionFactor;
    dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, angVelA, angVelB, rhs1);
    hkSimdFloat32 rhsa;
    rhsa.setAddMul(jf->m_jacAng.getRhsSr(), surface.getComponent<2>(), step.m_intregratePositionFactor);
    dva = getAngProjVel<ONE_BODY>(jf->m_jacAng, angVelA, angVelB, rhsa);
  } else {
    dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, angVelA, angVelB, jf->m_jacDir0.getRhsSr());
    dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, angVelA, angVelB, jf->m_jacDir1.getRhsSr());
    dva = getAngProjVel<ONE_BODY>(jf->m_jacAng, angVelA, angVelB, jf->m_jacAng.getRhsSr());
  }
}

template <int ONE_BODY>
__forceinline void solve3dFrictionOrig(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                                       const Jac3dFriction *jf, const hkSimdFloat32 &maxImpulse,
                                       VelocityAccumulator &accum, SolveStateHdr *state) {
  hkSimdFloat32 dv0, dv1, dva;
  calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

  // Q14: Read the angular mass directly from W as in 0x1416c9ab0.
  // Q14: Copy the projected angular velocity difference before scaling it in place with setMul.
  hkSimdFloat32 angularImp = dva;
  angularImp.setMul(jf->m_jacAng.m_angular[0].getComponent<3>(), angularImp);

  // Q14: Load the off-diagonal coefficient as a scalar.
  hkSimdFloat32 invJac01;
  invJac01.load<1>(&jf->m_invJac01);
  hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
  hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

  // Q14: Use setMul for the squared impulse limit.
  hkSimdFloat32 maxSquared;
  maxSquared.setMul(maxImpulse, maxImpulse);
  hkSimdFloat32 impSquared = imp0 * imp0 + imp1 * imp1 + angularImp * angularImp;

  if (impSquared.isGreater(maxSquared)) {
    if (maxSquared.isEqualZero()) {
      state->frictionFraction = 0.0f;
      return;
    }

    hkSimdFloat32 frictionRadius;
    // Q14: Read the radius through a reference for the limit and again for the final impulse.
    const float &radius = jf->m_contactRadius;
    frictionRadius.load<1>(&radius);
    hkSimdFloat32 angVel = dva * frictionRadius;
    // Q14: Halve the squared linear speed before squaring the angular speed.
    // Q14: Pass the half constant by value to getConstant.
    hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
    linVelSqr.mul(hkSimdFloat32::getConstant(HK_QUADREAL_INV_2));
    hkSimdFloat32 angVelSqr = angVel * angVel;

    hkSimdFloat32 relLinFrictionImportance;
    relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
    relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    // Q14: Read both lower bounds with the template overload.
    relLinFrictionImportance.setMax(relLinFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

    // Q14: As in solve3dFrictionOrig<1> (0x1416c9ab0), form the linear term again at normalization.
    const hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
    // Q14: Reuse the inverse length as the linear friction multiplier.
    hkSimdFloat32 linFrictionMultiplier = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();

    hkSimdFloat32 relAngFrictionImportance =
        hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
    relAngFrictionImportance.setMax(relAngFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

    hkSimdFloat32 maxAngFriction;
    maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

    linFrictionMultiplier.mul(relLinFrictionImportance * maxImpulse);
    linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

    hkSimdFloat32 angFrictionImpulse;
    angFrictionImpulse.setAbs(angularImp);
    hkSimdFloat32 angFrictionMultiplier;
    angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
    angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

    imp0 = imp0 * linFrictionMultiplier;
    imp1 = imp1 * linFrictionMultiplier;
    angularImp = angularImp * angFrictionMultiplier;

    if (step.isLastIteration()) {
      hkSimdFloat32 minMultiplier;
      minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
      minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
      hkSimdFloat32 maxMultiplier;
      maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
      hkSimdFloat32 multiplier;
      multiplier.setMin(minMultiplier, maxMultiplier);
      multiplier.store<1>(&state->frictionFraction);
    }
  } else {
    state->frictionFraction = 1.0f;
  }

  hkSimdFloat32 contactRadius;
  const float &radius = jf->m_contactRadius;
  contactRadius.load<1>(&radius);
  applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum, accum.m_invMassA,
                         accum.m_invMassB);
  applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum, accum.m_invMassA,
                         accum.m_invMassB);
  angularImp.mul(contactRadius);
  applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular, accum, accum.m_invMassA,
                                accum.m_invMassB);
}

template <int ONE_BODY>
__forceinline void solve3dFriction(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                                   const Jac3dFriction *jf, VelocityAccumulator &accum,
                                   SolveStateHdr *state) {
  hkSimdFloat32 maxImpulse;
  if (jh->m_frictionType == JH_FRICTION_3D_ITER) {
    // Q14: Broadcast the iterative coefficient with setFromFloat.
    hkSimdFloat32 iterFrict;
    iterFrict.setFromFloat(jf->m_iterativeFriction);
    maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
  } else {
    maxImpulse.load<1>(&jf->m_maxImpulse);
  }
  solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
}

template <int CONTIGUOUS, int ONE_BODY, int USE_PAIR, int EARLY_OUT, int CLIP>
__forceinline void solveContact(const hknpSolverStep &step, hknpCsUint8Reader &reader,
                                const hknpStreamContactJacobian *header, hknpSolverVelocity **const sv,
                                ImpulseClipper &clipper, SolveStateHdr *state, Stats &stats) {
  clipper.init<CLIP>(header);
  VelocityAccumulator accum;
  accum.read<ONE_BODY>(header, sv);
  modify(header, &accum);
  ConvergeState converge;
  solveContactNormals<CONTIGUOUS, ONE_BODY, USE_PAIR, EARLY_OUT, CLIP, false>(
      reader, header, accum, clipper, state, converge, stats);
  if (header->m_frictionType != JH_NO_FRICTION) {
    const Jac3dFriction *friction = byteOffset<const Jac3dFriction>(header, sizeoOfUpToFriction(header));
    solve3dFriction<ONE_BODY>(step, header, friction, accum, state);
  }
  if (header->m_flags & JH_CONVERGE) {
    solveContactNormalsConverge<CONTIGUOUS, ONE_BODY, USE_PAIR, EARLY_OUT, CLIP>(
        reader, header, accum, clipper, state, converge, stats);
  }
  accum.write<ONE_BODY>();
  // Q14: Advance the reader inside each specialization so a trap skips advancement.
  reader.advanceAndAccessNext<hknpStreamContactJacobian>(
      sizeOf(header->m_numPoints, header->m_frictionType, header->m_modTypes));
}

static __forceinline void skipContact(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *jac,
                                      Stats &) {
  const bool contiguous = !(jac->m_type & 2);
  hknpStreamContactJacobian local;
  if (!contiguous) {
    local = *jac;
    reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeof(local));
  }
  const hknpStreamContactJacobian *header = contiguous ? jac : &local;
  for (int i = 0; i < jac->m_numPoints; ++i)
    if (!contiguous)
      reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeof(JacAngular));
  if (header->m_frictionType && !contiguous)
    reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeof(Jac3dFriction));
  if (!contiguous) {
    // Q14: Read the modifier byte directly from the header for the fragment test and size.
    if (header->m_modTypes)
      reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeoOfJacModData(header->m_modTypes));
  } else {
    reader.advanceAndAccessNext<hknpStreamContactJacobian>(
        sizeOf(header->m_numPoints, header->m_frictionType, header->m_modTypes));
  }
}

// Q14: Index both callback loops directly and test the enabling bits with get() and the body mask.
static __forceinline void firePostSolveModifiers(const hknpSimulationThreadContext &tc,
                                                 const hknpStreamContactJacobian *jh,
                                                 const hknpStreamContactJacobian *jhInMainMemory,
                                                 const ImpulseClipper &clipper, const SolveStateHdr *state) {
  if (jh->m_modTypes < MODIFIER_FUNC_BEGIN)
    return;
  const hknpStreamContactSolverTypes::JacModHdr *jmh = getJacModHdr(jh);
  hknpModifier::ContactSolverCallbackInput callbackInput;
  callbackInput.m_contactJacobian = jh;
  callbackInput.m_contactJacobianInMainMemory = jhInMainMemory;
  callbackInput.m_collisionCache = jh->m_manifoldCache;
  callbackInput.m_manifoldIndex = 0;
  // Q14: Read the clipping flag directly for the input and the callback tests.
  callbackInput.m_wasImpulseClipped = clipper.wasClipped;
  if ((jh->m_modTypes & MODIFIER_FUNC_CLIPPED) && clipper.wasClipped &&
      tc.m_modifierManager->isFunctionRegistered(hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED,
                                                 jmh->m_bodyFlags)) {
    const hknpModifierManager::ModifierEntries &entries =
        tc.m_modifierManager
            ->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED];
    int i = 0;
    do {
      if (entries.m_entries[i].m_enablingFlags.get() & jmh->m_bodyFlags) {
        entries.m_entries[i].m_modifier->postContactImpulseClipped(tc, callbackInput, clipper.sumUnclipped,
                                                                   clipper.sumClipped);
      }
    } while (++i < entries.m_numModifiers);
  }
  if ((jh->m_modTypes & MODIFIER_FUNC_TOI) && jh->m_manifoldType == 2 && clipper.wasClipped) {
    hknpMotionWeldTOICommand event(jh->m_bodyA, jh->m_bodyB);
    event.m_contactJacobian = callbackInput.m_contactJacobian;
    event.m_manifoldIndex = hkUint8(callbackInput.m_manifoldIndex);
    event.m_contactSolverType = 0;
    tc.execCommand(event);
  }
  if ((jh->m_modTypes & MODIFIER_FUNC_POSTSOLVE) && tc.m_modifierManager->isFunctionRegistered(
                                  hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE, jmh->m_bodyFlags)) {
    hkVector4f contactImpulses;
    // Q14: Clear the callback vector before the point count switch.
    contactImpulses.setZero();
    // Q14: Name the first impulse through the const accessor and the point count before the load switch.
    const float *impulses = state->normalImpulse(0);
    const int numPoints = jh->m_numPoints;
    switch (numPoints) {
    case 0:
      break;
    case 1:
      contactImpulses.load<1, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    case 2:
      contactImpulses.load<2, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    case 3:
      contactImpulses.load<3, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    default:
      contactImpulses.load<4, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    }
    const hknpModifierManager::ModifierEntries &entries =
        tc.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE];
    int i = 0;
    do {
      if (entries.m_entries[i].m_enablingFlags.get() & jmh->m_bodyFlags) {
        entries.m_entries[i].m_modifier->postContactSolve(tc, callbackInput, contactImpulses,
                                                          state->frictionFraction);
      }
    } while (++i < entries.m_numModifiers);
  }
}

// Q14: Keep both stream setups and the contact loop together in the inline range helper.
// src: PC_PDB_2019 0x1416d90f0
static __forceinline void solveJacRanges(const hknpSimulationThreadContext &tc, const hknpSolverStepInfo &stepInfo,
                    const hknpSolverStep &solverStep, const hknpCsContactJacRange *jacRange,
                    hknpSolverVelocity *solverVelA, hknpSolverVelocity *solverVelB,
                    const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB) {
  hknpCsUint8Reader reader;
  reader.setToRange(jacRange);
  hknpSolverVelocity *sv[2] = {solverVelA, solverVelB};
  hkBlockStream<unsigned char>::Modifier stateModifier;
  // Q14: Bind the temporary range by reference before setting up the modifier.
  const hkBlockStreamBase::Range &temps = jacRange->m_tempsRange;
  stateModifier.setToRange(&temps);
  // src: PC_PDB_2019 0x1416d6580 takes an unused Stats reference in this build.
  Stats stats;
  // Only cases 0 and 1 initialize the clipping totals and flag.
  ImpulseClipper clipper;
  const hknpStreamContactJacobian *jac = static_cast<const hknpStreamContactJacobian *>(reader.access());
  SolveStateHdr *state = static_cast<SolveStateHdr *>(stateModifier.access());
  do {
    hknpManifoldCollisionCache *cache = jac->m_manifoldCache;
    // Q14: Name the point count and the number of words left in the block.
    const int numPoints = jac->m_numPoints;
    const int bytesLeft = stateModifier.getBlockBytesLeft();
    // Q14: Name the record size in bytes for the boundary test and in words for the final advance.
    const int stateBytes = SolveStateHdr::sizeOfSolveState(numPoints);
    if (bytesLeft < stateBytes) {
      const int wordsLeft = bytesLeft / 4;
      state = static_cast<SolveStateHdr *>(stateModifier.batchAdvanceAndAccessNext(wordsLeft, 4));
    }
    if (solverStep.m_flags.val() & 1)
      state->init(jac->m_numPoints);
    // Q14: Name the manifold type and the full solve condition, then switch on the type byte.
    const unsigned char manifoldType = jac->m_manifoldType;
    const bool solve = manifoldType != 3 && (manifoldType == 0 || solverStep.isLastIteration());
    if (solve) {
      switch (jac->m_type) {
      case 0:
        solveContact<1, 0, 0, 1, 1>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      case 1:
        solveContact<1, 1, 0, 1, 1>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      // Q14: Give each unsupported type its own breakpoint arm in numeric order.
      case 2:
        __debugbreak();
        break;
      case 3:
        __debugbreak();
        break;
      case 4:
        __debugbreak();
        break;
      case 5:
        __debugbreak();
        break;
      case 6:
        __debugbreak();
        break;
      case 7:
        __debugbreak();
        break;
      case 8:
        solveContact<1, 0, 0, 1, 0>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      case 9:
        solveContact<1, 1, 0, 1, 0>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      case 10:
        __debugbreak();
        break;
      case 11:
        __debugbreak();
        break;
      case 12:
        __debugbreak();
        break;
      case 13:
        __debugbreak();
        break;
      default:
        __debugbreak();
        break;
      }
    } else {
      skipContact(reader, jac, stats);
    }
    if ((solverStep.m_flags.val() & 2) && jac->m_manifoldType != 3) {
      firePostSolveModifiers(tc, jac, jac, clipper, state);
      if (cache)
        state->write<1>(cache, jac->m_numPoints);
    }
    const int stateWords = SolveStateHdr::sizeOfSolveState(jac->m_numPoints) / 4;
    state = static_cast<SolveStateHdr *>(stateModifier.batchAdvanceAndAccessNext(stateWords, 4));
    jac = static_cast<const hknpStreamContactJacobian *>(reader.access());
  } while (jac);
}
} // namespace StreamContactSolver

extern "C" void hknpCheckKeycode();
extern "C" void hknpProcessFlyingColors(hkBool *success);
extern hkBool HK_flyingcolors_newphysics_hknpStreamContactSolver;

class hknpConstraintSolver : public hkReferencedObject {
public:
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &tc,
                                                 const hknpSolverStepInfo &stepInfo, const hknpSolverStep &solverStep,
                                                 const hknpCsJacRange *jacRange, hknpSolverVelocity *__restrict solverVelA,
                                                 hknpSolverVelocity *__restrict solverVelB,
                                                 const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB);
};

class hknpContactConstraintSolver : public hknpConstraintSolver {};
class hknpStreamContactSolverBase : public hknpContactConstraintSolver, public hknpStreamContactSolverTypes {};
class hknpStreamContactSolver : public hknpStreamContactSolverBase {
public:
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &tc,
                                                 const hknpSolverStepInfo &stepInfo, const hknpSolverStep &solverStep,
                                                 const hknpCsJacRange *jacRange, hknpSolverVelocity *__restrict solverVelA,
                                                 hknpSolverVelocity *__restrict solverVelB,
                                                 const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB);
};

// src: PC_PDB_2019 0x1416b93c0
const hknpCsJacRange *hknpStreamContactSolver::solveJacobians(const hknpSimulationThreadContext &tc,
                                                              const hknpSolverStepInfo &stepInfo,
                                                              const hknpSolverStep &solverStep,
                                                              const hknpCsJacRange *jacRange,
                                                              hknpSolverVelocity *__restrict solverVelA,
                                                              hknpSolverVelocity *__restrict solverVelB,
                                                              const hknpIdxRange &motionEntryA,
                                                              const hknpIdxRange &motionEntryB) {
    using namespace StreamContactSolver;
    if (!HK_flyingcolors_newphysics_hknpStreamContactSolver) {
        hknpCheckKeycode();
        hknpProcessFlyingColors(&HK_flyingcolors_newphysics_hknpStreamContactSolver);
        if (!HK_flyingcolors_newphysics_hknpStreamContactSolver) {
            return 0;
        }
    }

    const hknpCsJacRange *firstRange = jacRange;
    while (jacRange && jacRange->m_solverId == firstRange->m_solverId) {
        solveJacRanges(tc, stepInfo, solverStep, static_cast<const hknpCsContactJacRange *>(jacRange),
                       solverVelA, solverVelB, motionEntryA, motionEntryB);
        jacRange = static_cast<const hknpCsJacRange *>(jacRange->m_next);
    }
    return jacRange;
}
}   // namespace ns_hknpStreamContactSolver_solveJacobians
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1416bf3a0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1916
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("hkPackedUnitVector_m_offset")
namespace ns_StreamContactSolver_buildContact_1_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_2

struct hknpManifoldCollisionCache;
struct hkcdManifold4 {
    int m_numPoints;
    hkReal m_minimumDistance;
    hkVector4f m_normal, m_weldNormal;
    hkReal m_distances[4];
    hkVector4f m_positions[4];
    __forceinline hkSimdFloat32 getDistance(int i) const {
        hkSimdFloat32 d;
        d.load<1>(&m_distances[i]);
        return d;
    }
};
struct hknpManifoldBase : hkcdManifold4 {};
template <int PadSize> struct hknpPaddedManifold : hknpManifoldBase {
    hkVector4f m_gskPosition;
    hkUint8 m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const class hknpMaterial* m_materialB;
    hkUint32 m_shapeKeyA, m_shapeKeyB;
    hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
struct hknpManifold : hknpPaddedManifold<0> {};
class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, struct hknpSolverIdDiscriminant> m_solverId;
    hkUint8 reserved30[16];
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
    __forceinline bool isStatic() const { return m_solverId.value() == 0; }
};
struct hknpCdBodyBase {
    const hknpBody* m_body;
    const class hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
};
struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType;
    hkUint8 m_modTypes, m_manifoldType, m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA, m_bodyB;
    hkUint32 m_solverVelIdA, m_solverVelIdB;
    hkReal m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};
class hknpSimulationThreadContext;
class hknpModifierSharedData;
class hknpModifier {
public:
    struct ManifoldCreatedCallbackInput;
    enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2, FUNCTION_MAX = 10 };
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBody&, const hknpCdBody&, ManifoldCreatedCallbackInput*);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBody&, const hknpCdBody&, hknpManifold*);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBodyBase&, const hknpCdBodyBase&, hknpManifoldCollisionCache*, hknpCollisionCacheDestructReason::Enum);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext&, const hknpSolverInfo&, const hknpCdBodyBase&, const hknpCdBodyBase&, const hknpManifoldCollisionCache*, const hknpManifold*, hknpStreamContactJacobian*, int);
};
class hknpModifierManager {
public:
    struct ModifierEntry {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };
    struct ModifierEntries {
        int m_allEnablingFlags, m_numModifiers;
        ModifierEntry m_entries[8];
    };
    ModifierEntries m_modifiersPerFunction[hknpModifier::FUNCTION_MAX];
    hkUint8 reserved550[0xc8];
};
class hknpSimulationThreadContext {
public:
    hkUint8 reserved00[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkUint8 reserved38[0x3a8];
};
class hkBlockStreamBase {
public:
    class Writer {
    public:
        hkBlockStreamBase* m_blockStream;
        class Block* m_currentBlock;
        int m_currentByteLocation, m_currentBlockNumElems;
        hkUint8 reserved18[16];
        __forceinline void advance(int size) { m_currentByteLocation += size; ++m_currentBlockNumElems; }
    };
};
template <typename T> class hkBlockStream {
public:
    class Writer : public hkBlockStreamBase::Writer {};
};
class hknpCsContactJacWriter : public hkBlockStream<hkUint8>::Writer {
public:
    struct SolveStateInfo {
        int totalBytes, maxNumPoints;
        __forceinline void add(int sizeBytes, int numPoints) {
            totalBytes += sizeBytes;
            maxNumPoints = hkMath::max2(maxNumPoints, numPoints);
        }
    } m_solveStateInfo;
};

namespace hknpStreamContactSolverTypes {
struct BuildConfig {
    hkVector4f m_comA, m_comB;
    hkRotationf m_orientA, m_orientB;
    hkSimdFloat32 m_linearRecoveryVel, m_exponentialRecoveryVel;
    hkHalf m_maxImpulse;
    unsigned char m_clipImpulseFraction;
    hkHalf m_friction, m_staticFrictionExtra, m_frictionRhsMultiplier;
    hknpCollisionFlags m_bodyFlags;
    unsigned short m_qualityFlags;
    const hknpModifierManager* m_modManager;
    const hknpSimulationThreadContext* m_tc;
};
struct BuildState {
    struct MergeFriction {
        bool m_enable;
        int m_numSamples;
        float m_sumImpulses;
        hkVector4f m_applNormal, m_applPoint, m_M2;
    } m_mergeFrict;
};
struct ConstraintState {
    hkVector4f m_invInertiaA, m_invInertiaB;
    hkVector4f* m_integratedFrictionRhs;
    hkReal *m_distanceOffsets, *m_prevFrameRhss, *m_appliedImpulses;
};
struct JacModHdr { unsigned int m_bodyFlags; hkUint8 m_modTypes, m_pad1[11]; };
struct JacModSurfaceVel { hkVector4f m_deltaRhs; };
struct JacModInertiaFactor { hkHalf m_invInertiaFactorA[4], m_invInertiaFactorB[4]; };
struct JacModMfoldData { unsigned int m_shapeKeyA, m_shapeKeyB, m_pad[2]; };
}

class hkp1Lin2AngJacobian {
public:
    hkVector4f m_linear0, m_angular[2];
    __forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    __forceinline void setRHS(hkSimdFloat32Parameter rhs) { m_linear0.setComponent<3>(rhs); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setComponent<3>(v); }
};
class hkp2AngJacobian {
public:
    hkVector4f m_angular[2];
    __forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setAngularRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setComponent<3>(rhs); }
};

namespace StreamContactSolver {
using namespace hknpStreamContactSolverTypes;
enum JacHeaderType {
    JH_SHIFT_DYNAMIC_STATIC = 0,
    JH_SHIFT_NOT_CONTIG = 1,
    JH_SHIFT_PAIR = 2,
    JH_SHIFT_PURE = 3,
    JH_SHIFT_NOT_BRANCHING = 4,
    JH_DYNAMIC_STATIC = 1,
    JH_NOT_CONTIG = 2,
    JH_PAIR = 4,
    JH_PURE = 8,
    JH_NOT_BRANCHING = 16
};
enum JacHeaderFlags {
    JH_NO_FLAGS = 0,
    JH_IS_LINK_FLIPPED = 1,
    JH_CONVERGE = 2,
    JH_ENABLE_STICKY = 4,
    JH_SURFACE_VELOCITY_DIRTY = 8
};
enum ModifierType { MODIFIER_MASSCHANGER = 1, MODIFIER_SURFACEVEL = 2, MODIFIER_MFOLD_DATA = 0x1c };

struct WriterHelperContig {
    template <typename T>
    __forceinline static T* reserve(void* address, int /*sizeBytes*/) {
        return static_cast<T*>(address);
    }
    template <typename T>
    __forceinline static void advance(void*& address, int sizeBytes) {
        address = hkAddByteOffset(address, sizeBytes);
    }
    template <typename T>
    __forceinline static T* reserveBatch(void* address, int /*num*/) {
        return static_cast<T*>(address);
    }
    template <typename T>
    __forceinline static void advanceBatch(void*& address, int num) {
        address = hkAddByteOffset(address, num * (int)sizeof(T));
    }
    __forceinline static void end(hknpCsContactJacWriter* writer, int fullSize) {
        writer->advance(fullSize);
    }
};

template <int Type> struct WriterHelper;
template <> struct WriterHelper<1> {
    hknpCsContactJacWriter* m_writer;
    void* m_address;
    int m_fullSize;
    template <typename T>
    __forceinline T* reserve(int sizeBytes = sizeof(T)) {
        return WriterHelperContig::reserve<T>(m_address, sizeBytes);
    }
    template <typename T>
    __forceinline void advance(int sizeBytes = sizeof(T)) {
        WriterHelperContig::advance<T>(m_address, sizeBytes);
    }
    template <typename T>
    __forceinline T* reserveBatch(int num) {
        return WriterHelperContig::reserveBatch<T>(m_address, num);
    }
    template <typename T>
    __forceinline void advanceBatch(int num) {
        WriterHelperContig::advanceBatch<T>(m_address, num);
    }
    __forceinline bool isContig() const { return true; }
    __forceinline void end() { WriterHelperContig::end(m_writer, m_fullSize); }
};

struct JacAngular {
    hkVector4f m_angular[2];
    __forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular[0].setW(mass); }
    __forceinline void setRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setW(rhs); }
};
struct Jac3dFriction {
    hkp1Lin2AngJacobian m_jacDir0, m_jacDir1;
    hkp2AngJacobian m_jacAng;
    hkReal m_invJac01, m_maxImpulse, m_contactRadius, m_iterativeFriction;
};

template <int I> __forceinline hkSimdFloat32 el(hkVector4fParameter v) { return v.getComponent<I>(); }
__forceinline hkSimdFloat32 el0(hkVector4fParameter v) { return el<0>(v); }
__forceinline hkSimdFloat32 el1(hkVector4fParameter v) { return el<1>(v); }
__forceinline hkSimdFloat32 el2(hkVector4fParameter v) { return el<2>(v); }
__forceinline hkSimdFloat32 el3(hkVector4fParameter v) { return el<3>(v); }
__forceinline bool decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache) {
    return (cache != 0) && clipImpulseMax.isMax();
}

__forceinline hkSimdFloat32 reciprocal(hkSimdFloat32Parameter value) {
    hkSimdFloat32 result;
    result.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(value);
    return result;
}

template <int StaticB, int AngularOnly>
__forceinline void calcEffMass(
    hkVector4fParameter invInertiaA, hkVector4fParameter axisAL,
    hkVector4fParameter invInertiaB, hkVector4fParameter axisBL,
    hkSimdFloat32Parameter effmFactor, hkSimdFloat32* effm)
{
    hkVector4f invEffm;
    invEffm.setMul(axisAL, axisAL);
    invEffm.zeroComponent<3>();
    invEffm.mul(invInertiaA);
    if (!StaticB) {
        hkVector4f invEffmB;
        invEffmB.setMul(axisBL, axisBL);
        invEffmB.zeroComponent<3>();
        invEffmB.mul(invInertiaB);
        invEffm.add(invEffmB);
        if (!AngularOnly) {
            hkVector4f sumMass;
            sumMass.setAdd(invInertiaA, invInertiaB);
            invEffm.setW(sumMass);
        }
    } else {
        if (!AngularOnly) {
            invEffm.setW(invInertiaA);
        }
    }
    if (AngularOnly) {
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm.horizontalAdd<3>());
    } else {
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm.horizontalAdd<4>());
    }
}

template <int StaticB>
__forceinline void calcLinearJac(
    hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkVector4fParameter position, hkVector4fParameter direction,
    hkSimdFloat32Parameter effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB,
    hkSimdFloat32& jacEffm)
{
    hkVector4f armA, crossA, axisAL;
    armA.setSub(position, comA);
    crossA.setCross(armA, direction);
    axisAL._setRotatedInverseDir(orientA, crossA);
    *jacAngA = axisAL;
    if (!StaticB) {
        hkVector4f armB, crossB, axisBL;
        armB.setSub(position, comB);
        crossB.setCross(direction, armB);
        axisBL._setRotatedInverseDir(orientB, crossB);
        *jacAngB = axisBL;
        calcEffMass<0, 0>(invInertiaA, axisAL, invInertiaB, axisBL, effmFactor, &jacEffm);
    } else {
        jacAngB->setZero();
        hkVector4f dummy;
        calcEffMass<1, 0>(invInertiaA, axisAL, invInertiaB, dummy, effmFactor, &jacEffm);
    }
}

template <int StaticB, typename JacType>
__forceinline void buildPairEffMass(
    hkVector4fParameter invInertiaA, hkVector4fParameter invInertiaB,
    hkSimdFloat32Parameter effmFactor,
    JacType* __restrict ja0, JacType* __restrict ja1)
{
    hkVector4f invEffm0A, invEffm1A;
    invEffm0A.setMul(ja0->m_angular[0], ja0->m_angular[0]);
    invEffm1A.setMul(ja1->m_angular[0], ja1->m_angular[0]);
    invEffm0A.zeroComponent<3>();
    invEffm1A.zeroComponent<3>();
    invEffm0A.mul(invInertiaA);
    invEffm1A.mul(invInertiaA);
    if (!StaticB) {
        hkVector4f invEffm0B, invEffm1B;
        invEffm0B.setMul(ja0->m_angular[1], ja0->m_angular[1]);
        invEffm1B.setMul(ja1->m_angular[1], ja1->m_angular[1]);
        invEffm0B.zeroComponent<3>();
        invEffm1B.zeroComponent<3>();
        invEffm0B.mul(invInertiaB);
        invEffm1B.mul(invInertiaB);
        invEffm0A.add(invEffm0B);
        invEffm1A.add(invEffm1B);
        hkVector4f sumMass;
        sumMass.setAdd(invInertiaA, invInertiaB);
        invEffm0A.setW(sumMass);
        invEffm1A.setW(sumMass);
    } else {
        invEffm0A.setW(invInertiaA);
        invEffm1A.setW(invInertiaA);
    }
    hkSimdFloat32 effm0, effm1;
    effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm0A.horizontalAdd<4>());
    effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm1A.horizontalAdd<4>());
    ja0->setEffMass(effm0);
    ja1->setEffMass(effm1);
}

template <int StaticB, typename JacType>
__forceinline void buildPairLinearJac_fromAxes(
    const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkSimdFloat32Parameter effmFactor,
    hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
    hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
    JacType* __restrict ja0, JacType* __restrict ja1)
{
    ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
    ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
    if (!StaticB) {
        ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
        ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
    } else {
        ja0->m_angular[1].setZero();
        ja1->m_angular[1].setZero();
    }
    buildPairEffMass<StaticB>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
}

template <int StaticB, typename JacType>
__forceinline void buildPairLinearJac_sameDir(
    hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkVector4fParameter position0, hkVector4fParameter position1,
    hkVector4fParameter direction, hkSimdFloat32Parameter effmFactor,
    JacType* __restrict ja0, JacType* __restrict ja1)
{
    hkVector4f armA0, armA1, axisA0, axisA1;
    armA0.setSub(position0, comA);
    armA1.setSub(position1, comA);
    axisA0.setCross(armA0, direction);
    axisA1.setCross(armA1, direction);
    hkVector4f axisB0, axisB1;
    if (!StaticB) {
        hkVector4f armB0, armB1;
        armB0.setSub(position0, comB);
        armB1.setSub(position1, comB);
        axisB0.setCross(direction, armB0);
        axisB1.setCross(direction, armB1);
    }
    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, axisA0, axisB0, axisA1, axisB1, ja0, ja1);
}

template <int StaticB>
__forceinline hkSimdFloat32 diffPointVelsForJac(
    hkVector4fParameter linVelA, hkVector4fParameter angVelA,
    hkVector4fParameter linVelB, hkVector4fParameter angVelB,
    hkVector4fParameter jacLinA, hkVector4fParameter jacAngA, hkVector4fParameter jacAngB)
{
    hkVector4f ang;
    ang.setMul(angVelA, jacAngA);
    if (!StaticB) {
        hkVector4f angB;
        angB.setMul(angVelB, jacAngB);
        ang.add(angB);
        hkVector4f lin;
        lin.setSub(linVelA, linVelB);
        return lin.dot<3>(jacLinA) + ang.horizontalAdd<3>();
    } else {
        return linVelA.dot<3>(jacLinA) + ang.horizontalAdd<3>();
    }
}

template <typename JacType>
__forceinline void calcLinearRhs(
    const hknpSolverInfo& si, hkUint8 reset,
    hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel,
    hkSimdFloat32Parameter dist, hkSimdFloat32Parameter prevVel, hkSimdFloat32Parameter prevRhs,
    const JacType* ja,
    hkSimdFloat32* __restrict distOffsetInOut, hkSimdFloat32* __restrict rhsOut)
{
    (void)ja;
    hkSimdFloat32 maxRecov = si.m_unitScale * si.m_deltaTime * linRecovVel;
    hkSimdFloat32 predictedRhs;
    if (!reset) {
        predictedRhs = prevVel * si.m_deltaTime + prevRhs;
    } else {
        predictedRhs = prevRhs;
    }
    hkSimdFloat32 distOffset = *distOffsetInOut;
    hkSimdFloat32 negEps = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    if (distOffset >= negEps && dist > predictedRhs - maxRecov) {
        *rhsOut = dist;
        return;
    }
    hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    hkSimdFloat32 recov;
    if (!reset) {
        recov.setMin(distOffset * expRecovVel, maxRecov);
    } else {
        hkSimdFloat32 tmp;
        tmp.setMin(dist * expRecovVel, maxRecov);
        recov.setMax(zero, tmp);
    }
    hkSimdFloat32 gap = dist - distOffset;
    hkSimdFloat32 minPrevRhs;
    minPrevRhs.setMin(predictedRhs, zero);
    hkSimdFloat32 excess;
    excess.setSub(minPrevRhs, gap);
    hkSimdFloat32 limit = recov * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + maxRecov;
    hkSimdFloat32 correction;
    correction.setSelect(excess.greater(limit), excess, zero);
    hkSimdFloat32 newOffset = distOffset + recov;
    newOffset.sub(correction);
    newOffset.setMax(newOffset, dist - recov);
    newOffset.setMin(newOffset, negEps);
    *distOffsetInOut = newOffset;
    hkSimdFloat32 newRhs;
    newRhs.setSub(gap, recov);
    newRhs.add(correction);
    *rhsOut = newRhs;
}

template <int StaticB, typename JacType>
__forceinline void buildLinearRhs(
    const hknpSolverInfo& si,
    hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
    hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB,
    const hknpManifold& manifold, hkUint8 reset,
    hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel,
    int pi, JacType* __restrict ja,
    float* __restrict distanceOffsets, float* __restrict prevFrameRhss)
{
    hkSimdFloat32 distOffset, prevRhs;
    distOffset.load<1>(&distanceOffsets[pi]);
    prevRhs.load<1>(&prevFrameRhss[pi]);
    hkSimdFloat32 dist = manifold.getDistance(pi);
    hkSimdFloat32 prevVel = diffPointVelsForJac<StaticB>(prevLinVelA, prevAngVelA, prevLinVelB, prevAngVelB, manifold.m_normal, ja->m_angular[0], ja->m_angular[1]);
    hkSimdFloat32 rhs;
    calcLinearRhs(si, reset, linRecovVel, expRecovVel, dist, prevVel, prevRhs, ja, &distOffset, &rhs);
    distOffset.store<1>(&distanceOffsets[pi]);
    rhs.store<1>(&prevFrameRhss[pi]);
    ja->setRhs(-si.m_rhsFactor * rhs);
}


template <int Merge>
__forceinline bool calcFrictCenter(const hknpManifold* manifold, hkVector4f& applNormal, hkVector4f& applPoint) {
    applNormal = manifold->m_normal;
    applPoint.setZero();
    for (int i = 0; i < manifold->m_numPoints; ++i) applPoint.add(manifold->m_positions[i]);
    applPoint.mul(hkSimdFloat32::fromInt32(manifold->m_numPoints).reciprocal());
    return true;
}

template <int StaticB>
__forceinline void calcAngularJac(
    const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkVector4fParameter direction, hkSimdFloat32Parameter effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f axisAL, axisBL;
    axisAL._setRotatedInverseDir(orientA, direction);
    *jacAngA = axisAL;
    if (!StaticB) {
        hkVector4f negDir; negDir.setNeg<4>(direction);
        axisBL._setRotatedInverseDir(orientB, negDir);
        *jacAngB = axisBL;
    } else {
        jacAngB->setZero();
    }
    calcEffMass<StaticB, 1>(invInertiaA, axisAL, invInertiaB, axisBL, effmFactor, &jacEffm);
}


template <int StaticB>
__forceinline void calcEffMassBlock2D(
    hkVector4fParameter invInertiaA, const hkp1Lin2AngJacobian& jacA,
    hkVector4fParameter invInertiaB, const hkp1Lin2AngJacobian& jacB,
    hkSimdFloat32Parameter effmFactor,
    hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD)
{
    (void)invInertiaB;
    struct Internal {
        static __forceinline hkSimdFloat32 calcNonDiag(hkVector4fParameter invInA, const hkp1Lin2AngJacobian& jA, const hkp1Lin2AngJacobian& jB) {
            hkVector4f invMassA; invMassA.setBroadcast<3>(invInA);
            hkVector4f lin; lin.setMul(jA.m_linear0, jB.m_linear0);
            hkVector4f linTerm; linTerm.setMul(invMassA, lin);
            hkVector4f a = jA.m_angular[0], b = jB.m_angular[0]; hkVector4f ang; ang.setMul(b, a);
            ang.mul(invInA);
            linTerm.add(ang);
            return linTerm.horizontalAdd<3>();
        }
    };
    hkSimdFloat32 nonDiag = Internal::calcNonDiag(invInertiaA, jacA, jacB);
    hkSimdFloat32 diagA = effmFactor * jacA.getEffMassSr().reciprocal();
    hkSimdFloat32 diagB = effmFactor * jacB.getEffMassSr().reciprocal();
    hkSimdFloat32 det = diagA * diagB - nonDiag * nonDiag;
    hkSimdFloat32 invDet; invDet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);
    invA = invDet * diagB;
    invC = invDet * diagA;
    invD = -nonDiag * invDet;
}


template <int StaticB>
__forceinline void calcFrictionRhs(
    const hknpSolverInfo& solverInfo,
    hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
    hkVector4fParameter frictPoint, hkVector4fParameter frictNormal,
    hkVector4fParameter frictTan1, hkVector4fParameter frictTan2,
    hkSimdFloat32Parameter frictRhsMultiplier,
    hkVector4f& ioRhsVec, hkVector4f& rhs)
{
    hkVector4f armA; armA.setSub(frictPoint, comA);
    hkVector4f angVelAW; angVelAW._setRotatedDir(orientA, prevAngVelA);
    hkVector4f velA; velA.setCross(angVelAW, armA); velA.add(prevLinVelA);
    hkSimdFloat32 angRhs = el3(ioRhsVec);
    ioRhsVec.addMul(velA, solverInfo.m_deltaTime);
    ioRhsVec.mul(frictRhsMultiplier);
    hkVector4f linRhs; linRhs.setSubMul(ioRhsVec, frictNormal, ioRhsVec.dot<3>(frictNormal));
    hkSimdFloat32 angVelN = angVelAW.dot<3>(frictNormal);
    angRhs = (angRhs + angVelN * solverInfo.m_deltaTime) * frictRhsMultiplier;
    rhs.set(frictTan1.dot<3>(linRhs), frictTan2.dot<3>(linRhs), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    rhs.mul(solverInfo.m_frictionRhsFactor);
    ioRhsVec.setXYZ_W(linRhs, angRhs);
}

__forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold, const BuildConfig& bcfg,
                               hkVector4fParameter invInertia, const hknpMotion& motion, float sumImpulses,
                               hkVector4f& integrated, Jac3dFriction& jf) {
    hkVector4f normal, center;
    calcFrictCenter<0>(manifold, normal, center);
    hkVector4f delta; delta.setSub(center, manifold->m_positions[0]);
    hkSimdFloat32 r2 = delta.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    hkSimdFloat32 radius = r2.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
    float friction = bcfg.m_friction.getReal();
    friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
    jf.m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
    jf.m_iterativeFriction = friction;
    radius.store<1>(&jf.m_contactRadius);
    hkp1Lin2AngJacobian& dir0 = jf.m_jacDir0;
    hkp1Lin2AngJacobian& dir1 = jf.m_jacDir1;
    hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<false>(normal, dir0.m_linear0, dir1.m_linear0);

    hkSimdFloat32 multiplier; multiplier.setFromHalf(bcfg.m_frictionRhsMultiplier);
    hkVector4f rhs;
    calcFrictionRhs<1>(si, bcfg.m_comA, bcfg.m_orientA, motion.m_previousStepLinearVelocity, motion.m_previousStepAngularVelocity,
                       center, normal, dir0.m_linear0, dir1.m_linear0, multiplier, integrated, rhs);

    hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
    hkVector4f arm; arm.setSub(center, bcfg.m_comA);
    arm.addMul(normal, minDist);
    hkVector4f axis0, axis1, dummy;
    axis0.setCross(arm, dir0.m_linear0);
    axis1.setCross(arm, dir1.m_linear0);
    buildPairLinearJac_fromAxes<1>(bcfg.m_orientA, invInertia, bcfg.m_orientB, invInertia, si.m_damping, axis0, dummy, axis1, dummy, &dir0, &dir1);
    dir0.setRHS(el0(rhs));
    dir1.setRHS(el1(rhs));

    hkSimdFloat32 invA, invC, invD;
    calcEffMassBlock2D<1>(invInertia, dir0, invInertia, dir1, si.m_damping, invA, invC, invD);
    dir0.setUserValue(invA);
    dir1.setUserValue(invC);
    invD.store<1>(&jf.m_invJac01);

    hkSimdFloat32 invRad; invRad.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(radius);
    hkSimdFloat32 angularDamping = si.m_damping * invRad;
    hkSimdFloat32 angularMass;
    calcAngularJac<1>(bcfg.m_orientA, invInertia, bcfg.m_orientB, invInertia, normal, angularDamping,
                      &jf.m_jacAng.m_angular[0], &jf.m_jacAng.m_angular[1], angularMass);
    jf.m_jacAng.setEffMass(angularMass);
    jf.m_jacAng.setAngularRhs(el2(rhs));
}

__forceinline void buildModifierData(const hknpManifold* manifold, hkUint8 modTypes, unsigned int bodyFlags, JacModHdr* hdr) {
    hdr->m_bodyFlags = bodyFlags;
    hdr->m_modTypes = modTypes;
    if (modTypes & MODIFIER_SURFACEVEL) {
        int offset = hdr->m_modTypes ? sizeof(JacModHdr) : 0;
        reinterpret_cast<JacModSurfaceVel*>(hkAddByteOffset(hdr, offset))->m_deltaRhs.setZero();
    }
    if (modTypes & MODIFIER_MASSCHANGER) {
        int offset = (hdr->m_modTypes ? sizeof(JacModHdr) : 0) + ((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(JacModSurfaceVel) : 0);
        JacModInertiaFactor* factor = reinterpret_cast<JacModInertiaFactor*>(hkAddByteOffset(hdr, offset));
        manifold->m_invInertiaAndMassFactorA.store<4>(factor->m_invInertiaFactorA);
        manifold->m_invInertiaAndMassFactorB.store<4>(factor->m_invInertiaFactorB);
    }
    if (modTypes & MODIFIER_MFOLD_DATA) {
        int offset = (hdr->m_modTypes ? sizeof(JacModHdr) : 0) + ((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(JacModSurfaceVel) : 0) + ((hdr->m_modTypes & MODIFIER_MASSCHANGER) ? sizeof(JacModInertiaFactor) : 0);
        JacModMfoldData* data = reinterpret_cast<JacModMfoldData*>(hkAddByteOffset(hdr, offset));
        data->m_shapeKeyA = manifold->m_shapeKeyA;
        data->m_shapeKeyB = manifold->m_shapeKeyB;
    }
}

template <int StaticB, int Sticky, int Contig>
hknpStreamContactJacobian* buildContact(bool, const hknpSolverInfo&, const hknpManifold*, const BuildConfig&, BuildState&, ConstraintState&, const hknpCdBodyBase&, const hknpCdBodyBase&, hkUint8, hkUint8, hkUint8, float, WriterHelper<Contig>&);
// src: PC_PDB_2019 0x1416bf3a0
template <> hknpStreamContactJacobian* buildContact<1,1,1>(bool runtimePathStaticB, const hknpSolverInfo& si, const hknpManifold* manifold,
        const BuildConfig& bcfg, BuildState&, ConstraintState& cs, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
        hkUint8 isLinkFlipped, hkUint8 modTypes, hkUint8 frictionType, float sumImpulses, WriterHelper<1>& writer) {
    const hkUint8 treatAsNew = manifold->m_isNewSurface;
    writer.m_writer->m_solveStateInfo.add(4 + manifold->m_numPoints * 4, manifold->m_numPoints);
    hknpStreamContactJacobian* __restrict jh = writer.reserve<hknpStreamContactJacobian>();
    int type = runtimePathStaticB ? JH_DYNAMIC_STATIC : 0;
    type |= decidePathPure(bcfg.m_maxImpulse, manifold->m_collisionCache) ? JH_PURE : 0;
    if (!writer.isContig()) type |= JH_NOT_CONTIG;
    jh->m_type = (hkUint8)type;
    jh->m_flags = (isLinkFlipped ? JH_IS_LINK_FLIPPED : 0) | (manifold->m_useIncreasedIterations ? JH_CONVERGE : 0) | JH_ENABLE_STICKY;
    jh->m_numPoints = (hkUint8)manifold->m_numPoints;
    jh->m_frictionType = frictionType;
    jh->m_manifoldCache = manifold->m_collisionCacheInMainMemory;
    const hknpMotion* motionA = bodyA.m_motion;
    const hknpMotion* motionB = bodyB.m_motion;
    jh->m_solverVelIdA = motionA->m_solverId.value();
    jh->m_solverVelIdB = motionB->m_solverId.value();
    jh->m_bodyA = bodyA.m_body->m_id;
    jh->m_bodyB = bodyB.m_body->m_id;
    const hknpMotion* motion = motionB->isStatic() ? motionA : motionB;
    const hkVector4f firstPoint = manifold->m_positions[0];
    hkVector4f planeNormal;
    planeNormal = manifold->m_normal;
    hkVector4f arm; arm.setSub(firstPoint, motion->m_centerOfMassAndMassFactor);
    jh->m_normal.setXYZ_W(planeNormal, arm.dot<3>(planeNormal));
    if (manifold->m_numPoints >= 3) {
        hkVector4f v0, v1;
        v1.setSub(manifold->m_positions[2], firstPoint);
        v0.setSub(manifold->m_positions[1], firstPoint);
        planeNormal.setCross(v0, v1);
        planeNormal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    }
    jh->m_contactPlaneNormal.pack(planeNormal);
    jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
    jh->m_clipMaxImpulse = bcfg.m_maxImpulse;
    jh->m_modTypes = modTypes;
    jh->m_manifoldType = manifold->m_manifoldType;
    writer.advance<hknpStreamContactJacobian>();

    int bi = 0, numPoints = manifold->m_numPoints;
    do {
        switch (numPoints) {
        case 0: break;
        case 1: {
            JacAngular* __restrict ja0 = writer.reserve<JacAngular>();
            hkSimdFloat32 jacEffm;
            calcLinearJac<1>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA,
                             bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                             manifold->m_positions[bi], manifold->m_normal, si.m_damping,
                             &ja0->m_angular[0], &ja0->m_angular[1], jacEffm);
            ja0->setEffMass(jacEffm);
            buildLinearRhs<1>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                              bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                              *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel,
                              bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advance<JacAngular>();
            break;
        }
        default: {
            JacAngular* __restrict ja0 = writer.reserveBatch<JacAngular>(2);
            JacAngular* __restrict ja1 = ja0 + 1;
            buildPairLinearJac_sameDir<1>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA,
                                          bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                                          manifold->m_positions[bi], manifold->m_positions[bi + 1],
                                          manifold->m_normal, si.m_damping, ja0, ja1);
            buildLinearRhs<1>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                              bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                              *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel,
                              bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            buildLinearRhs<1>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                              bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                              *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel,
                              bi + 1, ja1, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advanceBatch<JacAngular>(2);
            break;
        }
        }
        bi += 2;
        numPoints -= 2;
    } while (numPoints > 0);

    if (frictionType) {
        Jac3dFriction* __restrict jf = writer.reserve<Jac3dFriction>();
        buildJac3dFriction(si, manifold, bcfg, cs.m_invInertiaA, *bodyA.m_motion, sumImpulses, *cs.m_integratedFrictionRhs, *jf);
        writer.advance<Jac3dFriction>();
    }
    if (modTypes) { JacModHdr* __restrict jm = writer.reserve<JacModHdr>(); buildModifierData(manifold, modTypes, bcfg.m_bodyFlags.get(), jm); }

    const hknpSimulationThreadContext* tc = bcfg.m_tc;
    int flags = bcfg.m_bodyFlags.get();
    const hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
    if (bcfg.m_modManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP].m_allEnablingFlags & flags) {
        const hknpModifierManager::ModifierEntries& entries = tc->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
        int i = 0;
        do {
            if (entries.m_entries[i].m_enablingFlags.get() & flags)
                entries.m_entries[i].m_modifier->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold, jh, 0);
        } while (++i < entries.m_numModifiers);
        if (jh->m_clipMaxImpulse <= 1.8446726e19f) jh->m_type &= ~JH_PURE;
    }
    writer.end();
    return jh;
}
}
}   // namespace ns_StreamContactSolver_buildContact_1_1_1
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("hkPackedUnitVector_m_offset")

// @f4 0x1416c3040  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1916
#pragma push_macro("HK_ASSERT")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("hkPackedUnitVector_m_offset")
namespace ns_StreamContactSolver_buildContact_1_0_3 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_2

// The game was built without assertions: they leave no code.
#define HK_ASSERT(id, a) do { } while (0)

// src: PC_PDB_2019 (hknpMotion::isStatic): solver velocity 0 belongs to the fixed world. A free function here, because the shared class does not declare it.
__forceinline bool isStatic(const hknpMotion* motion) { return motion->m_solverId == hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>(0); }

// src: PC_PDB_2019 (hknpStreamContactJacobian): the header in front of the contact Jacobians of one manifold
struct hknpStreamContactJacobian
{
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType;
    hkUint8 m_modTypes, m_manifoldType, m_clipImpulseFraction, m_padding0;
    hknpBodyId m_bodyA, m_bodyB;
    unsigned int m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpContactJacobian;
// src: PC_PDB_2019 (hknpModifier::postContactJacobianSetup): the function after manifoldDestroyedCallback in the table of hknpModifier
// Q14: the shared hknpModifier ends at manifoldDestroyedCallback; this class of our own only adds the next table slot, and its name is not the game's.
class hknpModifierContactJacobianSlot : public hknpModifier
{
public:
    // src: PC_PDB_2019 hknpModifier::FunctionType: the index of postContactJacobianSetup in hknpModifierManager::m_modifiersPerFunction
    enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2 };
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, const hknpManifoldCollisionCache* cache,
        const hknpManifold* manifold, hknpContactJacobian* jacobian, int manifoldIndex);
};

namespace hknpStreamContactSolverTypes
{
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::BuildConfig): what stays the same for all manifolds of a pair of bodies
    struct BuildConfig
    {
        hkVector4f m_comA, m_comB;
        hkRotationf m_orientA, m_orientB;
        hkSimdFloat32 m_linearRecoveryVel, m_exponentialRecoveryVel;
        hkHalf m_maxImpulse;
        unsigned char m_clipImpulseFraction;
        hkHalf m_friction, m_staticFrictionExtra, m_frictionRhsMultiplier;
        hknpCollisionFlags m_bodyFlags;
        unsigned short m_qualityFlags;
        const hknpModifierManager* m_modManager;
        const hknpSimulationThreadContext* m_tc;
    };
    struct BuildState;
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::ConstraintState): the inverse inertias, and where the values are that a manifold keeps from step to step
    struct ConstraintState
    {
        hkVector4f m_invInertiaA, m_invInertiaB;
        hkVector4f* m_integratedFrictionRhs;
        float *m_distanceOffsets, *m_prevFrameRhss, *m_appliedImpulses;
    };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModHdr): in front of the data for modifiers; m_modTypes says which parts follow
    struct JacModHdr { unsigned m_bodyFlags; hkUint8 m_modTypes, m_padding[11]; };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModSurfaceVel): there when m_modTypes & 2
    struct JacModSurfaceVel { hkVector4f m_deltaRhs; };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModInertiaFactor): there when m_modTypes & 1
    struct JacModInertiaFactor { hkHalf m_inertiaFactorA[4], m_inertiaFactorB[4]; };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModMfoldData): there when m_modTypes & 0x1c
    struct JacModMfoldData { unsigned m_shapeKeyA, m_shapeKeyB; hkUint8 m_padding[8]; };
}

// src: PC_PDB_2019 (hkp2AngJacobian): the angular parts of both bodies; the w components hold the effective mass and the right hand side
class hkp2AngJacobian
{
public:
    hkVector4f m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setAngularRhs(const hkSimdFloat32& rhs) { m_angular[1].setComponent<3>(rhs); }
};
// src: PC_PDB_2019 (hkp1Lin2AngJacobian): one direction and the angular parts of both bodies; the w components hold the right hand side, the
// effective mass and a user value
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0, m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setRHS(const hkSimdFloat32& rhs) { m_linear0.setComponent<3>(rhs); }
    __forceinline void setUserValue(const hkSimdFloat32& x) { m_angular[1].setComponent<3>(x); }
    __forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
};
// src: PC_PDB_2019 (hknpCsContactJacWriter): writes contact Jacobians into the block stream
// Q14: INFERRED: m_blockStreamWriter stands for the 40 bytes of the block stream writer, which this function never touches.
class hknpCsContactJacWriter
{
public:
    // src: PC_PDB_2019 (hknpCsContactJacWriter::SolveStateInfo): how much solve state the written Jacobians will need
    // Q14: INFERRED: only the WriterNumJacs == 1 part of buildContact uses it; the names of the two fields are not known.
    struct SolveStateInfo
    {
        int totalBytes, maxNumPoints;
        __forceinline void add(int numBytes, int numPoints)
        {
            totalBytes += numBytes;
            maxNumPoints = hkMath::max2(maxNumPoints, numPoints);
        }
    };
    void* m_blockStreamWriter[5];
    SolveStateInfo m_solveStateInfo;
};

namespace StreamContactSolver
{
using namespace hknpStreamContactSolverTypes;

// src: PC_PDB_2019 (StreamContactSolver::JacAngular): the Jacobian of one contact point; its direction is the normal in the header
struct JacAngular
{
    hkVector4f m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setW(mass); }
    __forceinline void setRhs(const hkSimdFloat32& rhs) { m_angular[1].setW(rhs); }
};
// src: PC_PDB_2019 (StreamContactSolver::Jac3dFriction): two directions of friction and the friction of turning about the normal
struct Jac3dFriction
{
    hkp1Lin2AngJacobian m_jacDir0, m_jacDir1;
    hkp2AngJacobian m_jacAng;
    float m_invJac01, m_maxImpulse, m_contactRadius, m_iterativeFriction;
};
// src: PC_PDB_2019 (StreamContactSolver::SolveStateHdr): the solve state of one manifold, 4 bytes and then one impulse per contact point
// Q14: INFERRED: only its size is used here, and only when WriterNumJacs is 1; the names of the two fields are not known.
struct SolveStateHdr { float frictionFraction, firstNormalImpulse; };
__forceinline int sizeOfSolveState(int numPoints) { return sizeof(SolveStateHdr) + (numPoints - 1) * sizeof(float); }

// src: PC_PDB_2019 (StreamContactSolver::WriterHelperBasic): reserving and advancing at a plain pointer
// Q14: INFERRED: the parameters of its functions are not known.
struct WriterHelperBasic
{
    template<class T> static __forceinline T* reserve(void* current) { return reinterpret_cast<T*>(current); }
    template<class T> static __forceinline T* reserveBatch(void* current) { return reinterpret_cast<T*>(current); }
    static __forceinline void advance(void*& current, int size) { current = hkAddByteOffset(current, size); }
    template<class T> static __forceinline void advanceBatch(void*& current, int n) { current = hkAddByteOffset(current, n * sizeof(T)); }
};

// src: PC_PDB_2019 (StreamContactSolver::WriterHelper): where the Jacobians of one manifold are written. WriterHelper<3> writes into a plain buffer.
// Q14: INFERRED: this function only reads m_current (0x8) and m_reserved (0x10); the names of the fields are not known. The first field is the
// stream writer in the game's WriterHelper<1>, which only the WriterNumJacs == 1 part of buildContact uses. WriterHelper<1> needs a text of its own:
// its reserve does not count in m_reserved.
template <int NumJacs>
struct WriterHelper
{
    hknpCsContactJacWriter* m_writer;
    void* m_current;
    void* m_reserved;

    template<class T> __forceinline T* reserve(int size)
    {
        m_reserved = hkAddByteOffset(m_reserved, size);
        return WriterHelperBasic::reserve<T>(m_current);
    }
    template<class T> __forceinline void advance(int size) { WriterHelperBasic::advance(m_current, size); }
    template<class T> __forceinline T* reserveBatch(int n)
    {
        m_reserved = hkAddByteOffset(m_reserved, n * sizeof(T));
        return WriterHelperBasic::reserveBatch<T>(m_current);
    }
    template<class T> __forceinline void advanceBatch(int n) { WriterHelperBasic::advanceBatch<T>(m_current, n); }
    template<class T> __forceinline T* reserve() { return reserve<T>(sizeof(T)); }
    template<class T> __forceinline void advance() { advance<T>(sizeof(T)); }
};

// src: PC_PDB_2019 (el0, el1, el2): one component of a vector
template <int I>
__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

template <int StaticB, class Jac>
__forceinline void buildPairEffMass(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB, const hkSimdFloat32& effmFactor,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>(); angA0.mul(invInertiaA);
    hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>(); angA1.mul(invInertiaA);
    hkVector4f sum0, sum1, sm;
    if (!StaticB)
    {
        hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>(); angB0.mul(invInertiaB);
        hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>(); angB1.mul(invInertiaB);
        sum0.setAdd(angA0, angB0);
        sum1.setAdd(angA1, angB1);
        sm.setAdd(invInertiaA, invInertiaB);
    }
    else
    {
        // Q14: INFERRED: runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy (0x1416c5c40) has it.
        sum0 = angA0;
        sum1 = angA1;
        sm = invInertiaA;
    }
    sum0.setW(sm);
    sum1.setW(sm);
    hkSimdFloat32 effm0, effm1;
    effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, sum0.horizontalAdd<4>());
    effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, sum1.horizontalAdd<4>());
    ja0->setEffMass(effm0);
    ja1->setEffMass(effm1);
}

template <int StaticB, class Jac>
__forceinline void buildPairLinearJac_fromAxes(const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkSimdFloat32& effmFactor, const hkVector4f& angAxisA0, const hkVector4f& angAxisB0, const hkVector4f& angAxisA1, const hkVector4f& angAxisB1,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
    ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
    // Q14: INFERRED: the two else parts run when StaticB is 1 (body B is fixed to the world); they never run in this instantiation. The game's StaticB = 1 copy (0x1416c60f0) has them.
    if (!StaticB) ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0); else ja0->m_angular[1].setZero();
    if (!StaticB) ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1); else ja1->m_angular[1].setZero();

    buildPairEffMass<StaticB>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
}

template <int StaticB, class Jac>
__forceinline void buildPairLinearJac_sameDir(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& position0, const hkVector4f& position1, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f armA0; armA0.setSub(position0, comA);
    hkVector4f armA1; armA1.setSub(position1, comA);
    hkVector4f armB0; if (!StaticB) armB0.setSub(position0, comB);
    hkVector4f armB1; if (!StaticB) armB1.setSub(position1, comB);

    hkVector4f angAxisA0; angAxisA0.setCross(armA0, direction);
    hkVector4f angAxisA1; angAxisA1.setCross(armA1, direction);
    hkVector4f angAxisB0; if (!StaticB) angAxisB0.setCross(direction, armB0);
    hkVector4f angAxisB1; if (!StaticB) angAxisB1.setCross(direction, armB1);

    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
}

template <int StaticB, int Projected, class Jac>
__forceinline void buildPairLinearJac_samePos(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& projDirA, const hkSimdFloat32& projDistA, const hkVector4f& position, const hkVector4f& direction0, const hkVector4f& direction1,
    const hkSimdFloat32& effmFactor, Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f armA; armA.setSub(position, comA);
    if (Projected) armA.addMul(projDirA, projDistA);
    hkVector4f armB; if (!StaticB) armB.setSub(position, comB);

    hkVector4f angAxisA0; angAxisA0.setCross(armA, direction0);
    hkVector4f angAxisA1; angAxisA1.setCross(armA, direction1);
    hkVector4f angAxisB0; if (!StaticB) angAxisB0.setCross(direction0, armB);
    hkVector4f angAxisB1; if (!StaticB) angAxisB1.setCross(direction1, armB);

    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
}

template <int StaticB, int AngularOnly>
__forceinline void calcEffMass(const hkVector4f& invInertiaA, const hkVector4f& axisAL, const hkVector4f& invInertiaB, const hkVector4f& axisBL,
    const hkSimdFloat32& effmFactor, hkSimdFloat32* effm)
{
    hkVector4f angA; angA.setMul(axisAL, axisAL); angA.zeroComponent<3>();
    hkVector4f angB; if (!StaticB) { angB.setMul(axisBL, axisBL); angB.zeroComponent<3>(); }

    angA.mul(invInertiaA);
    if (!StaticB) angB.mul(invInertiaB);
    if (!StaticB) angA.add(angB);

    if (AngularOnly)
    {
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA.horizontalAdd<3>());
    }
    else
    {
        // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy of calcLinearJac (0x1416c8370) has it.
        hkVector4f sm; if (!StaticB) sm.setAdd(invInertiaA, invInertiaB); else sm = invInertiaA;
        angA.setW(sm);
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA.horizontalAdd<4>());
    }
}

template <int StaticB>
__forceinline void calcLinearJac(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& position, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f armA; armA.setSub(position, comA);
    hkVector4f armB; if (!StaticB) armB.setSub(position, comB);

    hkVector4f angAxisA; angAxisA.setCross(armA, direction);
    hkVector4f angAxisB; if (!StaticB) angAxisB.setCross(direction, armB);

    hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(orientA, angAxisA);
    hkVector4f angAxisBL; if (!StaticB) angAxisBL._setRotatedInverseDir(orientB, angAxisB);

    *jacAngA = angAxisAL;
    // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy (0x1416c8370) has it.
    if (!StaticB) *jacAngB = angAxisBL; else jacAngB->setZero();

    calcEffMass<StaticB, 0>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effmFactor, &jacEffm);
}

template <int StaticB>
__forceinline void calcAngularJac(const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f negDir; if (!StaticB) negDir.setNeg<4>(direction);

    hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(orientA, direction);
    hkVector4f angAxisBL; if (!StaticB) angAxisBL._setRotatedInverseDir(orientB, negDir);

    *jacAngA = angAxisAL;
    // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy of buildJac3dFriction (0x1416c47a0) has it.
    if (!StaticB) *jacAngB = angAxisBL; else jacAngB->setZero();

    calcEffMass<StaticB, 1>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effmFactor, &jacEffm);
}

template <int StaticB>
__forceinline hkSimdFloat32 diffPointVelsForJac(const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB,
    const hkVector4f& jacLinA, const hkVector4f& jacAngA, const hkVector4f& jacAngB)
{
    hkVector4f mulA; mulA.setMul(jacAngA, angVelA);
    hkVector4f mulB; if (!StaticB) mulB.setMul(jacAngB, angVelB);
    if (!StaticB) mulA.add(mulB);
    hkSimdFloat32 dv = mulA.horizontalAdd<3>();
    // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy of buildLinearRhs (0x1416c5870) has it.
    hkVector4f linDiff; if (!StaticB) linDiff.setSub(linVelA, linVelB); else linDiff = linVelA;
    return dv + linDiff.dot<3>(jacLinA);
}

// ja is a parameter of the game's function that its body does not use.
template <class Jac>
__forceinline void calcLinearRhs(const hknpSolverInfo& si, hkUint8 reset, const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel,
    const hkSimdFloat32& dist, const hkSimdFloat32& prevVel, const hkSimdFloat32& prevRhs, const Jac* ja,
    hkSimdFloat32* __restrict distOffsetInOut, hkSimdFloat32* __restrict rhsOut)
{
    const hkSimdFloat32 linRecoveryDist = si.m_deltaTime * si.m_unitScale * linRecovVel;
    hkSimdFloat32 distOffset = *distOffsetInOut;
    hkSimdFloat32 estimRhs;
    if (!reset)
    {
        estimRhs = prevVel * si.m_deltaTime + prevRhs;
    }
    else
    {
        estimRhs = prevRhs;
    }

    if (distOffset >= -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() && dist > estimRhs - linRecoveryDist)
    {
        *rhsOut = dist;
        return;
    }
    else
    {
        hkSimdFloat32 recoveryDist;
        if (!reset)
        {
            recoveryDist.setMin(distOffset * expRecovVel, linRecoveryDist);
        }
        else
        {
            recoveryDist.setMin(dist * expRecovVel, linRecoveryDist);
            recoveryDist.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), recoveryDist);
        }

        hkSimdFloat32 rhs = dist - distOffset;

        hkSimdFloat32 negEstimRhs; negEstimRhs.setMin(estimRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        hkSimdFloat32 secondOrderError; secondOrderError.setSub(negEstimRhs, rhs);

        distOffset = distOffset + recoveryDist;
        rhs.sub(recoveryDist);

        secondOrderError.setSelect(secondOrderError.greater(linRecoveryDist + recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>()), secondOrderError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

        distOffset.sub(secondOrderError);
        rhs.add(secondOrderError);

        distOffset.setMax(distOffset, dist - recoveryDist);
        distOffset.setMin(distOffset, -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());

        *distOffsetInOut = distOffset;
        *rhsOut = rhs;
    }
}

// Q14: this text is exact only where the function is inlined into buildContact: the game's copies of its own (0x1416c5a40, and 0x1416c5870 for
// StaticB = 1) read the distance after the relative velocity.
template <int StaticB, class Jac>
__forceinline void buildLinearRhs(const hknpSolverInfo& si, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
    const hknpManifold& manifold, hkUint8 reset, const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel, int pi,
    Jac* ja, float* __restrict distanceOffsets, float* __restrict prevFrameRhss)
{
    hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
    hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);
    hkSimdFloat32 dist; dist.load<1>(&manifold.m_distances[pi]);

    const hkSimdFloat32 dpv0 = diffPointVelsForJac<StaticB>(prevLinVelA, prevAngVelA, prevLinVelB, prevAngVelB, manifold.m_normal, ja->m_angular[0], ja->m_angular[1]);
    hkSimdFloat32 rhs;
    calcLinearRhs(si, reset, linRecovVel, expRecovVel, dist, dpv0, prevRhs, ja, &distOffset, &rhs);
    distOffset.store<1>(&distanceOffsets[pi]);
    rhs.store<1>(&prevFrameRhss[pi]);
    ja->setRhs(-si.m_rhsFactor * rhs);
}

template <int StaticB>
__forceinline void calcFrictionRhs(const hknpSolverInfo& si, const hkVector4f& comA, const hkRotationf& orientA,
    const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& comB, const hkRotationf& orientB,
    const hkVector4f& linVelB, const hkVector4f& angVelB, const hkVector4f& point, const hkVector4f& normal,
    const hkVector4f& dir0, const hkVector4f& dir1, const hkSimdFloat32& rhsMul, hkVector4f& integratedRhs,
    hkVector4f& rhsOut)
{
    hkVector4f armA;
    armA.setSub(point, comA);
    hkVector4f armB;
    if (!StaticB)
    {
        armB.setSub(point, comB);
    }
    hkVector4f angVelWsA;
    angVelWsA._setRotatedDir(orientA, angVelA);
    hkVector4f angVelWsB;
    if (!StaticB)
    {
        angVelWsB._setRotatedDir(orientB, angVelB);
    }
    hkVector4f velA;
    velA.setCross(angVelWsA, armA);
    hkVector4f vel;
    if (StaticB)
    {
        // Q14: INFERRED: runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy (0x1416c8020) has it.
        vel.setAdd(linVelA, velA);
    }
    else
    {
        hkVector4f velB;
        velB.setCross(angVelWsB, armB);
        hkVector4f linVel;
        linVel.setSub(linVelA, linVelB);
        vel.setAdd(linVel, velA);
        vel.sub(velB);
        angVelWsA.sub(angVelWsB);
    }

    hkSimdFloat32 angRhs = integratedRhs.getComponent<3>();
    integratedRhs.addMul(vel, si.m_deltaTime);
    integratedRhs.mul(rhsMul);

    hkVector4f linRhs;
    linRhs.setSubMul(integratedRhs, normal, normal.dot<3>(integratedRhs));
    const hkSimdFloat32 angVel = normal.dot<3>(angVelWsA);
    angRhs.addMul(angVel, si.m_deltaTime);
    angRhs.mul(rhsMul);

    rhsOut.set(linRhs.dot<3>(dir0), linRhs.dot<3>(dir1), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    rhsOut.mul(si.m_frictionRhsFactor);
    integratedRhs.setXYZ_W(linRhs, angRhs);
}

template <int StaticB>
__forceinline void calcEffMassBlock2D(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA, const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor, hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD)
{
    struct Internal
    {
        static __forceinline hkSimdFloat32 calcNonDiag(const hkVector4f& _invInertiaA, const hkVector4f& _invInertiaB, const hkp1Lin2AngJacobian& _jacA, const hkp1Lin2AngJacobian& _jacB)
        {
            hkVector4f lin; lin.setMul(_jacA.m_linear0, _jacB.m_linear0);

            hkVector4f ang0; ang0.setMul(_jacA.m_angular[0], _jacB.m_angular[0]);
            hkVector4f ang1; if (!StaticB) ang1.setMul(_jacA.m_angular[1], _jacB.m_angular[1]);

            hkVector4f lin0; lin0.setBroadcast<3>(_invInertiaA);
            hkVector4f lin1; if (!StaticB) lin1.setBroadcast<3>(_invInertiaB);
            lin0.setMul(lin0, lin);
            if (!StaticB) lin1.setMul(lin1, lin);

            ang0.mul(_invInertiaA);
            if (!StaticB) ang1.mul(_invInertiaB);

            if (!StaticB) lin0.add(lin1);
            if (!StaticB) ang0.add(ang1);

            lin0.add(ang0);

            return lin0.horizontalAdd<3>();
        }
    };

    const hkSimdFloat32 nonDiag = Internal::calcNonDiag(invInertiaA, invInertiaB, jacA, jacB);
    const hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
    const hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();

    const hkSimdFloat32 det = a * b - nonDiag * nonDiag;
    hkSimdFloat32 idet; idet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);

    invA = b * idet;
    invC = a * idet;
    invD = -nonDiag * idet;
}

__forceinline void calcFrictCenter(const hknpManifold* manifold, hkVector4f& normal, hkVector4f& center)
{
    normal = manifold->m_normal;
    center.setZero();
    for (int i = 0; i < manifold->m_numPoints; ++i)
    {
        const hkVector4f pos = manifold->m_positions[i];   // Q14: a copy of the position; adding it directly would say the same.
        center.add(pos);
    }
    hkSimdFloat32 invCount;
    invCount.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(manifold->m_numPoints));
    center.mul(invCount);
}

__forceinline hkSimdFloat32 calcFrictContactRad(const hknpManifold* manifold, const hkVector4f& applPoint)
{
    hkVector4f vec; vec.setSub(applPoint, manifold->m_positions[0]);
    const hkSimdFloat32 lengthSqrd = vec.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    return lengthSqrd.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
}

template <int StaticB>
__forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold, const BuildConfig& bcfg,
    const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
    const hkVector4f& invInertiaB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
    float sumImpulses, hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut)
{
    enum { Block2D = 1 };   // the two directions of friction are solved together as a 2 x 2 block
    hkVector4f frictApplyNormal;
    hkVector4f frictApplyPoint;
    hkSimdFloat32 frictContactRadius;
    calcFrictCenter(manifold, frictApplyNormal, frictApplyPoint);
    frictContactRadius = calcFrictContactRad(manifold, frictApplyPoint);

    {
        const float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
        float friction = bcfg.m_friction.getReal();
        friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
        jfOut->m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
        jfOut->m_iterativeFriction = friction;
    }
    frictContactRadius.store<1>(&jfOut->m_contactRadius);

    hkVector4f& frictTan1 = jfOut->m_jacDir0.m_linear0;
    hkVector4f& frictTan2 = jfOut->m_jacDir1.m_linear0;
    hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, frictTan1, frictTan2);
    if (!Block2D)
    {
        // Q14: INFERRED: runs when the two friction directions are solved one by one instead of as a 2 x 2 block: the block's values are cleared.
        // Never runs in this instantiation, because Block2D is 1; this text is not read from the game.
        jfOut->m_jacDir0.setUserValue(hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        jfOut->m_jacDir1.setUserValue(hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        jfOut->m_invJac01 = 0.0f;
    }

    hkVector4f frictRhs;
    hkSimdFloat32 frictRhsMul; frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
    calcFrictionRhs<StaticB>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA, bcfg.m_comB, bcfg.m_orientB, prevLinVelB, prevAngVelB,
        frictApplyPoint, frictApplyNormal, frictTan1, frictTan2, frictRhsMul, *integratedFrictionRhs, frictRhs);

    hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
    buildPairLinearJac_samePos<StaticB, 1>(bcfg.m_comA, bcfg.m_orientA, invInertiaA, bcfg.m_comB, bcfg.m_orientB, invInertiaB,
        frictApplyNormal, minDist, frictApplyPoint, frictTan1, frictTan2, si.m_damping, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
    jfOut->m_jacDir0.setRHS(el0(frictRhs));
    jfOut->m_jacDir1.setRHS(el1(frictRhs));
    {
        hkSimdFloat32 invA, invC, invD;
        calcEffMassBlock2D<StaticB>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, si.m_damping, invA, invC, invD);
        jfOut->m_jacDir0.setUserValue(invA);
        jfOut->m_jacDir1.setUserValue(invC);
        invD.store<1>(&jfOut->m_invJac01);
    }

    hkSimdFloat32 invRadius; invRadius.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
    const hkSimdFloat32 effMassFactor = si.m_damping * invRadius;
    hkSimdFloat32 jacEffm;
    calcAngularJac<StaticB>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal, effMassFactor, &jfOut->m_jacAng.m_angular[0], &jfOut->m_jacAng.m_angular[1], jacEffm);
    jfOut->m_jacAng.setEffMass(jacEffm);
    jfOut->m_jacAng.setAngularRhs(el2(frictRhs));
}

// The offsets of the parts behind a JacModHdr: surface velocity, inertia factors, manifold data; a part that is not there takes no room.
__forceinline int sizeoOfUpToSurfaceVel(const JacModHdr* jmh) { return jmh->m_modTypes ? sizeof(JacModHdr) : 0; }
__forceinline int sizeoOfUpToInertiaFactor(const JacModHdr* jmh) { return sizeoOfUpToSurfaceVel(jmh) + ((jmh->m_modTypes & 2) ? sizeof(JacModSurfaceVel) : 0); }
__forceinline int sizeoOfUpToMfoldData(const JacModHdr* jmh) { return sizeoOfUpToInertiaFactor(jmh) + ((jmh->m_modTypes & 1) ? sizeof(JacModInertiaFactor) : 0); }
__forceinline int sizeoOfJacModData(hkUint8 modTypes)
{
    if (modTypes)
    {
        return sizeof(JacModHdr) + ((modTypes & 2) ? sizeof(JacModSurfaceVel) : 0) + ((modTypes & 1) ? sizeof(JacModInertiaFactor) : 0)
            + ((modTypes & 0x1c) ? sizeof(JacModMfoldData) : 0);
    }
    return 0;
}

// Q14: INFERRED: this helper and getJacModInertiaFactor are ours; how the original writes these offsets is not known.
template <class To, class From>
__forceinline To* byteOffset(From* base, int offset) { return reinterpret_cast<To*>(hkAddByteOffset(const_cast<typename hkTrait::RemoveConst<From>::type*>(base), offset)); }
__forceinline JacModInertiaFactor* getJacModInertiaFactor(const JacModHdr* jmh) { return byteOffset<JacModInertiaFactor>(jmh, sizeoOfUpToInertiaFactor(jmh)); }
}

// src: PC_PDB_2019 (hknpStreamContactJacobianUtil::getJacModSurfaceVel 0x1416b2a50, getJacModMfoldData 0x1416b2aa0)
class hknpStreamContactJacobianUtil
{
public:
    static __forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* jmh)
    {
        return StreamContactSolver::byteOffset<hknpStreamContactSolverTypes::JacModSurfaceVel>(jmh, StreamContactSolver::sizeoOfUpToSurfaceVel(jmh));
    }
    static __forceinline hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(const hknpStreamContactSolverTypes::JacModHdr* jmh)
    {
        return StreamContactSolver::byteOffset<hknpStreamContactSolverTypes::JacModMfoldData>(jmh, StreamContactSolver::sizeoOfUpToMfoldData(jmh));
    }
};

namespace StreamContactSolver
{
__forceinline void buildModifierData(const hknpManifold* mfold, hkUint8 modTypes, unsigned int bodyFlags, JacModHdr* __restrict jmh)
{
    jmh->m_bodyFlags = bodyFlags;
    jmh->m_modTypes = modTypes;

    if (modTypes & 2)
    {
        JacModSurfaceVel* __restrict surfaceVel = hknpStreamContactJacobianUtil::getJacModSurfaceVel(jmh);
        surfaceVel->m_deltaRhs.setZero();
    }
    if (modTypes & 1)
    {
        JacModInertiaFactor* __restrict inertiaFactor = getJacModInertiaFactor(jmh);
        mfold->m_invInertiaAndMassFactorA.store<4>(inertiaFactor->m_inertiaFactorA);
        mfold->m_invInertiaAndMassFactorB.store<4>(inertiaFactor->m_inertiaFactorB);
    }
    if (modTypes & 0x1c)
    {
        JacModMfoldData* __restrict mfoldData = hknpStreamContactJacobianUtil::getJacModMfoldData(jmh);
        mfoldData->m_shapeKeyA = mfold->m_shapeKeyA;
        mfoldData->m_shapeKeyB = mfold->m_shapeKeyB;
    }
}

__forceinline void firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan,
    const hknpSolverInfo& si, const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
    hknpStreamContactJacobian* jh, hknpManifoldCollisionCache* cache, unsigned int bodyFlags)
{
    if (modMan->isFunctionRegistered(hknpModifierContactJacobianSlot::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, hknpCollisionFlags(bodyFlags)))
    {
        const hknpModifierManager::ModifierEntries& modifiersPerFunction = tc->m_modifierManager->m_modifiersPerFunction[hknpModifierContactJacobianSlot::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
        int uniqueIterator = 0;
        do {
            if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & bodyFlags)
            {
                static_cast<hknpModifierContactJacobianSlot*>(modifiersPerFunction.m_entries[uniqueIterator].m_modifier)->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold, reinterpret_cast<hknpContactJacobian*>(jh), 0);
            }
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
        // A modifier may have limited the impulse: then the Jacobian is no longer of the pure type (8, see decidePathPure).
        if (jh->m_clipMaxImpulse <= 1.8446726e+019f)
            jh->m_type &= ~8;
    }
}

// Pure: the manifold has a collision cache and no limit on its impulse.
__forceinline bool decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache)
{
    return cache && clipImpulseMax.isMax();
}

template <int UsePairs, int StaticB, int WriterNumJacs>
hknpStreamContactJacobian* buildContact(bool, const hknpSolverInfo&, const hknpManifold*, const BuildConfig&, BuildState&,
    ConstraintState&, const hknpCdBodyBase&, const hknpCdBodyBase&, hkUint8, hkUint8, hkUint8, float, WriterHelper<WriterNumJacs>&);

// bs is a parameter of the game's function that this instantiation does not read.
// src: PC_PDB_2019 0x1416c3040
template <>
hknpStreamContactJacobian* buildContact<1, 0, 3>(bool runtimePathStaticB, const hknpSolverInfo& si, const hknpManifold* manifold,
    const BuildConfig& bcfg, BuildState& bs, ConstraintState& cs, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
    hkUint8 isLinkFlipped, hkUint8 modTypes, hkUint8 frictionType, float sumImpulses, WriterHelper<3>& writer)
{
    enum { UsePairs = 1, StaticB = 0, WriterNumJacs = 3 };   // the template arguments by name
    const hkUint8 treatAsNew = manifold->m_isNewSurface;
    if (WriterNumJacs == 1)
    {
        // Q14: INFERRED: runs when WriterNumJacs is 1 (writing into the block stream): the stream also adds up the solve state it will need.
        // Never runs in this instantiation. The game's <1, 0, 1> copy (0x1416c1930) has it.
        writer.m_writer->m_solveStateInfo.add(sizeOfSolveState(manifold->m_numPoints), manifold->m_numPoints);
    }
    hknpStreamContactJacobian* __restrict jh = writer.reserve<hknpStreamContactJacobian>();
    // Type bits: 1 is a body B that is fixed to the world, 8 is the pure path.
    // Q14: cache, iterationFlag, linkFlag, numPoints8, cacheInMainMemory and clipMaxImpulse only hold a value until it is used; using it directly
    // would say the same.
    const hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
    int type = runtimePathStaticB ? 1 : 0;
    type |= decidePathPure(bcfg.m_maxImpulse, cache) ? 8 : 0;
    // Q14: INFERRED: a check of every contact point that leaves no code. What the original checks here is not known; this condition holds for every
    // valid manifold.
    for (int pi = 0; pi < manifold->m_numPoints; pi++) { HK_ASSERT(0x6, hkMath::isFinite(manifold->m_distances[pi])); }
    jh->m_type = static_cast<hkUint8>(type);
    const int iterationFlag = manifold->m_useIncreasedIterations ? 2 : 0;
    const int linkFlag = isLinkFlipped ? 1 : 0;
    jh->m_flags = static_cast<hkUint8>(iterationFlag | linkFlag | 4);
    const hkUint8 numPoints8 = static_cast<hkUint8>(manifold->m_numPoints);
    jh->m_numPoints = numPoints8;
    jh->m_frictionType = frictionType;
    hknpManifoldCollisionCache* cacheInMainMemory = manifold->m_collisionCacheInMainMemory;
    jh->m_manifoldCache = cacheInMainMemory;
    jh->m_solverVelIdA = bodyA.m_motion->m_solverId.value();
    jh->m_solverVelIdB = bodyB.m_motion->m_solverId.value();
    jh->m_bodyA = bodyA.m_body->m_id;
    jh->m_bodyB = bodyB.m_body->m_id;

    hkVector4f planeNormal = manifold->m_normal;
    const hknpMotion* motion = isStatic(bodyB.m_motion) ? bodyA.m_motion : bodyB.m_motion;
    hkVector4f arm; arm.setSub(manifold->m_positions[0], motion->m_centerOfMassAndMassFactor);
    jh->m_normal.setXYZ_W(planeNormal, arm.dot<3>(planeNormal));
    if (manifold->m_numPoints >= 3)
    {
        hkVector4f v0, v1;
        v0.setSub(manifold->m_positions[1], manifold->m_positions[0]);
        v1.setSub(manifold->m_positions[2], manifold->m_positions[0]);
        planeNormal.setCross(v0, v1);
        planeNormal.normalize<3>();
    }
    jh->m_contactPlaneNormal.pack(planeNormal);
    jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
    const float clipMaxImpulse = bcfg.m_maxImpulse;
    jh->m_clipMaxImpulse = clipMaxImpulse;
    jh->m_modTypes = modTypes;
    jh->m_manifoldType = manifold->m_manifoldType;
    writer.advance<hknpStreamContactJacobian>();

    int numPoints = manifold->m_numPoints;
    int bi = 0;
    do {
        enum { step = 2 };   // UsePairs: the contact points are built two at a time, a single one at the end alone
        switch (numPoints)
        {
        case 0:
            break;
        case 1:
        {
            JacAngular* __restrict ja0 = writer.reserve<JacAngular>();
            hkSimdFloat32 jacEffm;
            const hkVector4f& position = manifold->m_positions[bi];   // Q14: a name for the point; passing it directly would say the same.
            calcLinearJac<StaticB>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                position, manifold->m_normal, si.m_damping, &ja0->m_angular[0], &ja0->m_angular[1], jacEffm);
            ja0->setEffMass(jacEffm);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advance<JacAngular>();
            break;
        }
        default:
        {
            JacAngular* __restrict ja0 = writer.reserveBatch<JacAngular>(2); JacAngular* __restrict ja1 = ja0 + 1;
            buildPairLinearJac_sameDir<StaticB>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                manifold->m_positions[bi], manifold->m_positions[bi + 1], manifold->m_normal, si.m_damping, ja0, ja1);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi + 1, ja1, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advanceBatch<JacAngular>(2);
            break;
        }
        }
        numPoints -= step;
        bi += step;
    } while (numPoints > 0);

    if (frictionType)
    {
        Jac3dFriction* __restrict jf = writer.reserve<Jac3dFriction>();
        buildJac3dFriction<StaticB>(si, manifold, bcfg, cs.m_invInertiaA, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
            cs.m_invInertiaB, bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
            sumImpulses, cs.m_integratedFrictionRhs, jf);
        writer.advance<Jac3dFriction>();
    }
    if (modTypes)
    {
        JacModHdr* __restrict jm = writer.reserve<JacModHdr>(sizeoOfJacModData(modTypes));
        buildModifierData(manifold, modTypes, bcfg.m_bodyFlags.get(), jm);
    }
    firePostBuildModifiers(bcfg.m_tc, bcfg.m_modManager, si, manifold, bodyA, bodyB, jh, manifold->m_collisionCache, bcfg.m_bodyFlags.get());
    return jh;
}
}
}   // namespace ns_StreamContactSolver_buildContact_1_0_3
#pragma pop_macro("HK_ASSERT")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("hkPackedUnitVector_m_offset")

// @f4 0x1416c47a0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1821
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_StreamContactSolver_buildJac3dFriction_1 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

// Shared headers: kit f4_common.h, hkPlanarPrelude.h, hknpSolverInfo.h
// src: PC_PDB_2019 0x1416c47a0 (StreamContactSolver::buildJac3dFriction<1>, hknpStreamContactSolverTypes::BuildConfig, hknpManifold, hkp1Lin2AngJacobian, hkp2AngJacobian)
// src: Havok 2014.1.0 SDK (Common/Base/Math/Vector/hkVector4Util.inl:562-587)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h:16-115)


// src: PC_PDB_2019 (hknpStreamContactSolverTypes::BuildConfig)
struct hknpStreamContactSolverTypes
{
	struct BuildConfig
	{
		hkVector4f m_comA;
		hkVector4f m_comB;
		hkRotationf m_orientA;
		hkRotationf m_orientB;
		hkSimdFloat32 m_linearRecoveryVel;
		hkSimdFloat32 m_exponentialRecoveryVel;
		hkHalf m_maxImpulse;
		unsigned char m_clipImpulseFraction;
		hkHalf m_friction;
		hkHalf m_staticFrictionExtra;
		hkHalf m_frictionRhsMultiplier;
		hknpCollisionFlags m_bodyFlags;
		unsigned short m_qualityFlags;
		const hknpModifierManager* m_modManager;
		const hknpSimulationThreadContext* m_tc;
	};
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h:27-35); PC_PDB_2019 (hkp2AngJacobian, setEffMass rename)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline void setEffMass(const hkSimdFloat32& v) { m_angular[0].setComponent<3>(v); }
	__forceinline void setAngularRhs(const hkSimdFloat32& v) { m_angular[1].setComponent<3>(v); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h:69-83); PC_PDB_2019 (hkp1Lin2AngJacobian, getEffMassSr and setEffMass renames)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline void setRHS(const hkSimdFloat32& v) { m_linear0.setComponent<3>(v); }
	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline void setEffMass(const hkSimdFloat32& v) { m_angular[0].setComponent<3>(v); }
	__forceinline void setUserValue(const hkSimdFloat32& v) { m_angular[1].setComponent<3>(v); }
};

// src: PC_PDB_2019 0x1416c47a0
namespace StreamContactSolver
{
	// src: PC_PDB_2019 (StreamContactSolver::Jac3dFriction)
	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	// src: PC_PDB_2019 0x1416d48e0 StreamContactSolver::el0
	// @f4-second-body 0x1416d48e0
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return v.getComponent<0>(); }
	// src: PC_PDB_2019 0x1416d48f0 StreamContactSolver::el1
	// @f4-second-body 0x1416d48f0
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return v.getComponent<1>(); }
	// src: PC_PDB_2019 0x1416d4900 StreamContactSolver::el2
	// @f4-second-body 0x1416d4900
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return v.getComponent<2>(); }
	// src: PC_PDB_2019 0x1416d4910 StreamContactSolver::el3
	// @f4-second-body 0x1416d4910
	__forceinline hkSimdFloat32 el3(const hkVector4f& v) { return v.getComponent<3>(); }

	// src: PC_PDB_2019 0x1416d47b0 StreamContactSolver::calcFrictContactRad
	// @f4-second-body 0x1416d47b0
	__forceinline hkSimdFloat32 calcFrictContactRad(const hknpManifold* manifold, const hkVector4f& frictApplyPoint)
	{
		hkVector4f vec; vec.setSub(frictApplyPoint, manifold->m_positions[0]);
		hkSimdFloat32 lengthSqrd = vec.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
		return lengthSqrd.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
	}

	template <bool B_IS_FIXED>
	// src: PC_PDB_2019 0x1416c8020 StreamContactSolver::calcFrictionRhs
	// @f4-second-body 0x1416c8020
	__forceinline void calcFrictionRhs(
		const hknpSolverInfo& si,
		const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
		const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
		const hkVector4f& point, const hkVector4f& normal, const hkVector4f& dir0, const hkVector4f& dir1,
		const hkSimdFloat32& frictRhsMul,
		hkVector4f& integratedFrictionRhs, hkVector4f& frictRhsOut)
	{
		hkVector4f armA; armA.setSub(point, comA);
		hkVector4f armB;
		if (!B_IS_FIXED) armB.setSub(point, comB);
		hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
		hkVector4f angVelB;
		if (!B_IS_FIXED) angVelB._setRotatedDir(orientB, prevAngVelB);
		hkVector4f diffVel;
		if (!B_IS_FIXED)
		{
			diffVel.setSub(prevLinVelA, prevLinVelB);
			hkVector4f va; va.setCross(angVelA, armA); va.add(diffVel);
			hkVector4f vb; vb.setCross(angVelB, armB); va.sub(vb);
			diffVel = va;
		}
		else
		{
			diffVel.setCross(angVelA, armA);
			diffVel.add(prevLinVelA);
		}
		hkSimdFloat32 angRhs = el3(integratedFrictionRhs);
		integratedFrictionRhs.addMul(si.m_deltaTime, diffVel);
		integratedFrictionRhs.mul(frictRhsMul);
		hkVector4f planeRhsVec; planeRhsVec.setSubMul(integratedFrictionRhs, normal, integratedFrictionRhs.dot<3>(normal));
		if (!B_IS_FIXED)
		{
			hkVector4f diffAngVel; diffAngVel.setSub(angVelA, angVelB);
			angRhs = (diffAngVel.dot<3>(normal) * si.m_deltaTime + angRhs) * frictRhsMul;
		}
		else
		{
			angRhs = (angVelA.dot<3>(normal) * si.m_deltaTime + angRhs) * frictRhsMul;
		}
		frictRhsOut.set(planeRhsVec.dot<3>(dir0), planeRhsVec.dot<3>(dir1), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		frictRhsOut.mul(si.m_frictionRhsFactor);
		integratedFrictionRhs.setXYZ_W(planeRhsVec, angRhs);
	}

	template <bool B_IS_FIXED, bool PROJECT_A, class Jacobian>
	// src: PC_PDB_2019 0x1416c6f80 StreamContactSolver::buildPairLinearJac_samePos
	// @f4-second-body 0x1416c6f80
	__forceinline void buildPairLinearJac_samePos(
		const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
		const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
		const hkVector4f& normal, const hkSimdFloat32& minDist, const hkVector4f& pos,
		const hkVector4f& dir0, const hkVector4f& dir1, const hkSimdFloat32& effMassFactor,
		Jacobian* __restrict jac0, Jacobian* __restrict jac1)
	{
		hkVector4f armA; armA.setSub(pos, comA);
		if (PROJECT_A) armA.addMul(normal, minDist);
		hkVector4f angAxisA0; angAxisA0.setCross(armA, dir0);
		hkVector4f angAxisA1; angAxisA1.setCross(armA, dir1);
		hkVector4f angAxisB0;
		hkVector4f angAxisB1;
		if (!B_IS_FIXED)
		{
			hkVector4f armB; armB.setSub(pos, comB);
			angAxisB0.setCross(dir0, armB);
			angAxisB1.setCross(dir1, armB);
		}
		jac0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
		jac1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
		if (!B_IS_FIXED)
		{
			jac0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
			jac1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
		}
		else
		{
			jac0->m_angular[1].setZero();
			jac1->m_angular[1].setZero();
		}
		hkVector4f angA0; angA0.setMul(jac0->m_angular[0], jac0->m_angular[0]); angA0.zeroComponent<3>(); angA0.mul(invInertiaA);
		hkVector4f angA1; angA1.setMul(jac1->m_angular[0], jac1->m_angular[0]); angA1.zeroComponent<3>(); angA1.mul(invInertiaA);
		hkVector4f sm;
		if (!B_IS_FIXED)
		{
			hkVector4f angB0; angB0.setMul(jac0->m_angular[1], jac0->m_angular[1]); angB0.zeroComponent<3>(); angB0.mul(invInertiaB);
			hkVector4f angB1; angB1.setMul(jac1->m_angular[1], jac1->m_angular[1]); angB1.zeroComponent<3>(); angB1.mul(invInertiaB);
			angA0.add(angB0);
			angA1.add(angB1);
			sm.setAdd(invInertiaA, invInertiaB);
		}
		else
		{
			sm = invInertiaA;
		}
		angA0.setW(sm);
		angA1.setW(sm);
		hkSimdFloat32 effm0; effm0.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA0.horizontalAdd<4>());
		hkSimdFloat32 effm1; effm1.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA1.horizontalAdd<4>());
		jac0->setEffMass(effm0);
		jac1->setEffMass(effm1);
	}
	template <bool B_IS_FIXED>
	// src: PC_PDB_2019 0x1416c7d90 StreamContactSolver::calcEffMassBlock2D
	// @f4-second-body 0x1416c7d90
	__forceinline void calcEffMassBlock2D(
		const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jac0,
		const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jac1,
		const hkSimdFloat32& damping,
		hkSimdFloat32& out00, hkSimdFloat32& out11, hkSimdFloat32& out01)
	{
		hkSimdFloat32 nonDiag;
		{
			hkVector4f lin; lin.setMul(jac0.m_linear0, jac1.m_linear0);
			hkVector4f lin0; lin0.setBroadcast<3>(invInertiaA); lin0.setMul(lin, lin0);
			hkVector4f ang0; ang0.setMul(jac0.m_angular[0], jac1.m_angular[0]); ang0.mul(invInertiaA);
			if (!B_IS_FIXED)
			{
				hkVector4f lin1; lin1.setBroadcast<3>(invInertiaB); lin1.setMul(lin, lin1);
				hkVector4f ang1; ang1.setMul(jac0.m_angular[1], jac1.m_angular[1]); ang1.mul(invInertiaB);
				lin0.add(lin1);
				ang0.add(ang1);
			}
			lin0.add(ang0);
			nonDiag = lin0.horizontalAdd<3>();
		}
		hkSimdFloat32 a = jac0.getEffMassSr().reciprocal() * damping;
		hkSimdFloat32 b = jac1.getEffMassSr().reciprocal() * damping;
		hkSimdFloat32 det = a * b - nonDiag * nonDiag;
		hkSimdFloat32 idet; idet.setDiv<HK_ACC_MID, HK_DIV_IGNORE>(damping, det);
		out00 = idet * b;
		out11 = idet * a;
		out01 = (-nonDiag) * idet;
	}
	template <bool B_IS_FIXED>
	// src: PC_PDB_2019 0x1416c7bc0 StreamContactSolver::calcEffMass
	// @f4-second-body 0x1416c7bc0
	__forceinline void calcEffMass(
		const hkVector4f& invInertiaA, const hkVector4f& angAxisA,
		const hkVector4f& invInertiaB, const hkVector4f& angAxisB,
		const hkSimdFloat32& effMassFactor, hkSimdFloat32* effMassOut)
	{
		hkVector4f angA; angA.setMul(angAxisA, angAxisA); angA.zeroComponent<3>(); angA.mul(invInertiaA);
		if (!B_IS_FIXED)
		{
			hkVector4f angB; angB.setMul(angAxisB, angAxisB); angB.zeroComponent<3>(); angB.mul(invInertiaB);
			angA.add(angB);
			effMassOut->setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA.horizontalAdd<3>());
		}
		else
		{
			effMassOut->setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA.horizontalAdd<3>());
		}
	}
	// src: PC_PDB_2019 0x1416c47a0 (StreamContactSolver::buildJac3dFriction<1>)
	template <bool B_IS_FIXED>
	void buildJac3dFriction(
		const hknpSolverInfo& si,
		const hknpManifold* manifold,
		const hknpStreamContactSolverTypes::BuildConfig& bcfg,
		const hkVector4f& invInertiaA,
		const hkVector4f& prevLinVelA,
		const hkVector4f& prevAngVelA,
		const hkVector4f& invInertiaB,
		const hkVector4f& prevLinVelB,
		const hkVector4f& prevAngVelB,
		float sumImpulses,
		hkVector4f* integratedFrictionRhs,
		Jac3dFriction* jfOut)
	{
		hkVector4f frictApplyNormal;
		hkVector4f frictApplyPoint;
		frictApplyNormal = manifold->m_normal;
		frictApplyPoint.setZero();
		for (int i = 0; i < manifold->m_numPoints; ++i)
		{
			frictApplyPoint.add(manifold->m_positions[i]);
		}
		frictApplyPoint.mul(hkSimdFloat32::fromInt32(manifold->m_numPoints).reciprocal());
		hkSimdFloat32 frictContactRadius;
		frictContactRadius = calcFrictContactRad(manifold, frictApplyPoint);
		hkVector4f frictRhs;
		{
			float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
			float friction = bcfg.m_friction.getReal();
			friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
			jfOut->m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
			jfOut->m_iterativeFriction = friction;
		}
		frictContactRadius.store<1>(&jfOut->m_contactRadius);
		hkVector4f& dir0 = jfOut->m_jacDir0.m_linear0;
		hkVector4f& dir1 = jfOut->m_jacDir1.m_linear0;
		hkVector4Util::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, dir0, dir1);
		{
			hkSimdFloat32 frictRhsMul; frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
			calcFrictionRhs<B_IS_FIXED>(
				si,
				bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA,
				bcfg.m_comB, bcfg.m_orientB, prevLinVelB, prevAngVelB,
				frictApplyPoint, frictApplyNormal, dir0, dir1,
				frictRhsMul, *integratedFrictionRhs, frictRhs);
		}
		hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
		buildPairLinearJac_samePos<B_IS_FIXED, true>(
			bcfg.m_comA, bcfg.m_orientA, invInertiaA,
			bcfg.m_comB, bcfg.m_orientB, invInertiaB,
			frictApplyNormal, minDist, frictApplyPoint,
			dir0, dir1,
			si.m_damping, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
		jfOut->m_jacDir0.setRHS(el0(frictRhs));
		jfOut->m_jacDir1.setRHS(el1(frictRhs));
		{
			hkSimdFloat32 invJac00, invJac11, invJac01;
			calcEffMassBlock2D<B_IS_FIXED>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, si.m_damping, invJac00, invJac11, invJac01);
			jfOut->m_jacDir0.setUserValue(invJac00);
			jfOut->m_jacDir1.setUserValue(invJac11);
			invJac01.store<1>(&jfOut->m_invJac01);
		}
		hkSimdFloat32 effMassFactor; effMassFactor.setReciprocal(frictContactRadius);
		effMassFactor = effMassFactor * si.m_damping;
		hkSimdFloat32 jacEffm;
		hkVector4f& axis0 = jfOut->m_jacAng.m_angular[0];
		hkVector4f& axis1 = jfOut->m_jacAng.m_angular[1];
		hkVector4f negDir;
		if (!B_IS_FIXED) negDir.setNeg<4>(frictApplyNormal);
		hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(bcfg.m_orientA, frictApplyNormal);
		axis0 = angAxisAL;
		hkVector4f angAxisBL;
		if (!B_IS_FIXED)
		{
			angAxisBL._setRotatedInverseDir(bcfg.m_orientB, negDir);
			axis1 = angAxisBL;
		}
		else
		{
			axis1.setZero();
		}
		calcEffMass<B_IS_FIXED>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effMassFactor, &jacEffm);
		jfOut->m_jacAng.setEffMass(jacEffm);
		jfOut->m_jacAng.setAngularRhs(el2(frictRhs));
	}
}

template void StreamContactSolver::buildJac3dFriction<true>(const hknpSolverInfo&, const hknpManifold*, const hknpStreamContactSolverTypes::BuildConfig&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, float, hkVector4f*, StreamContactSolver::Jac3dFriction*);
}   // namespace ns_StreamContactSolver_buildJac3dFriction_1
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1416c5870  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1580
namespace ns_StreamContactSolver_buildLinearRhs_1_StreamContactSolver_JacAngular {


namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    template <int N, typename T>
    void buildLinearRhs(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, T* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss);

    // src: PC_PDB_2019 0x1416c5870
    template <>
    void buildLinearRhs<1, JacAngular>(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, JacAngular* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss)
    {
        hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
        hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);
        hkSimdFloat32 rhs; rhs.load<1>(&manifold.m_distances[pi]);
        hkVector4f angVel; angVel.setMul(ja->m_angular[0], prevAngVelA);
        hkVector4f linVel; linVel.setMul(manifold.m_normal, prevLinVelA);

        hkSimdFloat32 maxRecov = si.m_unitScale * si.m_deltaTime * linRecovVel;


        hkSimdFloat32 dpv0;
        if (!reset)
        {
            dpv0 = (linVel.horizontalAdd<3>() + angVel.horizontalAdd<3>()) * si.m_deltaTime + prevRhs;
        }
        else
        {
            dpv0 = prevRhs;
        }

        const hkSimdFloat32 minOffset = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset < minOffset || !(rhs > dpv0 - maxRecov))
        {
            const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 factor;
            if (!reset)
            {
                factor.setMin(expRecovVel * distOffset, maxRecov);
            }
            else
            {
                hkSimdFloat32 f; f.setMin(expRecovVel * rhs, maxRecov);
                factor.setMax(zero, f);
            }
            const hkSimdFloat32 lowRhs = rhs - factor;
            hkSimdFloat32 clamped; clamped.setMin(dpv0, zero);
            const hkSimdFloat32 limit = factor * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + maxRecov;
            const hkSimdFloat32 gap = rhs - distOffset;
            hkSimdFloat32 newOffset = distOffset + factor;
            const hkSimdFloat32 excess = clamped - gap;
            hkSimdFloat32 corr; corr.setSelect(limit.less(excess), excess, zero);
            newOffset = newOffset - corr;
            newOffset.setMax(newOffset, lowRhs);
            rhs = gap - factor;
            distOffset.setMin(newOffset, minOffset);
            rhs = rhs + corr;
        }

        distOffset.store<1>(&distanceOffsets[pi]);
        rhs.store<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 negRhsFactor = -si.m_rhsFactor;
        ja->m_angular[1].setW(negRhsFactor * rhs);
    }
}
}   // namespace ns_StreamContactSolver_buildLinearRhs_1_StreamContactSolver_JacAngular

// @f4 0x1416c5a40  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1580
namespace ns_StreamContactSolver_buildLinearRhs_0_StreamContactSolver_JacAngular {


namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    template <int N, typename T>
    void buildLinearRhs(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, T* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss);

    // src: PC_PDB_2019 0x1416c5a40
    template <>
    void buildLinearRhs<0, JacAngular>(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, JacAngular* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss)
    {
        hkVector4f dv; dv.setSub(prevLinVelA, prevLinVelB);
        hkVector4f angVel; angVel.setMul(ja->m_angular[0], prevAngVelA);
        hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
        hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);
        hkVector4f angVelB; angVelB.setMul(ja->m_angular[1], prevAngVelB);
        angVel.setAdd(angVelB, angVel);
        hkVector4f linVel; linVel.setMul(manifold.m_normal, dv);
        hkSimdFloat32 rhs; rhs.load<1>(&manifold.m_distances[pi]);

        hkSimdFloat32 maxRecov = si.m_unitScale * si.m_deltaTime * linRecovVel;

        hkSimdFloat32 dpv0;
        if (!reset)
        {
            dpv0 = (linVel.horizontalAdd<3>() + angVel.horizontalAdd<3>()) * si.m_deltaTime + prevRhs;
        }
        else
        {
            dpv0 = prevRhs;
        }

        const hkSimdFloat32 minOffset = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset < minOffset || !(rhs > dpv0 - maxRecov))
        {
            const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 factor;
            if (!reset)
            {
                factor.setMin(expRecovVel * distOffset, maxRecov);
            }
            else
            {
                hkSimdFloat32 f; f.setMin(expRecovVel * rhs, maxRecov);
                factor.setMax(zero, f);
            }
            const hkSimdFloat32 lowRhs = rhs - factor;
            hkSimdFloat32 clamped; clamped.setMin(dpv0, zero);
            const hkSimdFloat32 limit = factor * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + maxRecov;
            const hkSimdFloat32 gap = rhs - distOffset;
            hkSimdFloat32 newOffset = distOffset + factor;
            const hkSimdFloat32 excess = clamped - gap;
            hkSimdFloat32 corr; corr.setSelect(limit.less(excess), excess, zero);
            newOffset = newOffset - corr;
            newOffset.setMax(newOffset, lowRhs);
            rhs = gap - factor;
            distOffset.setMin(newOffset, minOffset);
            rhs = rhs + corr;
        }

        distOffset.store<1>(&distanceOffsets[pi]);
        rhs.store<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 negRhsFactor = -si.m_rhsFactor;
        ja->m_angular[1].setW(negRhsFactor * rhs);
    }
}
}   // namespace ns_StreamContactSolver_buildLinearRhs_0_StreamContactSolver_JacAngular

// @f4 0x1416c5e60  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1201
namespace ns_StreamContactSolver_buildPairEffMass_0_StreamContactSolver_JacAngular {
namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5e60
    template <>
    void buildPairEffMass<0, JacAngular>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        JacAngular* __restrict ja0,
        JacAngular* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
        hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
        angB0.mul(invInertiaB);
        effm0.add(angB0);
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        angB1.mul(invInertiaB);
        effm1.add(angB1);
        hkVector4f sm; sm.setAdd(invInertiaA, invInertiaB);
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace ns_StreamContactSolver_buildPairEffMass_0_StreamContactSolver_JacAngular

// @f4 0x1416c60f0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1238
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c60f0
    template void buildPairLinearJac_fromAxes<1, JacAngular>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c62c0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1238
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_1_hkp1Lin2AngJacobian {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c62c0
    template void buildPairLinearJac_fromAxes<1, hkp1Lin2AngJacobian>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        hkp1Lin2AngJacobian* __restrict ja0, hkp1Lin2AngJacobian* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_1_hkp1Lin2AngJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6490  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1238
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6490
    template void buildPairLinearJac_fromAxes<0, JacAngular>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6750  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1238
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_0_hkp1Lin2AngJacobian {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6750
    template void buildPairLinearJac_fromAxes<0, hkp1Lin2AngJacobian>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        hkp1Lin2AngJacobian* __restrict ja0, hkp1Lin2AngJacobian* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_0_hkp1Lin2AngJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6a10  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1253
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_sameDir_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
     void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    template <int N, typename T>
    void buildPairLinearJac_sameDir(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, T* __restrict ja0, T* __restrict ja1)
    {
        hkVector4f armA0; armA0.setSub(position0, comA);
        hkVector4f armA1; armA1.setSub(position1, comA);
        hkVector4f armB0; armB0.setSub(position0, comB);
        hkVector4f armB1; armB1.setSub(position1, comB);
        hkVector4f angAxisA0; angAxisA0.setCross(armA0, direction);
        hkVector4f angAxisA1; angAxisA1.setCross(armA1, direction);
        hkVector4f angAxisB0; angAxisB0.setCross(direction, armB0);
        hkVector4f angAxisB1; angAxisB1.setCross(direction, armB1);
        buildPairLinearJac_fromAxes<N>(orientA, invInertiaA, orientB, invInertiaB, effmFactor,
            angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6a10
    template void buildPairLinearJac_sameDir<1, JacAngular>(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_sameDir_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6c20  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1253
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_sameDir_0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    __forceinline void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    template <int N, typename T>
    void buildPairLinearJac_sameDir(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, T* __restrict ja0, T* __restrict ja1)
    {
        hkVector4f armA0; armA0.setSub(position0, comA);
        hkVector4f armA1; armA1.setSub(position1, comA);
        hkVector4f armB0; armB0.setSub(position0, comB);
        hkVector4f armB1; armB1.setSub(position1, comB);
        hkVector4f angAxisA0; angAxisA0.setCross(armA0, direction);
        hkVector4f angAxisA1; angAxisA1.setCross(armA1, direction);
        hkVector4f angAxisB0; angAxisB0.setCross(direction, armB0);
        hkVector4f angAxisB1; angAxisB1.setCross(direction, armB1);
        buildPairLinearJac_fromAxes<N>(orientA, invInertiaA, orientB, invInertiaB, effmFactor,
            angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6c20
    template void buildPairLinearJac_sameDir<0, JacAngular>(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_sameDir_0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6f80  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1279
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_samePos_1_1_hkp1Lin2AngJacobian {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    __forceinline void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    template <int N, int P, typename T>
    void buildPairLinearJac_samePos(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter projDirA, hkSimdFloat32Parameter projDistA,
        hkVector4fParameter position, hkVector4fParameter direction0, hkVector4fParameter direction1,
        hkSimdFloat32Parameter effmFactor, T* __restrict ja0, T* __restrict ja1)
    {
        hkVector4f armA; armA.setSub(position, comA);
        if (P)
        {
            armA.addMul(projDirA, projDistA);
        }
        hkVector4f armB; armB.setSub(position, comB);
        hkVector4f angAxisA0; angAxisA0.setCross(armA, direction0);
        hkVector4f angAxisA1; angAxisA1.setCross(armA, direction1);
        hkVector4f angAxisB0; angAxisB0.setCross(direction0, armB);
        hkVector4f angAxisB1; angAxisB1.setCross(direction1, armB);
        buildPairLinearJac_fromAxes<N>(orientA, invInertiaA, orientB, invInertiaB, effmFactor,
            angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6f80
    template void buildPairLinearJac_samePos<1, 1, hkp1Lin2AngJacobian>(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter projDirA, hkSimdFloat32Parameter projDistA,
        hkVector4fParameter position, hkVector4fParameter direction0, hkVector4fParameter direction1,
        hkSimdFloat32Parameter effmFactor, hkp1Lin2AngJacobian* __restrict ja0, hkp1Lin2AngJacobian* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_samePos_1_1_hkp1Lin2AngJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c71b0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1279
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_samePos_0_1_hkp1Lin2AngJacobian {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    __forceinline void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    template <int N, int P, typename T>
    void buildPairLinearJac_samePos(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter projDirA, hkSimdFloat32Parameter projDistA,
        hkVector4fParameter position, hkVector4fParameter direction0, hkVector4fParameter direction1,
        hkSimdFloat32Parameter effmFactor, T* __restrict ja0, T* __restrict ja1)
    {
        hkVector4f armA; armA.setSub(position, comA);
        if (P)
        {
            armA.addMul(projDirA, projDistA);
        }
        hkVector4f armB; armB.setSub(position, comB);
        hkVector4f angAxisA0; angAxisA0.setCross(armA, direction0);
        hkVector4f angAxisA1; angAxisA1.setCross(armA, direction1);
        hkVector4f angAxisB0; angAxisB0.setCross(direction0, armB);
        hkVector4f angAxisB1; angAxisB1.setCross(direction1, armB);
        buildPairLinearJac_fromAxes<N>(orientA, invInertiaA, orientB, invInertiaB, effmFactor,
            angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c71b0
    template void buildPairLinearJac_samePos<0, 1, hkp1Lin2AngJacobian>(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter projDirA, hkSimdFloat32Parameter projDistA,
        hkVector4fParameter position, hkVector4fParameter direction0, hkVector4fParameter direction1,
        hkSimdFloat32Parameter effmFactor, hkp1Lin2AngJacobian* __restrict ja0, hkp1Lin2AngJacobian* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_samePos_0_1_hkp1Lin2AngJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c7d90  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1380
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_calcEffMassBlock2D_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian {
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    hkSimdFloat32 getEffMassSr() const {
        return m_angular[0].getComponent<3>();
    }
};

namespace StreamContactSolver {

template <int N>
static inline hkSimdFloat32 calcNonDiag(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB)
{
    (void)invInertiaB;
    hkVector4f lin;
    lin.setMul(jacA.m_linear0, jacB.m_linear0);
    lin.setMul(invInertiaA.getComponent<3>(), lin);

    hkVector4f ang;
    ang.setMul(jacB.m_angular[0], jacA.m_angular[0]);
    ang.mul(invInertiaA);

    hkVector4f sum;
    sum.setAdd(lin, ang);
    return sum.horizontalAdd<3>();
}

template <int N>
void calcEffMassBlock2D(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor,
    hkSimdFloat32& invA,
    hkSimdFloat32& invC,
    hkSimdFloat32& invD);

// src: PC_PDB_2019 0x1416c7d90
template <>
void calcEffMassBlock2D<1>(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor,
    hkSimdFloat32& invA,
    hkSimdFloat32& invC,
    hkSimdFloat32& invD)
{
    hkSimdFloat32 nonDiag = calcNonDiag<1>(invInertiaA, jacA, invInertiaB, jacB);
    hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
    hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();

    hkSimdFloat32 det = a * b - nonDiag * nonDiag;
    hkSimdFloat32 idet;
    idet.setDiv(effmFactor, det);

    invA = idet * b;
    invC = idet * a;
    invD = (-nonDiag) * idet;
}

} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_calcEffMassBlock2D_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c8020  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1606
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_calcFrictionRhs_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    template <int N>
    void calcFrictionRhs(const hknpSolverInfo& solverInfo,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& frictTan1, const hkVector4f& frictTan2,
        const hkSimdFloat32& frictRhsMultiplier, hkVector4f& ioRhsVec, hkVector4f& rhs)
    {
        hkVector4f armA; armA.setSub(frictPoint, comA);
        hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
        hkVector4f va; va.setCross(angVelA, armA);
        va.add(prevLinVelA);
        hkVector4f diffVel = va;
        if (N == 0)
        {
            hkVector4f armB; armB.setSub(frictPoint, comB);
            hkVector4f angVelB; angVelB._setRotatedDir(orientB, prevAngVelB);
            hkVector4f vb; vb.setCross(angVelB, armB);
            vb.add(prevLinVelB);
            diffVel.sub(vb);
            angVelA.sub(angVelB);
        }
        const hkSimdFloat32 oldAngRhs = ioRhsVec.getW();
        ioRhsVec.addMul(diffVel, solverInfo.m_deltaTime);
        ioRhsVec.mul(frictRhsMultiplier);
        hkVector4f planeRhsVec; planeRhsVec.setSubMul(ioRhsVec, frictNormal, ioRhsVec.dot<3>(frictNormal));
        const hkSimdFloat32 angRhs = (oldAngRhs + frictNormal.dot<3>(angVelA) * solverInfo.m_deltaTime) * frictRhsMultiplier;
        rhs.set(frictTan1.dot<3>(planeRhsVec), frictTan2.dot<3>(planeRhsVec), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhs.mul(solverInfo.m_frictionRhsFactor);
        ioRhsVec.setXYZ_W(planeRhsVec, angRhs);
    }

    // src: PC_PDB_2019 0x1416c8020
    template void calcFrictionRhs<1>(const hknpSolverInfo& solverInfo,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& frictTan1, const hkVector4f& frictTan2,
        const hkSimdFloat32& frictRhsMultiplier, hkVector4f& ioRhsVec, hkVector4f& rhs);
}
}   // namespace ns_StreamContactSolver_calcFrictionRhs_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c8600  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1481
#pragma push_macro("g_vectorfConstants")
namespace ns_StreamContactSolver_calcLinearRhs_StreamContactSolver_JacAngular {
#define g_vectorfConstants g_vectorfConstants_2

// src: PC_PDB_2019 0x1416c8600

typedef struct
{
    float m_tau;
    float m_frictionTau;
    hkSimdFloat32 m_damping;
    hkSimdFloat32 m_deltaTime;
    hkSimdFloat32 m_invDeltaTime;
    hkSimdFloat32 m_subStepDeltaTime;
    hkSimdFloat32 m_subStepInvDeltaTime;
    hkSimdFloat32 m_distanceToLinearTim;
    hkSimdFloat32 m_linearTimToDistance;
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_unitScale;
    hkSimdFloat32 m_collisionAccuracy;
    float m_maxApproachSpeedForHighQualitySolver;
    int m_numSteps;
    float m_invNumSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_nominalGravityLength;
    float m_expectedDeltaTime;
    unsigned int m_stepSolveCount;
    hkVector4f m_globalAccelerationPerSubStep;
    hkVector4f m_globalAccelerationPerStep;
    hkVector4f m_integrateVelocityFactor;
    hkVector4f m_invIntegrateVelocityFactor;
    hkSimdFloat32 m_rhsFactor;
    hkSimdFloat32 m_frictionRhsFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;
} hknpSolverInfo;

namespace StreamContactSolver
{
    typedef struct
    {
        hkVector4f m_angular[2];
    } JacAngular;

    template <typename T>
    void calcLinearRhs(
        hknpSolverInfo const& si,
        unsigned char reset,
        hkSimdFloat32 const& linRecovVel,
        hkSimdFloat32 const& expRecovVel,
        hkSimdFloat32 const& dist,
        hkSimdFloat32 const& prevVel,
        hkSimdFloat32 const& prevRhs,
        T const* ja,
        hkSimdFloat32* __restrict distOffsetInOut,
        hkSimdFloat32* __restrict rhsOut)
    {
        hkSimdFloat32 linRecoveryDist = (si.m_unitScale * si.m_deltaTime) * linRecovVel;
        hkSimdFloat32 distOffset = *distOffsetInOut;
        hkSimdFloat32 estimRhs;
        if (!reset)
        {
            estimRhs = prevVel * si.m_deltaTime + prevRhs;
        }
        else
        {
            estimRhs = prevRhs;
        }
        hkSimdFloat32 secondOrderThreshold = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset >= secondOrderThreshold && dist > estimRhs - linRecoveryDist)
        {
            *rhsOut = dist;
        }
        else
        {
            hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 recoveryDist;
            if (!reset)
            {
                recoveryDist.setMin(expRecovVel * distOffset, linRecoveryDist);
            }
            else
            {
                recoveryDist.setMin(expRecovVel * dist, linRecoveryDist);
                recoveryDist.setMax(zero, recoveryDist);
            }

            hkSimdFloat32 negEstimRhs;
            negEstimRhs.setMin(estimRhs, zero);

            hkSimdFloat32 rhs;
            rhs.setSub(dist, distOffset);
            hkSimdFloat32 secondOrderError = negEstimRhs - rhs;
            rhs.sub(recoveryDist);

            secondOrderError.setSelect(
                secondOrderError.greater(recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + linRecoveryDist),
                secondOrderError,
                zero);

            distOffset.setMax(distOffset + recoveryDist - secondOrderError, dist - recoveryDist);
            distOffset.setMin(distOffset, secondOrderThreshold);
            *distOffsetInOut = distOffset;
            *rhsOut = rhs + secondOrderError;
        }
    }

    template void calcLinearRhs<JacAngular>(
        hknpSolverInfo const& si,
        unsigned char reset,
        hkSimdFloat32 const& linRecovVel,
        hkSimdFloat32 const& expRecovVel,
        hkSimdFloat32 const& dist,
        hkSimdFloat32 const& prevVel,
        hkSimdFloat32 const& prevRhs,
        JacAngular const* ja,
        hkSimdFloat32* __restrict distOffsetInOut,
        hkSimdFloat32* __restrict rhsOut);
}
}   // namespace ns_StreamContactSolver_calcLinearRhs_StreamContactSolver_JacAngular
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416c8d30  Havok/physics/physics/dynamics/solver/hknpConstraintSolver.inl:40
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    Node* next;
    uint64_t unk18;
    uint8_t key;
};

typedef void (*Callback)(Node* node, void* arg);

Node* hknpConstraintSolver_iterateAllocateTemps_hknpCsContactJacRange(Callback callback, Node* node, void* arg)
{
    uint8_t key = node->key;

    while (node != 0)
    {
        if (callback != 0)
            callback(node, arg);

        node = node->next;
        if (node == 0 || node->key != key)
            break;
    }

    return node;
}

// @f4 0x1416c9110  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1171
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solve3dFriction_1 {
// Shared header: kit hkPlanarPrelude.h
// src: PC_PDB_2019 0x1416c9110 (hknp* and StreamContactSolver structs, enums, and inline helpers)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

// src: PC_PDB_2019
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpBodyIdBaseDiscriminant {};


// src: PC_PDB_2019
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};

	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PC_PDB_2019
class hknpSolverVelocity;

// src: PC_PDB_2019 0x1416c9110
namespace StreamContactSolver
{
	enum FrictionType
	{
		JH_NO_FRICTION = 0,
		JH_FRICTION_3D = 3,
		JH_FRICTION_3D_ITER = 4,
		JH_NUM_FRICTION_TYPES = 5
	};

	enum ModifierType
	{
		MODIFIER_NONE = 0x0,
		MODIFIER_MASSCHANGER = 0x1,
		MODIFIER_SURFACEVEL = 0x2,
		MODIFIER_FUNC_BEGIN = 0x4,
		MODIFIER_FUNC_POSTSOLVE = 0x4,
		MODIFIER_FUNC_CLIPPED = 0x8,
		MODIFIER_FUNC_TOI = 0x10,
		MODIFIER_MFOLD_DATA = 0x1c
	};

	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	struct PairVelocities
	{
		hkVector4f m_angVelA;
		hkVector4f m_angVelB;
		hkVector4f m_linVelA;
		hkVector4f m_linVelB;
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4f m_invMassA;
		hkVector4f m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdFloat32 m_iterSumImpulses;
	};

	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;
	};

	template <int I>
	__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

	template <typename T>
	__forceinline T* byteOffset(const hknpStreamContactJacobian* jh, int offset)
	{
		return (T*)((char*)jh + offset);
	}

	__forceinline int sizeoOfJacFriction(int frictionType)
	{
		return StreamContactSolver_sizeoOfJacFriction_frictionDataSize[frictionType];
	}

	__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType)
	{
		return (int)sizeof(hknpStreamContactJacobian) + (numPoints << 5) + sizeoOfJacFriction(frictionType);
	}

	__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
	}

	__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
	}

	__forceinline hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
	}

	__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + sizeoOfUpToSurfaceVel(hdr));
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f& linear,
		const hkVector4f* angular,
		hkVector4f& linVelA,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& linVelB,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f linfA; linfA.setMul(linear, invMassA.getW());
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		linVelA.addMul(linfA, impulse);
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY)
		{
			hkVector4f linfB; linfB.setMul(linear, invMassB.getW());
			hkVector4f angfB; angfB.setMul(angular[1], invMassB);
			linVelB.subMul(linfB, impulse);
			angVelB.addMul(angfB, impulse);
		}
	}

	template <bool ONE_BODY>
	__forceinline void applyAngularImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f* angular,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY)
		{
			hkVector4f angfB; angfB.setMul(angular[1], invMassB);
			angVelB.addMul(angfB, impulse);
		}
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getLinProjVel(
		const hknpSolverStep& step,
		const hkp1Lin2AngJacobian& jac,
		const hkVector4f& velAminusB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		hkVector4f b;
		if (!ONE_BODY) { b.setMul(jac.m_angular[1], angVelB); }
		hkVector4f c; c.setMul(jac.m_linear0, velAminusB);
		if (!ONE_BODY) { a.add(b); }
		a.add(c);
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getAngProjVel(
		const hknpSolverStep& step,
		const hkp2AngJacobian& jac,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(jac.m_angular[1], angVelB);
			a.add(b);
		}
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline void calc3dFrictionVelDiffs(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		hkSimdFloat32& dv0,
		hkSimdFloat32& dv1,
		hkSimdFloat32& dva)
	{
		hkVector4f velAminusB;
		if (ONE_BODY)
		{
			velAminusB = accum.m_linVelA;
		}
		else
		{
			velAminusB.setSub(accum.m_linVelA, accum.m_linVelB);
		}
		if (jh->m_modTypes & MODIFIER_SURFACEVEL)
		{
			const hknpStreamContactSolverTypes::JacModSurfaceVel* sv = getJacModSurfaceVel(getJacModHdr(jh));
			hkSimdFloat32 rhs0; rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), el0(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			hkSimdFloat32 rhs1; rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), el1(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			hkSimdFloat32 rhsa; rhsa.setAddMul(jf->m_jacAng.getRhsSr(), el2(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, rhsa);
		}
		else
		{
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir0.getRhsSr());
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir1.getRhsSr());
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
		}
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFrictionOrig(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		const hkSimdFloat32& maxImpulse,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 dv0, dv1, dva;
		calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

		hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

		hkSimdFloat32 invJac01; invJac01.load<1>(&jf->m_invJac01);
		hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
		hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

		hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
		hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
		hkSimdFloat32 impSquared = sumSqrLinFrictionImpulses + angularImp * angularImp;

		if (impSquared.isGreater(maxSquared))
		{
			if (maxSquared.isEqualZero())
			{
				state->frictionFraction = 0.0f;
				return;
			}

			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jf->m_contactRadius);
			hkSimdFloat32 angVel = dva * frictionRadius;
			hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
			hkSimdFloat32 angVelSqr = angVel * angVel;
			linVelSqr.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

			hkSimdFloat32 relLinFrictionImportance;
			relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
			relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			hkSimdFloat32 relAngFrictionImportance = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
			relAngFrictionImportance.setMax(relAngFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 maxLinFriction; maxLinFriction.setMul(relLinFrictionImportance, maxImpulse);
			hkSimdFloat32 maxAngFriction; maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

			hkSimdFloat32 linFrictionMultiplier; linFrictionMultiplier.setMul(maxLinFriction, invLen);
			linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

			hkSimdFloat32 angFrictionImpulse; angFrictionImpulse.setAbs(angularImp);
			hkSimdFloat32 angFrictionMultiplier;
			angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
			angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

			imp0 = imp0 * linFrictionMultiplier;
			imp1 = imp1 * linFrictionMultiplier;
			angularImp = angularImp * angFrictionMultiplier;

			if (step.isLastIteration())
			{
				hkSimdFloat32 minMultiplier; minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
				minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
				hkSimdFloat32 maxMultiplier; maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
				hkSimdFloat32 multiplier; multiplier.setMin(minMultiplier, maxMultiplier);
				multiplier.store<1>(&state->frictionFraction);
			}
		}
		else
		{
			state->frictionFraction = 1.0f;
		}

		hkSimdFloat32 contactRadius; contactRadius.load<1>(&jf->m_contactRadius);
		applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		angularImp.mul(contactRadius);
		applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular, accum.m_angVelA, accum.m_invMassA, accum.m_angVelB, accum.m_invMassB);
	}

	// src: PC_PDB_2019 0x1416c9110
	template <bool ONE_BODY>
	void solve3dFriction(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 maxImpulse;
		if (jh->m_frictionType == JH_FRICTION_3D_ITER)
		{
			hkSimdFloat32 iterFrict; iterFrict.load<1>(&jf->m_iterativeFriction);
			maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
		}
		else
		{
			maxImpulse.load<1>(&jf->m_maxImpulse);
		}
		solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
	}

	template void solve3dFriction<true>(const hknpSolverStep&, const hknpStreamContactJacobian*, const Jac3dFriction*, VelocityAccumulator&, SolveStateHdr*);
}
}   // namespace ns_StreamContactSolver_solve3dFriction_1
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c9ab0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:1067
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_StreamContactSolver_solve3dFrictionOrig_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
struct hknpManifoldCollisionCache;

struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType, m_clipImpulseFraction,
      m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkPackedUnitVector<3> m_contactPlaneNormal;
  hkUint16 m_padding2;
  hknpManifoldCollisionCache *m_manifoldCache;
};
struct hknpSolverStep {
  hkPadSpu<int> m_currentStep;
  hkSimdFloat32 m_intregratePositionFactor;
  hkPadSpu<int> m_flags;
};
class hkp1Lin2AngJacobian {
public:
  hkVector4f m_linear0, m_angular[2];
};
class hkp2AngJacobian {
public:
  hkVector4f m_angular[2];
};
extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];
struct hknpSolverVelocity;
namespace StreamContactSolver {
struct Jac3dFriction {
  hkp1Lin2AngJacobian m_jacDir0, m_jacDir1;
  hkp2AngJacobian m_jacAng;
  float m_invJac01, m_maxImpulse, m_contactRadius, m_iterativeFriction;
};
struct ModifierHeader {
  unsigned m_enabledModifiers;
  unsigned char m_hasExtraHeader;
  unsigned char m_reserved[11];
};
struct SolveStateHdr {
  float frictionFraction, firstNormalImpulse;
};
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA, *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
static __forceinline void linearVelocity(hkSimdFloat32 &out, hkVector4fParameter linear,
                                         hkVector4fParameter angular, hkVector4fParameter linearA,
                                         hkVector4fParameter angularA) {
  hkVector4f velocity;
  velocity.setMul(angular, angularA);
  velocity.addMul(linear, linearA);
  out = velocity.horizontalAdd<3>();
}
static __forceinline void spinVelocity(hkSimdFloat32 &out, hkVector4fParameter angular,
                                       hkVector4fParameter angularA) {
  hkVector4f velocity;
  velocity.setMul(angular, angularA);
  out = velocity.horizontalAdd<3>();
}
static __forceinline void calc3dFrictionVelDiffs(const hknpSolverStep &step,
                                                 const hknpStreamContactJacobian *jh, const Jac3dFriction *jf,
                                                 const VelocityAccumulator &accum, hkSimdFloat32 &dv0,
                                                 hkSimdFloat32 &dv1, hkSimdFloat32 &dva) {
  const hkVector4f linearA(accum.m_linVelA.m_quad);
  const bool hasSurface = (jh->m_modTypes & 2) != 0;
  if (hasSurface) {
    const int offset = (jh->m_numPoints + 2) * 32 + StreamContactSolver_sizeoOfJacFriction_frictionDataSize[jh->m_frictionType];
    const ModifierHeader *header =
        reinterpret_cast<const ModifierHeader *>(reinterpret_cast<const char *>(jh) + offset);
    const hkVector4f &surface = *reinterpret_cast<const hkVector4f *>(reinterpret_cast<const char *>(header) +
                                                                      (header->m_hasExtraHeader ? 16 : 0));
    const hkVector4f &angularA = accum.m_angVelA;
    dv0 = jf->m_jacDir0.m_linear0.getComponent<3>();
    dv1 = jf->m_jacDir1.m_linear0.getComponent<3>();
    dva = jf->m_jacAng.m_angular[1].getComponent<3>();
    dv0.addMul(surface.getComponent<0>(), step.m_intregratePositionFactor);
    dv1.addMul(surface.getComponent<1>(), step.m_intregratePositionFactor);
    dva.addMul(surface.getComponent<2>(), step.m_intregratePositionFactor);
    hkSimdFloat32 velocity0;
    linearVelocity(velocity0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular[0], linearA, angularA);
    dv0.sub(velocity0);
    hkSimdFloat32 velocity1;
    linearVelocity(velocity1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular[0], linearA, angularA);
    dv1.sub(velocity1);
    hkSimdFloat32 velocity2;
    spinVelocity(velocity2, jf->m_jacAng.m_angular[0], angularA);
    dva.sub(velocity2);
  } else {
    const hkVector4f &angularA = accum.m_angVelA;
    dv0 = jf->m_jacDir0.m_linear0.getComponent<3>();
    dv1 = jf->m_jacDir1.m_linear0.getComponent<3>();
    dva = jf->m_jacAng.m_angular[1].getComponent<3>();
    hkSimdFloat32 velocity0;
    linearVelocity(velocity0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular[0], linearA, angularA);
    dv0.sub(velocity0);
    hkSimdFloat32 velocity1;
    linearVelocity(velocity1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular[0], linearA, angularA);
    dv1.sub(velocity1);
    hkSimdFloat32 velocity2;
    spinVelocity(velocity2, jf->m_jacAng.m_angular[0], angularA);
    dva.sub(velocity2);
  }
}
template <int STATIC_B>
void solve3dFrictionOrig(const hknpSolverStep &, const hknpStreamContactJacobian *, const Jac3dFriction *,
                         const hkSimdFloat32 &, VelocityAccumulator &, SolveStateHdr *);
// src: PC_PDB_2019 0x1416c9ab0
template <>
void solve3dFrictionOrig<1>(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                            const Jac3dFriction *jf, const hkSimdFloat32 &maxImpulse,
                            VelocityAccumulator &accum, SolveStateHdr *state) {
  hkSimdFloat32 dv0, dv1, dva;
  calc3dFrictionVelDiffs(step, jh, jf, accum, dv0, dv1, dva);
  const hkSimdFloat32 invJac01 = hkSimdFloat32::fromFloat(jf->m_invJac01);
  hkSimdFloat32 imp1 = jf->m_jacDir1.m_angular[1].getComponent<3>() * dv1;
  hkSimdFloat32 imp0 = jf->m_jacDir0.m_angular[1].getComponent<3>() * dv0;
  imp0.add(invJac01 * dv1);
  imp1.add(invJac01 * dv0);
  hkSimdFloat32 angularImp = jf->m_jacAng.m_angular[0].getComponent<3>() * dva;
  const hkSimdFloat32 impSquared = imp0 * imp0 + imp1 * imp1 + angularImp * angularImp;
  const hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
  if (impSquared.isGreater(maxSquared)) {
    if (maxSquared.isEqualZero()) {
      state->frictionFraction = 0;
      return;
    }

    hkSimdFloat32 frictionRadius;
    frictionRadius.load<1>(&jf->m_contactRadius);
    hkSimdFloat32 angVel = frictionRadius * dva;
    hkSimdFloat32 linVelSqr = (dv1 * dv1 + dv0 * dv0) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkSimdFloat32 relLinFrictionImportance;
    relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVel * angVel);
    relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    relLinFrictionImportance.setMax(relLinFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
    const hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
    hkSimdFloat32 linFrictionMultiplier =
        sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
    hkSimdFloat32 relAngFrictionImportance;
    relAngFrictionImportance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
    const hkSimdFloat32 maxAngFriction = relAngFrictionImportance * maxImpulse;
    linFrictionMultiplier.mul(maxImpulse * relLinFrictionImportance);
    hkSimdFloat32 angFrictionImpulse;
    angFrictionImpulse.setAbs(angularImp);
    hkSimdFloat32 angFrictionMultiplier;
    angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
    linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);
    angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);
    imp0.mul(linFrictionMultiplier);
    imp1.mul(linFrictionMultiplier);
    angularImp.mul(angFrictionMultiplier);
    if (step.m_flags.val() & 2) {
      hkSimdFloat32 minMultiplier, maxMultiplier, multiplier;
      minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
      maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
      multiplier.setMin(minMultiplier * hkSimdFloat32::getConstant<HK_QUADREAL_15>(), maxMultiplier);
      multiplier.store<1>(&state->frictionFraction);
    }
  } else {
    state->frictionFraction = 1;
  }

  hkSimdFloat32 contactRadius;
  contactRadius.load<1>(&jf->m_contactRadius);
  angularImp.m_real = _mm_mul_ps(angularImp.m_real, contactRadius.m_real);

  {
    const hkVector4f mass(_mm_load_ps(accum.m_invMassA.m_quad.m128_f32));
    hkVector4f spin;
    spin.setMul(mass, jf->m_jacDir0.m_angular[0]);
    hkVector4f linear;
    linear.setMul(jf->m_jacDir0.m_linear0, mass.getComponent<3>());
    accum.m_linVelA.addMul(linear, imp0);
    accum.m_angVelA.m_quad = _mm_add_ps(accum.m_angVelA.m_quad, _mm_mul_ps(imp0.m_real, spin.m_quad));
  }

  {
    const hkVector4f &mass = accum.m_invMassA;
    hkVector4f spin;
    spin.setMul(mass, jf->m_jacDir1.m_angular[0]);
    hkVector4f linear;
    linear.setMul(jf->m_jacDir1.m_linear0, mass.getComponent<3>());
    accum.m_linVelA.addMul(linear, imp1);
    accum.m_angVelA.m_quad = _mm_add_ps(accum.m_angVelA.m_quad, _mm_mul_ps(imp1.m_real, spin.m_quad));
  }

  const __m128 angular = _mm_mul_ps(jf->m_jacAng.m_angular[0].m_quad, accum.m_invMassA.m_quad);
  accum.m_angVelA.m_quad = _mm_add_ps(accum.m_angVelA.m_quad, _mm_mul_ps(angularImp.m_real, angular));
}
} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_solve3dFrictionOrig_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416ca400  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2212
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContact_1_1_0_1_1 {
// Shared header: kit hkPlanarPrelude.h
// src: PC_PDB_2019 0x1416ca400 (hknp* and StreamContactSolver structs, enums, and inline helpers)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50, hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50); PC_PDB_2019 0x1416d1880 (public advanceAndAccessNext)
namespace hkBlockStreamBase
{
	struct Block;

	class Reader
	{
	protected:
		const void* advanceToNewBlock();

	public:
		__forceinline const void* advanceAndAccessNext(int thisElemSize)
		{
			m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
			if (m_numElementsToReadInThisBlock > 0)
			{
				const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
				m_currentByteLocation = nextLocation;
				return nextLocation;
			}
			else
			{
				const void* data = advanceToNewBlock();
				return data;
			}
		}

		const hkBlockStreamBase::Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};
}

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
template <typename T>
class hkBlockStream
{
public:
	class Reader : public hkBlockStreamBase::Reader
	{
	public:
		template <typename T2>
		__forceinline const T2* advanceAndAccessNext(int thisElemSize)
		{
			return (const T2*)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
		}
	};
};

// src: PC_PDB_2019
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader
{
};

// src: PC_PDB_2019
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpBodyIdBaseDiscriminant {};


// src: PC_PDB_2019
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};

	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};

	struct JacModInertiaFactor
	{
		hkHalf m_inertiaFactorA[4];
		hkHalf m_inertiaFactorB[4];
	};

	struct JacModMfoldData
	{
		unsigned int m_shapeKeyA;
		unsigned int m_shapeKeyB;
		unsigned int m_pad[2];
	};
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpSolverVelocity
{
private:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;

	__forceinline const hkVector4f* vector1() const { return (const hkVector4f*)this + 1; }

public:
	__forceinline const hkVector4f* linearVelocity() const { return (const hkVector4f*)this; }
	__forceinline hkVector4f* linearVelocity() { return (hkVector4f*)this; }

	__forceinline void getAngularVelocity(hkVector4f& angVelOut) const
	{
		angVelOut.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
		angVelOut.zeroComponent<3>();
	}

	__forceinline void getInvInertias(hkVector4f& invInertiasOut) const
	{
		hkHalf8Util::unpackSecond(*vector1(), invInertiasOut);
	}

	__forceinline void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
	{
		hkVector4f angPerm;
		angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
		linearVelocity()->setXYZ_W(linVel, angPerm);
		angPerm.store<2>(&m_angularVelocity[1]);
	}
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getRhsSr, getUserValueSr renames)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PC_PDB_2019 0x1416ca400
namespace StreamContactSolver
{
	enum FrictionType
	{
		JH_NO_FRICTION = 0,
		JH_FRICTION_3D = 3,
		JH_FRICTION_3D_ITER = 4,
		JH_NUM_FRICTION_TYPES = 5
	};

	enum ModifierType
	{
		MODIFIER_NONE = 0x0,
		MODIFIER_MASSCHANGER = 0x1,
		MODIFIER_SURFACEVEL = 0x2,
		MODIFIER_FUNC_BEGIN = 0x4,
		MODIFIER_FUNC_POSTSOLVE = 0x4,
		MODIFIER_FUNC_CLIPPED = 0x8,
		MODIFIER_FUNC_TOI = 0x10,
		MODIFIER_MFOLD_DATA = 0x1c
	};

	enum JacHeaderFlags
	{
		JH_NO_FLAGS = 0x0,
		JH_IS_LINK_FLIPPED = 0x1,
		JH_CONVERGE = 0x2,
		JH_ENABLE_STICKY = 0x4,
		JH_SURFACE_VELOCITY_DIRTY = 0x8
	};

	struct JacAngular
	{
		hkVector4f m_angular[2];

		__forceinline hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
		__forceinline hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
	};

	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	struct PairVelocities
	{
		hkVector4f m_angVelA;
		hkVector4f m_angVelB;
		hkVector4f m_linVelA;
		hkVector4f m_linVelB;
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4f m_invMassA;
		hkVector4f m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdFloat32 m_iterSumImpulses;

		template <bool ONE_BODY>
		__forceinline void read(const hknpStreamContactJacobian* header, hknpSolverVelocity** sv)
		{
			const int flipped = header->m_flags & JH_IS_LINK_FLIPPED;
			m_velA = &sv[flipped][header->m_solverVelIdA];
			m_velA->getAngularVelocity(m_angVelA);
			m_linVelA = *m_velA->linearVelocity();
			m_velA->getInvInertias(m_invMassA);
			if (!ONE_BODY)
			{
				m_velB = &sv[1 - flipped][header->m_solverVelIdB];
				m_velB->getAngularVelocity(m_angVelB);
				m_linVelB = *m_velB->linearVelocity();
				m_velB->getInvInertias(m_invMassB);
			}
			m_iterSumImpulses.setZero();
		}

		template <bool ONE_BODY>
		__forceinline void write()
		{
			m_velA->setVelocity(m_linVelA, m_angVelA);
			if (!ONE_BODY) { m_velB->setVelocity(m_linVelB, m_angVelB); }
		}
	};

	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;

		__forceinline float* normalImpulse(int idx) { return &firstNormalImpulse + idx; }
	};

	struct ConvergeState
	{
		hkSimdFloat32 maxDv;

		__forceinline void reset() { maxDv.setZero(); }
		__forceinline void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
	};

	struct ImpulseClipper
	{
		hkSimdFloat32 maxImpulseThreshold;
		hkSimdFloat32 maxImpulseToAppply;
		float sumUnclipped;
		float sumClipped;
		unsigned int wasClipped;
		bool hasModifier;
		bool enableSticky;

		template <bool CLIP>
		__forceinline void init(const hknpStreamContactJacobian* header)
		{
			if (CLIP)
			{
				hasModifier = (header->m_modTypes & MODIFIER_FUNC_CLIPPED) != 0;
				sumClipped = 0.0f;
				wasClipped = 0;
				sumUnclipped = 0.0f;
				maxImpulseThreshold.load<1, HK_IO_NATIVE_ALIGNED>(&header->m_clipMaxImpulse);
				hkSimdFloat32 fraction;
				fraction.setFromUint8(header->m_clipImpulseFraction);
				fraction.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
				maxImpulseToAppply.setMul(fraction, maxImpulseThreshold);
			}
			enableSticky = (header->m_flags & JH_ENABLE_STICKY) != 0;
		}

		__forceinline void clipBelow(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse) const
		{
			hkSimdFloat32 minImp;
			minImp.setZero();
			if (enableSticky)
			{
				minImp = -impulseApplied;
			}
			impulse.setMax(minImp, impulse);
		}

		__forceinline void clipAbove(hkSimdFloat32& impulse)
		{
			wasClipped |= impulse.isGreater(maxImpulseThreshold);
			hkSimdFloat32 suc; suc.load<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			hkSimdFloat32 sc; sc.load<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
			suc.add(impulse);
			impulse.setSelect(impulse.greater(maxImpulseThreshold), maxImpulseToAppply, impulse);
			sc.add(impulse);
			suc.store<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			sc.store<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
		}

		template <bool CLIP>
		__forceinline void clip(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse)
		{
			clipBelow(impulseApplied, impulse);
			if (CLIP)
			{
				clipAbove(impulse);
			}
		}
	};

	struct Stats
	{
		int iter;
		unsigned int id;
		unsigned int solveJacCallCount;
		unsigned int manifoldCount;
		unsigned int contactPointCount;
		unsigned int contactPairPointCount;
		unsigned int solveSingleNoEarlyOutCount;
		unsigned int contiguousManifoldCount;
		unsigned int staticManifoldCount;
		unsigned int staticContactPointCount;
	};

	template <int I>
	__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

	template <typename T>
	__forceinline T* byteOffset(const void* base, int offset)
	{
		return (T*)((char*)base + offset);
	}

	__forceinline int sizeoOfJacFriction(int frictionType)
	{
		return StreamContactSolver_sizeoOfJacFriction_frictionDataSize[frictionType];
	}

	__forceinline int sizeoOfUpToJacAng(int pointIdx)
	{
		return (int)sizeof(hknpStreamContactJacobian) + pointIdx * (int)sizeof(JacAngular);
	}

	__forceinline int sizeoOfUpToFriction(int numPoints)
	{
		return sizeoOfUpToJacAng(numPoints);
	}

	__forceinline int sizeoOfUpToFriction(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToFriction(jh->m_numPoints);
	}

	__forceinline int sizeoOfJacModData(unsigned char modTypes, int bodyFlags)
	{
		(void)bodyFlags;
		if (!modTypes)
		{
			return 0;
		}
		return (int)(sizeof(hknpStreamContactSolverTypes::JacModHdr)
			+ ((modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0)
			+ ((modTypes & MODIFIER_MASSCHANGER) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0)
			+ ((modTypes & MODIFIER_MFOLD_DATA) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0));
	}

	__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType)
	{
		return sizeoOfUpToFriction(numPoints) + sizeoOfJacFriction(frictionType);
	}

	__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
	}

	__forceinline int sizeOf(int numPoints, unsigned char frictionType, unsigned char modTypes)
	{
		return sizeoOfUpToModHdr(numPoints, frictionType) + sizeoOfJacModData(modTypes, 0);
	}

	__forceinline int sizeOf(const hknpStreamContactJacobian* jh)
	{
		return sizeOf(jh->m_numPoints, jh->m_frictionType, jh->m_modTypes);
	}

	__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
	}

	__forceinline int sizeoOfUpToInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return sizeoOfUpToSurfaceVel(hdr) + (int)((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0);
	}

	__forceinline hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
	}

	__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + sizeoOfUpToSurfaceVel(hdr));
	}

	__forceinline hknpStreamContactSolverTypes::JacModInertiaFactor* getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModInertiaFactor>(hdr, sizeoOfUpToInertiaFactor(hdr));
	}

	template <bool ONE_BODY>
	__forceinline void modify(const hknpStreamContactJacobian* header, VelocityAccumulator* accum)
	{
		if (header->m_modTypes & MODIFIER_MASSCHANGER)
		{
			const hknpStreamContactSolverTypes::JacModHdr* jmh = getJacModHdr(header);
			const hknpStreamContactSolverTypes::JacModInertiaFactor* jmif = getJacModInertiaFactor(jmh);
			hkVector4f inertiaFactorA;
			inertiaFactorA.load<4>(jmif->m_inertiaFactorA);
			accum->m_invMassA.mul(inertiaFactorA);
			if (!ONE_BODY)
			{
				inertiaFactorA.load<4>(jmif->m_inertiaFactorB);
				accum->m_invMassB.mul(inertiaFactorA);
			}
		}
	}

	template <bool CONVERGE>
	struct NormalProjection
	{
		template <bool ONE_BODY>
		static __forceinline hkSimdFloat32 evaluate(
			const hkVector4f& normal,
			const JacAngular* aj,
			const hkVector4f& linVelA,
			const hkVector4f& angVelA,
			const hkVector4f& linVelB,
			const hkVector4f& angVelB)
		{
			// Q14: convergence projects the relative velocity and reduces the sum in the angular term.
			hkVector4f c;
			if (ONE_BODY)
			{
				c = linVelA;
			}
			else
			{
				c.setSub(linVelA, linVelB);
			}
			c.m_quad = _mm_mul_ps(c.m_quad, normal.m_quad);
			hkVector4f a; a.setMul(aj->m_angular[0], angVelA);
			if (!ONE_BODY)
			{
				hkVector4f b; b.setMul(aj->m_angular[1], angVelB);
				a.add(b);
			}
			a.add(c);
			return a.horizontalAdd<3>();
		}
	};

	template <>
	struct NormalProjection<false>
	{
		template <bool ONE_BODY>
		static __forceinline hkSimdFloat32 evaluate(
			const hkVector4f& normal,
			const JacAngular* aj,
			const hkVector4f& linVelA,
			const hkVector4f& angVelA,
			const hkVector4f& linVelB,
			const hkVector4f& angVelB)
		{
			// Q14: the initial pass reads the aligned linear product into the sum before reduction.
			hkVector4f c;
			if (ONE_BODY)
			{
				c = linVelA;
			}
			else
			{
				c.setSub(linVelA, linVelB);
			}
			c.mul(normal);
			hkVector4f a; a.setMul(aj->m_angular[0], angVelA);
			if (!ONE_BODY)
			{
				hkVector4f b; b.setMul(aj->m_angular[1], angVelB);
				a.add(b);
			}
			c.m_quad = _mm_add_ps(a.m_quad, _mm_load_ps(c.m_quad.m128_f32));
			return c.horizontalAdd<3>();
		}
	};

	template <bool ONE_BODY, bool CONVERGE>
	__forceinline hkSimdFloat32 calcNormalVelDiff(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		VelocityAccumulator& accum)
	{
		hkSimdFloat32 vel = NormalProjection<CONVERGE>::template evaluate<ONE_BODY>(header->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
		return aj->getRhs() - vel;
	}

	template <bool CLIP>
	__forceinline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* impulseAppliedPtr)
	{
		hkSimdFloat32 prevImpulse;
		prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(impulseAppliedPtr);
		clipper.clip<CLIP>(prevImpulse, impulse);
		hkSimdFloat32 impulseApplied = prevImpulse + impulse;
		impulseApplied.store<1>(impulseAppliedPtr);
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulseBroadscast(
		const hkSimdFloat32& impulse,
		const hkVector4f& normal,
		const hkVector4f& angularA,
		const hkVector4f& angularB,
		VelocityAccumulator& accum)
	{
		// Q14: update body A before the optional body B and sum the impulse last.
		hkVector4f impA; impA.setMul(impulse, accum.m_invMassA);
		hkVector4f linA; linA.setBroadcast<3>(impA);
		accum.m_linVelA.addMul(normal, linA);
		accum.m_angVelA.addMul(angularA, impA);
		if (!ONE_BODY)
		{
			hkVector4f impB; impB.setMul(impulse, accum.m_invMassB);
			hkVector4f linB; linB.setBroadcast<3>(impB);
			accum.m_linVelB.subMul(normal, linB);
			accum.m_angVelB.addMul(angularB, impB);
		}
		accum.m_iterSumImpulses.add(impulse);
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv = calcNormalVelDiff<ONE_BODY, CONVERGE>(header, aj, accum);
		if (CONVERGE)
		{
			converge.update(dv);
		}
		// Q14: keep the clipping and impulse store together in each path.
		if (!D)
		{
			hkSimdFloat32 impulse = dv * aj->getEffMass();
			hkSimdFloat32 prevImpulse; prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi));
			clipper.clip<CLIP>(prevImpulse, impulse);
			hkSimdFloat32 impulseApplied = prevImpulse + impulse;
			impulseApplied.store<1>(state->normalImpulse(pi));
			applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
			return;
		}
		hkSimdFloat32 checkdv; checkdv.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi));
		checkdv.setMax(checkdv, dv);
		if (checkdv.isLessEqualZero())
		{
			return;
		}
		hkSimdFloat32 impulse = dv * aj->getEffMass();
		hkSimdFloat32 prevImpulse; prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi));
		clipper.clip<CLIP>(prevImpulse, impulse);
		hkSimdFloat32 impulseApplied = prevImpulse + impulse;
		impulseApplied.store<1>(state->normalImpulse(pi));
		applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
	}

	template <bool ONE_BODY, bool A, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; ++pi, ++aj)
		{
			solveNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj, pi, accum, clipper, state, converge, stats);
		}
	}


	// src: PC_PDB_2019 0x1416cf310, 0x1416cefb0, 0x1416cfb80
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcPairDependency(
		const hkVector4f& angA0,
		const hkVector4f& angA1,
		const hkVector4f& invMassA,
		const hkVector4f& angB0,
		const hkVector4f& angB1,
		const hkVector4f& invMassB)
	{
		hkVector4f va; va.setMul(angA0, angA1);
		va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		hkSimdFloat32 dep = va.dot<4>(invMassA);
		if (!ONE_BODY)
		{
			va.setMul(angB0, angB1);
			va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			dep.add(va.dot<4>(invMassB));
		}
		return dep;
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj0,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv0 = calcNormalVelDiff<ONE_BODY, CONVERGE>(header, &aj0[0], accum);
		if (CONVERGE) { converge.update(dv0); }
		hkSimdFloat32 dv1 = calcNormalVelDiff<ONE_BODY, CONVERGE>(header, &aj0[1], accum);
		if (CONVERGE) { converge.update(dv1); }
		hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse0, state->normalImpulse(pi));
		applyImpulseBroadscast<ONE_BODY>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);
		dv1.subMul(calcPairDependency<ONE_BODY>(aj0[0].m_angular[0], aj0[1].m_angular[0], accum.m_invMassA, aj0[0].m_angular[1], aj0[1].m_angular[1], accum.m_invMassB), impulse0);
		hkSimdFloat32 checkdv1; checkdv1.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi + 1));
		checkdv1.setMax(checkdv1, dv1);
		if (checkdv1.isLessEqualZero()) { return; }
		hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse1, state->normalImpulse(pi + 1));
		applyImpulseBroadscast<ONE_BODY>(impulse1, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj0 = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
		{
			solvePairNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveContactNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		if (USE_PAIR)
		{
			solvePairNormals<ONE_BODY, D, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
		}
		else
		{
			solveNormals<ONE_BODY, A, D, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP>
	__forceinline void solveContactNormalsConverge(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		converge.reset();
		int z = 0;
		do
		{
			solveContactNormals<A, ONE_BODY, USE_PAIR, D, CLIP, true>(reader, header, accum, clipper, state, converge, stats);
			++z;
		} while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f& linear,
		const hkVector4f* angular,
		hkVector4f& linVelA,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& linVelB,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f linfA; linfA.setMul(linear, invMassA.getComponent<3>());
		hkVector4f linfB;
		if (!ONE_BODY) { linfB.setMul(linear, invMassB.getComponent<3>()); }
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB.setMul(angular[1], invMassB); }
		// Q14: read the aligned linear factor when applying the impulse. The angular factor stays in vector form.
		linVelA.m_quad = _mm_add_ps(linVelA.m_quad, _mm_mul_ps(_mm_load_ps(linfA.m_quad.m128_f32), impulse.m_real));
		if (!ONE_BODY) { linVelB.subMul(linfB, impulse); }
		angVelA.m_quad = _mm_add_ps(angVelA.m_quad, _mm_mul_ps(angfA.m_quad, impulse.m_real));
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline void applyAngularImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f* angular,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f angfA = angular[0]; angfA.mul(invMassA);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB = angular[1]; angfB.mul(invMassB); }
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getLinProjVel(
		const hknpSolverStep& step,
		const hkp1Lin2AngJacobian& jac,
		const hkVector4f& velAminusB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		// Q14: keep the angular product before the linear friction term.
		hkVector4f a;
		a.m_quad = _mm_mul_ps(angVelA.m_quad, jac.m_angular[0].m_quad);
		hkVector4f b;
		if (!ONE_BODY) { b.setMul(angVelB, jac.m_angular[1]); }
		hkVector4f c; c.setMul(velAminusB, jac.m_linear0);
		if (!ONE_BODY) { a.add(b); }
		a.add(c);
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getAngProjVel(
		const hknpSolverStep& step,
		const hkp2AngJacobian& jac,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			a.add(b);
		}
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline void calc3dFrictionVelDiffs(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		hkSimdFloat32& dv0,
		hkSimdFloat32& dv1,
		hkSimdFloat32& dva)
	{
		hkVector4f velAminusB;
		if (ONE_BODY) { velAminusB = accum.m_linVelA; }
		else { velAminusB.setSub(accum.m_linVelA, accum.m_linVelB); }
		if (jh->m_modTypes & MODIFIER_SURFACEVEL)
		{
			const hknpStreamContactSolverTypes::JacModSurfaceVel* sv = getJacModSurfaceVel(getJacModHdr(jh));
			hkSimdFloat32 rhs0; rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), el0(sv->m_deltaRhs), step.m_intregratePositionFactor);
			hkSimdFloat32 rhs1; rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), el1(sv->m_deltaRhs), step.m_intregratePositionFactor);
			hkSimdFloat32 rhsa; rhsa.setAddMul(jf->m_jacAng.getRhsSr(), el2(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, rhsa);
		}
		else
		{
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir0.getRhsSr());
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir1.getRhsSr());
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
		}
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFrictionOrig(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		const hkSimdFloat32& maxImpulse,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 dv0, dv1, dva;
		calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

		hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

		hkSimdFloat32 invJac01; invJac01.load<1>(&jf->m_invJac01);
		hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
		hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

		hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
		hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
		hkSimdFloat32 impSquared = sumSqrLinFrictionImpulses + angularImp * angularImp;

		if (impSquared.isGreater(maxSquared))
		{
			if (maxSquared.isEqualZero())
			{
				state->frictionFraction = 0.0f;
				return;
			}

			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jf->m_contactRadius);
			hkSimdFloat32 angVel = dva * frictionRadius;
			hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
			hkSimdFloat32 angVelSqr = angVel * angVel;
			linVelSqr.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

			hkSimdFloat32 relLinFrictionImportance;
			relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
			relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();

			hkSimdFloat32 relAngFrictionImportance = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
			relAngFrictionImportance.setMax(relAngFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 maxLinFriction; maxLinFriction.setMul(relLinFrictionImportance, maxImpulse);
			hkSimdFloat32 maxAngFriction; maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

			hkSimdFloat32 linFrictionMultiplier; linFrictionMultiplier.setMul(maxLinFriction, invLen);
			linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

			hkSimdFloat32 angFrictionImpulse; angFrictionImpulse.setAbs(angularImp);
			hkSimdFloat32 angFrictionMultiplier;
			angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
			angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

			imp0 = imp0 * linFrictionMultiplier;
			imp1 = imp1 * linFrictionMultiplier;
			angularImp = angularImp * angFrictionMultiplier;

			if (step.isLastIteration())
			{
				hkSimdFloat32 minMultiplier; minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
				minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
				hkSimdFloat32 maxMultiplier; maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
				hkSimdFloat32 multiplier; multiplier.setMin(minMultiplier, maxMultiplier);
				multiplier.store<1>(&state->frictionFraction);
			}
		}
		else
		{
			state->frictionFraction = 1.0f;
		}

		hkSimdFloat32 contactRadius; contactRadius.load<1>(&jf->m_contactRadius);
		applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		angularImp.mul(contactRadius);
		applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular, accum.m_angVelA, accum.m_invMassA, accum.m_angVelB, accum.m_invMassB);
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFriction(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 maxImpulse;
		if (jh->m_frictionType == JH_FRICTION_3D_ITER)
		{
			hkSimdFloat32 iterFrict; iterFrict.load<1>(&jf->m_iterativeFriction);
			maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
		}
		else
		{
			maxImpulse.load<1>(&jf->m_maxImpulse);
		}
		solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
	}

	// src: PC_PDB_2019 0x1416ca400
	template <int A, int ONE_BODY, int C, int D, int CLIP>
	void solveContact(
		const hknpSolverStep& step,
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		hknpSolverVelocity** const sv,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		Stats& stats)
	{
		(void)stats;
		clipper.init<(CLIP != 0)>(header);
		VelocityAccumulator accum;
		accum.read<(ONE_BODY != 0)>(header, sv);
		modify<(ONE_BODY != 0)>(header, &accum);
		ConvergeState converge;
		solveContactNormals<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0), false>(reader, header, accum, clipper, state, converge, stats);
		if (header->m_frictionType != JH_NO_FRICTION)
		{
			const Jac3dFriction* friction = byteOffset<const Jac3dFriction>(header, sizeoOfUpToFriction(header));
			solve3dFriction<(ONE_BODY != 0)>(step, header, friction, accum, state);
		}
		if (header->m_flags & JH_CONVERGE)
		{
			solveContactNormalsConverge<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0)>(reader, header, accum, clipper, state, converge, stats);
		}
		accum.write<(ONE_BODY != 0)>();
		reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeOf(header));
	}
	template void solveContact<1, 1, 0, 1, 1>(const hknpSolverStep&, hknpCsUint8Reader&, const hknpStreamContactJacobian*, hknpSolverVelocity** const, ImpulseClipper&, SolveStateHdr*, Stats&);
}
}   // namespace ns_StreamContactSolver_solveContact_1_1_0_1_1
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cb420  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2212
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContact_1_0_0_1_1 {
// Shared header: kit hkPlanarPrelude.h
// src: PC_PDB_2019 0x1416ca400 (hknp* and StreamContactSolver structs, enums, and inline helpers)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50, hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50); PC_PDB_2019 0x1416d1880 (public advanceAndAccessNext)
namespace hkBlockStreamBase
{
	struct Block;

	class Reader
	{
	protected:
		const void* advanceToNewBlock();

	public:
		__forceinline const void* advanceAndAccessNext(int thisElemSize)
		{
			m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
			if (m_numElementsToReadInThisBlock > 0)
			{
				const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
				m_currentByteLocation = nextLocation;
				return nextLocation;
			}
			else
			{
				const void* data = advanceToNewBlock();
				return data;
			}
		}

		const hkBlockStreamBase::Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};
}

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
template <typename T>
class hkBlockStream
{
public:
	class Reader : public hkBlockStreamBase::Reader
	{
	public:
		template <typename T2>
		__forceinline const T2* advanceAndAccessNext(int thisElemSize)
		{
			return (const T2*)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
		}
	};
};

// src: PC_PDB_2019
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader
{
};

// src: PC_PDB_2019
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpManifoldCollisionCache;

// src: PC_PDB_2019
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};

	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};

	struct JacModInertiaFactor
	{
		hkHalf m_inertiaFactorA[4];
		hkHalf m_inertiaFactorB[4];
	};

	struct JacModMfoldData
	{
		unsigned int m_shapeKeyA;
		unsigned int m_shapeKeyB;
		unsigned int m_pad[2];
	};
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpSolverVelocity
{
private:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;

	__forceinline const hkVector4f* vector1() const { return (const hkVector4f*)this + 1; }

public:
	__forceinline const hkVector4f* linearVelocity() const { return (const hkVector4f*)this; }
	__forceinline hkVector4f* linearVelocity() { return (hkVector4f*)this; }

	__forceinline void getAngularVelocity(hkVector4f& angVelOut) const
	{
		angVelOut.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
		angVelOut.zeroComponent<3>();
	}

	__forceinline void getInvInertias(hkVector4f& invInertiasOut) const
	{
		hkHalf8Util::unpackSecond(*vector1(), invInertiasOut);
	}

	__forceinline void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
	{
		hkVector4f angPerm;
		angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
		linearVelocity()->setXYZ_W(linVel, angPerm);
		angPerm.store<2>(&m_angularVelocity[1]);
	}
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getRhsSr, getUserValueSr renames)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PC_PDB_2019 0x1416ca400
namespace StreamContactSolver
{
	enum FrictionType
	{
		JH_NO_FRICTION = 0,
		JH_FRICTION_3D = 3,
		JH_FRICTION_3D_ITER = 4,
		JH_NUM_FRICTION_TYPES = 5
	};

	enum ModifierType
	{
		MODIFIER_NONE = 0x0,
		MODIFIER_MASSCHANGER = 0x1,
		MODIFIER_SURFACEVEL = 0x2,
		MODIFIER_FUNC_BEGIN = 0x4,
		MODIFIER_FUNC_POSTSOLVE = 0x4,
		MODIFIER_FUNC_CLIPPED = 0x8,
		MODIFIER_FUNC_TOI = 0x10,
		MODIFIER_MFOLD_DATA = 0x1c
	};

	enum JacHeaderFlags
	{
		JH_NO_FLAGS = 0x0,
		JH_IS_LINK_FLIPPED = 0x1,
		JH_CONVERGE = 0x2,
		JH_ENABLE_STICKY = 0x4,
		JH_SURFACE_VELOCITY_DIRTY = 0x8
	};

	struct JacAngular
	{
		hkVector4f m_angular[2];

		__forceinline hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
		__forceinline hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
	};

	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	struct PairVelocities
	{
		hkVector4f m_angVelA;
		hkVector4f m_angVelB;
		hkVector4f m_linVelA;
		hkVector4f m_linVelB;
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4f m_invMassA;
		hkVector4f m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdFloat32 m_iterSumImpulses;

		template <bool ONE_BODY>
		__forceinline void read(const hknpStreamContactJacobian* header, hknpSolverVelocity** sv)
		{
			const int flipped = header->m_flags & JH_IS_LINK_FLIPPED;
			m_velA = &sv[flipped][header->m_solverVelIdA];
			m_velA->getAngularVelocity(m_angVelA);
			m_linVelA = *m_velA->linearVelocity();
			m_velA->getInvInertias(m_invMassA);
			if (!ONE_BODY)
			{
				m_velB = &sv[1 - flipped][header->m_solverVelIdB];
				m_velB->getAngularVelocity(m_angVelB);
				m_linVelB = *m_velB->linearVelocity();
				m_velB->getInvInertias(m_invMassB);
			}
			m_iterSumImpulses.setZero();
		}

		template <bool ONE_BODY>
		__forceinline void write(hknpSolverVelocity* velA, hknpSolverVelocity* velB)
		{
			velA->setVelocity(m_linVelA, m_angVelA);
			if (!ONE_BODY)
			{
				velB->setVelocity(m_linVelB, m_angVelB);
			}
		}

		template <bool ONE_BODY>
		__forceinline void write()
		{
			write<ONE_BODY>(m_velA, m_velB);
		}
	};

	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;

		__forceinline float* normalImpulse(int idx) { return &firstNormalImpulse + idx; }
	};

	struct ConvergeState
	{
		hkSimdFloat32 maxDv;

		__forceinline void reset() { maxDv.setZero(); }
		__forceinline void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
	};

	struct ImpulseClipper
	{
		hkSimdFloat32 maxImpulseThreshold;
		hkSimdFloat32 maxImpulseToAppply;
		float sumUnclipped;
		float sumClipped;
		unsigned int wasClipped;
		bool hasModifier;
		bool enableSticky;

		template <bool CLIP>
		__forceinline void init(const hknpStreamContactJacobian* header)
		{
			if (CLIP)
			{
				hasModifier = (header->m_modTypes & MODIFIER_FUNC_CLIPPED) != 0;
				sumClipped = 0.0f;
				wasClipped = 0;
				sumUnclipped = 0.0f;
				maxImpulseThreshold.load<1, HK_IO_NATIVE_ALIGNED>(&header->m_clipMaxImpulse);
				hkSimdFloat32 fraction;
				fraction.setFromUint8(header->m_clipImpulseFraction);
				fraction.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
				maxImpulseToAppply.setMul(fraction, maxImpulseThreshold);
			}
			enableSticky = (header->m_flags & JH_ENABLE_STICKY) != 0;
		}

		__forceinline void clipBelow(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse) const
		{
			hkSimdFloat32 minImp;
			minImp.setZero();
			if (enableSticky)
			{
				minImp = -impulseApplied;
			}
			impulse.setMax(minImp, impulse);
		}

		__forceinline void clipAbove(hkSimdFloat32& impulse)
		{
			wasClipped |= impulse.isGreater(maxImpulseThreshold);
			hkSimdFloat32 suc; suc.load<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			hkSimdFloat32 sc; sc.load<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
			suc.add(impulse);
			impulse.setSelect(impulse.greater(maxImpulseThreshold), maxImpulseToAppply, impulse);
			sc.add(impulse);
			suc.store<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			sc.store<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
		}

		template <bool CLIP>
		__forceinline void clip(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse)
		{
			clipBelow(impulseApplied, impulse);
			if (CLIP)
			{
				clipAbove(impulse);
			}
		}
	};

	struct Stats
	{
		int iter;
		unsigned int id;
		unsigned int solveJacCallCount;
		unsigned int manifoldCount;
		unsigned int contactPointCount;
		unsigned int contactPairPointCount;
		unsigned int solveSingleNoEarlyOutCount;
		unsigned int contiguousManifoldCount;
		unsigned int staticManifoldCount;
		unsigned int staticContactPointCount;
	};

	template <int I>
	__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

	template <typename T>
	__forceinline T* byteOffset(const void* base, int offset)
	{
		return (T*)((char*)base + offset);
	}

	__forceinline int sizeoOfJacFriction(int frictionType)
	{
		return StreamContactSolver_sizeoOfJacFriction_frictionDataSize[frictionType];
	}

	__forceinline int sizeoOfUpToJacAng(int pointIdx)
	{
		return (int)sizeof(hknpStreamContactJacobian) + pointIdx * (int)sizeof(JacAngular);
	}

	__forceinline int sizeoOfUpToFriction(int numPoints)
	{
		return sizeoOfUpToJacAng(numPoints);
	}

	__forceinline int sizeoOfUpToFriction(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToFriction(jh->m_numPoints);
	}

	__forceinline int sizeoOfJacModData(unsigned char modTypes, int bodyFlags)
	{
		(void)bodyFlags;
		if (!modTypes)
		{
			return 0;
		}
		return (int)(sizeof(hknpStreamContactSolverTypes::JacModHdr)
			+ ((modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0)
			+ ((modTypes & MODIFIER_MASSCHANGER) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0)
			+ ((modTypes & MODIFIER_MFOLD_DATA) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0));
	}

	__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType)
	{
		return sizeoOfUpToFriction(numPoints) + sizeoOfJacFriction(frictionType);
	}

	__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
	}

	__forceinline int sizeOf(int numPoints, unsigned char frictionType, unsigned char modTypes)
	{
		return sizeoOfUpToModHdr(numPoints, frictionType) + sizeoOfJacModData(modTypes, 0);
	}

	__forceinline int sizeOf(const hknpStreamContactJacobian* jh)
	{
		return sizeOf(jh->m_numPoints, jh->m_frictionType, jh->m_modTypes);
	}

	__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
	}

	__forceinline int sizeoOfUpToInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return sizeoOfUpToSurfaceVel(hdr) + (int)((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0);
	}

	__forceinline hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
	}

	__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + sizeoOfUpToSurfaceVel(hdr));
	}

	__forceinline hknpStreamContactSolverTypes::JacModInertiaFactor* getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModInertiaFactor>(hdr, sizeoOfUpToInertiaFactor(hdr));
	}

	template <bool ONE_BODY>
	__forceinline void modify(const hknpStreamContactJacobian* header, VelocityAccumulator* accum)
	{
		if (header->m_modTypes & MODIFIER_MASSCHANGER)
		{
			const hknpStreamContactSolverTypes::JacModHdr* jmh = getJacModHdr(header);
			const hknpStreamContactSolverTypes::JacModInertiaFactor* jmif = getJacModInertiaFactor(jmh);
			hkVector4f inertiaFactorA;
			inertiaFactorA.load<4>(jmif->m_inertiaFactorA);
			accum->m_invMassA.mul(inertiaFactorA);
			if (!ONE_BODY)
			{
				inertiaFactorA.load<4>(jmif->m_inertiaFactorB);
				accum->m_invMassB.mul(inertiaFactorA);
			}
		}
	}

	// Q14: the normal and the four velocities are taken by value (copies); taken by const reference the whole
	// function gets other saved-register seats and the converge loop keeps the normal in a register.
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiff(
		const hkVector4f& normal,
		const JacAngular* aj,
		const hkVector4f& linVelA,
		hkVector4f angVelA,
		const hkVector4f& linVelB,
		hkVector4f angVelB)
	{
		hkVector4f c;
		if (ONE_BODY)
		{
			c = linVelA;
		}
		else
		{
			c.setSub(linVelA, linVelB);
		}
		c.mul(normal);
		hkVector4f b; b.setMul(aj->m_angular[1], angVelB);
		hkVector4f a; a.setMul(aj->m_angular[0], angVelA);
		a.setAdd(a, b);
		a.add(c);
		return a.horizontalAdd<3>();
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiff(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		VelocityAccumulator& accum)
	{
		hkSimdFloat32 vel = calcNormalVelDiff<ONE_BODY>(header->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
		return aj->getRhs() - vel;
	}

	template <bool CLIP>
	__forceinline void clipAndStoreImpulseImpl0(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* impulseAppliedPtr)
	{
		hkSimdFloat32 prevImpulse;
		prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(impulseAppliedPtr);
		clipper.clip<CLIP>(prevImpulse, impulse);
		hkSimdFloat32 impulseApplied = prevImpulse; impulseApplied.add(impulse);
		impulseApplied.store<1>(impulseAppliedPtr);
	}

	template <bool CLIP>
	__forceinline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* impulseAppliedPtr)
	{
		clipAndStoreImpulseImpl0<CLIP>(clipper, impulse, impulseAppliedPtr);
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulseBroadscast(
		const hkSimdFloat32& impulse,
		const hkVector4f& normal,
		const hkVector4f& angularA,
		const hkVector4f& angularB,
		VelocityAccumulator& accum)
	{
		hkVector4f impA = accum.m_invMassA; impA.mul(impulse);
		hkVector4f impB;
		if (!ONE_BODY)
		{
			impB = accum.m_invMassB; impB.mul(impulse);
		}
		accum.m_linVelA.addMul(impA.getW(), normal);
		if (!ONE_BODY)
		{
			accum.m_linVelB.subMul(impB.getW(), normal);
		}
		impA.mul(angularA); accum.m_angVelA.add(impA);
		if (!ONE_BODY)
		{
			impB.mul(angularB); accum.m_angVelB.add(impB);
		}
		accum.m_iterSumImpulses.add(impulse);
	}

	// Q14: same maths as calcNormalVelDiff, different by-value parameters; see PassHelpers.
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiffConverge(
		hkVector4f normal,
		const JacAngular* aj,
		hkVector4f linVelA,
		const hkVector4f& angVelA,
		const hkVector4f& linVelB,
		hkVector4f angVelB)
	{
		hkVector4f c;
		if (ONE_BODY)
		{
			c = linVelA;
		}
		else
		{
			c.setSub(linVelA, linVelB);
		}
		c.mul(normal);
		hkVector4f a; a.setMul(aj->m_angular[0], angVelA);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(aj->m_angular[1], angVelB);
			a.add(b);
		}
		a.add(c);
		return a.horizontalAdd<3>();
	}
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiffConverge(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		VelocityAccumulator& accum)
	{
		hkSimdFloat32 vel = calcNormalVelDiffConverge<ONE_BODY>(header->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
		return aj->getRhs() - vel;
	}

	// Q14: PassHelpers only selects between two forms of the same helper (calcNormalVelDiff and its Converge twin, same maths).
	// The original most likely has one shared helper; with one form for both passes, operand order differs in one of the loops.
	template <bool CONVERGE>
	struct PassHelpers;

	template <>
	struct PassHelpers<false>
	{
		template <bool ONE_BODY>
		static __forceinline hkSimdFloat32 velDiff(const hknpStreamContactJacobian* header, const JacAngular* aj, VelocityAccumulator& accum)
		{
			return calcNormalVelDiff<ONE_BODY>(header, aj, accum);
		}

		template <bool ONE_BODY>
		static __forceinline void apply(const hkSimdFloat32& impulse, const hknpStreamContactJacobian* header, const JacAngular* aj, VelocityAccumulator& accum)
		{
			applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
		}
	};

	template <>
	struct PassHelpers<true>
	{
		template <bool ONE_BODY>
		static __forceinline hkSimdFloat32 velDiff(const hknpStreamContactJacobian* header, const JacAngular* aj, VelocityAccumulator& accum)
		{
			return calcNormalVelDiffConverge<ONE_BODY>(header, aj, accum);
		}

		template <bool ONE_BODY>
		static __forceinline void apply(const hkSimdFloat32& impulse, const hknpStreamContactJacobian* header, const JacAngular* aj, VelocityAccumulator& accum)
		{
			applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
		}
	};

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv = PassHelpers<CONVERGE>::template velDiff<ONE_BODY>(header, aj, accum);
		if (CONVERGE)
		{
			converge.update(dv);
		}
		if (!D)
		{
			hkSimdFloat32 impulse = dv * aj->getEffMass();
			clipAndStoreImpulse<CLIP>(clipper, impulse, state->normalImpulse(pi));
			applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
			return;
		}
		hkSimdFloat32 checkdv; checkdv.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi)); checkdv.setMax(checkdv, dv);
		if (!checkdv.isLessEqualZero())
		{
		hkSimdFloat32 impulse = dv * aj->getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse, state->normalImpulse(pi));
		applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
		}
	}

	template <bool ONE_BODY, bool A, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; ++pi)
		{
			solveNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj++, pi, accum, clipper, state, converge, stats);
		}
	}


	// src: PC_PDB_2019 0x1416cf310, 0x1416cefb0, 0x1416cfb80
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcPairDependency(
		const hkVector4f& angA0,
		const hkVector4f& angA1,
		const hkVector4f& invMassA,
		const hkVector4f& angB0,
		const hkVector4f& angB1,
		const hkVector4f& invMassB)
	{
		hkVector4f va; va.setMul(angA0, angA1);
		va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		hkSimdFloat32 dep = va.dot<4>(invMassA);
		if (!ONE_BODY)
		{
			va.setMul(angB0, angB1);
			va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			dep.add(va.dot<4>(invMassB));
		}
		return dep;
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj0,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv0 = calcNormalVelDiff<ONE_BODY>(header, &aj0[0], accum);
		if (CONVERGE) { converge.update(dv0); }
		hkSimdFloat32 dv1 = calcNormalVelDiff<ONE_BODY>(header, &aj0[1], accum);
		if (CONVERGE) { converge.update(dv1); }
		hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse0, state->normalImpulse(pi));
		applyImpulseBroadscast<ONE_BODY>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);
		dv1.subMul(calcPairDependency<ONE_BODY>(aj0[0].m_angular[0], aj0[1].m_angular[0], accum.m_invMassA, aj0[0].m_angular[1], aj0[1].m_angular[1], accum.m_invMassB), impulse0);
		hkSimdFloat32 checkdv1; checkdv1.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi + 1));
		checkdv1.setMax(checkdv1, dv1);
		if (checkdv1.isLessEqualZero()) { return; }
		hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse1, state->normalImpulse(pi + 1));
		applyImpulseBroadscast<ONE_BODY>(impulse1, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj0 = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
		{
			solvePairNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveContactNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		if (USE_PAIR)
		{
			solvePairNormals<ONE_BODY, D, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
		}
		else
		{
		const JacAngular* aj = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; ++pi)
		{
			solveNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj++, pi, accum, clipper, state, converge, stats);
		}
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP>
	__forceinline void solveContactNormalsConverge(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		converge.reset();
		int z = 0;
		do
		{
			solveContactNormals<A, ONE_BODY, USE_PAIR, D, CLIP, true>(reader, header, accum, clipper, state, converge, stats);
			++z;
		} while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulse(
		hkSimdFloat32 impulse,
		const hkVector4f& linear,
		const hkVector4f* angular,
		hkVector4f& linVelA,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& linVelB,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f linfA; linfA.setMul(invMassA.getComponent<3>(), linear);
		hkVector4f linfB;
		if (!ONE_BODY) { linfB.setMul(invMassB.getComponent<3>(), linear); }
		hkVector4f angfA; angfA.setMul(invMassA, angular[0]);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB.setMul(invMassB, angular[1]); }
		linVelA.addMul(linfA, impulse);
		if (!ONE_BODY) { linVelB.subMul(linfB, impulse); }
		angVelA.addMul(impulse, angfA);
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline void applyAngularImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f& angularA,
		hkVector4f angularB,
		VelocityAccumulator& accum)
	{
		hkVector4f angfA; angfA = accum.m_invMassA; angfA.mul(angularA);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB = accum.m_invMassB; angfB.mul(angularB); }
		accum.m_angVelA.addMul(angfA, impulse);
		if (!ONE_BODY) { accum.m_angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getLinProjVel(
		const hkp1Lin2AngJacobian& jac,
		hkVector4f velAminusB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		hkVector4f c; c.setMul(jac.m_linear0, velAminusB);
		hkVector4f b;
		if (!ONE_BODY) { b.setMul(jac.m_angular[1], angVelB); }
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		if (!ONE_BODY) { b.add(a); }
		else { b = a; }
		b.add(c);
		hkSimdFloat32 vel = rhs - b.horizontalAdd<3>();
		return vel;
	}

	// Q14: angVelB taken by value, angVelA by const reference (decides which product the friction code copies).
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getAngProjVel(
		const hknpSolverStep& step,
		const hkVector4f& angularA,
		hkVector4f angularB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(angVelA, angularA);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(angVelB, angularB);
			a.add(b);
		}
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline void calc3dFrictionVelDiffs(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		hkSimdFloat32& dv0,
		hkSimdFloat32& dv1,
		hkSimdFloat32& dva)
	{
		hkVector4f velAminusB;
		if (ONE_BODY) { velAminusB = accum.m_linVelA; }
		else { velAminusB.setSub(accum.m_linVelA, accum.m_linVelB); }
		if (jh->m_modTypes & MODIFIER_SURFACEVEL)
		{
			const hknpStreamContactSolverTypes::JacModSurfaceVel* sv = (getJacModSurfaceVel)(getJacModHdr(jh));
			// Q14: each rhs is formed right before its own projected velocity, so m_deltaRhs is re-read after each store.
			hkSimdFloat32 rhs0; rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), el0(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			hkSimdFloat32 rhs1; rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), el1(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			hkSimdFloat32 rhsa; rhsa.setAddMul(jf->m_jacAng.getRhsSr(), el2(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng.m_angular[0], jf->m_jacAng.m_angular[1], accum.m_angVelA, accum.m_angVelB, rhsa);
		}
		else
		{
			hkSimdFloat32 rhs0 = jf->m_jacDir0.getRhsSr();
			hkSimdFloat32 rhs1 = jf->m_jacDir1.getRhsSr();
			dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng.m_angular[0], jf->m_jacAng.m_angular[1], accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
		}
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFrictionOrig(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		const hkSimdFloat32& maxImpulse,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 dv0, dv1, dva;
		calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

		hkSimdFloat32 invJac01; invJac01.load<1>(&jf->m_invJac01);
		hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

		hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
		hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

		hkSimdFloat32 maxSquared; maxSquared.setMul(maxImpulse, maxImpulse);
		hkSimdFloat32 sumSqrLinFrictionImpulses; sumSqrLinFrictionImpulses.setMul(imp0, imp0); sumSqrLinFrictionImpulses.addMul(imp1, imp1);
		hkSimdFloat32 impSquared = sumSqrLinFrictionImpulses; impSquared.addMul(angularImp, angularImp);

		if (impSquared.isGreater(maxSquared))
		{
			if (maxSquared.isEqualZero())
			{
				state->frictionFraction = 0.0f;
				return;
			}

			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jf->m_contactRadius);
			hkSimdFloat32 angVel = dva * frictionRadius;
			hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
			hkSimdFloat32 angVelSqr = angVel * angVel;
			linVelSqr.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

			hkSimdFloat32 relLinFrictionImportance;
			relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
			relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();

			hkSimdFloat32 relAngFrictionImportance = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
			relAngFrictionImportance.setMax(relAngFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 maxLinFriction; maxLinFriction.setMul(relLinFrictionImportance, maxImpulse);
			hkSimdFloat32 maxAngFriction; maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

			hkSimdFloat32 linFrictionMultiplier = maxLinFriction * invLen;
			linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

			hkSimdFloat32 angFrictionImpulse; angFrictionImpulse.setAbs(angularImp);
			hkSimdFloat32 angFrictionMultiplier;
			angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
			angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

			imp0 = imp0 * linFrictionMultiplier;
			imp1 = imp1 * linFrictionMultiplier;
			angularImp = angularImp * angFrictionMultiplier;

			if (step.isLastIteration())
			{
				hkSimdFloat32 minMultiplier; minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
				minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
				hkSimdFloat32 maxMultiplier; maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
				hkSimdFloat32 multiplier; multiplier.setMin(minMultiplier, maxMultiplier);
				multiplier.store<1>(&state->frictionFraction);
			}
		}
		else
		{
			state->frictionFraction = 1.0f;
		}

		hkSimdFloat32 contactRadius; contactRadius.load<1>(&jf->m_contactRadius);
		applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		angularImp.mul(contactRadius);
		applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular[0], jf->m_jacAng.m_angular[1], accum);
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFriction(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 maxImpulse;
		if (jh->m_frictionType == JH_FRICTION_3D_ITER)
		{
			hkSimdFloat32 iterFrict; iterFrict.load<1>(&jf->m_iterativeFriction);
			maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
		}
		else
		{
			maxImpulse.load<1>(&jf->m_maxImpulse);
		}
		solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
	}

	// src: PC_PDB_2019 0x1416cb420
	template <int A, int ONE_BODY, int C, int D, int CLIP>
	void solveContact(
		const hknpSolverStep& step,
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		hknpSolverVelocity** const sv,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		Stats& stats)
	{
		(void)stats;
		clipper.init<(CLIP != 0)>(header);
		VelocityAccumulator accum;
		accum.read<(ONE_BODY != 0)>(header, sv);
		modify<(ONE_BODY != 0)>(header, &accum);
		ConvergeState converge;
		solveContactNormals<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0), false>(reader, header, accum, clipper, state, converge, stats);
		if (header->m_frictionType != JH_NO_FRICTION)
		{
			solve3dFriction<(ONE_BODY != 0)>(step, header, byteOffset<const Jac3dFriction>(header, sizeoOfUpToFriction(header)), accum, state);
		}
		if (header->m_flags & JH_CONVERGE)
		{
			solveContactNormalsConverge<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0)>(reader, header, accum, clipper, state, converge, stats);
		}
		accum.write<(ONE_BODY != 0)>();
		reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeOf(header));
	}
	template void solveContact<1, 0, 0, 1, 1>(const hknpSolverStep&, hknpCsUint8Reader&, const hknpStreamContactJacobian*, hknpSolverVelocity** const, ImpulseClipper&, SolveStateHdr*, Stats&);
}
}   // namespace ns_StreamContactSolver_solveContact_1_0_0_1_1
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cc780  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2202
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContactNormals_1_1_0_1_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCsUint8Reader;
struct hknpSolverVelocity;


struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // src: PC_PDB_2019 0x1416cd8f0
    struct JacAngular
    {
        hkVector4f m_angularA;
        hkVector4f m_angularB;
    };

    // src: reasoned: the accumulator's pair of velocities for the two bodies.
    struct PairVelocities
    {
        hkVector4f m_angularVelA;
        hkVector4f m_angularVelB;
        hkVector4f m_linearVelA;
        hkVector4f m_linearVelB;
    };

    // src: PC_PDB_2019 0x1416cc780
    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;
    };

    struct Stats;

    template <int, int, int, int, int, int>
    void solveContactNormals(hknpCsUint8Reader&, const hknpStreamContactJacobian*,
                             VelocityAccumulator&, ImpulseClipper&, SolveStateHdr*,
                             ConvergeState&, Stats&);

    // src: PC_PDB_2019 0x1416cc780
    template <>
    void solveContactNormals<1, 1, 0, 1, 1, 1>(
        hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh,
        VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
        ConvergeState& converge, Stats& stats)
    {
        const JacAngular* point =
            reinterpret_cast<const JacAngular*>(jh + 1);
        for (int pointIndex = 0; pointIndex < jh->m_numPoints; ++pointIndex, ++point)
        {
            float& normalImpulse = (&state->firstNormalImpulse)[pointIndex];
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.m_angularVelA, point->m_angularA);
            projectedVelocity.addMul(jh->m_normal, accum.m_linearVelA);
            hkSimdFloat32 dv;
            dv.setSub(point->m_angularB.getComponent<3>(), projectedVelocity.horizontalAdd<3>());
            converge.maxDv.setMax(converge.maxDv, dv);

            hkSimdFloat32 previousImpulse = hkSimdFloat32::fromFloat(normalImpulse);
            hkSimdFloat32 active;
            active.setMax(previousImpulse, dv);
            if (active.isGreaterZero())
            {
                hkSimdFloat32 impulse;
                impulse.setMul(point->m_angularA.getComponent<3>(), dv);
                hkSimdFloat32 minImpulse;
                minImpulse.setZero();
                if (clipper.enableSticky)
                {
                    minImpulse.sub(previousImpulse);
                }
                impulse.setMax(minImpulse, impulse);

                const hkSimdFloat32 unclipped = impulse;
                const hkSimdFloat32 limit = clipper.maxImpulseToAppply;
                clipper.wasClipped |= unclipped.isGreater(clipper.maxImpulseThreshold);
                const hkVector4fComparison exceeds = unclipped.greater(clipper.maxImpulseThreshold);
                hkSimdFloat32 clippedImpulse;
                clippedImpulse.m_real = _mm_or_ps(_mm_and_ps(limit.m_real, exceeds.m_mask),
                                                  _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
                hkSimdFloat32 clippedSum, unclippedSum;
                unclippedSum = hkSimdFloat32::fromFloat(clipper.sumUnclipped);
                unclippedSum.add(unclipped);
                clippedSum.load<1>(&clipper.sumClipped);
                clippedSum.add(clippedImpulse);
                unclippedSum.store<1>(&clipper.sumUnclipped);
                clippedSum.store<1>(&clipper.sumClipped);
                previousImpulse.add(clippedImpulse);
                previousImpulse.store<1>(&normalImpulse);

                hkVector4f scaledImpulse;
                scaledImpulse.setMul(accum.m_invMassA, clippedImpulse);
                accum.m_linearVelA.addMul(jh->m_normal, scaledImpulse.getComponent<3>());
                accum.m_angularVelA.addMul(scaledImpulse, point->m_angularA);
                accum.m_iterSumImpulses.add(clippedImpulse);
            }
        }
    }
}
}   // namespace ns_StreamContactSolver_solveContactNormals_1_1_0_1_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cca40  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2202
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContactNormals_1_1_0_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1416cca40
class hknpCsUint8Reader;
class hknpSolverVelocity;


// src: PC_PDB_2019 0x1416cca40
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        // src: reasoned names from the angular Jacobian and its packed scalars.
        hkVector4f angularA;
        hkVector4f angularB;
    };

    struct PairVelocities
    {
        // src: reasoned names from the two bodies' angular and linear velocities.
        hkVector4f angularA;
        hkVector4f angularB;
        hkVector4f linearA;
        hkVector4f linearB;
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;
    };

    struct Stats;

    template <bool, bool, bool, bool, bool, bool>
    void solveContactNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh,
        VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
        ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416cca40
    template <>
    void solveContactNormals<true, true, false, true, false, true>(hknpCsUint8Reader&,
        const hknpStreamContactJacobian* jh, VelocityAccumulator& accum, ImpulseClipper& clipper,
        SolveStateHdr* state, ConvergeState& converge, Stats&)
    {
        // The angular Jacobians follow the contact header.
        const JacAngular* points = reinterpret_cast<const JacAngular*>(jh + 1);

        for (int index = 0; index < jh->m_numPoints; ++index)
        {
            const JacAngular& point = points[index];
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.angularA, point.angularA);
            projectedVelocity.addMul(accum.linearA, jh->m_normal);

            // Q14: Keep the zero initialization between the projection and its reduction.
            hkSimdFloat32 zero;
            zero.setZero();
            const hkSimdFloat32 dv = point.angularB.getComponent<3>() - projectedVelocity.horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);

            // The normal impulses are packed starting at the first impulse.
            float& normalImpulse = (&state->firstNormalImpulse)[index];
            hkSimdFloat32 previousImpulse;
            previousImpulse.load<1>(&normalImpulse);
            hkSimdFloat32 activity;
            activity.setMax(previousImpulse, dv);
            if (activity.isGreater(zero))
            {
                hkSimdFloat32 impulse = point.angularA.getComponent<3>() * dv;
                hkSimdFloat32 minImpulse;
                minImpulse = zero;
                if (clipper.enableSticky)
                    minImpulse.sub(previousImpulse);
                impulse.setMax(minImpulse, impulse);
                (previousImpulse + impulse).store<1>(&normalImpulse);

                hkVector4f velocityImpulse = accum.m_invMassA;
                velocityImpulse.mul(impulse);
                const hkSimdFloat32 linearImpulse = velocityImpulse.getComponent<3>();
                accum.linearA.addMul(linearImpulse, jh->m_normal);
                velocityImpulse.mul(point.angularA);
                accum.angularA.add(velocityImpulse);
                accum.m_iterSumImpulses.add(impulse);
            }
        }
    }
}
}   // namespace ns_StreamContactSolver_solveContactNormals_1_1_0_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ccf60  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2202
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContactNormals_1_0_0_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCsUint8Reader;
struct hknpBodyIdBaseDiscriminant;
struct hknpSolverVelocity;


struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    struct PairVelocities
    {
        hkVector4f uiUnknown00;  // meaning unknown
        hkVector4f uiUnknown10;  // meaning unknown
        hkVector4f uiUnknown20;  // meaning unknown
        hkVector4f uiUnknown30;  // meaning unknown
    };

    struct VelocityAccumulator : public PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;
    };

    struct Stats;

    template <int, int, int, int, int, int>
    void solveContactNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh,
        VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
        ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416ccf60
    template <>
    void solveContactNormals<1, 0, 0, 1, 0, 1>(hknpCsUint8Reader&,
        const hknpStreamContactJacobian* jh, VelocityAccumulator& accum,
        ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats&)
    {
        int pi = 0;
        // The angular Jacobians follow the contact header.
        const JacAngular* point = reinterpret_cast<const JacAngular*>(jh + 1);
        if (jh->m_numPoints > 0)
        do
        {
            hkVector4f angularA;
            angularA.setMul(point->m_angular[0], accum.uiUnknown00);
            hkVector4f linear;
            linear.setSub(accum.uiUnknown20, accum.uiUnknown30);
            linear.mul(jh->m_normal);
            hkVector4f angularB;
            angularB.setMul(point->m_angular[1], accum.uiUnknown10);
            hkVector4f projected;
            projected.setAdd(angularA, angularB);
            projected.add(linear);
            const hkSimdFloat32 dv = point->m_angular[1].getComponent<3>() - projected.horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);

            // The normal impulses are contiguous starting at firstNormalImpulse.
            float& normalImpulse = (&state->firstNormalImpulse)[pi];
            hkSimdFloat32 impulse;
            impulse.load<1>(&normalImpulse);
            hkSimdFloat32 activity;
            activity.setMax(impulse, dv);

            hkSimdFloat32 zero;
            zero.setZero();
            if (activity.isGreater(zero))
            {
                hkSimdFloat32 impulseApplied = point->m_angular[0].getComponent<3>() * dv;
                hkSimdFloat32 minimum;  // Q14: assign separately in both branches to keep the minimum in a SIMD register.
                if (clipper.enableSticky)
                    minimum.setSub(zero, impulse);
                else
                    minimum.setZero();
                impulseApplied.setMax(minimum, impulseApplied);
                impulse = impulse + impulseApplied;
                impulse.store<1>(&normalImpulse);

                hkVector4f impB = accum.m_invMassB;
                impB.mul(impulseApplied);
                hkVector4f impA = accum.m_invMassA;
                impA.mul(impulseApplied);
                accum.uiUnknown20.addMul(jh->m_normal, impA.getW());
                accum.uiUnknown30.subMul(jh->m_normal, impB.getW());
                impA.mul(point->m_angular[0]);
                accum.uiUnknown00.add(impA);
                hkVector4f& impBRef = impB;
                impBRef.mul(point->m_angular[1]);
                accum.uiUnknown10.setAdd(accum.uiUnknown10, impBRef);
                accum.m_iterSumImpulses.add(impulseApplied);
            }
            ++pi;
            ++point;
        } while (pi < jh->m_numPoints);
    }
}
}   // namespace ns_StreamContactSolver_solveContactNormals_1_0_0_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cd1c0  Havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolverhelper.h:285
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContactNormalsConverge_1_1_0_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpSolverVelocity;

struct hknpStreamContactJacobian
{
    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
    hkUint8 m_frictionType;
    hkUint8 m_modTypes;
    hkUint8 m_manifoldType;
    hkUint8 m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkUint32 m_solverVelIdA;
    hkUint32 m_solverVelIdB;
    hkReal m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

class hknpCsUint8Reader;

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
    };

    struct VelocityAccumulator : public PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
        void reset(hkSimdFloat32Parameter z) { maxDv = z; }
    };

    struct Stats
    {
        hkUint32 m_pad;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        a.setMul(angVelA, aj->m_angular[0]);
        hkVector4f c;
        if (SINGLE_BODY)
        {
            c.setMul(linVelA, normal);
        }
        else
        {
            hkVector4f b;
            b.setMul(angVelB, aj->m_angular[1]);
            c.setSub(linVelA, linVelB);
            c.mul(normal);
            a.add(b);
        }
        a.add(c);
        return a.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        return aj->getRhs() - calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        hkVector4f impB;
        impB.setMul(accum.m_invMassB, impulse);
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            impB.mul(angJacB);
            accum.m_angVelA.addMul(impA, angJacA);
            impB.add(accum.m_angVelB);
            accum.m_angVelB = impB;
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    __forceinline void solveNormal(const hknpStreamContactJacobian* header, const JacAngular* aj, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        (void)stats;
        hkSimdFloat32 dv = calcNormalVelDiff<BODY_A_ONLY>(header, aj, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv);
        }
        hkSimdFloat32 impulse;
        impulse.load<1>(state->normalImpulse(pi));
        hkSimdFloat32 checkdv;
        checkdv.setMax(impulse, dv);
        if (!checkdv.isLessEqualZero())
        {
            impulse = aj->getEffMass() * dv;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse, state->normalImpulse(pi));
            applyImpulseBroadscast<BODY_A_ONLY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
        }
    }

    template <int A, int B, int C, int D, int E>
    void solveContactNormalsConverge(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416cd1c0
    template <>
    void solveContactNormalsConverge<1, 1, 0, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 z;
        z.setZero();
        converge.reset(z);
        int iter = 0;
        do
        {
            const JacAngular* aj = reinterpret_cast<const JacAngular*>(jh + 1);
            for (int pi = 0; pi < jh->m_numPoints; pi++, aj++)
            {
                solveNormal<1, 0, 1, 1>(jh, aj, pi, accum, clipper, state, converge, stats);
            }
        }
        while (++iter < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
}
}   // namespace ns_StreamContactSolver_solveContactNormalsConverge_1_1_0_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cd480  Havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolverhelper.h:285
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContactNormalsConverge_1_0_0_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpSolverVelocity;


struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

class hknpCsUint8Reader;

namespace StreamContactSolver
{

    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void reset() { maxDv.setZero(); }
        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
        unsigned int solveJacCallCount;
        unsigned int manifoldCount;
        unsigned int contactPointCount;
        unsigned int contactPairPointCount;
        unsigned int solveSingleNoEarlyOutCount;
        unsigned int contiguousManifoldCount;
        unsigned int staticManifoldCount;
        unsigned int staticContactPointCount;
    };

    template <int FIRST_MODE, int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solveContactNormalsConverge(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416cd480
    template <>
    void solveContactNormalsConverge<1, 0, 0, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32& running = accum.m_iterSumImpulses; // Q14: Bind the running impulse total before the convergence loop.
        converge.reset();
        int z = 0;
        do
        {
            const JacAngular* aj = reinterpret_cast<const JacAngular*>(header + 1);
            for (int pi = 0; pi < header->m_numPoints; ++pi, ++aj)
            {
                hkVector4f angSum;
                angSum.setMul(aj->m_angular[1], accum.m_angVelB);
                angSum.addMul(accum.m_angVelA, aj->m_angular[0]);
                hkVector4f lin;
                lin.setSub(accum.m_linVelA, accum.m_linVelB);
                lin.mul(header->m_normal);
                angSum.add(lin);
                hkSimdFloat32 dv = aj->getRhs() - angSum.horizontalAdd<3>();
                converge.update(dv);
                hkSimdFloat32 impulse;
                impulse.load<1>(state->normalImpulse(pi));
                hkSimdFloat32 checkdv;
                checkdv.setMax(impulse, dv);
                if (!checkdv.isLessEqualZero())
                {
                    hkSimdFloat32 imp = aj->getEffMass() * dv;
                    hkSimdFloat32 minImpulse;
                    minImpulse.setZero();
                    if (clipper.enableSticky)
                    {
                        minImpulse.sub(impulse);
                    }
                    imp.setMax(minImpulse, imp);
                    clipper.wasClipped |= imp.isGreater(clipper.maxImpulseThreshold);
                    hkSimdFloat32 sc;
                    sc.load<1>(&clipper.sumClipped);
                    hkSimdFloat32 suc;
                    suc.load<1>(&clipper.sumUnclipped);
                    suc.add(imp);
                    hkVector4fComparison over = clipper.maxImpulseThreshold.less(imp);
                    imp.setSelect(over, clipper.maxImpulseToAppply, imp);
                    sc.add(imp);
                    suc.store<1>(&clipper.sumUnclipped);
                    sc.store<1>(&clipper.sumClipped);
                    hkSimdFloat32 impulseApplied;
                    impulseApplied.setAdd(impulse, imp);
                    impulseApplied.store<1>(state->normalImpulse(pi));
                    hkVector4f impA;
                    impA.setMul(accum.m_invMassA, imp);
                    hkVector4f impB;
                    impB.setMul(accum.m_invMassB, imp);
                    accum.m_linVelA.addMul(impA.getComponent<3>(), header->m_normal);
                    accum.m_linVelB.subMul(impB.getComponent<3>(), header->m_normal);
                    accum.m_angVelA.addMul(impA, aj->m_angular[0]);
                    accum.m_angVelB.addMul(aj->m_angular[1], impB);
                    running = imp + running;
                }
            }
            ++z;
        } while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
}
}   // namespace ns_StreamContactSolver_solveContactNormalsConverge_1_0_0_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ce060  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:842
#pragma push_macro("g_vectorfConstants")
namespace ns_StreamContactSolver_solveNormals_1_1_1_1_1 {
#define g_vectorfConstants g_vectorfConstants_2

class hknpCsUint8Reader;
struct hknpSolverVelocity;
class hknpManifoldCollisionCache;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes,
      m_manifoldType, m_clipImpulseFraction, m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkUint16 m_contactPlaneNormal[3], m_padding2;
  hknpManifoldCollisionCache* m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
  float sumUnclipped, sumClipped;
  unsigned wasClipped;
  bool hasModifier, enableSticky;
  hkSimdFloat32 clipAbove(hkSimdFloat32 impulse) {
    hkSimdFloat32 unclipped = impulse;
    hkSimdFloat32 limit = maxImpulseToAppply;
    wasClipped |= unclipped.isGreater(maxImpulseThreshold);
    hkVector4fComparison exceeds = unclipped.greater(maxImpulseThreshold);
    impulse.m_real = _mm_or_ps(_mm_and_ps(limit.m_real, exceeds.m_mask),
                               _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
    hkSimdFloat32 clippedSum, unclippedSum;
    unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
    unclippedSum.add(unclipped);
    clippedSum.load<1>(&sumClipped);
    clippedSum.add(impulse);
    unclippedSum.store<1>(&sumUnclipped);
    clippedSum.store<1>(&sumClipped);
    return impulse;
  }
};
struct SolveStateHdr {
  float frictionFraction, firstNormalImpulse;
  float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
  hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
  hkVector4f m_angular[2];
  hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
template <int CLIP>
static __forceinline hkSimdFloat32
clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 impulse,
                    hkSimdFloat32 previous, float *storedImpulse) {
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -previous;
  impulse.setMax(lower, impulse);
  if (CLIP) {
    impulse = clipper.clipAbove(impulse);
  }
  (impulse + previous).store<1>(storedImpulse);
  return impulse;
}
template <int STATIC_B>
static __forceinline void
applyImpulseBroadscast(const hkVector4f &normal, const JacAngular &aj,
                       hkSimdFloat32 impulse, VelocityAccumulator &accum) {
  hkVector4f scaleA, scaleB;
  scaleA.setMul(impulse, accum.m_invMassA);
  if (!STATIC_B)
    scaleB.setMul(impulse, accum.m_invMassB);
  accum.m_linVelA.addMul(scaleA.getComponent<3>(), normal);
  if (!STATIC_B)
    accum.m_linVelB.subMul(scaleB.getComponent<3>(), normal);
  accum.m_angVelA.addMul(scaleA, aj.m_angular[0]);
  if (!STATIC_B)
    accum.m_angVelB.addMul(scaleB, aj.m_angular[1]);
  accum.m_iterSumImpulses.add(impulse);
}
template <int StaticB, int Normal, int Clip, int Converge, int StatsEnabled>
void solveNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *,
                  VelocityAccumulator &, ImpulseClipper &, SolveStateHdr *,
                  ConvergeState &, Stats &);

// src: PC_PDB_2019 0x1416ce060
template <>
void solveNormals<1, 1, 1, 1, 1>(hknpCsUint8Reader &reader,
                                 const hknpStreamContactJacobian *header,
                                 VelocityAccumulator &accum,
                                 ImpulseClipper &clipper, SolveStateHdr *state,
                                 ConvergeState &converge, Stats &stats) {
  const JacAngular *aj = reinterpret_cast<const JacAngular *>(header + 1);
  for (int pi = 0; pi < header->m_numPoints; ++pi, ++aj) {
    hkVector4f linear, angularVelocity;
    linear.setMul(header->m_normal, accum.m_linVelA);
    angularVelocity.setMul(accum.m_angVelA, aj->m_angular[0]);
    angularVelocity.add(linear);
    hkSimdFloat32 dv =
        aj->m_angular[1].getComponent<3>() - angularVelocity.horizontalAdd<3>();
    converge.maxDv.setMax(converge.maxDv, dv);
    hkSimdFloat32 previous =
        hkSimdFloat32::fromFloat(*state->normalImpulse(pi));
    hkSimdFloat32 checkdv;
    checkdv.setMax(previous, dv);
    if (checkdv.isGreaterZero()) {
      hkSimdFloat32 impulse = clipAndStoreImpulse<1>(
          clipper, aj->getEffMass() * dv, previous, state->normalImpulse(pi));
      applyImpulseBroadscast<1>(header->m_normal, *aj, impulse, accum);
    }
  }
}
} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_solveNormals_1_1_1_1_1
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416ce330  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:842
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveNormals_1_1_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1416ce330
class hknpCsUint8Reader;
class hknpSolverVelocity;


// src: PC_PDB_2019 0x1416ce330
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        // src: reasoned names from the angular Jacobian and its packed scalars.
        hkVector4f angularA;
        hkVector4f angularB;
    };

    struct PairVelocities
    {
        // src: reasoned names from the two bodies' angular and linear velocities.
        hkVector4f angularA;
        hkVector4f angularB;
        hkVector4f linearA;
        hkVector4f linearB;
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;
    };

    struct Stats;

    template <int, int, int, int, int>
    void solveNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header,
        VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
        ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416ce330
    template <>
    void solveNormals<1, 1, 1, 0, 1>(hknpCsUint8Reader&,
        const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper,
        SolveStateHdr* state, ConvergeState& converge, Stats&)
    {
        // The angular Jacobians follow the contact header.
        const JacAngular* points = reinterpret_cast<const JacAngular*>(header + 1);

        for (int pi = 0; pi < header->m_numPoints; ++pi)
        {
            const JacAngular& aj = points[pi];
            hkSimdFloat32 zero;
            zero.setZero();
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.angularA, aj.angularA);
            projectedVelocity.addMul(accum.linearA, header->m_normal);

            const hkSimdFloat32 dv = aj.angularB.getComponent<3>() - projectedVelocity.horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);

            // The normal impulses are packed starting at the first impulse.
            float& normalImpulse = (&state->firstNormalImpulse)[pi];
            hkSimdFloat32 previousImpulse;
            previousImpulse.load<1>(&normalImpulse);
            hkSimdFloat32 activity;
            activity.setMax(previousImpulse, dv);
            if (activity.isGreater(zero))
            {
                hkSimdFloat32 requested = aj.angularA.getComponent<3>() * dv;
                hkSimdFloat32 impulse;
                hkSimdFloat32 minImpulse;
                minImpulse = zero;
                if (clipper.enableSticky)
                    minImpulse.sub(previousImpulse);
                impulse.setMax(minImpulse, requested);
                (impulse + previousImpulse).store<1>(&normalImpulse);

                hkVector4f velocityImpulse = accum.m_invMassA;
                velocityImpulse.mul(impulse);
                const hkSimdFloat32 linearImpulse = velocityImpulse.getComponent<3>();
                accum.linearA.addMul(linearImpulse, header->m_normal);
                velocityImpulse.mul(aj.angularA);
                accum.angularA.add(velocityImpulse);
                accum.m_iterSumImpulses.add(impulse);
            }
        }
    }
}
}   // namespace ns_StreamContactSolver_solveNormals_1_1_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ce520  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:842
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveNormals_0_1_1_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (class and members)
struct hknpBodyIdBaseDiscriminant;
struct hknpSolverVelocity;


class hknpCsUint8Reader;

// src: PDB 1.10.155 (class and members)
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // src: PDB 1.10.155 (class and members)
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    // src: PDB 1.10.155 (class and members)
    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
    };

    // src: PDB 1.10.155 (class, base and members)
    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    // src: PDB 1.10.155 (class and members)
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    // src: PDB 1.10.155 (class and members)
    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    // src: PDB 1.10.155 (class and members)
    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    // src: PDB 1.10.155 (class and members)
    struct Stats
    {
        int iter;
        unsigned int id;
        unsigned int solveJacCallCount;
        unsigned int manifoldCount;
        unsigned int contactPointCount;
        unsigned int contactPairPointCount;
        unsigned int solveSingleNoEarlyOutCount;
        unsigned int contiguousManifoldCount;
        unsigned int staticManifoldCount;
        unsigned int staticContactPointCount;
    };

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        a.setMul(angVelA, aj->m_angular[0]);
        hkVector4f c;
        if (SINGLE_BODY)
        {
            c.setMul(linVelA, normal);
        }
        else
        {
            hkVector4f b;
            b.setMul(angVelB, aj->m_angular[1]);
            c.setSub(linVelA, linVelB);
            c.mul(normal);
            a.add(b);
        }
        a.add(c);
        return a.horizontalAdd<3>();
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        return aj->getRhs() - calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    // src: PDB 1.10.155
    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcPairDependency(const hkVector4f& angJac0A, const hkVector4f& angJac0B, const hkVector4f& angJac1A, const hkVector4f& angJac1B, const hkVector4f& invMassA, const hkVector4f& invMassB)
    {
        hkVector4f va;
        va.setMul(angJac0A, angJac1A);
        va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkSimdFloat32 result = va.dot<4>(invMassA);
        if (!SINGLE_BODY)
        {
            hkVector4f vb;
            vb.setMul(angJac0B, angJac1B);
            vb.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            result.add(vb.dot<4>(invMassB));
        }
        return result;
    }

    // src: PDB 1.10.155
    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    inline void solveNormal(const hknpStreamContactJacobian* header, const JacAngular* aj, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv = calcNormalVelDiff<BODY_A_ONLY>(header, aj, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv);
        }
        hkSimdFloat32 impulse;
        impulse.load<1>(state->normalImpulse(pi));
        hkSimdFloat32 checkdv;
        checkdv.setMax(impulse, dv);
        if (!checkdv.isLessEqualZero())
        {
            hkSimdFloat32 imp = aj->getEffMass() * dv;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
        }
    }

    template <int FIRST_MODE, int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solveNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416ce520
    template <>
    void solveNormals<0, 1, 1, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        // the contact points' angular jacobians follow the 0x40-byte header in the stream (the PDB has no accessor for them)
        const JacAngular* aj = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi++, aj++)
        {
            solveNormal<0, 1, 1, 1>(header, aj, pi, accum, clipper, state, converge, stats);
        }
    }
}
}   // namespace ns_StreamContactSolver_solveNormals_0_1_1_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ce880  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:842
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveNormals_0_1_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpCsUint8Reader
{
    uint64_t m_currentBlock;
    uint64_t m_currentByteLocation;
    uint64_t m10;
};

struct hknpStreamContactJacobian
{
    uint8_t m_type;
    uint8_t m_flags;
    uint8_t m_numPoints;
    uint8_t m_frictionType;
    uint8_t m_modTypes;
    uint8_t m_manifoldType;
    uint8_t m_clipImpulseFraction;
    uint8_t m_padding0;
    uint32_t m_bodyA;
    uint32_t m_bodyB;
    uint32_t m_solverVelIdA;
    uint32_t m_solverVelIdB;
    float m_clipMaxImpulse;
    uint32_t m_padding1;
    hkVector4f m_normal;
};

struct NormalJacobian
{
    hkVector4f m_a;
    hkVector4f m_b;
};

struct VelocityAccumulator
{
    hkVector4f m_angVelA;
    hkVector4f m_angVelB;
    hkVector4f m_linVelA;
    hkVector4f m_linVelB;
    hkVector4f m_invMassA;
    hkVector4f m_invMassB;
    void* m_velA;
    void* m_velB;
    hkSimdFloat32 m_iterSumImpulses;
};

struct ImpulseClipper
{
    hkSimdFloat32 maxImpulseThreshold;
    hkSimdFloat32 maxImpulseToAppply;
    float sumUnclipped;
    float sumClipped;
    uint32_t wasClipped;
    bool hasModifier;
    bool enableSticky;
};

struct SolveStateHdr
{
    float frictionFraction;
    float firstNormalImpulse;
};

struct ConvergeState
{
    hkSimdFloat32 maxDv;
};


void StreamContactSolver_solveNormals_0_1_1_0_1(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
{
    const NormalJacobian* aj = (const NormalJacobian*)((const uint8_t*)header + 0x40);
    for (int i = 0; i < (int)header->m_numPoints; ++i, ++aj)
    {
        hkVector4f linVel;
        linVel.setSub(accum.m_linVelA, accum.m_linVelB);
        hkVector4f dotLin;
        dotLin.setMul(linVel, header->m_normal);
        hkVector4f dotAngA;
        dotAngA.setMul(accum.m_angVelA, aj->m_a);
        hkVector4f dotAngB;
        dotAngB.setMul(accum.m_angVelB, aj->m_b);
        hkVector4f sum;
        sum.setAdd(dotAngA, dotAngB);
        sum.add(dotLin);
        hkSimdFloat32 dv;
        dv.setSub(aj->m_b.getComponent<3>(), sum.horizontalAdd<3>());
        converge.maxDv.setMax(converge.maxDv, dv);

        float* pi = &state->firstNormalImpulse;
        hkSimdFloat32 oldImpulse = hkSimdFloat32::fromFloat(pi[i]);
        hkSimdFloat32 maxDvOld;
        maxDvOld.setMax(oldImpulse, dv);
        if (maxDvOld.isGreaterZero())
        {
            hkSimdFloat32 deltaImpulse;
            deltaImpulse.setMul(aj->m_a.getComponent<3>(), dv);
            hkSimdFloat32 minDelta;
            minDelta.setZero();
            if (clipper.enableSticky)
            {
                minDelta = -oldImpulse;
            }
            deltaImpulse.setMax(minDelta, deltaImpulse);
            hkSimdFloat32 newImpulse;
            newImpulse.setAdd(deltaImpulse, oldImpulse);
            newImpulse.store<1>(&pi[i]);

            hkVector4f impA;
            impA.setMul(accum.m_invMassA, deltaImpulse);
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, deltaImpulse);

            hkVector4f linImpA;
            linImpA.setMul(impA.getComponent<3>(), header->m_normal);
            accum.m_linVelA.add(linImpA);

            hkVector4f linImpB;
            linImpB.setMul(impB.getComponent<3>(), header->m_normal);
            accum.m_linVelB.sub(linImpB);

            hkVector4f angImpA;
            angImpA.setMul(impA, aj->m_a);
            accum.m_angVelA.add(angImpA);

            hkVector4f angImpB;
            angImpB.setMul(aj->m_b, impB);
            accum.m_angVelB.add(angImpB);

            accum.m_iterSumImpulses.add(deltaImpulse);
        }
    }
}
}   // namespace ns_StreamContactSolver_solveNormals_0_1_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ceb00  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:870
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solvePairNormal_1_1_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpSolverVelocity;


struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], (aj0 + 1)->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        dv1 = dv1 - dependency.dot<4>(accum.m_invMassA) * impulse0;

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }

    // src: PC_PDB_2019 0x1416ceb00
    template void solvePairNormal<1, 1, 1, 1>(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace ns_StreamContactSolver_solvePairNormal_1_1_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cf910  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:870
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solvePairNormal_0_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
class hknpCsUint8Reader;
struct hknpSolverVelocity;


struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        hkVector4f impB;
        if (!SINGLE_BODY)
        {
            impB.setMul(accum.m_invMassB, impulse);
        }
        accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
        if (!SINGLE_BODY)
        {
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
        }
        accum.m_angVelA.addMul(impA, angJacA);
        if (!SINGLE_BODY)
        {
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // The coupling of the pair's two points through body A's inverse mass and inertia (w = 1 adds the linear part).
    // Q14: written as one specialization per body count; the one-body instances need the bare return, and a shared body
    // with a test of BODY_A_ONLY changes the registers of the standalone instances
    template <int BODY_A_ONLY>
    inline hkSimdFloat32 calcPairDependency(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum);

    template <>
    inline hkSimdFloat32 calcPairDependency<1>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA);
    }

    template <>
    inline hkSimdFloat32 calcPairDependency<0>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        // Q14: as the game computes it for two bodies: the W lane is set again and the same body-A product is dotted
        // with body A's inverse mass twice (no body-B angular or inverse-mass read appears in the code)
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA) + dependency.dot<4>(accum.m_invMassA);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        dv1.subMul(calcPairDependency<BODY_A_ONLY>(aj0, aj0 + 1, accum), impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = (header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416cf910
    template void solvePairNormal<0, 1, 0, 1>(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace ns_StreamContactSolver_solvePairNormal_0_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cfde0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:905
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solvePairNormals_1_1_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
class hknpCsUint8Reader;
struct hknpSolverVelocity;


struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], (aj0 + 1)->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        dv1 = dv1 - dependency.dot<4>(accum.m_invMassA) * impulse0;

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416cfde0
    template void solvePairNormals<1, 1, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace ns_StreamContactSolver_solvePairNormals_1_1_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416d0320  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:905
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solvePairNormals_1_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (class and members)
struct hknpBodyIdBaseDiscriminant;
struct hknpSolverVelocity;


// src: PDB 1.10.155 (class and members)
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

class hknpCsUint8Reader;

namespace StreamContactSolver
{
    // src: PDB 1.10.155 (class and members)
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    // src: PDB 1.10.155 (class and members)
    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
    };

    // src: PDB 1.10.155 (class, base and members)
    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    // src: PDB 1.10.155 (class and members)
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse, const hkSimdFloat32& zero) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse = zero;
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse, const hkSimdFloat32& zero)
        {
            clipBelow(prevImpulse, impulse, zero);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    // src: PDB 1.10.155 (class and members)
    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    // src: PDB 1.10.155 (class and members)
    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    // src: PDB 1.10.155 (class and members)
    struct Stats
    {
        int iter;
        unsigned int id;
        unsigned int solveJacCallCount;
        unsigned int manifoldCount;
        unsigned int contactPointCount;
        unsigned int contactPairPointCount;
        unsigned int solveSingleNoEarlyOutCount;
        unsigned int contiguousManifoldCount;
        unsigned int staticManifoldCount;
        unsigned int staticContactPointCount;
    };

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        a.setMul(angVelA, aj->m_angular[0]);
        hkVector4f c;
        if (SINGLE_BODY)
        {
            c.setMul(linVelA, normal);
        }
        else
        {
            hkVector4f b;
            b.setMul(angVelB, aj->m_angular[1]);
            c.setSub(linVelA, linVelB);
            c.mul(normal);
            a.add(b);
        }
        a.add(c);
        return a.horizontalAdd<3>();
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        return aj->getRhs() - calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    // src: PDB 1.10.155
    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem, const hkSimdFloat32& zero)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse, zero);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcPairDependency(const hkVector4f& angJac0A, const hkVector4f& angJac0B, const hkVector4f& angJac1A, const hkVector4f& angJac1B, const hkVector4f& invMassA, const hkVector4f& invMassB)
    {
        hkVector4f va;
        va.setMul(angJac0A, angJac1A);
        va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkSimdFloat32 result = va.dot<4>(invMassA);
        if (!SINGLE_BODY)
        {
            hkVector4f vb;
            vb.setMul(angJac0B, angJac1B);
            vb.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            result.add(vb.dot<4>(invMassB));
        }
        return result;
    }

    // src: PDB 1.10.155
    template <int BODY_A_ONLY, int APPLY_A_ONLY, int CLIP_ABOVE, int UPDATE_CONVERGE>
    inline void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 zero;
        zero.setZero();
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0[0].getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi), zero);
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);

        hkSimdFloat32 dep = calcPairDependency<BODY_A_ONLY>(aj0[0].m_angular[0], aj0[0].m_angular[1], aj0[1].m_angular[0], aj0[1].m_angular[1], accum.m_invMassA, accum.m_invMassB);
        dv1.subMul(dep, impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 impulse = aj0[1].getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse, state->normalImpulse(pi + 1), zero);
            applyImpulseBroadscast<BODY_A_ONLY>(impulse, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
        }
    }

    template <int BODY_A_ONLY, int APPLY_A_ONLY, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416d0320
    template <>
    void solvePairNormals<1, 1, 0, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<1, 1, 0, 1>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }
}
}   // namespace ns_StreamContactSolver_solvePairNormals_1_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416d0d70  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:905
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solvePairNormals_0_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
class hknpCsUint8Reader;
struct hknpSolverVelocity;


struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        hkVector4f impB;
        if (!SINGLE_BODY)
        {
            impB.setMul(accum.m_invMassB, impulse);
        }
        accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
        if (!SINGLE_BODY)
        {
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
        }
        accum.m_angVelA.addMul(impA, angJacA);
        if (!SINGLE_BODY)
        {
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // The coupling of the pair's two points through body A's inverse mass and inertia (w = 1 adds the linear part).
    // Q14: written as one specialization per body count; the one-body instances need the bare return, and a shared body
    // with a test of BODY_A_ONLY changes the registers of the standalone instances
    template <int BODY_A_ONLY>
    inline hkSimdFloat32 calcPairDependency(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum);

    template <>
    inline hkSimdFloat32 calcPairDependency<1>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA);
    }

    template <>
    inline hkSimdFloat32 calcPairDependency<0>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        // Q14: as the game computes it for two bodies: the W lane is set again and the same body-A product is dotted
        // with body A's inverse mass twice (no body-B angular or inverse-mass read appears in the code)
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA) + dependency.dot<4>(accum.m_invMassA);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        dv1.subMul(calcPairDependency<BODY_A_ONLY>(aj0, aj0 + 1, accum), impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416d0d70
    template void solvePairNormals<0, 1, 0, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace ns_StreamContactSolver_solvePairNormals_0_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416d1310  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:560
namespace ns_StreamContactSolver_SolveStateHdr_write_1 {

struct hknpManifoldCollisionCache
{
	hkUint8 m_pad00[0x0b];
	hkUint8 m_sizeInQuads;             // 0x0b
	hkUint8 m_pad0c[0x09];
	hkUint8 m_flags;                   // 0x15
	hkUint8 m_pad16[0x02];
	hkUint32 m_numContactPointsBits;   // 0x18
	hkUint8 m_pad1c[0x04];
	hknpManifoldSolverInfo m_manifoldSolverInfo; // 0x20

	__forceinline int getPropertyOffset() const { return m_numContactPointsBits & 0xf; }

	__forceinline hkReal* getNormalImpulsesAddress()
	{
		const int hasNoImpulses = m_flags & 1;
		const int pointsSize = ((getPropertyOffset() * int(sizeof(hkReal)) + 15) & ~15) * (1 - hasNoImpulses);
		const int offset = pointsSize + (m_sizeInQuads + hasNoImpulses * 4) * 16;
		return reinterpret_cast<hkReal*>(reinterpret_cast<char*>(this) + offset);
	}

	__forceinline hkHalf& getImpulsesApplied() { return m_manifoldSolverInfo.m_frictionRhsMultiplier; }
};

namespace StreamContactSolver
{
	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;

		template <int N>
		void write(hknpManifoldCollisionCache* cache, int numPoints);
	};
}

// src: PC_PDB_2019 0x1416d1310
template <>
void StreamContactSolver::SolveStateHdr::write<1>(hknpManifoldCollisionCache* cache, int numPoints)
{
	hkReal* __restrict normalImpulses = cache->getNormalImpulsesAddress();
	const hkReal* __restrict src = &firstNormalImpulse;
	for (int i = 0; i < numPoints; i++)
	{
		normalImpulses[i] = src[i];
	}
	hkHalf& pimp = cache->getImpulsesApplied();
	pimp.setReal<false>(frictionFraction);
}
}   // namespace ns_StreamContactSolver_SolveStateHdr_write_1

// @f4 0x1416d1470  Havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolverhelper.h:130
namespace ns_StreamContactSolver_WriterHelper_1_ctor {
struct Object;
struct hknpCsContactJacWriter;
struct Block;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct hknpCsContactJacWriter
{
    uint8_t pad0[0x8];
    Block* m_currentBlock; // +0x8
    int m_currentByteLocation; // +0x10
};

struct Block
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(hknpCsContactJacWriter*, hknpCsContactJacWriter*, void*, int);

void* StreamContactSolver_WriterHelper_1_ctor(Object* apArg1, hknpCsContactJacWriter* writer_, void* runtimePathContiguous_, int fullSizeBytes_)
{
    apArg1->m0 = writer_;
    apArg1->m10 = fullSizeBytes_;
    if (((int)(writer_->m_currentByteLocation + fullSizeBytes_)) <= 0xfe0)
    {
        apArg1->m8 = ((uint8_t*)&writer_->m_currentBlock->m20 + (__int64)writer_->m_currentByteLocation);
        return apArg1;
    }
    apArg1->m8 = (hkBlockStreamBase_Writer_allocateAndAccessNewBlock(writer_, writer_, runtimePathContiguous_, fullSizeBytes_));
    return apArg1;
}
}   // namespace ns_StreamContactSolver_WriterHelper_1_ctor

// @f4 0x1416d15c0  Havok/physics/physics/dynamics/solver/event/hknpSolverEvents.h:36

struct hknpEventType
{
    enum Enum : int;
};

class hkCommand
{
protected:
    enum PrimaryType
    {
        TYPE_PHYSICS_EVENT = 0,
    };

    enum DispatchFilter
    {
        DISPATCH_ALL = 3,
    };

    hkCommand(PrimaryType primaryType, hkUint16 secondaryType, int size)
    {
        const hkUint16 alignedSize = static_cast<hkUint16>((size + 15) & ~15);
        m_primaryType = primaryType;
        m_dispatchFilter = DISPATCH_ALL;
        m_secondaryType = secondaryType;
        m_size = alignedSize;
    }

    hkUint16 m_size;
    hkEnum<PrimaryType, hkUint8> m_primaryType;
    hkEnum<DispatchFilter, hkUint8> m_dispatchFilter;
    hkUint16 m_secondaryType;
};

struct hknpEvent : hkCommand
{
protected:
    hknpEvent(hknpEventType::Enum type, int size)
        : hkCommand(TYPE_PHYSICS_EVENT, static_cast<hkUint16>(type), size)
    {
    }
};

struct hknpBinaryBodyEvent : hknpEvent
{
protected:
    hknpBinaryBodyEvent(hknpEventType::Enum type, int size, hknpBodyId bodyA, hknpBodyId bodyB)
        : hknpEvent(type, size)
    {
        m_bodyIds[0] = bodyA;
        m_bodyIds[1] = bodyB;
    }

    hknpBodyId m_bodyIds[2];
};

struct hknpContactJacobian;

struct __declspec(align(16)) hknpContactSolverEvent : hknpBinaryBodyEvent
{
    hknpContactSolverEvent(hknpEventType::Enum type, int size, hknpBodyId bodyA, hknpBodyId bodyB);

    enum JacobianType
    {
        JACOBIAN_TYPE_INVALID = 2,
    };

    const hknpContactJacobian* m_contactJacobian;
    hkUint8 m_manifoldIndex;
    hkEnum<JacobianType, hkUint8> m_jacobianType;
};

// src: PC_PDB_2019 0x1416d15c0
hknpContactSolverEvent::hknpContactSolverEvent(
    hknpEventType::Enum type, int size, hknpBodyId bodyA, hknpBodyId bodyB)
    : hknpBinaryBodyEvent(type, size, bodyA, bodyB),
      m_contactJacobian(nullptr),
      m_manifoldIndex(0),
      m_jacobianType(JACOBIAN_TYPE_INVALID)
{
}

// @f4 0x1416d1600  Havok/physics/physics/dynamics/solver/hknpConstraintSolver.h:336
namespace ns_hknpCsContactJacRange_ctor {
// src: PC_PDB_2019 0x1416d1600 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hknpCsJacAndTempsRange
{
public:
    hknpCsJacAndTempsRange() : m_numElements(0), m_next(0), m_solverId(0), m_tempsRange_m_numElements(0) {}

    uint8_t pad00[0xc];
    uint32_t m_numElements;   // 0C
    uint64_t m_next;   // 10
    uint8_t pad18[0x8];
    uint8_t m_solverId;   // 20
    uint8_t pad21[0x1b];
    uint32_t m_tempsRange_m_numElements;   // 3C
};

struct hknpCsContactJacWriter_SolveStateInfo
{
    hknpCsContactJacWriter_SolveStateInfo() : unk00(0), unk04(0) {}

    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint8_t pad08[0x8];
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
    hknpCsContactJacRange();

    hknpCsContactJacWriter_SolveStateInfo m_solveStateInfo;   // 40 hknpCsContactJacWriter::SolveStateInfo
};

hknpCsContactJacRange::hknpCsContactJacRange()
    : m_solveStateInfo()
{
}
}   // namespace ns_hknpCsContactJacRange_ctor

// @f4 0x1416d1620  Havok/physics/physics/dynamics/solver/hknpConstraintSolver.inl:16
namespace ns_hknpCsJacAndTempsRange_ctor {
struct hknpCsJacAndTempsRange;

struct hknpCsJacAndTempsRange
{
    uint8_t pad0[0xc];
    int m_numElements; // +0xc
    void* m_next; // +0x10
    uint8_t pad18[0x8];
    unsigned char m_solverId; // +0x20
    uint8_t pad21[0x1b];
    int m_tempsRange_m_numElements; // +0x3c
};


hknpCsJacAndTempsRange* hknpCsJacAndTempsRange_ctor(hknpCsJacAndTempsRange* apArg1, unsigned char solverId)
{
    apArg1->m_solverId = solverId;
    apArg1->m_numElements = 0;
    apArg1->m_next = 0;
    apArg1->m_tempsRange_m_numElements = 0;
    return apArg1;
}
}   // namespace ns_hknpCsJacAndTempsRange_ctor

// @f4 0x1416d1640  Havok/physics/physics/dynamics/solver/hknpConstraintSolver.inl:11
namespace ns_hknpCsJacRange_ctor {
struct hknpCsJacRange;

struct hknpCsJacRange
{
    uint8_t pad0[0xc];
    int m_numElements; // +0xc
    void* m_next; // +0x10
    uint8_t pad18[0x8];
    unsigned char m_solverId; // +0x20
};


hknpCsJacRange* hknpCsJacRange_ctor(hknpCsJacRange* apArg1, unsigned char solverId)
{
    apArg1->m_solverId = solverId;
    apArg1->m_numElements = 0;
    apArg1->m_next = 0;
    return apArg1;
}
}   // namespace ns_hknpCsJacRange_ctor

// @f4 0x1416d1650
namespace ns_hknpCsUint8Reader_ctor {
// src: PC_PDB_2019 0x1416d1650
struct hknpCsUint8Reader_ctor
{
    hknpCsUint8Reader_ctor();
};

hknpCsUint8Reader_ctor::hknpCsUint8Reader_ctor()
{
}
}   // namespace ns_hknpCsUint8Reader_ctor

// @f4 0x1416d1660
// src: PC_PDB_2019 0x1416d1660  hknpStreamContactJacobian::hknpStreamContactJacobian()
struct hknpManifold_ctor
{
    hknpManifold_ctor();
};

hknpManifold_ctor::hknpManifold_ctor()
{
}

// @f4 0x1416d1670  Havok/physics/physics/dynamics/world/commands/hknpInternalCommands.h:124
namespace ns_hknpMotionWeldTOICommand_ctor {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

struct hknpBodyIdBaseDiscriminant;


struct hkCommand
{
    enum PrimaryType
    {
        TYPE_PHYSICS_EVENTS = 2
    };

    hkCommand(PrimaryType type, hkUint16 subType, int sizeInBytes)
    {
        m_sizePaddedTo16 = hkUint16(sizeInBytes);
        m_filterBits = 0;
        m_primaryType = hkUint8(type);
        m_secondaryType = subType;
    }

    hkUint16 m_sizePaddedTo16;
    hkUint8  m_filterBits;
    hkUint8  m_primaryType;
    hkUint16 m_secondaryType;
};

struct hknpEventType
{
    enum Enum
    {
        MOTION_WELD_TOI = 3
    };
};

struct hknpEvent : public hkCommand
{
    hknpEvent(hkUint16 subType, int sizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, subType, sizeInBytes) {}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpEvent(subType, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }

    hknpBodyId m_bodyIds[2];
};

struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
    hknpContactSolverEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(subType, sizeInBytes, idA, idB)
    {
        m_contactJacobian = 0;
        unk18 = 0;
        unk19 = 2;
    }

    void*   m_contactJacobian;
    hkUint8 unk18;
    hkUint8 unk19;
};

struct hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
    hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB);
};

// src: PC_PDB_2019 0x1416d1670
hknpMotionWeldTOICommand::hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB)
    : hknpContactSolverEvent(hknpEventType::MOTION_WELD_TOI, sizeof(hknpMotionWeldTOICommand), idA, idB)
{
}
}   // namespace ns_hknpMotionWeldTOICommand_ctor

// @f4 0x1416d16a0
namespace ns_hknpStreamContactJacobian_ctor {
// src: PC_PDB_2019 0x1416d16a0  hknpStreamContactJacobian::hknpStreamContactJacobian()
struct hknpStreamContactJacobian_ctor
{
    hknpStreamContactJacobian_ctor();
};

hknpStreamContactJacobian_ctor::hknpStreamContactJacobian_ctor()
{
}
}   // namespace ns_hknpStreamContactJacobian_ctor

// @f4 0x1416d16b0
struct BlockStreamReaderU8
{
    void hkBlockStream_Modifier_dtor();
};

void BlockStreamReaderU8::hkBlockStream_Modifier_dtor()
{
}

// @f4 0x1416d16c0
namespace ns_hkBlockStreamBase_Modifier_dtor {
class hkBaseObject {
public:
    virtual void hkBlockStreamBase_Modifier_dtor();
};

// src: PC_PDB_2019 0x1416d16c0
void hkBaseObject::hkBlockStreamBase_Modifier_dtor() {}
}   // namespace ns_hkBlockStreamBase_Modifier_dtor

// @f4 0x1416d16d0
namespace ns_hkBlockStream_Reader_dtor {
class hknpCsUint8Reader
{
public:
    ~hknpCsUint8Reader();
    void* m_reader;
};

// src: PC_PDB_2019 0x1416d16d0
hknpCsUint8Reader::~hknpCsUint8Reader()
{
}
}   // namespace ns_hkBlockStream_Reader_dtor

// @f4 0x1416d16e0  Havok/common/base/container/blockstream/hkBlockStreamBaseIterators.inl:17
namespace ns_hkBlockStreamBase_Reader_dtor {
class hkBlockStreamBase
{
public:
    class Reader
    {
    public:
        ~Reader();
        void* m_data;
    };
};

// src: PC_PDB_2019 0x1416d16e0
hkBlockStreamBase::Reader::~Reader()
{
}
}   // namespace ns_hkBlockStreamBase_Reader_dtor

// @f4 0x1416d16f0
// No-op stub: the function performs no work and returns without a value.
void hknpCsUint8Reader_dtor()
{
}

// @f4 0x1416d1700  Havok/common/base/types/hkBaseTypes.h:763
struct ContactSolverTypeEnum
{
    void hkEnum_hknpContactSolverType_Enum_unsigned_char_operator_assign(int e);
    unsigned char m_storage;
};

void ContactSolverTypeEnum::hkEnum_hknpContactSolverType_Enum_unsigned_char_operator_assign(int e)
{
    m_storage = (unsigned char)e;
}

// @f4 0x1416d1710
namespace ns_hknpStreamContactJacobian_operator_assign {
struct Big { char bytes[8]; int a[6]; __m128 v; int b; short s1, s2; unsigned long long q; };
void* Copy(Big* dst, const Big* src) {

    for (int i = 0; i < 8; ++i) ((unsigned char*)dst)[i] = ((const unsigned char*)src)[i];
    for (int i = 0; i < 6; ++i) dst->a[i] = src->a[i];
    dst->v = src->v;
    dst->b = src->b;
    dst->s1 = src->s1;
    dst->s2 = src->s2;
    dst->q = src->q;
    return dst;
}
}   // namespace ns_hknpStreamContactJacobian_operator_assign

// @f4 0x1416d17a0  Havok/common/base/types/hkBaseTypes.h:767
namespace ns_hkEnum_hknpManifoldBase_ManifoldType_unsigned_char_operator_eq {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkEnum_hknpManifoldBase_ManifoldType_unsigned_char_operator_eq(Object* apArg1, Object2* apArg2, unsigned char e)
{
    apArg2->m0 = (apArg1->m0 == e);
    return apArg2;
}
}   // namespace ns_hkEnum_hknpManifoldBase_ManifoldType_unsigned_char_operator_eq

// @f4 0x1416d17b0  Havok/common/base/container/array/hkarray.inl:20
namespace ns_hkArrayBase_hkBlockStreamBase_Range_operator_index {
struct PointerArray {
    void** data;
};

void** hkArrayBase_hkBlockStreamBase_Range_operator_index(const PointerArray* array, int i)
{
    return array->data + i;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Range_operator_index

// @f4 0x1416d17c0  Havok/common/base/container/array/hkarray.inl:20
namespace ns_hkArrayBase_hknpCsContactJacRange_operator_index_hknpStreamContactSolver {
struct PointerArray {
    void** data;
};

void** hkArrayBase_hknpCsContactJacRange_operator_index_hknpStreamContactSolver(const PointerArray* array, int i)
{
    return array->data + i;
}
}   // namespace ns_hkArrayBase_hknpCsContactJacRange_operator_index_hknpStreamContactSolver

// @f4 0x1416d17d0  Havok/common/base/container/array/hkarray.inl:13
namespace ns_hkArrayBase_hknpCsContactJacRange_operator_index_hknpStreamContactSolver_2 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCsContactJacRange
{
    uint8_t unknown000[0x50];
};

struct hkArrayBasehknpCsContactJacRange
{
    hknpCsContactJacRange* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hknpCsContactJacRange& hkArrayBase_hknpCsContactJacRange_operator_index_hknpStreamContactSolver_2(hkArrayBasehknpCsContactJacRange* const object, int i)
{
    return object->m_data[i];
}
}   // namespace ns_hkArrayBase_hknpCsContactJacRange_operator_index_hknpStreamContactSolver_2

// @f4 0x1416d17e0  Havok/common/base/types/hkBaseTypes.h:759
namespace ns_hkEnum_operator_enum_hknpManifoldBase_ManifoldType {
// src: PC_PDB_2019 0x1416d17e0  hkPadSpu<hknpModifierManager*>::operator->
struct hkPadSpu
{
    uint8_t value;            // 0x00
    unsigned int operator->() const;
};

unsigned int hkPadSpu::operator->() const
{
    return value;
}
}   // namespace ns_hkEnum_operator_enum_hknpManifoldBase_ManifoldType

// @f4 0x1416d17f0  Havok/common/base/types/hkBaseTypes.h:883
namespace ns_hkPadSpu_hknpModifierManager_operator_cast_hknpModifierManager {
// src: PC_PDB_2019 0x1416d17f0  hkPadSpu<hknpModifierManager*>::operator hknpModifierManager*
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkPadSpu::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkPadSpu_hknpModifierManager_operator_cast_hknpModifierManager

// @f4 0x1416d1800  Havok/common/base/types/hkBaseTypes.h:878
namespace ns_hkPadSpu_hknpModifierManager_operator_arrow {
// src: PC_PDB_2019 0x1416d1800  hkPadSpu<hknpModifierManager*>::operator->
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* hkPadSpu_hknpModifierManager_operator_arrow() const;
};

void* hkPadSpu::hkPadSpu_hknpModifierManager_operator_arrow() const
{
    return ptr;
}
}   // namespace ns_hkPadSpu_hknpModifierManager_operator_arrow

// @f4 0x1416d1810  Havok/common/base/container/blockstream/hkblockstream.inl:193
namespace ns_hkBlockStream_Modifier_access {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkBlockStream_Modifier_access();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkBlockStream_Modifier_access()
{
    return form;
}
}   // namespace ns_hkBlockStream_Modifier_access

// @f4 0x1416d1820  Havok/common/base/container/blockstream/hkBlockStreamBaseIterators.inl:370
namespace ns_hkBlockStreamBase_Modifier_access {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkBlockStreamBase_Modifier_access();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkBlockStreamBase_Modifier_access()
{
    return form;
}
}   // namespace ns_hkBlockStreamBase_Modifier_access

// @f4 0x1416d1830  Havok/common/base/container/blockstream/hkBlockStreamBaseIterators.inl:53
namespace ns_hkBlockStreamBase_Reader_access {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkBlockStreamBase_Reader_access();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkBlockStreamBase_Reader_access()
{
    return form;
}
}   // namespace ns_hkBlockStreamBase_Reader_access

// @f4 0x1416d1840  Havok/physics/physics/dynamics/solver/hknpConstraintSolver.h:319
void hknpCsContactJacWriter_SolveStateInfo_add(int* object, int count, int maximum)
{
    *object += count;
    if (object[1] > maximum)
        maximum = object[1];
    object[1] = maximum;
}

// @f4 0x1416d1850  Havok/common/base/math/vector/hkSimdFloat32.inl:90
// src: REASONED 0x1416d1850
//
// No name for this address survived in the symbol data. It is the four-wide float kernel of
// the engine's vector math: it multiplies two adjacent vectors and adds the running value,
// all four lanes at once, which is why it moves whole 16-byte values.

// A four-wide float vector: the engine keeps one per SSE register.
class Vector4
{
public:
    __m128 m_quad;
};

// Stores a * b + value back into value.
void hkSimdFloat32_addMul(Vector4* apResult, const Vector4* apA, const Vector4* apB)
{
    apResult->m_quad = _mm_add_ps(_mm_mul_ps(apA->m_quad, apB->m_quad), apResult->m_quad);
}

// @f4 0x1416d1860  Havok/common/base/container/blockstream/hkblockstream.inl:131
namespace ns_hkBlockStream_Reader_advanceAndAccessNext_uchar {
// src: PC_PDB_2019 0x1416d1860
namespace hkBlockStreamBase
{
	class Reader
	{
	public:
		char m_pad0[8];
		const char* m_pData;
		char m_pad10[4];
		int m_iCount;

		const void* Advance(int numBytes);

	protected:
		const void* advanceToNewBlock();
	};
}

// src: PC_PDB_2019 0x1416d1860
const void* hkBlockStreamBase::Reader::Advance(int thisElemSize)
{
	if (--m_iCount > 0)
	{
		const char* pNew = m_pData + thisElemSize;
		m_pData = pNew;
		return pNew;
	}
	return advanceToNewBlock();
}
}   // namespace ns_hkBlockStream_Reader_advanceAndAccessNext_uchar

// @f4 0x1416d1880  Havok/common/base/container/blockstream/hkBlockStreamBaseIterators.inl:31
namespace ns_hkBlockStreamBase_Reader_advanceAndAccessNext {
class hkBlockStreamBase
{
public:
    class Block;

    class Reader
    {
    public:
        const void* advanceAndAccessNext(int thisElemSize);

        const Block* m_currentBlock;              // 0x00
        const char* m_currentByteLocation;        // 0x08
        int m_numElementsToReadInOtherBlocks;     // 0x10
        int m_numElementsToReadInThisBlock;       // 0x14

    protected:
        const void* advanceToNewBlock();
    };
};

// src: PC_PDB_2019 0x1416d1880
const void* hkBlockStreamBase::Reader::advanceAndAccessNext(int thisElemSize)
{
    if (--m_numElementsToReadInThisBlock > 0)
    {
        const char* nextLocation = m_currentByteLocation + thisElemSize;
        m_currentByteLocation = nextLocation;
        return nextLocation;
    }
    return advanceToNewBlock();
}
}   // namespace ns_hkBlockStreamBase_Reader_advanceAndAccessNext

// @f4 0x1416d18a0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2553
namespace ns_StreamContactSolver_allocateTemps {
class hkBlockStreamBase {
public:
    class Stream {
    public:
        void* m_allocator;
        int m_numTotalElements;
    };

    class Writer {
    public:
        Stream* m_blockStream;
        void* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        void* unk18;
        void* unk20;

        void batchReserveAndAdvance(int numElements, int elementSize);
    };

    class Range {
    public:
        void* m_startBlock;
        uint16_t m_startByteOffset;
        uint16_t m_startBlockNumElements;
        int m_numElements;

        void setStartPoint(const Writer* writer)
        {
            void* block = writer->m_currentBlock;
            uint16_t byteOffset = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteOffset = byteOffset;
            m_startBlockNumElements = blockNumElems;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);
    };
};

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {
};

class hknpCsJacAndTempsRange {
public:
    uint8_t m_jacobians[0x30];
    hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
    int m_numTempBytes;
    int m_numManifolds;
    uint64_t unk48;
};

namespace StreamContactSolver {
    void allocateTemps(hknpCsContactJacRange* jacRange, hknpCsUint8Writer* writer);
}

// Reserves the solver temporaries of a jacobian range in the writer, adding the per-block overhead
// for every block boundary the reservation crosses.
// src: PC_PDB_2019 0x1416d18a0
void StreamContactSolver::allocateTemps(hknpCsContactJacRange* jacRange, hknpCsUint8Writer* writer)
{
    int stateSizeBytes = jacRange->m_numManifolds * 4 + 4;
    int bytes = writer->m_currentByteLocation + jacRange->m_numTempBytes;
    int extraBytes = 0;
    int numBlocks = bytes / 0xfe0;
    while (numBlocks > 0) {
        bytes += numBlocks * (stateSizeBytes - 0xfe0);
        extraBytes += numBlocks * stateSizeBytes;
        numBlocks = bytes / 0xfe0;
    }
    hkBlockStreamBase::Range* range = &jacRange->m_tempsRange;
    range->setStartPoint(writer);
    writer->batchReserveAndAdvance((jacRange->m_numTempBytes + extraBytes) / 4, 4);
    range->setEndPoint(writer);
}
}   // namespace ns_StreamContactSolver_allocateTemps

// @f4 0x1416d1ae0  Havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolverhelper.h:41
extern void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock();

void StreamContactSolver_WriterHelperContig_begin(void* apArg1, int apArg2, void*& apArg3)
{
    int size = ((fields::hknpCsContactJacWriter *)apArg1)->m_currentByteLocation;
    int offset = size + apArg2;
    if (offset <= 0xfe0)
    {
        void* block = *(void* *)&((fields::hknpCsContactJacWriter *)apArg1)->m_currentBlock;
        block = (uint8_t*)block + 0x20 + size;
        apArg3 = block;
    }
    else
    {
        apArg3 = hkBlockStreamBase_Writer_allocateAndAccessNewBlock();
    }
}

// @f4 0x1416d4980  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:206
namespace ns_StreamContactSolver_firePostBuildModifiers {
class hknpSimulationThreadContext;
class hknpModifierManager;

struct hknpStreamContactJacobian
{
	hkUint8 m_flags;
	char pad1[0x17];
	float m_clipMaxImpulse;
};

class hknpModifier
{
public:
	virtual ~hknpModifier();
	virtual void getEnabledFunctions();
	virtual void manifoldCreatedCallback();
	virtual void manifoldProcessCallback();
	virtual void manifoldDestroyedCallback();
	virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tc, const hknpSolverInfo& solverInfo,
		const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache,
		const hknpManifold* manifold, hknpStreamContactJacobian* jacobian, int manifoldIndex);
};

class hknpModifierManager
{
public:
	enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 1 };

	struct ModifierEntry
	{
		hkUint32 m_enabledFunctions;
		hknpModifier* m_modifier;
	};

	struct ModifierEntries
	{
		hkUint32 m_allEnabledFlags;
		int m_numModifiers;
		ModifierEntry m_entries[16];
		char pad108[8];
	};

	__forceinline bool isFunctionRegistered(FunctionType f, hkUint32 flags) const
	{
		return (m_modifiersPerFunction[f].m_allEnabledFlags & flags) != 0;
	}

	ModifierEntries m_modifiersPerFunction[5];
};

class hknpSimulationThreadContext
{
public:
	char pad0[0x30];
	hknpModifierManager* m_modifierManager;
};

namespace StreamContactSolver
{
	void firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan, const hknpSolverInfo& si,
		const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB, hknpStreamContactJacobian* jh,
		hknpManifoldCollisionCache* cache, unsigned int bodyFlags);
}

// src: PC_PDB_2019 0x1416d4980
void StreamContactSolver::firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan, const hknpSolverInfo& si,
	const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB, hknpStreamContactJacobian* jh,
	hknpManifoldCollisionCache* cache, unsigned int bodyFlags)
{
	if (modMan->isFunctionRegistered(hknpModifierManager::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, bodyFlags))
	{
		const hknpModifierManager::ModifierEntries& modifiersPerFunction = tc->m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
		int uniqueIterator = 0;
		do
		{
			const hknpModifierManager::ModifierEntry& entry = modifiersPerFunction.m_entries[uniqueIterator];
			if (entry.m_enabledFunctions & bodyFlags)
			{
				entry.m_modifier->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold, jh, 0);
			}
		} while (++uniqueIterator < modifiersPerFunction.m_numModifiers);

		if (jh->m_clipMaxImpulse <= 1.8446726e+019f)
		{
			jh->m_flags &= ~0x08;
		}
	}
}
}   // namespace ns_StreamContactSolver_firePostBuildModifiers

// @f4 0x1416d4a70  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactJacobianUtil.h:244
namespace ns_StreamContactSolver_firePostSolveModifiers {
class hknpSimulationThreadContext;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;

    hknpBodyId() {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    void operator=(const hknpBodyId& other) { m_serialAndIndex = other.m_serialAndIndex; }
};

struct hknpJacobianModifierHeader
{
    hkUint32 m_enabledFlags;
};

extern "C" const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

struct hknpStreamContactJacobian
{
    enum ModifierType
    {
        MOD_POST_SOLVE = 4,
        MOD_POST_SOLVE_CLIPPED = 8,
        MOD_IMPULSE_CLIPPED_EVENT = 16
    };

    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
    hkUint8 m_frictionType;
    hkUint8 m_modTypes;
    hkUint8 m_manifoldType;
    hkUint8 m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    char pad10[0x28];
    hknpManifoldCollisionCache* m_manifoldCache;

    __forceinline const hknpJacobianModifierHeader* getJacModHdr() const
    {
        const int offset = (m_numPoints + 2) * 32 + StreamContactSolver_sizeoOfJacFriction_frictionDataSize[m_frictionType];
        return reinterpret_cast<const hknpJacobianModifierHeader*>(reinterpret_cast<const char*>(this) + offset);
    }
};

class hknpModifier
{
public:
    struct ContactSolverCallbackInput
    {
        const hknpStreamContactJacobian* m_contactJacobian;
        const hknpStreamContactJacobian* m_contactJacobianInMainMemory;
        hknpManifoldCollisionCache* m_collisionCache;
        int m_manifoldIndex;
        hkUint32 m_wasImpulseClipped;
    };

    virtual ~hknpModifier();
    virtual void getEnabledFunctions();
    virtual void manifoldCreatedCallback();
    virtual void manifoldProcessCallback();
    virtual void manifoldDestroyedCallback();
    virtual void postContactJacobianSetup();
    virtual void postContactJacobianReused();
    virtual void postContactSolve(const hknpSimulationThreadContext& tc,
        const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, float frictionFraction);
    virtual void postContactSolveImpulseClipped(const hknpSimulationThreadContext& tc,
        const ContactSolverCallbackInput& input, const float& sumUnclipped, const float& sumClipped);
};

class hknpModifierManager
{
public:
    enum FunctionType { FUNCTION_POST_SOLVE = 2, FUNCTION_POST_SOLVE_CLIPPED = 3 };

    struct ModifierEntry
    {
        hkUint32 m_enabledFunctions;
        hknpModifier* m_modifier;
    };

    // Q14: Traverse the entries using the address of each modifier pointer.
    class UniqueIterator
    {
    public:
        __forceinline explicit UniqueIterator(const ModifierEntry& entry) : m_modifier(&entry.m_modifier) {}

        __forceinline hkUint32 getEnabledFlags() const
        {
            const char* member = reinterpret_cast<const char*>(m_modifier);
            const ModifierEntry* entry = reinterpret_cast<const ModifierEntry*>(member - offsetof(ModifierEntry, m_modifier));
            return entry->m_enabledFunctions;
        }

        __forceinline hknpModifier* operator->() const { return *m_modifier; }

        __forceinline void advance()
        {
            const char* member = reinterpret_cast<const char*>(m_modifier);
            m_modifier = reinterpret_cast<hknpModifier* const*>(member + sizeof(ModifierEntry));
        }

    private:
        hknpModifier* const* m_modifier;
    };

    struct ModifierEntries
    {
        hkUint32 m_allEnabledFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    __forceinline bool isFunctionRegistered(FunctionType function, hkUint32 flags) const
    {
        return (getModifierEntries(function).m_allEnabledFlags & flags) != 0;
    }

    __forceinline const ModifierEntries& getModifierEntries(FunctionType function) const
    {
        return function == FUNCTION_POST_SOLVE ? m_postSolveModifiers : m_postSolveClippedModifiers;
    }

    char pad0[0x220];
    ModifierEntries m_postSolveModifiers;
    ModifierEntries m_postSolveClippedModifiers;
};

struct hkCommand
{
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
};

struct hknpContactImpulseClippedEvent : hkCommand
{
    __forceinline void initialize(hknpBodyId bodyA, hknpBodyId bodyB,
        const hknpModifier::ContactSolverCallbackInput& input)
    {
        m_jacobian = input.m_contactJacobian;
        m_bodyIds[0] = bodyA;
        // Q14: Read the manifold index between the body ID assignments.
        const hkUint8 manifoldIndex = hkUint8(input.m_manifoldIndex);
        m_bodyIds[1] = bodyB;
        m_filterBits = 0;
        m_primaryType = 2;
        m_secondaryType = 3;
        m_manifoldIndex = manifoldIndex;
        m_sizePaddedTo16 = sizeof(*this);
        m_contactSolverType = 0;
    }

    hknpBodyId m_bodyIds[2];
    const hknpStreamContactJacobian* m_jacobian;
    hkUint8 m_manifoldIndex;
    hkUint8 m_contactSolverType;
};

class hkBlockStreamCommandWriter
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void exec(const hkCommand& command, int size);
};

class hknpSimulationThreadContext
{
public:
    char pad0[0x30];
    hknpModifierManager* m_modifierManager;
    char pad38[0x368];
    hkBlockStreamCommandWriter* m_commandWriter;

    __forceinline void execCommand(const hkCommand& command, int size) const
    {
        m_commandWriter->exec(command, size);
    }
};

namespace StreamContactSolver
{
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        hkUint32 wasClipped;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    void firePostSolveModifiers(const hknpSimulationThreadContext& tc, const hknpStreamContactJacobian* jh,
        const hknpStreamContactJacobian* jhInMainMemory, const ImpulseClipper& clipper, const SolveStateHdr* state);
}

// src: PC_PDB_2019 0x1416d4a70
void StreamContactSolver::firePostSolveModifiers(const hknpSimulationThreadContext& tc,
    const hknpStreamContactJacobian* jh, const hknpStreamContactJacobian* jhInMainMemory,
    const ImpulseClipper& clipper, const SolveStateHdr* state)
{
    const hkUint8 modTypes = jh->m_modTypes;
    if (modTypes < hknpStreamContactJacobian::MOD_POST_SOLVE)
        return;

    const hknpJacobianModifierHeader* jmh = jh->getJacModHdr();
    hknpModifier::ContactSolverCallbackInput callbackInput;
    callbackInput.m_contactJacobian = jh;
    callbackInput.m_contactJacobianInMainMemory = jhInMainMemory;
    callbackInput.m_collisionCache = jh->m_manifoldCache;
    callbackInput.m_manifoldIndex = 0;
    callbackInput.m_wasImpulseClipped = clipper.wasClipped;

    if ((modTypes & hknpStreamContactJacobian::MOD_POST_SOLVE_CLIPPED) && callbackInput.m_wasImpulseClipped)
    {
        const hknpModifierManager& manager = *tc.m_modifierManager;
        const hknpModifierManager::FunctionType function = hknpModifierManager::FUNCTION_POST_SOLVE_CLIPPED;
        if (manager.isFunctionRegistered(function, jmh->m_enabledFlags))
        {
            const hknpModifierManager::ModifierEntries& entries = manager.getModifierEntries(function);
            int modifierIndex = 0;
            hknpModifierManager::UniqueIterator uniqueIterator(entries.m_entries[0]);
            do
            {
                const hkUint32 enabledFlags = uniqueIterator.getEnabledFlags();
                if (enabledFlags & jmh->m_enabledFlags)
                {
                    uniqueIterator->postContactSolveImpulseClipped(tc, callbackInput, clipper.sumUnclipped, clipper.sumClipped);
                }
                uniqueIterator.advance();
            } while (++modifierIndex < entries.m_numModifiers);
        }
    }

    if ((jh->m_modTypes & hknpStreamContactJacobian::MOD_IMPULSE_CLIPPED_EVENT)
        && jh->m_manifoldType == 2 && clipper.wasClipped)
    {
        hknpContactImpulseClippedEvent event;
        event.initialize(jh->m_bodyA, jh->m_bodyB, callbackInput);
        tc.execCommand(event, sizeof(event));
    }

    if (jh->m_modTypes & hknpStreamContactJacobian::MOD_POST_SOLVE)
    {
        const hknpModifierManager& manager = *tc.m_modifierManager;
        const hknpModifierManager::FunctionType function = hknpModifierManager::FUNCTION_POST_SOLVE;
        if (manager.isFunctionRegistered(function, jmh->m_enabledFlags))
        {
            hkVector4f contactImpulses;
            contactImpulses.setZero();
            const float* normalImpulses = &state->firstNormalImpulse;
            switch (jh->m_numPoints)
            {
            case 0: break;
            case 1: contactImpulses.load<1>(normalImpulses); break;
            case 2: contactImpulses.load<2>(normalImpulses); break;
            case 3: contactImpulses.load<3>(normalImpulses); break;
            default: contactImpulses.load<4, HK_IO_NATIVE_ALIGNED>(normalImpulses); break;
            }

            const hknpModifierManager::ModifierEntries& entries = manager.getModifierEntries(function);
            int modifierIndex = 0;
            hknpModifierManager::UniqueIterator uniqueIterator(entries.m_entries[0]);
            do
            {
                const hkUint32 enabledFlags = uniqueIterator.getEnabledFlags();
                if (enabledFlags & jmh->m_enabledFlags)
                {
                    uniqueIterator->postContactSolve(tc, callbackInput, contactImpulses, state->frictionFraction);
                }
                uniqueIterator.advance();
            } while (++modifierIndex < entries.m_numModifiers);
        }
    }
}
}   // namespace ns_StreamContactSolver_firePostSolveModifiers

// @f4 0x1416d4f70  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2970
namespace ns_StreamContactSolver_getJacCrossGridTarget {
class hknpCsContactJacGrid;
class hknpCsContactJacWriter;
class hknpSimulationThreadContext;
struct hknpStreamContactJacobian;
namespace StreamContactSolver { void getJacCrossGridTarget(hknpSimulationThreadContext * tc, hknpStreamContactJacobian const * jh, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid, hknpCsContactJacWriter *& writer, hknpCsContactJacGrid *& grid, int & linkIdx); }

extern uint8_t hknpSpaceSplitter_s_cellPairToLinkIdlookup;

// src: PC_PDB_2019 0x1416d4f70
void StreamContactSolver::getJacCrossGridTarget(hknpSimulationThreadContext * tc, hknpStreamContactJacobian const * jh, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid, hknpCsContactJacWriter *& writer, hknpCsContactJacGrid *& grid, int & linkIdx)
{
    uint8_t * a1 = (uint8_t *)tc;
    uint8_t * a2 = (uint8_t *)jh;
    uint8_t * a3 = (uint8_t *)fixedWriter;
    uint8_t * a4 = (uint8_t *)fixedGrid;
    uint8_t * a5 = (uint8_t *)movingWriter;
    uint8_t * a6 = (uint8_t *)movingGrid;
    uint8_t ** a7 = (uint8_t **)&writer;
    uint8_t ** a8 = (uint8_t **)&grid;
    int * a9 = (int *)&linkIdx;
    uint32_t cellIdxA;
    uint32_t v2;
    int64_t v3;
    int64_t v4;

    v3 = *(int64_t *)(*(int64_t *)a1 + 0xe0);
    v4 = *(int64_t *)(*(int64_t *)a1 + 0x20);
    cellIdxA = *(uint8_t *)((int64_t)*(int *)(v4 + 0x68 + (int64_t)*(int *)(a2 + 8) * 0x90) * 0x80 + 0x3e + v3);
    v2 = *(uint8_t *)((int64_t)*(int *)(v4 + 0x68 + (int64_t)*(int *)(a2 + 0xc) * 0x90) * 0x80 + 0x3e + v3);
    *a7 = a3;
    *a8 = a4;
    if (cellIdxA != 0xff) {
        if (v2 == 0xff) {
            *a9 = (uint32_t)cellIdxA;
            return;
        }
        *a7 = a5;
        *a8 = a6;
        v2 = (&hknpSpaceSplitter_s_cellPairToLinkIdlookup)[(uint64_t)(v2 + 1 & 0xff) * 0x11 + (uint64_t)(cellIdxA + 1 & 0xff)];
    }
    *a9 = (uint32_t)v2;
    return;
}
}   // namespace ns_StreamContactSolver_getJacCrossGridTarget

// @f4 0x1416d5470  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:544
namespace ns_StreamContactSolver_SolveStateHdr_init {
typedef uint32_t hkUint32;

namespace hkString
{
    inline void memSet4(void* dst, int numWords)
    {
        hkUint32* d = static_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; i--)
        {
            *(d++) = 0;
        }
    }
}

namespace StreamContactSolver
{
    struct SolveStateHdr
    {
        void init(int numPoints);

        float frictionFraction;
        float firstNormalImpulse;
    };

    // Clears the header word and one impulse per contact point.
    // src: PC_PDB_2019 0x1416d5470
    void SolveStateHdr::init(int numPoints)
    {
        int numBytes = int(sizeof(float)) * numPoints + int(sizeof(float));
        hkString::memSet4(this, numBytes / 4);
    }
}
}   // namespace ns_StreamContactSolver_SolveStateHdr_init

// @f4 0x1416d55f0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolverBase.inl:29
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpStreamContactSolverTypes_BuildConfig_initConfig {
#define HK_DISABLE_MATH_CONSTRUCTORS


template <int I0> struct hknpPaddedManifold;

// src: PDB 1.10.155 (the instance hknpPaddedManifold<0>, base, the members used, at their offsets, the size, 0x100, gaps named by their offset)
template <>
struct hknpPaddedManifold<0> : public hknpManifoldBase
{
    unsigned char unknown080[0x10];
    hkEnum<enum hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType;
    unsigned char unknown091[0x2f];
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    unsigned char unknown0e0[0x20];
};


namespace hknpBodyQuality
{
    enum FlagsEnum;
}
namespace hknpCollisionCacheType
{
    enum Enum;
}


namespace hkBlockStreamBase
{
    struct Block;
}


namespace hknpStreamContactSolverTypes
{
    // src: PDB 1.10.155 (the constructor, the members used, at their offsets, the size, 0xd0, gaps named by their offset)
    struct BuildConfig
    {
        BuildConfig();

        hkVector4f m_comA;
        hkVector4f m_comB;
        hkRotationf m_orientA;
        hkRotationf m_orientB;
        hkSimdFloat32 m_linearRecoveryVel;
        hkSimdFloat32 m_exponentialRecoveryVel;
        hkHalf m_maxImpulse;
        unsigned char m_clipImpulseFraction;
        hkHalf m_friction;
        hkHalf m_staticFrictionExtra;
        hkHalf m_frictionRhsMultiplier;
        hknpCollisionFlags m_bodyFlags;
        unsigned short m_qualityFlags;
        const hknpModifierManager* m_modManager;
        const hknpSimulationThreadContext* m_tc;
        unsigned char unknown0c8[0x8];

        void initConfig(const hknpManifold& manifold, float linRecVel, float expRecVel, const hknpSimulationThreadContext& tc, const hknpManifoldCollisionCache& cache);
    };
}

// src: PC_PDB_2019 0x1416d55f0
void hknpStreamContactSolverTypes::BuildConfig::initConfig(const hknpManifold& manifold, float linRecVel, float expRecVel, const hknpSimulationThreadContext& tc, const hknpManifoldCollisionCache& cache)
{
    const hknpModifierManager* modManager = tc.m_modifierManager; // Q14: the modifier manager read from the thread context, kept for the bytes (the PDB lists no such local; read at its use instead, the target DIFFERS)
    const unsigned short qualityFlags = cache.m_qualityFlagsOrTriggerFlags.get(); // Q14: the quality flags read from the cache, kept for the bytes (the PDB lists no such local; read at each use instead, the target DIFFERS)
    const hknpCollisionFlags bodyFlags = cache.m_collisionFlags; // Q14: the collision flags read from the cache, kept for the bytes (the PDB lists no such local; read at each use instead, the target DIFFERS)

    switch (manifold.m_manifoldType)
    {
    case hknpManifoldBase::TYPE_NORMAL:
        m_maxImpulse = cache.m_maxImpulse;
        m_clipImpulseFraction = cache.m_fractionOfClippedImpulseToApply;
        m_friction = cache.m_friction;
        m_staticFrictionExtra = cache.m_staticFrictionExtra;
        m_frictionRhsMultiplier = cache.m_manifoldSolverInfo.m_frictionRhsMultiplier;
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;
    case hknpManifoldBase::TYPE_TRIGGER:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 0xff;
        m_friction.setZero();
        m_staticFrictionExtra.setZero();
        m_frictionRhsMultiplier.setZero();
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;
    case hknpManifoldBase::TYPE_TOI:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 0xff;
        m_friction = cache.m_friction;
        m_staticFrictionExtra = cache.m_staticFrictionExtra;
        m_frictionRhsMultiplier = cache.m_manifoldSolverInfo.m_frictionRhsMultiplier;
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;
    case hknpManifoldBase::TYPE_DISABLED:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 0xff;
        m_friction.setZero();
        m_staticFrictionExtra.setZero();
        m_frictionRhsMultiplier.setZero();
        m_bodyFlags.clear();
        m_qualityFlags = 0;
        break;
    }

    m_comA.add(manifold.m_comAOffset);
    m_comB.add(manifold.m_comBOffset);
    m_linearRecoveryVel.load<1>(&linRecVel);
    m_exponentialRecoveryVel.load<1>(&expRecVel);
    m_modManager = modManager;
    m_tc = &tc;
}
}   // namespace ns_hknpStreamContactSolverTypes_BuildConfig_initConfig
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416d5740  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2705
namespace ns_StreamContactSolver_initContactBuildingParams {
extern "C"
{
	extern const float real_42c80000;
	extern const float real_bd4ccccd;
}

// Havok collision-detection types of the streaming contact solver. Only the
// members this code reads are declared. Layouts: hknpCdBodyBase, hknpManifold,
// hknpMotion, BuildConfig and ConstraintState follow the 1.10.155 symbols.
// src: PDB 1.10.155


namespace hknpStreamContactSolverTypes
{
	struct BuildConfig
	{
		hkVector4f m_comA;                  // 0x00
		hkVector4f m_comB;                  // 0x10
		hkRotationf m_orientA;              // 0x20
		hkRotationf m_orientB;              // 0x50
		hkSimdFloat32 m_linearRecoveryVel;  // 0x80
		hkSimdFloat32 m_exponentialRecoveryVel; // 0x90
		hkHalf m_maxImpulse;                // 0xa0
		unsigned char m_clipImpulseFraction;    // 0xa2
		hkHalf m_friction;                  // 0xa4
		hkHalf m_staticFrictionExtra;       // 0xa6
		hkHalf m_frictionRhsMultiplier;     // 0xa8
		hknpCollisionFlags m_bodyFlags;     // 0xac
		unsigned short m_qualityFlags;      // 0xb0
		const hknpModifierManager* m_modManager;            // 0xb8
		const hknpSimulationThreadContext* m_tc;            // 0xc0
	};

	struct ConstraintState
	{
		hkVector4f m_invInertiaA;           // 0x00
		hkVector4f m_invInertiaB;           // 0x10
		hkVector4f* m_integratedFrictionRhs;    // 0x20
		float* m_distanceOffsets;           // 0x28
		float* m_prevFrameRhss;             // 0x30
		float* m_appliedImpulses;           // 0x38
	};
}

namespace StreamContactSolver
{
	// src: PC_PDB_2019 0x1416d5740
	void initContactBuildingParams(
		const hknpManifold& manifold,
		const hknpSolverInfo& solverInfo,
		const hknpModifierManager* modifierManager,
		float frictionIn,
		float maxImpulseIn,
		float clipImpulseFractionIn,
		hknpCollisionFlags bodyFlagsIn,
		unsigned short bodyQualityFlagsIn,
		const hknpBody* bodyA,
		const hknpMotion* motionA,
		const hknpMaterial* childMaterialA,
		const hknpBody* bodyB,
		const hknpMotion* motionB,
		const hknpMaterial* childMaterialB,
		hkVector4f* frictionRhsBuffer,
		float* distancesOfssetBuffer,
		float* prevRhsBuffer,
		float* prevImpulsesBuffer,
		hknpStreamContactSolverTypes::BuildConfig& bcfgOut,
		hknpStreamContactSolverTypes::ConstraintState& csOut,
		hknpCdBodyBase& cdBodyAOut,
		hknpCdBodyBase& cdBodyBOut)
	{
		// friction is kept as a half float and used by two of the types
		hkHalf maxImpulse;
		maxImpulse = maxImpulseIn;
		hkHalf friction;
		friction = frictionIn;

		bcfgOut.m_comA = motionA->m_centerOfMassAndMassFactor;
		bcfgOut.m_comB = motionB->m_centerOfMassAndMassFactor;

		hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionA->m_orientation, bcfgOut.m_orientA);
		hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionB->m_orientation, bcfgOut.m_orientB);

		switch (manifold.m_manifoldType.val())
		{
		case hknpManifoldBase::TYPE_NORMAL:
			bcfgOut.m_maxImpulse = maxImpulse;
			bcfgOut.m_clipImpulseFraction = (unsigned char)(clipImpulseFractionIn * 0.003921569f);
			bcfgOut.m_friction = friction;
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags = bodyFlagsIn;
			bcfgOut.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case hknpManifoldBase::TYPE_TRIGGER:
			bcfgOut.m_maxImpulse.setStorage(0);
			bcfgOut.m_clipImpulseFraction = 0xFF;
			bcfgOut.m_friction.setStorage(0);
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags = bodyFlagsIn;
			bcfgOut.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case hknpManifoldBase::TYPE_TOI:
			bcfgOut.m_maxImpulse.setStorage(0);
			bcfgOut.m_clipImpulseFraction = 0xFF;
			bcfgOut.m_friction = friction;
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags = bodyFlagsIn;
			bcfgOut.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case hknpManifoldBase::TYPE_DISABLED:
			bcfgOut.m_maxImpulse.setStorage(0);
			bcfgOut.m_clipImpulseFraction = 0xFF;
			bcfgOut.m_friction.setStorage(0);
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags.clear();
			bcfgOut.m_qualityFlags = 0;
			break;
		}

		bcfgOut.m_comA.add(manifold.m_comAOffset);
		hknpStreamContactSolverTypes::BuildConfig* __restrict bcfgPtr = &bcfgOut;
		bcfgPtr->m_comB.add(manifold.m_comBOffset);
		bcfgPtr->m_linearRecoveryVel.setFromFloat(real_42c80000);
		bcfgOut.m_exponentialRecoveryVel.setFromFloat(real_bd4ccccd);
		bcfgPtr->m_modManager = modifierManager;
		bcfgPtr->m_tc = nullptr;

		// The inverse inertia is stored as four half floats and is widened to a
		// vector by placing each half in the high end of its float lane.
		_mm_store_ps(reinterpret_cast<float*>(&csOut.m_invInertiaA), _mm_castsi128_ps(_mm_unpacklo_epi16(
			_mm_setzero_si128(),
			_mm_castps_si128(_mm_castpd_ps(_mm_load_sd((const double*)&motionA->m_inverseInertia[0]))))));
		csOut.m_invInertiaB.getQuad() = _mm_castsi128_ps(_mm_unpacklo_epi16(
			_mm_setzero_si128(),
			_mm_castps_si128(_mm_castpd_ps(_mm_load_sd((const double*)&motionB->m_inverseInertia[0])))));

		hkVector4f invInertiaSum;
		invInertiaSum.setAdd(csOut.m_invInertiaA, csOut.m_invInertiaB);
		hkSimdFloat32 invInertia = invInertiaSum.getW();

		hkSimdFloat32 effMass;
		effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(invInertia);

		hkSimdFloat32 accPerSubStep;
		accPerSubStep.setFromFloat(solverInfo.m_nominalGravityLength);
		accPerSubStep.mul(solverInfo.m_subStepDeltaTime);
		effMass.mul(accPerSubStep);
		*prevImpulsesBuffer = effMass.getReal();

		csOut.m_integratedFrictionRhs = frictionRhsBuffer;
		csOut.m_distanceOffsets = distancesOfssetBuffer;
		csOut.m_prevFrameRhss = prevRhsBuffer;
		csOut.m_appliedImpulses = prevImpulsesBuffer;

		cdBodyAOut.m_body = bodyA;
		cdBodyAOut.m_rootShape = nullptr;
		cdBodyAOut.m_material = childMaterialA;
		cdBodyAOut.m_quality = nullptr;
		cdBodyAOut.m_motion = motionA;
		cdBodyAOut.m_shapeKey = 0xFFFFFFFF;

		cdBodyBOut.m_body = bodyB;
		cdBodyBOut.m_rootShape = nullptr;
		cdBodyBOut.m_material = childMaterialB;
		cdBodyBOut.m_quality = nullptr;
		cdBodyBOut.m_motion = motionB;
		cdBodyBOut.m_shapeKey = 0xFFFFFFFF;
	}
}
}   // namespace ns_StreamContactSolver_initContactBuildingParams

// @f4 0x1416d5af0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolverBase.inl:18
namespace ns_hknpStreamContactSolverTypes_BuildConfig_initMotion {
extern const __m128 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0;
extern const __m128 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1;
extern const __m128 g_vectorfConstants_29_m128_f32_0;


namespace hknpStreamContactSolverTypes {
struct BuildConfig {
    hkVector4f m_comA;
    hkVector4f m_comB;
    hkRotationf m_orientA;
    hkRotationf m_orientB;
    hkSimdFloat32 m_linearRecoveryVel;
    hkSimdFloat32 m_exponentialRecoveryVel;
    hkHalf m_maxImpulse;
    unsigned char m_clipImpulseFraction;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_frictionRhsMultiplier;
    unsigned int m_bodyFlags;
    unsigned short m_qualityFlags;
    const void* m_modManager;
    const void* m_tc;

    void initMotion(hknpMotion const* motionA, hknpMotion const* motionB);
};
}

static __forceinline void convertQuaternionToRotation(const hkQuaternionf& qi, hkRotationf& rotationOut)
{
    const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
    const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);

    hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(1, 0, 0, 1));
    hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(2, 2, 1, 1));
    tmp2 = _mm_mul_ps(tmp2, tmp3);

    hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(3, 3, 3, 2));
    hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(0, 1, 2, 2));
    tmp4 = _mm_mul_ps(tmp4, tmp5);

    hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);

    hkQuadFloat32 tmp6 = g_vectorfConstants_29_m128_f32_0;
    tmp6 = _mm_sub_ss(tmp6, tmp1);
    tmp6 = _mm_sub_ss(tmp6, tmp2);

    tmp2 = _mm_xor_ps(tmp2, hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
    tmp4 = _mm_xor_ps(tmp4, hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1);
    tmp4 = _mm_add_ss(tmp4, g_vectorfConstants_29_m128_f32_0);
    tmp3 = _mm_sub_ps(tmp4, tmp2);
    rotationOut.setColumn<0>((const hkVector4f&)tmp3);

    tmp2 = _mm_move_ss(tmp2, tmp1);
    tmp4 = _mm_xor_ps(tmp4, hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
    tmp4 = _mm_sub_ps(tmp4, tmp2);
    tmp4 = _mm_shuffle_ps(tmp4, tmp4, _MM_SHUFFLE(2, 3, 0, 1));
    rotationOut.setColumn<1>((const hkVector4f&)tmp4);

    tmp3 = _mm_movehl_ps(tmp3, tmp4);
    tmp3 = _mm_shuffle_ps(tmp3, tmp6, _MM_SHUFFLE(2, 0, 3, 1));
    rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

// src: PC_PDB_2019 0x1416d5af0
void hknpStreamContactSolverTypes::BuildConfig::initMotion(
    hknpMotion const* motionA, hknpMotion const* motionB)
{
    m_comA = motionA->m_centerOfMassAndMassFactor;
    m_comB = motionB->m_centerOfMassAndMassFactor;
    convertQuaternionToRotation(motionA->m_orientation, m_orientA);
    convertQuaternionToRotation(motionB->m_orientation, m_orientB);
}
}   // namespace ns_hknpStreamContactSolverTypes_BuildConfig_initMotion

// @f4 0x1416d5c20  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolverBase.inl:138
namespace ns_hknpStreamContactSolverTypes_ConstraintState_initState {

struct hknpManifoldCollisionCache
{
    char pad00[0x0b];
    uint8_t m_b;                    // 0x0b
    char pad0c[0x15 - 0x0c];
    uint8_t m_flags;                // 0x15
    char pad16[2];
    uint32_t m_count;               // 0x18
    char pad1c[0x3b - 0x1c];
    uint8_t m_numContactPoints;     // 0x3b
    char pad3c[4];
    hkVector4f m_integratedFrictionRhs;     // 0x40
};

namespace hknpStreamContactSolverTypes {

struct ConstraintState
{
    hkVector4f m_invInertiaA;
    hkVector4f m_invInertiaB;
    hkVector4f* m_integratedFrictionRhs;
    float* m_distanceOffsets;
    float* m_prevFrameRhss;
    float* m_appliedImpulses;

    void initState(hknpManifoldCollisionCache& cache);
};

static inline float* getImpulsesApplied(hknpManifoldCollisionCache& cache)
{
    int jacSize = 1 - (cache.m_flags & 1);
    int a = (((cache.m_count & 0xf) * 4 + 15) & ~15) * jacSize;
    int b = (cache.m_b + (cache.m_flags & 1) * 4) * 16;
    return (float*)((char*)&cache + (a + b));
}

static inline float* getPreviousFrameRhs(hknpManifoldCollisionCache& cache)
{
    int n = (cache.m_numContactPoints + 3) & ~3;
    return (float*)((char*)getImpulsesApplied(cache) + n * 8);
}

static inline float* getDistanceOffsets(hknpManifoldCollisionCache& cache)
{
    int n = (cache.m_numContactPoints + 3) & ~3;
    return (float*)((char*)getImpulsesApplied(cache) + n * 4);
}

// src: PC_PDB_2019 0x1416d5c20
void ConstraintState::initState(hknpManifoldCollisionCache& cache)
{
    m_integratedFrictionRhs = &cache.m_integratedFrictionRhs;
    m_distanceOffsets = getDistanceOffsets(cache);
    m_prevFrameRhss = getPreviousFrameRhs(cache);
    m_appliedImpulses = getImpulsesApplied(cache);
}

}
}   // namespace ns_hknpStreamContactSolverTypes_ConstraintState_initState

// @f4 0x1416d5fe0  Havok/physics/physics/dynamics/solver/hknpConstraintSolver.h:347
namespace ns_hknpCsContactJacRange_setEndPoint {
// hknpCsContactJacWriter: the solve-state info word is at +0x28.
struct hknpCsContactJacWriter {
    unsigned long long pad00;
    unsigned long long pad08;
    unsigned long long pad10;
    unsigned long long pad18;
    unsigned long long pad20;
    unsigned long long m_solveStateInfo;  // +0x28
};

// hknpCsContactJacRange: its own solve-state info copy is at +0x40.
struct hknpCsContactJacRange {
    unsigned long long pad00;
    unsigned long long pad08;
    unsigned long long pad10;
    unsigned long long pad18;
    unsigned long long pad20;
    unsigned long long pad28;
    unsigned long long pad30;
    unsigned long long pad38;
    unsigned long long m_solveStateInfo;  // +0x40
    void setEndPoint(const hknpCsContactJacWriter* it);
};

extern void hkBlockStreamBase_Range_setEndPoint(hknpCsContactJacRange* self, const hknpCsContactJacWriter* it);

// src: PC_PDB_2019 0x1416d5fe0
void hknpCsContactJacRange::setEndPoint(const hknpCsContactJacWriter* it)
{
    hkBlockStreamBase_Range_setEndPoint(this, it);
    m_solveStateInfo = it->m_solveStateInfo;
}
}   // namespace ns_hknpCsContactJacRange_setEndPoint

// @f4 0x1416d6360  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2253
namespace ns_StreamContactSolver_skipContact {
class hknpCsUint8Reader;
extern const void *hkBlockStreamBase_Reader_advanceToNewBlock(hknpCsUint8Reader *);
class hknpCsUint8Reader {
public:
  const void *m_currentBlock;
  const char *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks;
  int m_numElementsToReadInThisBlock;
  void advanceAndAccessNext(int size) {
    if (--m_numElementsToReadInThisBlock > 0)
      m_currentByteLocation += size;
    else
      hkBlockStreamBase_Reader_advanceToNewBlock(this);
  }
};
class hknpManifoldCollisionCache;
struct hknpStreamContactJacobian {
  unsigned char flags, solverFlags, numContactPoints, frictionType,
      modifierFlags;
  unsigned char bodyFlags, surfaceFlags, quality;
  unsigned bodyA, bodyB, motionA, motionB;
  float friction;
  unsigned material;
  __m128 normal;
  unsigned manifoldId;
  unsigned short indexA, indexB;
  const hknpManifoldCollisionCache* cache;
  void copyFrom(const hknpStreamContactJacobian &s) {
    flags = s.flags;
    solverFlags = s.solverFlags;
    numContactPoints = s.numContactPoints;
    frictionType = s.frictionType;
    modifierFlags = s.modifierFlags;
    bodyFlags = s.bodyFlags;
    surfaceFlags = s.surfaceFlags;
    quality = s.quality;
    bodyA = s.bodyA;
    bodyB = s.bodyB;
    motionA = s.motionA;
    motionB = s.motionB;
    friction = s.friction;
    material = s.material;
    normal = s.normal;
    manifoldId = s.manifoldId;
    indexA = s.indexA;
    indexB = s.indexB;
    cache = s.cache;
  }
  int sizeoOfJacModData() const {
    unsigned char f = modifierFlags;
    if (!f)
      return 0;
    const int firstVectorBytes = int((size_t(f) << 4) & 16);
    const int secondVectorBytes = int((size_t(f) << 3) & 16);
    return 16 + ((f & 28) ? 16 : 0) + firstVectorBytes + secondVectorBytes;
  }
};
extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];
namespace StreamContactSolver {
struct Stats;
// src: PC_PDB_2019 0x1416d6360
void skipContact(hknpCsUint8Reader &reader,
                 const hknpStreamContactJacobian *jac, Stats &) {
  const bool pathContig = !(jac->flags & 2);
  hknpStreamContactJacobian hdr_;
  if (!pathContig) {
    hdr_.copyFrom(*jac);
    reader.advanceAndAccessNext(sizeof(hdr_));
  }
  const hknpStreamContactJacobian *header = pathContig ? jac : &hdr_;
  for (int i = 0; i < jac->numContactPoints; ++i)
    if (!pathContig)
      reader.advanceAndAccessNext(32);
  if (header->frictionType && !pathContig)
    reader.advanceAndAccessNext(144);
  if (!pathContig) {
    if (header->modifierFlags)
      reader.advanceAndAccessNext(header->sizeoOfJacModData());
  } else {
    int sizeoOfJacModData = 0;
    int frictionSize = StreamContactSolver_sizeoOfJacFriction_frictionDataSize[header->frictionType];
    sizeoOfJacModData = header->sizeoOfJacModData();
    reader.advanceAndAccessNext((header->numContactPoints + 2) * 32 + frictionSize +
                   sizeoOfJacModData);
  }
}
} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_skipContact
