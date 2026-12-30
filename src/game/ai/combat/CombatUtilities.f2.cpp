// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "NiPoint2.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSScrapArray.h"
#include <new>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cfloat>
#include <cmath>
#include "Actor.h"
#include "shared/CombatRange.h"
#include "BSFixedString.h"
#include "shared/TESObjectWEAP.h"
#include "TESForm.h"
#include "shared/BGSPreloadable.h"
#include "NiAVObject.h"
#include "shared/ActorStance.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "TESFileContainer.h"
#include "NiPoint3A.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "OBJ_REFR.h"
#include "TESObjectREFR.h"
#include "stddef.h"
#include "types/TESObject.h"
#include "types/TESFullName.h"
#include "types/TESModel.h"
#include "types/DestructibleObjectData.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/Projectile.h"
#include "types/BGSKeyword.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraDataList.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TESObjectCELL.h"
#include "enums/BSContainer.h"

// @f4 0x1410aebd0  game/ai/combat/CombatUtilities.cpp:864
namespace ns_CombatUtilities_GetAngleToTarget {
struct Actor;
struct CombatController;

// The Actor vtable, of which only the heading accessor is used: it sits at 0x638. // src: reasoned
struct ActorVtbl
{
    char pad000[0x638];
    float (*GetHeading)(Actor* apSelf);
};

// Only the part of Actor this function reads. // src: PDB 1.10.155
struct Actor
{
    ActorVtbl* vtbl;                        // 0x000
    char pad008[0xc8];                      // 0x008
    __m128 location;                        // 0x0d0  position in the world, the first REFR_DATA field
    char pad0e0[0x248];                     // 0x0e0
    CombatController* pCombatController;    // 0x328
};

extern const float real_3f800000;   // 1.0f
extern const float real_40490fdb;   // pi
extern const float real_c0490fdb;   // -pi
extern const float real_358637bd;   // 1.0e-6f
extern float TWOPI_CombatUtilities;         // two pi

struct CombatUtilities
{
    static float GetAngleToTarget(Actor* apAttacker, Actor* apTarget, float& afDeltaX);
};

// Angle from the attacker's heading to the target's position, wrapped into -pi..pi. // src: PC_PDB_2019 0x1410aebd0
float CombatUtilities::GetAngleToTarget(Actor* apAttacker, Actor* apTarget, float& afDeltaX)
{
    afDeltaX = 0.0f;
    if (apAttacker == nullptr || apTarget == nullptr || apAttacker->pCombatController == nullptr)
        return 0.0f;

    // The heading of the line of sight, with the position read as the 16-byte value it is stored as.
    __m128 vDelta = _mm_sub_ps(apTarget->location, apAttacker->location);
    float dx = vDelta.m128_f32[0];
    float dy = vDelta.m128_f32[1];
    float dz = vDelta.m128_f32[2];
    float dy2 = dy * dy;
    float dz2 = dz * dz;
    float dx2 = dx * dx;
    float fLength = sqrtf(dy2 + dx2 + dz2);

    NiPoint3 movedir;
    if (fLength > real_358637bd)
    {
        float fInvLength = real_3f800000 / fLength;
        movedir.x = dx * fInvLength;
        movedir.y = dy * fInvLength;
        movedir.z = dz * fInvLength;
    }
    else
    {
        movedir.x = 0.0f;
        movedir.y = 0.0f;
        movedir.z = 0.0f;
    }

    float fAngleDelta = movedir.GetUnclampedZAngleFromVector() - apAttacker->vtbl->GetHeading(apAttacker);
    if (fAngleDelta == 0.0f)
        return fAngleDelta;
    if (fAngleDelta < 0.0f)
    {
        if (fAngleDelta <= real_c0490fdb)
            fAngleDelta += TWOPI_CombatUtilities;
    }
    else if (fAngleDelta > real_40490fdb)
    {
        fAngleDelta = TWOPI_CombatUtilities - fAngleDelta;
    }
    return fAngleDelta;
}
}   // namespace ns_CombatUtilities_GetAngleToTarget

// @f4 0x1410af070  game/ai/combat/CombatUtilities.cpp:1197
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_GetAngleToProjectedPoint {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float NI_HALF_PI_CombatUtilities;   // NI_HALF_PI
extern float TWOPI_CombatUtilities;   // TWOPI
extern const float real_40490fdb;   // pi

// Wraps the angle into (-pi, pi].
static __forceinline void NormalizeAngle(float& arfAngle)
{
    const float fTwoPi = TWOPI_CombatUtilities;
    const float fPi = real_40490fdb;
    if (arfAngle <= -3.1415927f)
        arfAngle = fTwoPi + arfAngle;
    else if (arfAngle > fPi)
        arfAngle -= fTwoPi;
}

// The angle wrapped into (-pi, pi].
static __forceinline float GetNormalizedAngle(float afAngle)
{
    NormalizeAngle(afAngle);
    return afAngle;
}

// The arcsine, clamped to its domain.
static __forceinline float NiASin(float afValue)
{
    if (afValue > -1.0f)
    {
        if (afValue < 1.0f)
            return asinf(afValue);
        return NI_HALF_PI_CombatUtilities;
    }
    return -NI_HALF_PI_CombatUtilities;
}

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    static NiPoint3 GetAngleToProjectedPoint(NiPoint3 aStartLocation, NiPoint3 aProjectedPoint);
};

// The pitch (x) and heading (z) from one point to another.
// src: PC_PDB_2019 0x1410af070
NiPoint3 CombatUtilities::GetAngleToProjectedPoint(NiPoint3 aStartLocation, NiPoint3 aProjectedPoint)
{
    NiPoint3 finalDirection = aProjectedPoint - aStartLocation;
    const float fZ = finalDirection.z;
    float fLength = sqrtf(finalDirection.x * finalDirection.x + finalDirection.y * finalDirection.y + finalDirection.z * finalDirection.z);
    if (fLength > 1e-06f)
    {
        const float fInverse = 1.0f / fLength;
        finalDirection.z *= fInverse;
        finalDirection.x *= fInverse;
        finalDirection.y *= fInverse;
    }
    else
    {
        finalDirection.x = 0.0f;
        finalDirection.y = 0.0f;
        finalDirection.z = 0.0f;
        fLength = 0.0f;
    }
    float fPitch = -NiASin(fZ / fLength);
    NormalizeAngle(fPitch);
    float fHeading = 0.0f;
    if (finalDirection.x != 0.0f || finalDirection.y != 0.0f)
        fHeading = finalDirection.GetUnclampedZAngleFromVector();
    return NiPoint3(fPitch, 0.0f, GetNormalizedAngle(fHeading));
}
}   // namespace ns_CombatUtilities_GetAngleToProjectedPoint
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410af320  game/ai/combat/CombatUtilities.cpp:1251
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_GetProjectedPointForTarget {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
extern int iAimingNumIterations_uValue_str;
extern const float DEG_45_CombatUtilities;

// The five scalar arguments occupy the same slots as the static member.
// @f4-second-body 0x1410afa50
float CombatUtilities_FindAngleOfProjectile(float afDeltaXY, float afDeltaZ, float afSpeed, float afGravity, bool abLargeRoot) {
  const float speedSquared = afSpeed * afSpeed;
  const float denominator = afGravity * afDeltaXY;
  const float discriminant =
      speedSquared * speedSquared -
      afGravity * (afGravity * afDeltaXY * afDeltaXY + 2.0f * afDeltaZ * speedSquared);
  if (discriminant > 0.0f) {
    const float root = sqrtf(discriminant);
    const float first = (speedSquared - root) / denominator;
    const float second = (speedSquared + root) / denominator;
    float selected;
    if (abLargeRoot)
      selected = first > second ? first : second;
    else
      selected = first < second ? first : second;
    return atanf(selected);
  }
  return DEG_45_CombatUtilities;
}

class CombatUtilities {
public:
  static NiPoint3 GetProjectedPointForTarget(NiPoint3 aStartLocation, NiPoint3 aTargetLocation,
                                             NiPoint3 aTargetVelocity, float afProjectileSpeed,
                                             float afProjectileGravity, bool abHighArc);
};

// src: PC_PDB_2019 0x1410af320
NiPoint3 CombatUtilities::GetProjectedPointForTarget(NiPoint3 aStartLocation, NiPoint3 aTargetLocation,
                                                     NiPoint3 aTargetVelocity, float afProjectileSpeed,
                                                     float afProjectileGravity, bool abHighArc) {
  int iNumIterations = iAimingNumIterations_uValue_str;
  if (aTargetVelocity.x == 0.0f && aTargetVelocity.y == 0.0f && aTargetVelocity.z == 0.0f)
    iNumIterations = 1;
  NiPoint3 kResult = aTargetLocation;
  if (afProjectileGravity == 0.0f) {
    for (int i = 0; i < iNumIterations; ++i) {
      float fDistance = (kResult - aStartLocation).Length();
      if (fDistance < 1.0f || fDistance > 8192.0f)
        break;
      float fTime = fDistance / afProjectileSpeed;
      kResult = aTargetLocation + aTargetVelocity * fTime;
    }
    return kResult;
  }
  float fAngle = 0.0f;
  for (int i = 0; i < iNumIterations; ++i) {
    NiPoint3 kDelta = kResult - aStartLocation;
    float fDeltaXY = kDelta.XYLength();
    float fDeltaZ = kDelta.z;
    if (fDeltaZ > 8192.0f || fDeltaXY < 1.0f || fDeltaXY > 8192.0f)
      break;
    fAngle = CombatUtilities_FindAngleOfProjectile(fDeltaXY, fDeltaZ, afProjectileSpeed, afProjectileGravity, abHighArc);
    float fTime = fDeltaXY / (cosf(fAngle) * afProjectileSpeed);
    kResult = aTargetLocation + aTargetVelocity * fTime;
  }
  float fDeltaXY = (kResult - aStartLocation).XYLength();
  kResult.z = aStartLocation.z + fDeltaXY * tanf(fAngle);
  return kResult;
}
}   // namespace ns_CombatUtilities_GetProjectedPointForTarget
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410afa50  game/ai/combat/CombatUtilities.cpp:940
extern const float DEG_45_CombatUtilities;

// addr: 0x1410afa50
// src: public symbol PC_PDB_2019 0x1410afa50
// CombatUtilities::FindAngleOfProjectile
float CombatUtilities_FindAngleOfProjectile(float afDeltaXY, float afDeltaZ, float afSpeed, float afGravity, bool abLargeRoot)
{
    float speedSq = afSpeed * afSpeed;
    float gx = afDeltaXY * afGravity;
    float discriminant = speedSq * speedSq - (afDeltaZ * 2.0f * (afSpeed * afSpeed) + gx * afDeltaXY) * afGravity;
    if (discriminant > 0.0f)
    {
        float root = sqrtf(discriminant);
        float inv = 1.0f / gx;
        float lowSlope = (speedSq - root) * inv;
        float highSlope = (root + speedSq) * inv;
        float slope;
        if (abLargeRoot)
            slope = lowSlope > highSlope ? lowSlope : highSlope;
        else
            slope = lowSlope < highSlope ? lowSlope : highSlope;
        return atanf(slope);
    }
    return DEG_45_CombatUtilities;
}

// @f4 0x1410afb10  game/ai/combat/CombatUtilities.cpp:959
namespace ns_CombatUtilities_FindAngleOfProjectile_NiPoint3 {
extern "C" {
extern float CombatUtilities_fWorldGravity;
float CombatUtilities_FindAngleOfProjectile(float length, float height, float angle, float scale, bool flag);
}

struct FloatVector3 {
    float x;
    float y;
    float z;
};

void CombatUtilities_FindAngleOfProjectile_NiPoint3(FloatVector3* akToTarget, float afSpeed, float afProjectileGravity, bool abHighArc)
{
    float y = akToTarget->y;
    float x = akToTarget->x;
    float z = akToTarget->z;
    akToTarget->z = 0.0f;
    float length = sqrtf(x * x + y * y);
    CombatUtilities_FindAngleOfProjectile(length, z, afSpeed, CombatUtilities_fWorldGravity * afProjectileGravity, abHighArc);
}
}   // namespace ns_CombatUtilities_FindAngleOfProjectile_NiPoint3

// @f4 0x1410afc50  game/ai/combat/CombatUtilities.cpp:997
namespace ns_CombatUtilities_ComputeProjectileTime_BGSProjectile {

// Projectile record data; field names are guesses.
class BGSProjectileData
{
public:
    uint32_t uiFlags;  // 0x00
    float fGravity;    // 0x04
};




class TESBoundObject : public TESObject
{
public:
    uint64_t uiUnknown20;  // 0x20 BoundData, layout not needed here
    uint64_t uiUnknown28;  // 0x28 BoundData, layout not needed here
    uint64_t uiUnknown30;  // 0x30 ObjectTemplate, layout not needed here
    uint64_t uiUnknown38;  // 0x38 ObjectTemplate, layout not needed here
    uint64_t uiUnknown40;  // 0x40 ObjectTemplate, layout not needed here
    uint64_t uiUnknown48;  // 0x48 ObjectTemplate, layout not needed here
    uint64_t uiUnknown50;  // 0x50 PreviewTransform, layout not needed here
    uint64_t uiUnknown58;  // 0x58 PreviewTransform, layout not needed here
    uint64_t uiUnknown60;  // 0x60 SoundTagComponent, layout not needed here
};





class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable,
                      public BGSDestructibleObjectForm
{
public:
    // Bit 17 forces a gravity of 1 (flag meaning unknown).
    bool IsFlag17Set() const { return (Data.uiFlags >> 17) & 1; }
    float GetGravity() const { return IsFlag17Set() ? 1.0f : Data.fGravity; }

    BGSProjectileData Data;  // 0xC0
};

extern SettingT<GameSettingCollection> fGrenadeHighArcSpeedMult;
extern float CombatUtilities_fWorldGravity;  // gravity scale (meaning guessed)
extern const float DEG_45_CombatUtilities;  // DEG_45 (45 degrees in radians), not bound in the symbol map

class CombatUtilities
{
public:
    static float FindAngleOfProjectile(float afDistance, float afHeight, float afSpeed, float afGravity, bool abHighArc)
    {
        float fAngle = DEG_45_CombatUtilities;
        float fSpeedSqr = afSpeed * afSpeed;
        float fRoot = fSpeedSqr * fSpeedSqr - afGravity * (afGravity * afDistance * afDistance + 2.0f * afHeight * fSpeedSqr);
        if (fRoot > 0.0f)
        {
            fRoot = sqrtf(fRoot);
            float fInverse = 1.0f / (afGravity * afDistance);
            float fLow = (fSpeedSqr - fRoot) * fInverse;
            float fHigh = (fSpeedSqr + fRoot) * fInverse;
            float fTangent;
            if (abHighArc)
                fTangent = fLow > fHigh ? fLow : fHigh;
            else
                fTangent = fLow < fHigh ? fLow : fHigh;
            fAngle = atanf(fTangent);
        }
        return fAngle;
    }

    static float ComputeProjectileTime(BGSProjectile* apProjectile, NiPoint3 aStartPoint, NiPoint3 aTargetedPoint,
                                       bool abHighArc, float afSpeed);
};

// src: PC_PDB_2019 0x1410afc50
float CombatUtilities::ComputeProjectileTime(BGSProjectile* apProjectile, NiPoint3 aStartPoint,
                                             NiPoint3 aTargetedPoint, bool abHighArc, float afSpeed)
{
    NiPoint3 delta = aStartPoint - aTargetedPoint;
    if (apProjectile->GetGravity() == 0.0f)
        return delta.Length() / afSpeed;

    if (abHighArc && afSpeed == 0.0f)
        afSpeed *= fGrenadeHighArcSpeedMult.uValue.f;

    float fHeight = delta.z;
    float fDistance = sqrtf(delta.x * delta.x + delta.y * delta.y);
    float fAngle = FindAngleOfProjectile(fDistance, fHeight, afSpeed, apProjectile->GetGravity() * CombatUtilities_fWorldGravity, false);
    return fDistance / (cosf(fAngle) * afSpeed);
}
}   // namespace ns_CombatUtilities_ComputeProjectileTime_BGSProjectile

// @f4 0x1410afde0  game/ai/combat/CombatUtilities.cpp:1020
namespace ns_CombatUtilities_GetProjectileMaximumRange {
// src: PC_PDB_2019 (BGSProjectileData, reduced). Flag and type bits from the PRJ record layout (modding community):
// bit 0 = hitscan; the projectile type sits in bits 16-22 (lobber = 0x20000, flamethrower = 0x80000).
struct BGSProjectileData
{
    bool IsHitscan() const { return (uiFlags & 1) != 0; }
    unsigned int GetType() const { return uiFlags & 0x7f0000; }
    bool IsLobber() const { return (uiFlags >> 17) & 1; }

    unsigned int uiFlags;   // 00
    float fGravity;         // 04
    float fSpeed;           // 08
    float fRange;           // 0c
};

class BGSProjectile
{
public:
    char unk00[0xc0];
    BGSProjectileData Data;  // c0
};

extern float real_3f800000;
extern float CombatUtilities_fWorldGravity;

class CombatUtilities
{
public:
    static float GetProjectileMaximumRange(BGSProjectile* apProjectile, float afProjectileSpeed);
};

// src: PC_PDB_2019 0x1410afde0
float CombatUtilities::GetProjectileMaximumRange(BGSProjectile* apProjectile, float afProjectileSpeed)
{
    float fRange = apProjectile->Data.fRange;
    if (!apProjectile->Data.IsHitscan() && apProjectile->Data.GetType() != 0x80000)
    {
        float fGravity;
        if (apProjectile->Data.IsLobber())
            fGravity = real_3f800000;
        else
        {
            fGravity = apProjectile->Data.fGravity;
            if (fGravity <= 0.0f)
                return fRange;
        }
        fGravity *= CombatUtilities_fWorldGravity;
        if (afProjectileSpeed == 0.0f)
            afProjectileSpeed = apProjectile->Data.fSpeed;
        return afProjectileSpeed * afProjectileSpeed / fGravity;
    }
    return fRange;
}
}   // namespace ns_CombatUtilities_GetProjectileMaximumRange

// @f4 0x1410b02e0  game/ai/combat/CombatUtilities.cpp:1109
namespace ns_CombatUtilities_CalculateClosestProjectileLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& v) const { return NiPoint3(x - v.x, y - v.y, z - v.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    float SqrLength() const { return x * x + y * y + z * z; }
};
extern const NiPoint3 NiPoint3_ZERO;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
    NiPoint3A operator+(const NiPoint3A& o) const {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&o.x)));
        return r;
    }
};

namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 start, direction;
    float lengthSquared;
    LineSegment(const NiPoint3& from, const NiPoint3& to)
        : start(from), direction(to - from), lengthSquared(direction.SqrLength()) {}
};
void CalculateClosestPoint(const LineSegment& arSegment, const NiPoint3& arPoint, NiPoint3& arClosestPoint);
}

class BSUtilities {
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned auiAxis);
};

class BGSProjectile {
public:
    char pad[0xc0];
    unsigned flags;
};

class Projectile {
public:
    virtual ~Projectile();
    BGSProjectile* GetProjectileBase() const;
    char pad08[0xc0 - 8];
    NiPoint3 angle;
    char padcc[4];
    NiPoint3A location;
    char pade0[0x18c - 0xe0];
    NiPoint3 velocity;
    char pad198[0x220 - 0x198];
    float fRange;
    float fLifetime;
};
static_assert(offsetof(Projectile, angle) == 0xc0, "projectile angle");
static_assert(offsetof(Projectile, location) == 0xd0, "projectile location");
static_assert(offsetof(Projectile, velocity) == 0x18c, "projectile velocity");
static_assert(offsetof(Projectile, fRange) == 0x220, "projectile range");

class CombatUtilities {
public:
    static void CalculateClosestProjectileLocation(const Projectile& arProjectile, const NiPoint3& arLocation, float afTime, NiPoint3& arProjectileLocation);
};

static inline void RotateByAngles(NiPoint3& arVector, NiPoint3 aAngle) {
    arVector = NiPoint3(0.0f, 1.0f, 0.0f);
    BSUtilities::RotateVector(arVector, -aAngle.x, 0);
    BSUtilities::RotateVector(arVector, -aAngle.z, 2);
}

// src: PC_PDB_2019 0x1410b02e0
void CombatUtilities::CalculateClosestProjectileLocation(const Projectile& arProjectile, const NiPoint3& arLocation, float afTime, NiPoint3& arProjectileLocation) {
    NiPoint3 projectileVector = NiPoint3_ZERO;
    unsigned type = arProjectile.GetProjectileBase()->flags & 0x7f0000;
    if (type != 0x40000 && type != 0x80000) {
        float fTime = arProjectile.fLifetime < afTime ? arProjectile.fLifetime : afTime;
        projectileVector = arProjectile.velocity * -fTime;
    } else {
        RotateByAngles(projectileVector, arProjectile.angle);
        projectileVector *= arProjectile.fRange;
    }
    CombatMathUtilities::CalculateClosestPoint(CombatMathUtilities::LineSegment(arProjectile.location, arProjectile.location + projectileVector), arLocation, arProjectileLocation);
}
}   // namespace ns_CombatUtilities_CalculateClosestProjectileLocation

// @f4 0x1410b0570  game/ai/combat/CombatUtilities.cpp:327
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_IsTargetWithinStrikeAngle_NiPoint3 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class SpellItem;
class Actor;


// src: PC_PDB_2019 0x1410b0570
class TESFileArray;
class TESForm
{
    // src: reasoned names for the unneeded virtual slots
    virtual void ReservedFormSlot00();
    virtual void ReservedFormSlot01();
    virtual void ReservedFormSlot02();
    virtual void ReservedFormSlot03();
    virtual void ReservedFormSlot04();
    virtual void ReservedFormSlot05();
    virtual void ReservedFormSlot06();
    virtual void ReservedFormSlot07();
    virtual void ReservedFormSlot08();
    virtual void ReservedFormSlot09();
    virtual void ReservedFormSlot0A();
    virtual void ReservedFormSlot0B();
    virtual void ReservedFormSlot0C();
    virtual void ReservedFormSlot0D();
    virtual void ReservedFormSlot0E();
    virtual void ReservedFormSlot0F();
    virtual void ReservedFormSlot10();
    virtual void ReservedFormSlot11();
    virtual void ReservedFormSlot12();
    virtual void ReservedFormSlot13();
    virtual void ReservedFormSlot14();
    virtual void ReservedFormSlot15();
    virtual void ReservedFormSlot16();
    virtual void ReservedFormSlot17();
    virtual void ReservedFormSlot18();
    virtual void ReservedFormSlot19();
    virtual void ReservedFormSlot1A();
    virtual void ReservedFormSlot1B();
    virtual void ReservedFormSlot1C();
    virtual void ReservedFormSlot1D();
    virtual void ReservedFormSlot1E();
    virtual void ReservedFormSlot1F();
    virtual void ReservedFormSlot20();
    virtual void ReservedFormSlot21();
    virtual void ReservedFormSlot22();
    virtual void ReservedFormSlot23();
    virtual void ReservedFormSlot24();
    virtual void ReservedFormSlot25();
    virtual void ReservedFormSlot26();
    virtual void ReservedFormSlot27();
    virtual void ReservedFormSlot28();
    virtual void ReservedFormSlot29();
    virtual void ReservedFormSlot2A();
    virtual void ReservedFormSlot2B();
    virtual void ReservedFormSlot2C();
    virtual void ReservedFormSlot2D();
    virtual void ReservedFormSlot2E();
    virtual void ReservedFormSlot2F();
    virtual void ReservedFormSlot30();
    virtual void ReservedFormSlot31();
    virtual void ReservedFormSlot32();
    virtual void ReservedFormSlot33();
    virtual void ReservedFormSlot34();
    virtual void ReservedFormSlot35();
    virtual void ReservedFormSlot36();
    virtual void ReservedFormSlot37();
    virtual void ReservedFormSlot38();
    virtual void ReservedFormSlot39();
    virtual void ReservedFormSlot3A();
    virtual void ReservedFormSlot3B();
    virtual void ReservedFormSlot3C();
    virtual void ReservedFormSlot3D();
    virtual void ReservedFormSlot3E();
    virtual void ReservedFormSlot3F();
    virtual void ReservedFormSlot40();
    virtual void ReservedFormSlot41();
    virtual void ReservedFormSlot42();
    virtual void ReservedFormSlot43();
    virtual void ReservedFormSlot44();
    virtual void ReservedFormSlot45();
    virtual void ReservedFormSlot46();
    virtual void ReservedFormSlot47();
    virtual void ReservedFormSlot48();
    virtual void ReservedFormSlot49();

public:
    enum FormType
    {
        kActorReference = 0x41
    };

    bool IsActor() const { return formType == kActorReference; }

private:
    const TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};


// src: PC_PDB_2019 0x1410b0570
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
    // src: reasoned names for the unneeded virtual slots
    virtual void ReservedReferenceSlot4A();
    virtual void ReservedReferenceSlot4B();
    virtual void ReservedReferenceSlot4C();
    virtual void ReservedReferenceSlot4D();
    virtual void ReservedReferenceSlot4E();
    virtual void ReservedReferenceSlot4F();
    virtual void ReservedReferenceSlot50();
    virtual void ReservedReferenceSlot51();
    virtual void ReservedReferenceSlot52();
    virtual void ReservedReferenceSlot53();
    virtual void ReservedReferenceSlot54();
    virtual void ReservedReferenceSlot55();
    virtual void ReservedReferenceSlot56();
    virtual void ReservedReferenceSlot57();
    virtual void ReservedReferenceSlot58();
    virtual void ReservedReferenceSlot59();
    virtual void ReservedReferenceSlot5A();
    virtual void ReservedReferenceSlot5B();
    virtual void ReservedReferenceSlot5C();
    virtual void ReservedReferenceSlot5D();
    virtual void ReservedReferenceSlot5E();
    virtual void ReservedReferenceSlot5F();
    virtual void ReservedReferenceSlot60();
    virtual void ReservedReferenceSlot61();
    virtual void ReservedReferenceSlot62();
    virtual void ReservedReferenceSlot63();
    virtual void ReservedReferenceSlot64();
    virtual void ReservedReferenceSlot65();
    virtual void ReservedReferenceSlot66();
    virtual void ReservedReferenceSlot67();
    virtual void ReservedReferenceSlot68();
    virtual void ReservedReferenceSlot69();
    virtual void ReservedReferenceSlot6A();
    virtual void ReservedReferenceSlot6B();
    virtual void ReservedReferenceSlot6C();
    virtual void ReservedReferenceSlot6D();
    virtual void ReservedReferenceSlot6E();
    virtual void ReservedReferenceSlot6F();
    virtual void ReservedReferenceSlot70();
    virtual void ReservedReferenceSlot71();
    virtual void ReservedReferenceSlot72();
    virtual void ReservedReferenceSlot73();
    virtual void ReservedReferenceSlot74();
    virtual void ReservedReferenceSlot75();
    virtual void ReservedReferenceSlot76();
    virtual void ReservedReferenceSlot77();
    virtual void ReservedReferenceSlot78();
    virtual void ReservedReferenceSlot79();
    virtual void ReservedReferenceSlot7A();
    virtual void ReservedReferenceSlot7B();
    virtual void ReservedReferenceSlot7C();
    virtual void ReservedReferenceSlot7D();
    virtual void ReservedReferenceSlot7E();
    virtual void ReservedReferenceSlot7F();
    virtual void ReservedReferenceSlot80();
    virtual void ReservedReferenceSlot81();
    virtual void ReservedReferenceSlot82();
    virtual void ReservedReferenceSlot83();
    virtual void ReservedReferenceSlot84();
    virtual void ReservedReferenceSlot85();
    virtual void ReservedReferenceSlot86();
    virtual void ReservedReferenceSlot87();
    virtual void ReservedReferenceSlot88();
    virtual void ReservedReferenceSlot89();
    virtual void ReservedReferenceSlot8A();

public:
    // src: PC_PDB_2019 0x14042ad90
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual void ReservedReferenceSlot8C();
    virtual void ReservedReferenceSlot8D();
    virtual void ReservedReferenceSlot8E();
    virtual void ReservedReferenceSlot8F();
    virtual void ReservedReferenceSlot90();
    virtual void ReservedReferenceSlot91();
    virtual void ReservedReferenceSlot92();
    virtual void ReservedReferenceSlot93();
    virtual void ReservedReferenceSlot94();
    virtual void ReservedReferenceSlot95();
    virtual void ReservedReferenceSlot96();
    virtual void ReservedReferenceSlot97();
    virtual void ReservedReferenceSlot98();
    virtual void ReservedReferenceSlot99();
    virtual void ReservedReferenceSlot9A();
    virtual void ReservedReferenceSlot9B();
    virtual void ReservedReferenceSlot9C();
    virtual void ReservedReferenceSlot9D();
    virtual void ReservedReferenceSlot9E();
    virtual void ReservedReferenceSlot9F();
    virtual void ReservedReferenceSlotA0();
    virtual void ReservedReferenceSlotA1();
    virtual void ReservedReferenceSlotA2();
    virtual void ReservedReferenceSlotA3();
    virtual void ReservedReferenceSlotA4();
    virtual void ReservedReferenceSlotA5();
    virtual void ReservedReferenceSlotA6();
    virtual void ReservedReferenceSlotA7();
    virtual void ReservedReferenceSlotA8();
    virtual void ReservedReferenceSlotA9();
    virtual void ReservedReferenceSlotAA();
    virtual void ReservedReferenceSlotAB();
    virtual void ReservedReferenceSlotAC();
    virtual void ReservedReferenceSlotAD();
    virtual void ReservedReferenceSlotAE();
    virtual void ReservedReferenceSlotAF();
    virtual void ReservedReferenceSlotB0();
    virtual void ReservedReferenceSlotB1();
    virtual void ReservedReferenceSlotB2();
    virtual void ReservedReferenceSlotB3();
    virtual void ReservedReferenceSlotB4();
    virtual void ReservedReferenceSlotB5();
    virtual void ReservedReferenceSlotB6();
    virtual void ReservedReferenceSlotB7();
    virtual void ReservedReferenceSlotB8();
    virtual void ReservedReferenceSlotB9();
    virtual void ReservedReferenceSlotBA();
    virtual void ReservedReferenceSlotBB();
    virtual void ReservedReferenceSlotBC();
    virtual void ReservedReferenceSlotBD();
    virtual void ReservedReferenceSlotBE();
    virtual void ReservedReferenceSlotBF();

public:
    // src: PC_PDB_2019 0x14040f520
    virtual bool IsDead(bool notEssential) const;
};

// src: PC_PDB_2019 0x1410b0570
class Actor : public TESObjectREFR
{
public:

    bool IsOnMount() const;
    ActorStance GetFullStance() const;
    void GetStanceLookingLocation(const ActorStance& stance, const NiPoint3& location,
                                  const NiPoint3& rotation, NiPoint3& lookingLocation) const;
};


// src: PC_PDB_2019 0x140efe680
class PlayerCharacter : public Actor
{
public:
    void GetAutoAimActor(NiPointer<Actor>& actor) const throw();
    void ApplyAutoAimActor(Projectile* projectile, NiAVObject* fireNode, float& heading,
                           float& pitch, NiPoint3* aimPoint, float headingLimit, float pitchLimit);
};


// src: modding community
struct AttackData
{
    enum AttackFlag
    {
        kRotatingAttack = 1 << 4
    };

    float damageMult;
    float attackChance;
    SpellItem* attackSpell;
    unsigned int flags;

    bool IsRotatingAttack() const { return ((flags >> 4) & 1) != 0; }
    float attackAngle;
    float strikeAngle;
    float stagger;
    BGSKeyword* attackType;
    float knockDown;
    float recoveryTime;
    float staminaMult;
};

// src: PC_PDB_2019 0x1410b0570
class BGSAttackData : public NiRefObject
{
public:
    BSFixedString Event;
    AttackData Data;
};

// src: PC_PDB_2019 0x141c93980
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name,
                                       bool recurse, bool compareInterned);
};

extern PlayerCharacter* pPlayer_2;
extern const BSFixedString FixedStrings_strProjectileNode;
extern const float real_00800000;
extern const float DEG_1_CombatUtilities;
extern const float RAD_TO_DEG_CombatUtilities;
extern const float fCombatHitConeAngle_uValue_str;
extern const float fCombatDeadActorHitConeMult_uValue_str;

// src: reasoned name for the target-actor holder used by the strike-angle check
class TargetActor
{
public:
    TargetActor() : m_pActor(nullptr) {}
    TargetActor(Actor* pActor) : m_pActor(pActor) {}
    operator Actor*() const { return m_pActor; }
    Actor* operator->() const { return m_pActor; }
private:
    Actor* m_pActor;
};

class CombatUtilities
{
public:
    static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget,
                                          const NiPoint3& arAttackerLocation,
                                          const NiPoint3& arAttackerRotation,
                                          const NiPoint3& arTargetLocation,
                                          BGSAttackData* apAttackData, float afAngleMult,
                                          float* afDelta, bool abStriking);
};

// src: PC_PDB_2019 0x1410b0570
bool CombatUtilities::IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget,
                                              const NiPoint3& arAttackerLocation,
                                              const NiPoint3& arAttackerRotation,
                                              const NiPoint3& arTargetLocation,
                                              BGSAttackData* apAttackData, float afAngleMult,
                                              float* afDelta, bool abStriking)
{
    NiPoint3 attackerLookingLocation;
    NiPoint3 movedir;
    float fdeltaHeading = 0.0f;
    bool withinStrikeAngle = false;
    TargetActor targetActor;

    if (apAttacker == pPlayer_2 && !apAttacker->IsOnMount())
    {
        float heading = 0.0f;
        float pitch = 0.0f;
        NiAVObject* fireNode = BSUtilities::GetObjectByName(pPlayer_2->Get3D(false),
                                                            FixedStrings_strProjectileNode, true, true);
        pPlayer_2->ApplyAutoAimActor(nullptr, fireNode, heading, pitch, nullptr,
                                         real_00800000, real_00800000);
        NiPointer<Actor> spautoAimActor;
        pPlayer_2->GetAutoAimActor(spautoAimActor);
        if (spautoAimActor)
            fdeltaHeading = heading;
    }

    if (apAttackData && (!abStriking || !apAttackData->Data.IsRotatingAttack()))
        fdeltaHeading += DEG_1_CombatUtilities * apAttackData->Data.attackAngle;

    apAttacker->GetStanceLookingLocation(apAttacker->GetFullStance(), arAttackerLocation,
                                         arAttackerRotation, attackerLookingLocation);
    fdeltaHeading += arAttackerRotation.z;
    movedir = arTargetLocation - attackerLookingLocation;
    float fdeltaLooking = movedir.x == 0.0f && movedir.y == 0.0f
                              ? fdeltaHeading
                              : movedir.GetUnclampedZAngleFromVector();
    fdeltaHeading = fabsf(fdeltaHeading - fdeltaLooking) * RAD_TO_DEG_CombatUtilities;
    if (fdeltaHeading > 180.0f)
        fdeltaHeading = fabsf(fdeltaHeading - 360.0f);

    float strikeAngle = fCombatHitConeAngle_uValue_str;
    if (apAttackData)
        strikeAngle = apAttackData->Data.strikeAngle;
    strikeAngle *= afAngleMult;

    if (apTarget && apTarget->IsActor())
        targetActor = static_cast<Actor*>(apTarget);
    if (!(fdeltaHeading > strikeAngle))
        withinStrikeAngle = true;
    else if (targetActor && targetActor->IsDead(false))
    {
        if (fCombatDeadActorHitConeMult_uValue_str * strikeAngle >= fdeltaHeading)
            withinStrikeAngle = true;
    }

    if (afDelta)
        *afDelta = fdeltaHeading;
    return withinStrikeAngle;
}
}   // namespace ns_CombatUtilities_IsTargetWithinStrikeAngle_NiPoint3
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410b0800  game/ai/combat/CombatUtilities.cpp:422
namespace ns_CombatUtilities_IsTargetWithinFiringArc {


extern const float TWOPI_CombatUtilities, real_c0490fdb, real_40490fdb;
extern float DEG_360_CombatUtilities;

class CombatUtilities {
public:
    static NiPoint3 GetAngleToProjectedPoint(NiPoint3 aStartLocation, NiPoint3 aProjectedPoint);
    static bool IsTargetWithinFiringArc(Actor* apAttacker, const NiPoint3& arReleaseLocation, const NiPoint3& arTargetLocation, float afArcAngle, float afLookingAngle);
};

static __forceinline float NormalizeAngle(float afAngle) {
    float value = fmodf(afAngle, DEG_360_CombatUtilities);
    if (value < 0.0f) {
        value += DEG_360_CombatUtilities;
    }
    return value;
}

static __forceinline float AngleDifference(float afDifference) {
    if (afDifference != 0.0f) {
        if (afDifference < 0.0f) {
            if (afDifference > real_c0490fdb) {
                afDifference = -afDifference;
            } else {
                afDifference += TWOPI_CombatUtilities;
            }
        } else if (afDifference > real_40490fdb) {
            afDifference = TWOPI_CombatUtilities - afDifference;
        }
    }
    return fabsf(afDifference);
}

// src: PC_PDB_2019 0x1410b0800
bool CombatUtilities::IsTargetWithinFiringArc(Actor* apAttacker, const NiPoint3& arReleaseLocation, const NiPoint3& arTargetLocation, float afArcAngle, float afLookingAngle) {
    NiPoint3 rot = GetAngleToProjectedPoint(arReleaseLocation, arTargetLocation);
    if (afArcAngle < TWOPI_CombatUtilities) {
        float heading = apAttacker->GetAimHeading();
        if (AngleDifference(NormalizeAngle(rot.z) - heading) > afArcAngle * 0.5f) {
            return false;
        }
    }
    if (afLookingAngle < TWOPI_CombatUtilities) {
        float looking = apAttacker->GetAimLooking();
        if (AngleDifference(NormalizeAngle(rot.x) - looking) > afLookingAngle * 0.5f) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatUtilities_IsTargetWithinFiringArc

// @f4 0x1410b2450  game/ai/combat/CombatUtilities.cpp:1660
namespace ns_CombatUtilities_CalculateAnticipatedLocationSimple {
extern __m128 DirectX_g_XMInfinity;
extern __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMOne;

struct PackedFloat4 {
  __m128 value;
  PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
  operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) {
  return _mm_shuffle_ps(v, v, order);
}

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A() {}
  NiPoint3A &operator=(const NiPoint3A &p) {
    put(p.get());
    return *this;
  }
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(__m128 p) { put(p); }
  NiPoint3 point() const { return *this; }
  __m128 get() const { return _mm_load_ps(&x); }
  void put(__m128 v) { _mm_store_ps(&x, v); }
  float squaredLength() const {
    PackedFloat4 squares = _mm_mul_ps(get(), get());
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    return _mm_cvtss_f32(sum);
  }
  NiPoint3A operator*(float f) const {
    return _mm_mul_ps(get(), _mm_set1_ps(f));
  }
  NiPoint3A operator/(float f) const {
    return _mm_mul_ps(get(), _mm_div_ps(DirectX_g_XMOne, _mm_set1_ps(f)));
  }
  NiPoint3A operator-(const NiPoint3A &p) const {
    return _mm_sub_ps(get(), p.get());
  }
  NiPoint3A &normalize() {
    __m128 direction = get();
    PackedFloat4 squares = _mm_mul_ps(direction, direction);
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    __m128 length = _mm_sqrt_ps(permute<0>(sum));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, nonzero);
    put(_mm_and_ps(unit, finite));
    return *this;
  }
  NiPoint3A crossFrom(const NiPoint3A &other) const {
    PackedFloat4 azxy = permute<0xd2>(get());
    PackedFloat4 byzx = permute<0xc9>(other.get());
    __m128 ayzx = permute<0xd2>(azxy);
    __m128 bzxy = permute<0xc9>(byzx);
    __m128 positive = _mm_mul_ps(azxy, byzx);
    __m128 negative = _mm_mul_ps(ayzx, bzxy);
    NiPoint3A result;
    result.put(_mm_and_ps(_mm_sub_ps(positive, negative), DirectX_g_XMMask3));
    return result;
  }
};

extern const NiPoint3 NiPoint3_ZERO, NiPoint3_UNIT_Z;
extern float fCombatAnticipatedLocationMinTime_uValue_str, fSmallAngleS_CombatUtilities, fMinMoveSpeedSqrS_CombatUtilities, fCombatAnticipatedLocationCheckDistance_uValue_str;
struct AIProcess {
  float AIProcess_GetHeadingRotationSpeed() const;
};
struct TESObjectREFR;
struct ReferenceMethods {
  void *preceding[172];
  void (*GetLinearVelocity)(const TESObjectREFR *, NiPoint3 &);
};
struct TESObjectREFR {
  const ReferenceMethods *methods;
  char formData[0x1a - 8];
  unsigned char formType;
  char refData[0xd0 - 0x1b];
  NiPoint3 position;
};
struct Actor : TESObjectREFR {
  char actorData[0x300 - sizeof(TESObjectREFR)];
  AIProcess *process;
};
void BSUtilities_RotateVector_2(const NiPoint3 &, float, NiPoint3 &, int);
bool CombatUtilities_CheckStraightPathNavmeshFast(const TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float);
void CombatUtilities_CalculateAnticipatedLocationSimple(TESObjectREFR* apRef, float afTime, NiPoint3 &arLocation) {
  arLocation = apRef->position;
  if (afTime > fCombatAnticipatedLocationMinTime_uValue_str) {
    NiPoint3A moveVector(NiPoint3_ZERO);
    NiPoint3A velocity;
    apRef->methods->GetLinearVelocity(apRef, velocity);
    const Actor *actor =
        apRef->formType == 0x41 ? static_cast<const Actor *>(apRef) : 0;
    float turnRate =
        actor && actor->process ? -actor->process->AIProcess_GetHeadingRotationSpeed() : 0.0f;
    float speedSquared = velocity.squaredLength();
    if (fabsf(turnRate) >= fSmallAngleS_CombatUtilities && speedSquared >= fMinMoveSpeedSqrS_CombatUtilities) {
      NiPoint3A normal = NiPoint3A(NiPoint3_UNIT_Z).crossFrom(velocity);
      normal.normalize();
      NiPoint3 vec = ((normal * sqrtf(speedSquared)) / turnRate).point();
      BSUtilities_RotateVector_2(vec, turnRate * afTime, moveVector, 2);
      moveVector = moveVector - NiPoint3A(vec);
    } else {
      moveVector = velocity * afTime;
    }
    arLocation += moveVector.point();
    if (moveVector.squaredLength() > fCombatAnticipatedLocationCheckDistance_uValue_str * fCombatAnticipatedLocationCheckDistance_uValue_str &&
        !CombatUtilities_CheckStraightPathNavmeshFast(apRef, apRef->position, arLocation, 0.0f))
      arLocation = apRef->position;
  }
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedLocationSimple

// @f4 0x1410b2710  game/ai/combat/CombatUtilities.cpp:1702
namespace ns_CombatUtilities_CalculateAnticipatedLocation {
extern "C" bool CalculateAnticipatedPathLocation(void* self, float a);
extern "C" void CombatUtilities_CalculateAnticipatedLocationSimple(void* self, float a, void* out);
extern "C" float fCombatAnticipatedLocationMinTime_uValue_str;

struct TESObjectREFR {
    uint8_t unk00[0xd0];
    float data_Location_x;
    float data_Location_y;
    float data_Location_z;
};

extern "C" void CombatUtilities_CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, float* arLocation)
{
    if (afTime < fCombatAnticipatedLocationMinTime_uValue_str) {
        arLocation[0] = apRef->data_Location_x;
        arLocation[1] = apRef->data_Location_y;
        arLocation[2] = apRef->data_Location_z;
        return;
    }
    void* rcx = nullptr;
    if (*(reinterpret_cast<uint8_t*>(apRef) + 0x1a) == 0x41) {
        rcx = apRef;
    }
    if (!CalculateAnticipatedPathLocation(rcx, afTime)) {
        CombatUtilities_CalculateAnticipatedLocationSimple(apRef, afTime, arLocation);
    }
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedLocation

// @f4 0x1410b27a0  game/ai/combat/CombatUtilities.cpp:1720
namespace ns_CombatUtilities_CalculateAnticipatedLocationAndHeading {
// src: PC_PDB_2019 0x1410b27a0

extern float fCombatAnticipatedLocationMinTime_uValue_str;
extern float real_3f800000;
extern float real_bf800000;
extern float real_c0490fdb;
extern float real_40490fdb;
extern float TWOPI_CombatUtilities;


__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A operator-(const NiPoint3A& rhs) const {
        NiPoint3A res;
        _mm_store_ps(&res.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
        return res;
    }
    float pad;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk_B2();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual float GetHeading();

    uint64_t SourceFiles_pArray;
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
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    NiPoint3 location; // +0xd0
};

class Actor : public TESObjectREFR {
public:
    bool GetLookAtTarget(NiPoint3& arTarget) const;
    bool CanLookAtTarget() const;
    float GetTurningSpeed() const;
};

bool CalculateAnticipatedPathLocationAndDirection(Actor* apActor, float afTime, NiPoint3& arLocation, NiPoint3* apOut);

class CombatUtilities {
public:
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static void CalculateAnticipatedLocationSimple(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static float CalculateAnticipatedLocationAndHeading(Actor* apActor, float afTime, NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b27a0
float CombatUtilities::CalculateAnticipatedLocationAndHeading(Actor* apActor, float afTime, NiPoint3& arLocation)
{
    if (afTime < fCombatAnticipatedLocationMinTime_uValue_str) {
        arLocation = apActor->location;
        return apActor->GetHeading();
    }

    NiPoint3A lookAtTarget;
    if (apActor->GetLookAtTarget(lookAtTarget) && apActor->CanLookAtTarget()) {
        CalculateAnticipatedLocation(apActor, afTime, arLocation);
        NiPoint3A lookatVec = lookAtTarget - arLocation;
        float heading = apActor->GetHeading();
        float target;
        if (lookatVec.x == 0.0f && lookatVec.y == 0.0f) {
            target = heading;
        } else {
            target = lookatVec.GetZAngleFromVector();
        }
        float diff = target - heading;
        float sign = 0.0f;
        if (diff != 0.0f) {
            sign = real_3f800000;
            if (diff < 0.0f) {
                if (diff > real_c0490fdb) {
                    diff = -diff;
                    sign = real_bf800000;
                } else {
                    diff += TWOPI_CombatUtilities;
                }
            } else if (diff > real_40490fdb) {
                diff = TWOPI_CombatUtilities - diff;
                sign = real_bf800000;
            }
        }
        float absDiff = diff < 0.0f ? -diff : diff;
        float maxTurn = apActor->GetTurningSpeed() * afTime;
        if (absDiff >= maxTurn) {
            absDiff = maxTurn;
        }
        return absDiff * sign + heading;
    }

    {
    NiPoint3 direction;
    if (CalculateAnticipatedPathLocationAndDirection(apActor, afTime, arLocation, &direction)) {
        if (direction.x != 0.0f || direction.y != 0.0f) {
            return direction.GetZAngleFromVector();
        }
    } else {
        CalculateAnticipatedLocationSimple(apActor, afTime, arLocation);
    }
    }
    return apActor->GetHeading();
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedLocationAndHeading

// @f4 0x1410b29c0  game/ai/combat/CombatUtilities.cpp:1773
namespace ns_CombatUtilities_CalculateAnticipatedLocationAndAim {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  void Set(const NiPoint3 &p) {x=p.x;y=p.y;z=p.z;}
};
struct ActorState {
  void **methods;
  float EyeHeight() { typedef float (*GetHeight)(ActorState *); return reinterpret_cast<GetHeight>(methods[16])(this); }
};
struct TESRace {char raceForm[0x1a0]; unsigned flags;bool HasFlag(unsigned bit) {return ((flags>>bit)&1)!=0;} };
class TESObjectREFR {
public:
  void **methods; char refState[0xd0-8]; NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  char actorBases[0x128-0xe0]; ActorState state;
  char actorData[0x418-0x130]; TESRace *pRace;
  float Heading() {typedef float (*GetHeading)(Actor*);return reinterpret_cast<GetHeading>(methods[199])(this);}
};
extern NiPoint3 NiPoint3_ZERO;
extern NiPoint2 NiPoint2_ZERO;
extern float fCombatAnticipatedLocationMinTime_uValue_str,real_c0490fdb,real_40490fdb,TWOPI_CombatUtilities;
extern class NiPoint3 & Actor_GetActorRotation(Actor const *self, class NiPoint3 & arRotation);
extern bool Actor_GetCurrentAimAngles(Actor const *self, float & arfHeading, float & arfLooking);
extern bool Actor_GetLookAtTarget(Actor const *self, class NiPoint3 & arPoint);
extern bool Actor_CanLookAtTarget(Actor const *self);
extern void CombatUtilities_CalculateAnticipatedLocation(class TESObjectREFR * apRef, float afTime, class NiPoint3 & arLocation);
extern void CombatUtilities_GetAimAnglesFromVector(class NiPoint3 const & arVector, float & arfHorizontalAngle, float & arfVerticalAngle);
extern void CombatUtilities_CalculateAnticipatedLocationSimple(class TESObjectREFR * apRef, float afTime, class NiPoint3 & arLocation);
extern bool Actor_GetMaximumAimAngles(Actor const *self, float & arfHeadingMaxLeft, float & arfHeadingMaxRight, float & arfLookingMaxDown, float & arfLookingMaxUp);
extern float NiPoint3_GetZAngleFromVector(NiPoint3 const *self);
extern bool Actor_IsPathing(Actor const *self);
extern float Actor_GetTurningSpeed(Actor const *self);
extern void ActorUtils_ApplyActorRotationInverse(class NiPoint3 const & arActorRotation, class NiPoint3 & arVector);
extern bool CalculateAnticipatedPathLocationAndDirection(Actor *,float,NiPoint3 &,NiPoint3 &);
class CombatUtilities {
public:
  static void CalculateAnticipatedLocationAndAim(Actor *,float,NiPoint3 &,NiPoint3 &,NiPoint2 &);
};
// src: PC_PDB_2019 0x1410b29c0
void CombatUtilities::CalculateAnticipatedLocationAndAim(Actor *apActor,float afTime,NiPoint3 &arLocation,NiPoint3 &arRotation,NiPoint2 &arAimAngles) {
  arRotation.x=NiPoint3_ZERO.x;arRotation.y=NiPoint3_ZERO.y;arRotation.z=NiPoint3_ZERO.z;
  arAimAngles=NiPoint2_ZERO;
  if(afTime<fCombatAnticipatedLocationMinTime_uValue_str) {
    arLocation.x=apActor->location.x;arLocation.y=apActor->location.y;arLocation.z=apActor->location.z;
    Actor_GetActorRotation(apActor,arRotation);
    Actor_GetCurrentAimAngles(apActor,arAimAngles.x,arAimAngles.y);
    return;
  }
  NiPoint3A lookAtTarget;
  bool hasTarget=Actor_GetLookAtTarget(apActor,lookAtTarget);
  bool canLook=hasTarget && Actor_CanLookAtTarget(apActor);
  if(canLook) CombatUtilities_CalculateAnticipatedLocation(apActor,afTime,arLocation);
  else {
    NiPoint3 direction;
    if(CalculateAnticipatedPathLocationAndDirection(apActor,afTime,arLocation,direction)) {
      float fignore;
      CombatUtilities_GetAimAnglesFromVector(direction,arRotation.z,apActor->pRace->HasFlag(3)?arRotation.x:fignore);
    } else {
      CombatUtilities_CalculateAnticipatedLocationSimple(apActor,afTime,arLocation);Actor_GetActorRotation(apActor,arRotation);
    }
  }
  if(!hasTarget) return;
  NiPoint3A lookAtVec;
  lookAtVec.Set(arLocation);
  _mm_store_ps(&lookAtVec.x,_mm_sub_ps(_mm_load_ps(&lookAtTarget.x),_mm_load_ps(&lookAtVec.x)));
  lookAtVec.z-=apActor->state.EyeHeight();
  NiPoint2 maxAimHeadingAngles,maxAimLookingAngles;
  bool canAim=Actor_GetMaximumAimAngles(apActor,maxAimHeadingAngles.x,maxAimHeadingAngles.y,maxAimLookingAngles.x,maxAimLookingAngles.y);
  if(canLook) {
    float heading=apActor->Heading();
    float target=(lookAtVec.x!=0 || lookAtVec.y!=0)?NiPoint3_GetZAngleFromVector(&lookAtVec):heading;
    float delta=target-heading,sign=0;
    if(delta!=0) {
      sign=1;
      if(delta<0) {
        if(delta>real_c0490fdb) {delta=-delta;sign=-1;}
        else delta+=TWOPI_CombatUtilities;
      } else if(delta>real_40490fdb) {delta=TWOPI_CombatUtilities-delta;sign=-1;}
    }
    delta=fabsf(delta);
    if(!Actor_IsPathing(apActor) && delta <= (sign<0?maxAimHeadingAngles.x:maxAimHeadingAngles.y))
      Actor_GetActorRotation(apActor,arRotation);
    else {
      float maxTurn=Actor_GetTurningSpeed(apActor)*afTime;
      arRotation.z=heading+sign*(delta<maxTurn?delta:maxTurn);
    }
  }
  if(canAim) {
    NiPoint3 direction;
    direction.x=lookAtVec.x;direction.y=lookAtVec.y;direction.z=lookAtVec.z;
    ActorUtils_ApplyActorRotationInverse(arRotation,direction);
    CombatUtilities_GetAimAnglesFromVector(direction,arAimAngles.x,arAimAngles.y);
    {float low=-maxAimHeadingAngles.x, high=maxAimHeadingAngles.y;float &value=arAimAngles.x;if(value>high) value=high;else if(value<low) value=low;}
    {float low=-maxAimLookingAngles.x, high=maxAimLookingAngles.y;float &value=arAimAngles.y;if(value>high) value=high;else if(value<low) value=low;}
  }
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedLocationAndAim

// @f4 0x1410b2eb0  game/ai/combat/CombatUtilities.cpp:1991
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_CheckNavmeshLocation {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSNavmesh;
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavmesh;
  unsigned short usTriangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &rhs)
      : pNavmesh(rhs.pNavmesh), usTriangle(rhs.usTriangle) {}
  bool operator==(const BSFastNavmeshTriHandle &rhs) const {
    return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
  }
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdge;
  BSFastNavmeshEdgeHandle() {}
  BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle &tri, int edge)
      : BSFastNavmeshTriHandle(tri), iEdge(edge) {}
};
struct BSNavmeshEdgeVertices {
  const NiPoint3 *pVertex1, *pVertex2;
};
enum EDGE_EXTRA_INFO_TYPE {};
class BSNavmesh {
public:
  char meshState[0x28];
  BSNavmeshTriangle *Triangles;
  BSNavmeshEdgeVertices GetEdgeVertices(unsigned short, int);
  static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle &);
  static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle &,
                              BSFastNavmeshEdgeHandle &);
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilter {
  float fMaxDeltaZUp, fMaxDeltaZDown;
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
class BSPathingLocation {
public:
  bool ResolveNavMeshInfo(FindTriangleForLocationFilter &);
  bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation &) const;
};
namespace CombatMathUtilities {
class LineSegment {
public:
  NiPoint3 Origin, Direction;
  float fLengthSquared;
  LineSegment(const NiPoint3 &first, const NiPoint3 &last) {
    Origin.x = first.x;
    Origin.y = first.y;
    Origin.z = first.z;
    const float z = last.z - first.z;
    const float y = last.y - first.y;
    const float x = last.x - first.x;
    Direction.x = x;
    Direction.y = y;
    Direction.z = z;
    fLengthSquared = Direction.x * Direction.x + Direction.y * Direction.y +
                     Direction.z * Direction.z;
  }
};
float CalculateXYDistanceSquared(const LineSegment &, const NiPoint3 &);
} // namespace CombatMathUtilities
extern bool TraversalFlagsAreCompatible(unsigned char, unsigned char);
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned count) {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count,
                   sizeof(T));
  }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  void PushBack(const T &value) {
    unsigned i;
    {
      unsigned available = capacity;
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
      i = AddUninitialized(allocator, available, sizeof(T));
    }
    new (&(*this)[i]) T(value);
  }
  void EmplaceBack(const BSFastNavmeshTriHandle &tri, const int &edge) {
    unsigned i;
    {
      unsigned available = capacity;
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
      i = AddUninitialized(allocator, available, sizeof(T));
    }
    if (i != ~0u)
      new (&(*this)[i]) T(tri, edge);
  }
  unsigned Find(const BSFastNavmeshTriHandle &value) const {
    unsigned result = ~0u;
    unsigned i = 0;
    if (i < size) {
      const T *p = static_cast<const T *>(data);
      do {
        if (result != ~0u)
          break;
        if (*p == value)
          result = i;
        ++p;
      } while (++i < size);
    }
    return result;
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
extern const float real_42800000;
class CombatUtilities {
public:
  static bool CheckNavmeshLocation(BSPathingLocation &, float,
                                   unsigned char) throw();
};

// src: PC_PDB_2019 0x1410b2eb0
bool CombatUtilities::CheckNavmeshLocation(
    BSPathingLocation &arLocation, float afRadius,
    unsigned char aucTraversalFlags) throw() {
  FindTriangleForLocationTraversableFilter filter(aucTraversalFlags, 0,
                                                  real_42800000);
  BSFastNavmeshTriLocation location;
  if (!arLocation.ResolveNavMeshInfo(filter) ||
      !arLocation.GetFastNavMeshTriLocation(location))
    return false;
  bool valid = true;
  float radiusSquared = afRadius * afRadius;
  BSScrapArray<BSFastNavmeshEdgeHandle> edgeArray(32);
  edgeArray.PushBack(BSFastNavmeshEdgeHandle(location, -1));
  for (unsigned i = 0; i < edgeArray.size; ++i) {
    const BSFastNavmeshEdgeHandle *entries =
        static_cast<BSFastNavmeshEdgeHandle *>(edgeArray.data);
    const BSFastNavmeshEdgeHandle &current = entries[i];
    for (int edge = 0; edge < 3 && valid; ++edge) {
      if (edge == current.iEdge)
        continue;
      BSNavmeshEdgeVertices edgeVertices =
          current.pNavmesh->GetEdgeVertices(current.usTriangle, edge);
      float distanceSquared;
      {
        CombatMathUtilities::LineSegment segment(*edgeVertices.pVertex1,
                                                 *edgeVertices.pVertex2);
        distanceSquared = CombatMathUtilities::CalculateXYDistanceSquared(
            segment, location.Location);
      }
      if (distanceSquared < radiusSquared) {
        BSFastNavmeshEdgeHandle tested(current, edge), neighbor;
        const EDGE_EXTRA_INFO_TYPE type = BSNavmesh::GetEdgeType(tested);
        if (type != 1 && type != 2 &&
            BSNavmesh::GetMatchingEdge(tested, neighbor)) {
          BSFastNavmeshTriHandle tri = neighbor;
          if (TraversalFlagsAreCompatible(
                  aucTraversalFlags,
                  tri.pNavmesh->Triangles[tri.usTriangle].ucTraversalFlags)) {
            if (edgeArray.Find(tri) == ~0u)
              edgeArray.EmplaceBack(tri, neighbor.iEdge);
          } else
            valid = false;
        } else
          valid = false;
      }
    }
  }
  return valid;
}
}   // namespace ns_CombatUtilities_CheckNavmeshLocation
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410b67d0  game/ai/combat/CombatUtilities.cpp:2577
// Reasoned: the square root of the squared length (CombatUtilities_CalculateAnticipatedDistanceSquared).
struct CombatUtilities_CalculateAnticipatedDistance_Vector
{
    float CombatUtilities_CalculateAnticipatedDistanceSquared() const; // squared length
    float CombatUtilities_CalculateAnticipatedDistance() const;
};

float CombatUtilities_CalculateAnticipatedDistance_Vector::CombatUtilities_CalculateAnticipatedDistance() const
{
    return sqrtf(CombatUtilities_CalculateAnticipatedDistanceSquared());
}

// @f4 0x1410b67f0  game/ai/combat/CombatUtilities.cpp:2587
namespace ns_CombatUtilities_CalculateAnticipatedDistanceSquared {

class TESFileArray;



enum
{
    kFormType_ACHR = 0x41   // name guess: the form type of an actor reference
};








class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class BGSInventoryList;
class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* pPtr;
};




extern SettingT<GameSettingCollection> fCombatAnticipatedLocationMinTime;

// CalculateAnticipatedPathLocation (pdb name); not bound in the symbol map.
bool CalculateAnticipatedPathLocation(Actor* apActor, float afTime, NiPoint3& arLocation);

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocationSimple(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static float CalculateAnticipatedDistanceSquared(TESObjectREFR* apRef1, TESObjectREFR* apRef2, float afTime);
};

// Same unit as the target (symbol map 0x1410b2710); its body is inlined into the target.
// This form compiles alone to the same bytes as the game copy.
inline void CombatUtilities::CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation)
{
    if (afTime < fCombatAnticipatedLocationMinTime.uValue.f)
    {
        arLocation = apRef->data.Location;
    }
    else
    {
        Actor* pActor = apRef->cFormType == kFormType_ACHR ? static_cast<Actor*>(apRef) : 0;
        if (!CalculateAnticipatedPathLocation(pActor, afTime, arLocation))
            CalculateAnticipatedLocationSimple(apRef, afTime, arLocation);
    }
}

// src: PC_PDB_2019 0x1410b67f0
float CombatUtilities::CalculateAnticipatedDistanceSquared(TESObjectREFR* apRef1, TESObjectREFR* apRef2, float afTime)
{
    float fResult = 0.0f;
    if (apRef1 && apRef2)
    {
        NiPoint3 anticipatedLocation1;
        NiPoint3 anticipatedLocation2;
        CalculateAnticipatedLocation(apRef1, afTime, anticipatedLocation1);
        CalculateAnticipatedLocation(apRef2, afTime, anticipatedLocation2);

        float fDeltaX = anticipatedLocation1.x - anticipatedLocation2.x;
        float fDeltaY = anticipatedLocation1.y - anticipatedLocation2.y;
        float fDeltaZ = anticipatedLocation1.z - anticipatedLocation2.z;
        fResult = fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ;
    }
    return fResult;
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedDistanceSquared

// @f4 0x1410b6b90  game/ai/combat/CombatUtilities.cpp:2667
namespace ns_CombatUtilities_CalculateMeleeDistanceSquared_NiPoint3 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  float squaredLength() const { return x * x + y * y + z * z; }
};
struct PathActor;
struct PathSetting {
  const void *vtable;
  float value;
  const char *name;
};
// src: STRING "fCombatPathingHeightOffsetMult",
// "fCombatPathingFloatHeightOffset"
extern const PathSetting fCombatPathingHeightOffsetMult, fCombatPathingFloatHeightOffset;
extern const NiPoint3 NiPoint3_ZERO;
extern float Actor_GetFloatHeight(PathActor *);
extern bool Actor_IsOnCeiling(PathActor *);
extern float Actor_GetHeight(PathActor *);

float CombatUtilities_CalculateMeleeDistanceSquared_NiPoint3(PathActor *apAttacker, const NiPoint3 &arAttackerLocation, PathActor *apTarget,
                    const NiPoint3 &arTargetLocation) {
  NiPoint3 a =
      arAttackerLocation - (Actor_GetFloatHeight(apAttacker) > 0.0f
               ? NiPoint3(0, 0, fCombatPathingFloatHeightOffset.value)
               : (Actor_IsOnCeiling(apAttacker) ? NiPoint3(0, 0, Actor_GetHeight(apAttacker))
                                       : NiPoint3_ZERO));
  NiPoint3 b =
      arTargetLocation - (Actor_GetFloatHeight(apTarget) > 0.0f
               ? NiPoint3(0, 0, fCombatPathingFloatHeightOffset.value)
               : (Actor_IsOnCeiling(apTarget) ? NiPoint3(0, 0, Actor_GetHeight(apTarget))
                                        : NiPoint3_ZERO));
  float secondHeight = Actor_GetHeight(apTarget);
  float firstHeight = Actor_GetHeight(apAttacker);

  NiPoint3 delta = a - b;

  if (a.z + firstHeight < b.z)
    delta.z = b.z - a.z - firstHeight;
  else if (b.z + secondHeight < a.z)
    delta.z = a.z - b.z - secondHeight;
  else
    delta.z = 0.0f;
  delta.z = delta.z * fCombatPathingHeightOffsetMult.value;
  return delta.squaredLength();
}
}   // namespace ns_CombatUtilities_CalculateMeleeDistanceSquared_NiPoint3

// @f4 0x1410b7600  game/ai/combat/CombatUtilities.cpp:2826
namespace ns_CombatUtilities_CalculateVelocityAngle {

float GetAngleDelta(float a, float b);

class TESObjectREFR {
public:
    virtual void slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void slot5();
    virtual void slot6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void slot50();
    virtual void slot51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void slot76();
    virtual void slot77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void slot112();
    virtual void slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void slot139();
    virtual void slot140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void slot161();
    virtual void slot162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetVelocity(NiPoint3& arVelocity);  // vtable +0x560
    char pad[0xc8];
    NiPoint3 position;  // 0xd0
};

class CombatUtilities {
public:
    static float CalculateVelocityAngle(TESObjectREFR* apRef, NiPoint3 const& arLocation);
};

// src: PC_PDB_2019 0x1410b7600
float CombatUtilities::CalculateVelocityAngle(TESObjectREFR* apRef, NiPoint3 const& arLocation)
{
    float angle = -FLT_MAX;
    if (apRef != 0) {
        NiPoint3 velocity;
        NiPoint3 locationVec;
        apRef->GetVelocity(velocity);
        if (velocity.y * velocity.y + velocity.x * velocity.x > 9.99999905104687e-9f) {
            locationVec.x = arLocation.x - apRef->position.x;
            locationVec.y = arLocation.y - apRef->position.y;
            locationVec.z = arLocation.z - apRef->position.z;
            float velocityAngle = velocity.GetUnclampedZAngleFromVector();
            float locationAngle = (locationVec.x == 0.0f && locationVec.y == 0.0f)
                ? velocityAngle : locationVec.GetUnclampedZAngleFromVector();
            float delta = GetAngleDelta(locationAngle, velocityAngle);
            angle = delta < 0.0f ? -delta : delta;
        }
    }
    return angle;
}
}   // namespace ns_CombatUtilities_CalculateVelocityAngle

// @f4 0x1410b7a30  game/ai/combat/CombatUtilities.cpp:2945
namespace ns_CombatUtilities_CalculateItemRanges {
enum FormType {
  kENCH = 24,
  kSPEL = 25,
  kSCRL = 26,
  kARMO = 29,
  kLIGH = 34,
  kWEAP = 43,
  kAMMO = 44,
  kSHOU = 123
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *old = spInstanceData;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
class TESAmmo;
class TESObjectWEAP {
public:
  struct InstanceData : TBO_InstanceData {
    char settings[0x68 - 16];
    TESForm *pAmmo;
    char projectileSettings[0xc8 - 0x70];
    float fSpeed;
    char ranges[8];
    float fMaxRange;
    char falloff[8];
    float fOutOfRangeDamageMult;
    char tuning[0x137 - 0xe4];
    signed char eType;
  };
  char objectData[0xd0];
  TESForm *enchantment;
  char formFields[0x198 - 0xd8];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(TESForm *p, TBO_InstanceData *d)
      : BGSObjectInstance(p, d) {}
  T *object() const { return reinterpret_cast<T *>(pObject); }
  typename T::InstanceData *data() const {
    return static_cast<typename T::InstanceData *>(spInstanceData);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> BGSObjectInstanceWeapon;
class BGSExplosion {
public:
  char data[0x128];
  float radius;
};
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned flags;
  float gravity, speed;
  char collision[0xe8 - 0xcc];
  BGSExplosion *explosion;
};
class MagicItem {
public:
  typedef TBO_InstanceData InstanceData;
  struct Methods {
    void *forms[0x358 / 8];
    int (*GetDelivery)(MagicItem *);
  } *methods;
};
class EffectSetting {
public:
  char formData[0xe0];
  BGSProjectile *projectile;
};
class SpellItem : public TESForm {};
class TESShout {
public:
  enum VariationID { First, Second, Third };
  VariationID GetHighestVariation() const;
  SpellItem *GetHighestVariationSpell() const {
    VariationID index = GetHighestVariation();
    const Variation &variation = pVariationsA[index];
    return variation.spell;
  }
  char formData[0x68];
  struct Variation {
    void *word;
    SpellItem *spell;
    float recovery;
  } pVariationsA[3];
};
extern float CombatUtilities_GetWeaponReach(Actor *, const BGSObjectInstanceWeapon &) throw();
extern BGSProjectile *
TESObjectWEAP_GetProjectile(const TESObjectWEAP *, const TESAmmo *,
              const TESObjectWEAP::InstanceData *) throw();
extern float CombatFormulas_GetArrowWeaponSpeedMult(float) throw();
extern float TESObjectREFR_GetScale(const Actor *) throw();
extern float CombatFormulas_CalcWeaponReach(float) throw();
extern EffectSetting *MagicItem_GetAVEffect(MagicItem *) throw();
extern float CombatUtilities_GetProjectileMaximumRange(BGSProjectile *, float) throw();

extern const CombatRange CombatRange_ZERO;
extern float fCombatMaximumRange_uValue_str, fCombatProjectileGrenadeMaxRangeMult_uValue_str, fCombatProjectileMaxRangeMult_uValue_str, fCombatMaximumProjectileRange_uValue_str,
    fCombatRangedDistance_uValue_str, fCombatRangedMinimumRange_uValue_str, fCombatRangeSize_uValue_str;
class CombatUtilities {
public:
  static void CalculateItemRanges(Actor *, const BGSObjectInstance &,
                                  CombatRange &, TESForm *) throw();
};
// src: PC_PDB_2019 0x1410b7a30
void CombatUtilities::CalculateItemRanges(Actor *apAttacker,
                                          const BGSObjectInstance &arItem,
                                          CombatRange &arRange,
                                          TESForm *apSecondaryItem) throw() {
  arRange = CombatRange_ZERO;
  BGSProjectile *projectile = 0;
  float speed = 0.f;
  TESForm *item = arItem.pObject;
  if (!item)
    arRange.fMaxRange =
        CombatUtilities_GetWeaponReach(apAttacker, BGSObjectInstanceWeapon(0, 0));
  else
    switch (static_cast<int>(item->cFormType)) {
    case kWEAP: {
      BGSObjectInstanceWeapon weapon(item, arItem.spInstanceData);
      signed char type = weapon.object()->WeaponData.eType;
      if (static_cast<unsigned>(type + 1) <= 7)
        arRange.fMaxRange = CombatUtilities_GetWeaponReach(apAttacker, weapon);
      else if ((type == 7 || type == 9) ||
               static_cast<unsigned char>(type - 10) <= 1) {
        if (!apSecondaryItem)
          apSecondaryItem = weapon.data() ? weapon.data()->pAmmo
                                          : weapon.object()->WeaponData.pAmmo;
        TESAmmo *ammo = apSecondaryItem && apSecondaryItem->cFormType == kAMMO
                            ? reinterpret_cast<TESAmmo *>(apSecondaryItem)
                            : 0;
        projectile = TESObjectWEAP_GetProjectile(weapon.object(), ammo, weapon.data());
        float mult =
            weapon.object()->WeaponData.eType == 7
                ? (weapon.data()
                       ? CombatFormulas_GetArrowWeaponSpeedMult(weapon.data()->fSpeed)
                       : CombatFormulas_GetArrowWeaponSpeedMult(weapon.object()->WeaponData.fSpeed))
                : 1.f;
        speed = projectile ? mult * projectile->speed : 0.f;
        if ((weapon.data()
                 ? weapon.data()->fOutOfRangeDamageMult
                 : weapon.object()->WeaponData.fOutOfRangeDamageMult) <= 0.f)
          arRange.fMaxRange = weapon.data()
                                  ? weapon.data()->fMaxRange
                                  : weapon.object()->WeaponData.fMaxRange;
      } else if (type == 8 && weapon.object()->enchantment)
        CalculateItemRanges(
            apAttacker,
            BGSObjectInstanceT<MagicItem>(weapon.object()->enchantment, 0),
            arRange, 0);
      break;
    }
    case kARMO:
    case kLIGH:
      arRange.fMaxRange = TESObjectREFR_GetScale(apAttacker) * CombatFormulas_CalcWeaponReach(1.f);
      break;
    case kENCH:
    case kSPEL:
    case kSCRL: {
      MagicItem *magic = reinterpret_cast<MagicItem *>(item);
      switch (magic->methods->GetDelivery(magic)) {
      case 2:
        projectile = MagicItem_GetAVEffect(magic)->projectile;
        break;
      case 3:
      case 4:
        arRange.fMaxRange = fCombatMaximumRange_uValue_str;
        break;
      }
      break;
    }
    case kSHOU: {
      TESShout *shout = reinterpret_cast<TESShout *>(item);
      CalculateItemRanges(
          apAttacker,
          BGSObjectInstanceT<MagicItem>(shout->GetHighestVariationSpell(), 0),
          arRange, 0);
      break;
    }
    }
  if (projectile) {
    float range = CombatUtilities_GetProjectileMaximumRange(projectile, speed);
    arRange.fMaxRange = arRange.fMaxRange > 0 && arRange.fMaxRange < range
                            ? arRange.fMaxRange
                            : range;
    float adjusted =
        ((projectile->flags & 0x7f0000) == 0x20000 ? fCombatProjectileGrenadeMaxRangeMult_uValue_str
                                                   : fCombatProjectileMaxRangeMult_uValue_str) *
        arRange.fMaxRange;
    arRange.fMaxRange = adjusted < fCombatMaximumProjectileRange_uValue_str ? adjusted : fCombatMaximumProjectileRange_uValue_str;
    float minRange = arRange.fMaxRange > fCombatRangedDistance_uValue_str ? fCombatRangedMinimumRange_uValue_str : 0.f;
    arRange.fMinRange =
        arRange.fMinRange > minRange ? arRange.fMinRange : minRange;
    if (projectile->explosion) {
      float radius = projectile->explosion->radius;
      minRange = arRange.fMinRange > radius ? arRange.fMinRange : radius;
      arRange.fMinRange =
          minRange < arRange.fMaxRange ? minRange : arRange.fMaxRange;
    }
  }
  float limit = arRange.fMaxRange - fCombatRangeSize_uValue_str;
  limit = limit > 0.f ? limit : 0.f;
  arRange.fMinRange = arRange.fMinRange < limit ? arRange.fMinRange : limit;
}
}   // namespace ns_CombatUtilities_CalculateItemRanges

// @f4 0x1410b7ee0  game/ai/combat/CombatUtilities.cpp:3061
namespace ns_CombatUtilities_CalculateItemAccurateRange {
extern "C" void CombatUtilities_CalculateItemRanges(void* self, void* a, void* out);
extern "C" float CombatAIFormulas_CalcRangedGunAccurateRange(void* self, void* a, void* b);
extern "C" float real_7f7fffff;

struct Actor {
    uint8_t unk00[0x1a];
    uint8_t cFormType;
    uint8_t unk1b[0x2cf - 0x1b];
    uint8_t unk2cf;
};

extern "C" float CombatUtilities_CalculateItemAccurateRange(Actor* arAttacker, void* apTarget, void** b)
{
    void* local = nullptr;
    CombatUtilities_CalculateItemRanges(arAttacker, b, &local);
    float result;
    void* rax = *b;
    if (rax != nullptr && *(reinterpret_cast<uint8_t*>(rax) + 0x1a) == 0x2b) {
        uint8_t v = *(reinterpret_cast<uint8_t*>(rax) + 0x2cf);
        uint8_t d = static_cast<uint8_t>(v - 7);
        if ((d & 0xfd) == 0) {
            result = CombatAIFormulas_CalcRangedGunAccurateRange(arAttacker, apTarget, b);
            goto done;
        }
    }
    result = real_7f7fffff;
done:
    float xmm1 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(&local) + 4);
    if (xmm1 < result) {
        result = xmm1;
    }
    return result;
}
}   // namespace ns_CombatUtilities_CalculateItemAccurateRange

// @f4 0x1410b8640  game/ai/combat/CombatUtilities.cpp:3357
namespace ns_CombatUtilities_CalculateMovementAngle {
struct NiPoint2 {
    float x;
    float y;

    NiPoint2(float x, float y) : x(x), y(y) {}
    NiPoint2 operator-(const NiPoint2& other) const { return NiPoint2(x - other.x, y - other.y); }
    float Dot(const NiPoint2& other) const { return x * other.x + y * other.y; }
    float Length() const { return sqrtf(x * x + y * y); }
    void Unitize()
    {
        float length = Length();
        if (length > 1e-06f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
        }
    }
};

// src: reasoned name (angle at origin between the directions to the two points, in radians)
float AngleBetween2D(const NiPoint2& arLocation, const NiPoint2& arDestination, const NiPoint2& arReferenceLocation)
{
    NiPoint2 b = arReferenceLocation - arLocation;
    NiPoint2 a = arDestination - arLocation;
    a.Unitize();
    b.Unitize();
    float cosine = a.Dot(b);
    float clamped;
    if (cosine > 1.0f) {
        clamped = 1.0f;
    } else if (!(cosine >= -1.0f)) {
        clamped = -1.0f;
    } else {
        clamped = cosine;
    }
    return acosf(clamped);
}
}   // namespace ns_CombatUtilities_CalculateMovementAngle

// @f4 0x1410b8770  game/ai/combat/CombatUtilities.cpp:3386
extern "C" {
    extern float DEG_90_CombatUtilities;
    extern float real_40490fdb;
}

extern "C" bool CombatUtilities_CheckMovementAngle(float val1, float val2)
{
    float v0 = val1;
    if (v0 <= DEG_90_CombatUtilities)
    {
        if (val2 > v0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        float pi = real_40490fdb;
        float diff = pi - val2;
        if (v0 > diff)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
}

// @f4 0x1410b8990  game/ai/combat/CombatUtilities.cpp:3428
namespace ns_CombatUtilities_GetAimAnglesFromVector {
// addr: 0x1410b8990
// src: reasoned layout from PC_PDB_2019 0x1410b8990, CombatUtilities GetAimAnglesFromVector

extern const float NI_HALF_PI_CombatUtilities;
extern const float real_c0490fdb;
extern const float real_bf800000;
extern const float real_3f800000;
extern const float real_40c90fdb;

struct NiPoint3
{
    float x;
    float y;
    float z;
};

float NiPoint3_GetUnclampedZAngleFromVector(const NiPoint3& arVector);

void CombatUtilities_GetAimAnglesFromVector(const NiPoint3& arVector, float& arfHorizontalAngle, float& arfVerticalAngle)
{
    float fHorizontal = 0.0f;
    if (arVector.x != 0.0f || arVector.y != 0.0f)
        fHorizontal = NiPoint3_GetUnclampedZAngleFromVector(arVector);
    arfHorizontalAngle = fHorizontal;

    const float fZ = arVector.z;
    const float fSin = fZ / sqrtf(arVector.x * arVector.x + arVector.y * arVector.y + fZ * fZ);

    float fPitch;
    if (fSin > real_bf800000)
    {
        if (fSin < real_3f800000)
            fPitch = asinf(fSin);
        else
            fPitch = NI_HALF_PI_CombatUtilities;
    }
    else
    {
        fPitch = -NI_HALF_PI_CombatUtilities;
    }
    arfVerticalAngle = -fPitch;

    if (arfHorizontalAngle > 3.14159265f)
        arfHorizontalAngle = fmodf(arfHorizontalAngle - real_c0490fdb, real_40c90fdb) - 3.14159265f;
    else if (arfHorizontalAngle < real_c0490fdb)
        arfHorizontalAngle = fmodf(arfHorizontalAngle - real_c0490fdb, real_40c90fdb) + 3.14159265f;
}
}   // namespace ns_CombatUtilities_GetAimAnglesFromVector

// @f4 0x1410b8b10  game/ai/combat/CombatUtilities.cpp:3455
namespace ns_CombatUtilities_CheckFiringArc {
extern "C" {
    float fmodf(float, float);
    extern float TWOPI_CombatUtilities;
    extern float DEG_360_CombatUtilities;
    extern const float real_40490fdb;
    extern const float real_c0490fdb;
}

void CombatUtilities_GetAngleToProjectedPoint(NiPoint3* result, const NiPoint3& a, const NiPoint3& b);

class CombatUtilities
{
public:
    static bool CheckFiringArc(const NiPoint3& arFireLocation, const NiPoint3& arTargetLocation,
                               float afHeading, float afMaxHorizontalAngle);
};

bool CombatUtilities::CheckFiringArc(const NiPoint3& arFireLocation, const NiPoint3& arTargetLocation,
                                     float afHeading, float afMaxHorizontalAngle) // src: PC_PDB_2019 0x1410b8b10
{
    bool result = true;
    if (afMaxHorizontalAngle < TWOPI_CombatUtilities)
    {
        NiPoint3 v14;
        v14.x = arTargetLocation.x;
        v14.y = arTargetLocation.y;
        v14.z = arTargetLocation.z;
        NiPoint3 v15;
        v15.x = arFireLocation.x;
        v15.y = arFireLocation.y;
        v15.z = arFireLocation.z;
        NiPoint3 rot;
        CombatUtilities_GetAngleToProjectedPoint(&rot, v15, v14);

        float angle = fmodf(rot.z, DEG_360_CombatUtilities);
        if (angle < 0.0f)
            angle += DEG_360_CombatUtilities;

        float diff = angle - afHeading;
        if (diff != 0.0f)
        {
            if (diff < 0.0f)
            {
                if (diff > real_c0490fdb)
                    diff = -diff;
                else
                    diff += TWOPI_CombatUtilities;
            }
            else
            {
                if (diff > real_40490fdb)
                    diff = TWOPI_CombatUtilities - diff;
            }
        }

        float absDiff = fabsf(diff);
        afMaxHorizontalAngle *= 0.5f;
        if (absDiff > afMaxHorizontalAngle)
            result = false;
    }
    return result;
}
}   // namespace ns_CombatUtilities_CheckFiringArc

// @f4 0x1410b98c0  game/ai/combat/CombatUtilities.cpp:3213
namespace ns_CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() throw() {
        TBO_InstanceData* old = spInstanceData;
        if (old && !_InterlockedDecrement(&old->refCount)) delete old;
    }
};
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class CombatActor : public Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const throw();
};
struct EquippedItem {
    BGSObjectInstance item;
    const class BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    class EquippedItemData* spData;
};
struct EquippedIterator {
    const EquippedItem* ptr;
    EquippedIterator(const EquippedItem* p) : ptr(p) {}
    bool operator!=(const EquippedIterator& that) const { return ptr != that.ptr; }
    void operator++() { ++ptr; }
    const EquippedItem& operator*() const { return *ptr; }
};
struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
    EquippedIterator begin() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data));
    }
    EquippedIterator end() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data) + size);
    }
};
class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance&) throw();
    static void CalculateItemRanges(Actor*,const BGSObjectInstance&,CombatRange&,TESForm*) throw();
    static bool IsActorUsingUnarmed(Actor*) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*) throw();
};
extern BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*) throw();
extern const EquippedArray* AIProcess_GetEquippedItemArray(const AIProcess*) throw();
struct IsOffensive {
    bool operator()(const BGSObjectInstance& item) const {
        return CombatUtilities::IsOffensiveItem(item);
    }
};
struct GetMaximumRange {
    Actor* const& actor;
    static float maximum(Actor* actor,const BGSObjectInstance& item) {
        CombatRange range = {0.0f, 0.0f};
        CombatUtilities::CalculateItemRanges(actor,item,range,0);
        return range.fMaxRange;
    }
    float operator()(const BGSObjectInstance& item) const {
        return maximum(actor, item);
    }
};
template<class ItemFunctor, class RangeFunctor> struct EquippedRangeVisitor {
    const ItemFunctor& arItemFunctor;
    const RangeFunctor& arRangeFunctor;
    float& frange;
    __forceinline void operator()(const EquippedItem& equipped) const {
        if (arItemFunctor(equipped.item)) {
            float itemRange = arRangeFunctor(equipped.item);
            frange = frange > itemRange ? frange : itemRange;
        }
    }
};

template<class Visitor> __forceinline void ForEachEquipped(AIProcess* process,const Visitor& visit) {
    BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
    const EquippedArray* items = AIProcess_GetEquippedItemArray(process);
    if (items) {
        for (const EquippedItem& item : *items) visit(item);
    }
}

// src: PC_PDB_2019 0x1410b98c0
template<class ItemFunctor, class RangeFunctor>
float CalculateActorRange(Actor* apActor, Actor* apTarget, const ItemFunctor& arItemFunctor,
                          const RangeFunctor& arRangeFunctor) throw() {
    float frange = 0.0f;
    if (apActor && apActor->pCurrentProcess) {
        AIProcess* process = apActor->pCurrentProcess;
        EquippedRangeVisitor<ItemFunctor, RangeFunctor> visitor = { arItemFunctor, arRangeFunctor, frange };
        ForEachEquipped(process, visitor);
        CombatActor* actor = static_cast<CombatActor*>(apActor);
        if (frange == 0 && arItemFunctor(actor->Actor_GetUnarmedWeapon()) && CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(actor->Actor_GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}

template float CalculateActorRange(Actor*, Actor*, const IsOffensive&, const GetMaximumRange&) throw();
}   // namespace ns_CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f

// @f4 0x1410ba390  game/ai/combat/CombatUtilities.cpp:3213
namespace ns_CalculateActorRange_lambda_855d791c_lambda_e8bcdb62 {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *old = spInstanceData;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : TBO_InstanceData {
    char firingAndDamageData[0x110 - sizeof(TBO_InstanceData)];
    unsigned iFlags;
    bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
    char weaponStats[0x137 - 0x114];
    unsigned char eType;
  };
  char weaponComponents[0x198 - sizeof(TESForm)];
  InstanceData weaponData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class CombatActor : public Actor {
public:
  BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const throw();
};
struct EquippedItem {
  BGSObjectInstance item;
  const class BGSEquipSlot *pEquipSlot;
  unsigned EquipIndex;
  class EquippedItemData *spData;
};
struct EquippedIterator {
  const EquippedItem *ptr;
  EquippedIterator(const EquippedItem *p) : ptr(p) {}
  bool operator!=(const EquippedIterator &that) const {
    return ptr != that.ptr;
  }
  void operator++() { ++ptr; }
  const EquippedItem &operator*() const { return *ptr; }
};
struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
  EquippedIterator begin() const {
    return EquippedIterator(!size ? 0
                                  : static_cast<const EquippedItem *>(data));
  }
  EquippedIterator end() const {
    return EquippedIterator(
        !size ? 0 : static_cast<const EquippedItem *>(data) + size);
  }
};
class CombatUtilities {
public:
  static bool IsOffensiveItem(const BGSObjectInstance &) throw();
  static void CalculateItemRanges(Actor *, const BGSObjectInstance &,
                                  CombatRange &, TESForm *) throw();
  static bool IsActorUsingUnarmed(Actor *) throw();
  static float GetAttackerTargetExtents(const TESObjectREFR *,
                                        const TESObjectREFR *) throw();
};
extern BSSpinLock *AIProcess_GetEquippedItemArrayLock(const AIProcess *) throw();
extern const EquippedArray *AIProcess_GetEquippedItemArray(const AIProcess *) throw();
struct ItemFilter;
extern bool CombatUtilities_lambda_855d791c_operator_call(const ItemFilter *,
                          const BGSObjectInstance &) throw();
struct ItemFilter {
  bool Accept(const BGSObjectInstance &item) const {
    if (!CombatUtilities::IsOffensiveItem(item))
      return false;
    if (item.pObject->cFormType == 43) {
      const TESObjectWEAP *weapon =
          static_cast<const TESObjectWEAP *>(item.pObject);
      if (weapon->weaponData.eType == 10 || weapon->weaponData.eType == 11)
        return false;
      const TESObjectWEAP::InstanceData *instance =
          static_cast<const TESObjectWEAP::InstanceData *>(item.spInstanceData);
      bool excluded =
          instance ? instance->TestFlag(23) : weapon->weaponData.TestFlag(23);
      if (excluded)
        return false;
    }
    return true;
  }
  bool operator()(const BGSObjectInstance &item) const {
    return CombatUtilities_lambda_855d791c_operator_call(this, item);
  }
};
struct GetMaximumRange {
  Actor *const &actor;
  static float maximum(Actor *actor, const BGSObjectInstance &item) {
    CombatRange range = {0.0f, 0.0f};
    CombatUtilities::CalculateItemRanges(actor, item, range, 0);
    return range.fMaxRange;
  }
  float operator()(const BGSObjectInstance &item) const {
    return maximum(actor, item);
  }
};
template <class ItemFunctor, class RangeFunctor> struct EquippedRangeVisitor {
  const ItemFunctor &arItemFunctor;
  const RangeFunctor &arRangeFunctor;
  float &frange;
  __forceinline void operator()(const EquippedItem &equipped) const {
    if (arItemFunctor.Accept(equipped.item)) {
      float itemRange = arRangeFunctor(equipped.item);
      frange = frange > itemRange ? frange : itemRange;
    }
  }
};

template <class Visitor>
__forceinline void ForEachEquipped(AIProcess *process, const Visitor &visit) {
  BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
  const EquippedArray *items = AIProcess_GetEquippedItemArray(process);
  if (items) {
    for (const EquippedItem &item : *items)
      visit(item);
  }
}

// src: PC_PDB_2019 0x1410ba390
float CalculateActorRange(Actor *apActor, Actor *apTarget,
                          const ItemFilter &arItemFunctor,
                          const GetMaximumRange &arRangeFunctor) throw() {
  float frange = 0.0f;
  if (apActor && apActor->pCurrentProcess) {
    AIProcess *process = apActor->pCurrentProcess;
    EquippedRangeVisitor<ItemFilter, GetMaximumRange> visitor = {
        arItemFunctor, arRangeFunctor, frange};
    ForEachEquipped(process, visitor);
    CombatActor *actor = static_cast<CombatActor *>(apActor);
    if (frange == 0 && arItemFunctor(actor->Actor_GetUnarmedWeapon()) &&
        CombatUtilities::IsActorUsingUnarmed(apActor))
      frange = arRangeFunctor(actor->Actor_GetUnarmedWeapon());
    if (frange > 0.0f)
      frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
  }
  return frange;
}
}   // namespace ns_CalculateActorRange_lambda_855d791c_lambda_e8bcdb62

// @f4 0x1410ba720  game/ai/combat/CombatUtilities.cpp:3213
namespace ns_CalculateActorRange_lambda_275958fa_lambda_d3c7e972 {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() throw() {
        TBO_InstanceData* old = spInstanceData;
        if (old && !_InterlockedDecrement(&old->refCount)) delete old;
    }
};
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class CombatActor : public Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const throw();
};
struct EquippedItem {
    BGSObjectInstance item;
    const class BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    class EquippedItemData* spData;
};
struct EquippedIterator {
    const EquippedItem* ptr;
    EquippedIterator(const EquippedItem* p) : ptr(p) {}
    bool operator!=(const EquippedIterator& that) const { return ptr != that.ptr; }
    void operator++() { ++ptr; }
    const EquippedItem& operator*() const { return *ptr; }
};
struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
    EquippedIterator begin() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data));
    }
    EquippedIterator end() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data) + size);
    }
};
class CombatUtilities {
public:
    static void CalculateItemRanges(Actor*,const BGSObjectInstance&,CombatRange&,TESForm*) throw();
    static bool IsActorUsingUnarmed(Actor*) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*) throw();
};
extern BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*) throw();
extern const EquippedArray* AIProcess_GetEquippedItemArray(const AIProcess*) throw();
struct ItemFilter;
extern bool CombatUtilities_lambda_275958fa_operator_call(const ItemFilter*, const BGSObjectInstance&) throw();
struct ItemFilter {
    bool operator()(const BGSObjectInstance& item) const {
        return CombatUtilities_lambda_275958fa_operator_call(this, item);
    }
};
struct GetMaximumRange {
    Actor* const& actor;
    static float maximum(Actor* actor,const BGSObjectInstance& item) {
        CombatRange range = {0.0f, 0.0f};
        CombatUtilities::CalculateItemRanges(actor,item,range,0);
        return range.fMaxRange;
    }
    float operator()(const BGSObjectInstance& item) const {
        return maximum(actor, item);
    }
};
template<class ItemFunctor, class RangeFunctor> struct EquippedRangeVisitor {
    const ItemFunctor& arItemFunctor;
    const RangeFunctor& arRangeFunctor;
    float& frange;
    __forceinline void operator()(const EquippedItem& equipped) const {
        if (arItemFunctor(equipped.item)) {
            float itemRange = arRangeFunctor(equipped.item);
            frange = frange > itemRange ? frange : itemRange;
        }
    }
};

template<class Visitor> __forceinline void ForEachEquipped(AIProcess* process,const Visitor& visit) {
    BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
    const EquippedArray* items = AIProcess_GetEquippedItemArray(process);
    if (items) {
        for (const EquippedItem& item : *items) visit(item);
    }
}

// src: PC_PDB_2019 0x1410ba720
template<class ItemFunctor, class RangeFunctor>
float CalculateActorRange(Actor* apActor, Actor* apTarget, const ItemFunctor& arItemFunctor,
                          const RangeFunctor& arRangeFunctor) throw() {
    float frange = 0.0f;
    if (apActor && apActor->pCurrentProcess) {
        AIProcess* process = apActor->pCurrentProcess;
        EquippedRangeVisitor<ItemFunctor, RangeFunctor> visitor = { arItemFunctor, arRangeFunctor, frange };
        ForEachEquipped(process, visitor);
        CombatActor* actor = static_cast<CombatActor*>(apActor);
        if (frange == 0 && arItemFunctor(actor->Actor_GetUnarmedWeapon()) && CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(actor->Actor_GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}

template float CalculateActorRange(Actor*, Actor*, const ItemFilter&, const GetMaximumRange&) throw();
}   // namespace ns_CalculateActorRange_lambda_275958fa_lambda_d3c7e972

// @f4 0x1410bb020  game/ai/combat/CombatUtilities.cpp:3218
namespace ns_CombatUtilities_lambda_dc037346_operator_call {
typedef uint64_t code_t(...);


struct LambdaClosure
{
    uint64_t field0; // +0x0
    uint64_t field8; // +0x8
    uint64_t field10; // +0x10

    uint64_t CombatUtilities_lambda_dc037346_operator_call(uint64_t apArg2);
};

void CombatUtilities_CalculateItemRanges(uint64_t actor, uint64_t item, CombatRange* range, void* form);
extern "C" uint64_t CombatUtilities_IsOffensiveItem(uint64_t);

uint64_t LambdaClosure::CombatUtilities_lambda_dc037346_operator_call(uint64_t arEquippedItem)
{
    LambdaClosure& self = *this;
    char enabled = (char)CombatUtilities_IsOffensiveItem(arEquippedItem);
    if (enabled != 0) {
        uint64_t* __restrict actorPtr = ((uint64_t**)self.field8)[0];
        __declspec(align(8)) uint64_t rangeBits = 0;
        CombatUtilities_CalculateItemRanges(*(0 + actorPtr), arEquippedItem, (CombatRange*)&rangeBits, 0);
        float value = *(float*)self.field10;
        float limit = *(float*)((uint8_t*)&rangeBits + 4);
        if (value <= limit) {
            value = limit;
        }
        *(float*)self.field10 = value;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatUtilities_lambda_dc037346_operator_call

// @f4 0x1410bb320  game/ai/combat/CombatUtilities.cpp:3218
namespace ns_CombatUtilities_lambda_a33a0595_operator_call {
typedef uint64_t code_t(...);


struct LambdaClosure
{
    uint64_t field0; // +0x0
    uint64_t field8; // +0x8
    uint64_t field10; // +0x10

    uint64_t CombatUtilities_lambda_a33a0595_operator_call(uint64_t apArg2);
};

void CombatUtilities_CalculateItemRanges(uint64_t actor, uint64_t item, CombatRange* range, void* form);
uint64_t CombatUtilities_lambda_275958fa_operator_call(uint64_t);

uint64_t LambdaClosure::CombatUtilities_lambda_a33a0595_operator_call(uint64_t arEquippedItem)
{
    char enabled = (char)CombatUtilities_lambda_275958fa_operator_call(this->field0);
    if (enabled != 0) {
        uint64_t* __restrict actorPtr = ((uint64_t**)this->field8)[0];
        uint64_t rangeBits = 0;
        CombatUtilities_CalculateItemRanges(actorPtr[0], arEquippedItem, (CombatRange*)&rangeBits, 0);
        float value = *(float*)this->field10;
        float limit = *(float*)((uint8_t*)&rangeBits + 4);
        if (value <= limit) {
            value = limit;
        }
        *(float*)this->field10 = value;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatUtilities_lambda_a33a0595_operator_call
