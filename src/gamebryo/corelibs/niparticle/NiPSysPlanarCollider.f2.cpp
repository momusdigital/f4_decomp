// Functions of gamebryo/corelibs/niparticle/NiPSysPlanarCollider in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include <math.h>
#include "NiTransform.h"
#include "NiAVObject.h"
#include <xmmintrin.h>
#include <cmath>
#include "types/NiParticleInfo.h"
#include "types/NiPlane.h"
#include "types/NiPSysSpawnModifier.h"
#include "types/NiPSysColliderManager.h"
#include "shared/NiColorA.h"

// @f4 0x141c75500  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:315
namespace ns_NiPSysPlanarCollider_IsEqual {
// NiPSysPlanarCollider::IsEqual (vtable slot 31): equal when the base class data matches and
// the collider object, width, height and axes are the same.

struct NiPSysPlanarCollider
{
	char pad00[0x40];
	NiObject* m_pkColliderObj;  // +0x40
	float m_fWidth;  // +0x48
	float m_fHeight;  // +0x4C
	float m_kXAxis_x;  // +0x50
	float m_kXAxis_y;  // +0x54
	float m_kXAxis_z;  // +0x58
	float m_kYAxis_x;  // +0x5C
	float m_kYAxis_y;  // +0x60
	float m_kYAxis_z;  // +0x64
};

bool NiPSysCollider_IsEqual(NiPSysPlanarCollider* self, NiPSysPlanarCollider* other);

bool NiPSysPlanarCollider_IsEqual(NiPSysPlanarCollider* self, NiPSysPlanarCollider* pkObject)
{
	return NiPSysCollider_IsEqual(self, pkObject) && !(self->m_pkColliderObj && !pkObject->m_pkColliderObj || !self->m_pkColliderObj && pkObject->m_pkColliderObj) && (!self->m_pkColliderObj || !pkObject->m_pkColliderObj || self->m_pkColliderObj->IsEqual(pkObject->m_pkColliderObj))
		&& self->m_fWidth == pkObject->m_fWidth
		&& self->m_fHeight == pkObject->m_fHeight
		&& self->m_kXAxis_x == pkObject->m_kXAxis_x
		&& self->m_kXAxis_y == pkObject->m_kXAxis_y
		&& self->m_kXAxis_z == pkObject->m_kXAxis_z
		&& self->m_kYAxis_x == pkObject->m_kYAxis_x
		&& self->m_kYAxis_y == pkObject->m_kYAxis_y
		&& self->m_kYAxis_z == pkObject->m_kYAxis_z;
}
}   // namespace ns_NiPSysPlanarCollider_IsEqual

// @f4 0x141c75840  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:44
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysPlanarCollider_Resolve {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


class NiPSysData {
public:
    char particlesData[0x90];
    NiParticleInfo* m_pkParticleInfo;
};



class NiPSysCollider : public NiRefObject {
public:
    virtual NiPSysCollider* Resolve(float fInitialTime, float& fCollisionTime, NiPSysData* pkData,
                                    unsigned short usCurParticle, const NiPoint3& arPosition);
    float m_fBounce;
    bool m_bSpawnOnCollide, m_bDieOnCollide;
    NiPSysSpawnModifier* m_pkSpawnModifier;
    NiPoint3 m_kCollisionPoint;
    float m_fCollisionTime;
    NiPSysColliderManager* m_pkManager;
    NiPSysCollider* m_spNext; // The next collider occupies one pointer slot before the plane data.
};

class NiPSysPlanarCollider : public NiPSysCollider {
public:
    virtual NiPSysCollider* Resolve(float fInitialTime, float& fCollisionTime, NiPSysData* pkData,
                                    unsigned short usCurParticle, const NiPoint3& arPosition);
    NiAVObject* m_pkColliderObj;
    float m_fWidth, m_fHeight;
    NiPoint3 m_kXAxis, m_kYAxis;
    float m_fHalfSqScaledWidth, m_fHalfSqScaledHeight;
    NiPlane m_kPlane;
    NiPoint3 m_kPosition;
    NiMatrix3 m_kRotation;
};

static unsigned S2_NiPSysPlanarCollider; // Initialization guard for the contact tolerance.
static float sfCollisionEpsilon;   // sfCollisionEpsilon

static inline const float& Component(const NiPoint4& row, int index) {
    return row.m_pt[index];
}

static inline void RotateAxis(const NiPoint3& axis, NiPoint3& result, const NiMatrix3& rotation) {
    result.x = axis.x * Component(rotation.m_pEntry[0], 0)
             + axis.y * Component(rotation.m_pEntry[1], 0)
             + axis.z * Component(rotation.m_pEntry[2], 0);
    result.y = axis.x * Component(rotation.m_pEntry[0], 1)
             + axis.y * Component(rotation.m_pEntry[1], 1)
             + axis.z * Component(rotation.m_pEntry[2], 1);
    result.z = axis.x * Component(rotation.m_pEntry[0], 2)
             + axis.y * Component(rotation.m_pEntry[1], 2)
             + axis.z * Component(rotation.m_pEntry[2], 2);
}

static inline NiPoint3 RotatedAxis(const NiMatrix3& rotation, NiPoint3 axis) {
    NiPoint3 result;
    RotateAxis(axis, result, rotation);
    return result;
}

// src: PC_PDB_2019 0x141c75840
NiPSysCollider* NiPSysPlanarCollider::Resolve(float fInitialTime, float& fCollisionTime, NiPSysData* pkData,
                                              unsigned short usCurParticle, const NiPoint3& arPosition) {
    const NiPoint3& velocity = pkData->m_pkParticleInfo[usCurParticle].m_kVelocity;
    bool hit = false;
    float startDistance = m_kPlane.m_kNormal.Dot(arPosition) - m_kPlane.m_fConstant;
    if (startDistance < 0.001f && -startDistance < 0.001f) {
        NiPoint3 delta = arPosition - m_kPosition;
        NiPoint3 u;
        RotateAxis(m_kXAxis, u, m_kRotation);
        NiPoint3 v;
        RotateAxis(m_kYAxis, v, m_kRotation);
        const float projectionU = delta.Dot(u);
        u *= projectionU;
        const float projectionV = delta.Dot(v);
        v *= projectionV;
        if (u.Dot(u) < m_fHalfSqScaledWidth && v.Dot(v) < m_fHalfSqScaledHeight) {
            fCollisionTime = fInitialTime;
            m_fCollisionTime = fInitialTime;
            m_kCollisionPoint = arPosition;
            return this;
        }
    } else {
        float duration = fCollisionTime - fInitialTime;
        NiPoint3 travel = velocity * duration;
        float normalTravel = m_kPlane.m_kNormal.Dot(travel);
        float endDistance = startDistance + normalTravel;
        if (fabsf(endDistance) < 0.001f)
            endDistance = 0.0f;
        if (endDistance * startDistance < 0.0f) {
            float interval = -(duration * startDistance / normalTravel);
            NiPoint3 point = arPosition + velocity * interval;
            // Initialize the rounding tolerance on the first crossing.
            if (!(S2_NiPSysPlanarCollider & 1u)) {
                S2_NiPSysPlanarCollider |= 1u;
                sfCollisionEpsilon = powf(2.0f, -21.0f);
            }
            if ((m_kPlane.m_kNormal.Dot(point) - m_kPlane.m_fConstant) * startDistance < 0.0f) {
                float largest = fabsf(point.x);
                if (fabsf(point.y) > largest) largest = fabsf(point.y);
                if (fabsf(point.z) > largest) largest = fabsf(point.z);
                NiPoint3 adjustment = m_kPlane.m_kNormal * (sfCollisionEpsilon * largest);
                if (startDistance < 0.0f)
                    point -= adjustment;
                else
                    point += adjustment;
            }
            NiPoint3 delta = point - m_kPosition;
            NiPoint3 localXAxis;
            localXAxis.y = m_kXAxis.y;
            localXAxis.x = m_kXAxis.x;
            localXAxis.z = m_kXAxis.z;
            NiPoint3 u = RotatedAxis(m_kRotation, localXAxis);
            NiPoint3 v(m_kYAxis);
            v = RotatedAxis(m_kRotation, v);
            const float projectionU = delta.Dot(u);
            u *= projectionU;
            const float projectionV = delta.Dot(v);
            v *= projectionV;
            if (u.Dot(u) < m_fHalfSqScaledWidth && v.Dot(v) < m_fHalfSqScaledHeight) {
                fCollisionTime = fInitialTime + interval;
                m_fCollisionTime = fCollisionTime;
                m_kCollisionPoint = point;
                hit = true;
            }
        }
    }
    NiPSysCollider* next = NiPSysCollider::Resolve(fInitialTime, fCollisionTime, pkData, usCurParticle, arPosition);
    if (next) return next;
    return hit ? this : 0;
}
}   // namespace ns_NiPSysPlanarCollider_Resolve
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c76030  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:160
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysPlanarCollider_Update {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


class NiParticleInfo {
public:
    const NiPoint3& QVelocity() const { return m_kVelocity; }
    void SetVelocity(const NiPoint3& value) { m_kVelocity = value; }
    NiPoint3 m_kVelocity;
    float m_fAge, m_fLifeSpan, m_fLastUpdate;
    unsigned short m_usCode;
    unsigned char particleState[6];
};
class NiPSysData {
public:
    unsigned char particlesData[0x90];
    NiParticleInfo* m_pkParticleInfo;
};
class NiPSysCollider : public NiRefObject {
public:
    float m_fBounce;
    bool m_bSpawnOnCollide, m_bDieOnCollide;
    NiPSysSpawnModifier* m_pkSpawnModifier;
    NiPoint3 m_kCollisionPoint;
    float m_fCollisionTime;
    NiPSysColliderManager* m_pkManager;
    NiPSysCollider* m_spNext;

    virtual void Update(float, NiPSysData*, unsigned short, NiPoint3*, NiPoint3*, NiColorA*);
};
class NiPSysPlanarCollider : public NiPSysCollider {
public:
    NiAVObject* m_pkColliderObj;
    float m_fWidth, m_fHeight;
    NiPoint3 m_kXAxis, m_kYAxis;
    float m_fHalfSqScaledWidth, m_fHalfSqScaledHeight;
    NiPlane m_kPlane;
    NiPoint3 m_kPosition;
    NiMatrix3 m_kRotation;
    NiTransform m_kLastColliderTransform, m_kLastPSysTransform;

    virtual void Update(float, NiPSysData*, unsigned short, NiPoint3*, NiPoint3*, NiColorA*);
};

// src: PC_PDB_2019 0x141c76030
void NiPSysPlanarCollider::Update(float fTime, NiPSysData* pkData, unsigned short usCurParticle,
                                  NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors)
{
    NiParticleInfo& particle = pkData->m_pkParticleInfo[usCurParticle];
    const NiPoint3& incoming = particle.QVelocity();
    NiPoint3 correction = m_kPlane.m_kNormal;
    float normalSpeed = incoming.Dot(correction);
    correction *= -normalSpeed;
    if (fTime == m_fCollisionTime && normalSpeed < 0.001f) {
        particle.SetVelocity(incoming + correction);
    } else {
        correction *= 2.0f;
        particle.SetVelocity(incoming + correction);
        particle.SetVelocity(particle.QVelocity() * m_fBounce);
    }
    NiPSysCollider::Update(fTime, pkData, usCurParticle, apVerts, apNormals, apColors);
}
}   // namespace ns_NiPSysPlanarCollider_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c76160  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:183
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysPlanarCollider_SetResolveConstants {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
};

struct PackedRotation {
    __m128 row[3];
    PackedRotation transpose() const {
        const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
        PackedVector ab = _mm_shuffle_ps(row[0], row[1], 0x44);
        PackedVector abHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
        PackedVector cd = _mm_shuffle_ps(row[2], fourth, 0x44);
        __m128 cdHigh = _mm_shuffle_ps(row[2], fourth, 0xee);
        PackedRotation result;
        result.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
        result.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
        result.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
        return result;
    }

    PackedVector rotate(__m128 v) const {
        PackedVector x = _mm_shuffle_ps(v, v, 0);
        __m128 y = _mm_shuffle_ps(v, v, 0x55);
        __m128 xAxis = _mm_mul_ps(x, row[0]);
        __m128 yAxis = _mm_mul_ps(y, row[1]);
        __m128 z = _mm_shuffle_ps(v, v, 0xaa);
        __m128 zAxis = _mm_mul_ps(z, row[2]);
        return _mm_add_ps(_mm_add_ps(yAxis, xAxis), zAxis);
    }
};

struct AffineMatrix {
    PackedRotation rotation;
    __m128 origin;
    __m128 vector() const { return origin; }
    void setVector(__m128 v) { origin = v; }
    AffineMatrix inverse() const {
        AffineMatrix result;
        result.rotation = rotation.transpose();
        __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
        __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(vector(), vector(), 0xff));
        __m128 offset = result.rotation.rotate(negative);
        offset = _mm_mul_ps(offset, reciprocal);
        offset = _mm_shuffle_ps(offset, offset, 0x27);
        offset = _mm_move_ss(offset, reciprocal);
        result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
        return result;
    }

    AffineMatrix operator*(const AffineMatrix& rhs) const {
        AffineMatrix result;
        result.rotation.row[0] = rotation.rotate(rhs.rotation.row[0]);
        result.rotation.row[1] = rotation.rotate(rhs.rotation.row[1]);
        result.rotation.row[2] = rotation.rotate(rhs.rotation.row[2]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55), rotation.row[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa), rotation.row[2]);
        __m128 xy = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0), rotation.row[0]);
        xy = _mm_add_ps(xy, y);
        __m128 rotated = _mm_add_ps(xy, z);
        __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
        __m128 translation = _mm_and_ps(vector(), DirectX_g_XMMask3);
        __m128 w = _mm_and_ps(rhs.vector(), DirectX_g_XMMaskW);
        __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
        __m128 composed = _mm_or_ps(w, xyz);
        result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
        return result;
    }
};

static inline AffineMatrix loadTransform(const NiTransform &src) {
  AffineMatrix value;
  value.rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
  value.rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
  value.rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
  value.setVector(_mm_load_ps(&src.m_Translate.x));
  return value;
}

static inline void storeTransform(NiTransform &dest, const AffineMatrix &src) {
  _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
  _mm_store_ps(&dest.m_Translate.x, src.vector());
}

static inline NiTransform compose(const NiTransform &left, const NiTransform &right) {
  AffineMatrix product = loadTransform(left) * loadTransform(right);
  NiTransform result;
  result.m_fScale = 1.0f;
  _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, product.rotation.row[0]);
  _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, product.rotation.row[1]);
  _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, product.rotation.row[2]);
  _mm_store_ps(&result.m_Translate.x, product.vector());
  return result;
}

static inline void setRow(NiPoint4& row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}

static inline void copyRow(NiPoint4& dst, const NiPoint4& src) {
    setRow(dst, src.v.x, src.v.y, src.v.z, src.v.w);
}

static __forceinline void copyTransform(NiTransform& dst, const NiTransform& src) {
    for (int i = 0; i < 3; ++i)
        copyRow(dst.m_Rotate.m_pEntry[i], src.m_Rotate.m_pEntry[i]);
    dst.m_Translate = src.m_Translate;
    dst.m_fScale = src.m_fScale;
}

// The transform comparison receives the cached transform as its object.
extern bool NiTransform_operator_ne(const NiTransform* self, const NiTransform& xform);

class NiParticleSystem : public NiAVObject {};

class NiPSysColliderManager {
public:
    unsigned char modifierState[0x20];
    NiParticleSystem* m_pkTarget;
};

class NiPSysSpawnModifier;
class NiPSysData;
class NiPSysCollider : public NiRefObject {
public:
    float m_fBounce;
    bool m_bSpawnOnCollide, m_bDieOnCollide;
    NiPSysSpawnModifier* m_pkSpawnModifier;
    NiPoint3 m_kCollisionPoint;
    float m_fCollisionTime;
    NiPSysColliderManager* m_pkManager;
    NiPSysCollider* m_spNext;

    // Slots 2 through 41 precede the collider chain update.
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual NiPSysCollider* Resolve(float start, float& hitTime, NiPSysData* data,
                                    unsigned short particle, const NiPoint3& position);
    virtual void Update(float time, NiPSysData* data, unsigned short particle,
                        NiPoint3* positions, NiPoint3* velocities, NiColorA* colors);
    virtual void SetResolveConstants();
};

struct NiPlane {
    float v[4];
};
// Both constructors return the destination for the following comparison or copy.
// The default plane takes the zero vector by address.
extern NiPlane* NiPlane_ctor_float(NiPlane* self, const void* apNormal, float afConstant);
extern NiPlane* NiPlane_ctor_NiPoint3(NiPlane* self, const NiPoint3& arNormal, const NiPoint3& arPoint);
extern const NiPoint3 NiPoint3_ZERO;  // zero point
extern const NiMatrix3 NiMatrix3_IDENTITY;  // identity rotation (3 rows of 4 floats)

struct NiPSysPlanarCollider : NiPSysCollider {
    NiAVObject* m_pkColliderObj;
    float m_fWidth;
    float m_fHeight;
    NiPoint3 m_kXAxis;
    NiPoint3 m_kYAxis;
    float m_fHalfSqScaledWidth;
    float m_fHalfSqScaledHeight;
    NiPlane m_kPlane;
    NiPoint3 m_kPosition;
    NiMatrix3 m_kRotation;
    NiTransform m_kLastColliderTransform;
    NiTransform m_kLastPSysTransform;

    virtual void SetResolveConstants();
};

static inline bool IsDefault(const NiPlane& plane) {
    NiPlane zero;
    const NiPlane* test = NiPlane_ctor_float(&zero, &NiPoint3_ZERO, 0.0f);
    return plane.v[0] == test->v[0] && plane.v[1] == test->v[1] &&
           plane.v[2] == test->v[2] && plane.v[3] == test->v[3];
}

// src: PC_PDB_2019 0x141c76160
void NiPSysPlanarCollider::SetResolveConstants() {
    if (IsDefault(m_kPlane) ||
        (m_pkColliderObj && (NiTransform_operator_ne(&m_kLastColliderTransform, m_pkColliderObj->m_kWorld) ||
                             NiTransform_operator_ne(&m_kLastPSysTransform, m_pkManager->m_pkTarget->m_kWorld)))) {
        m_kPosition = NiPoint3_ZERO;
        for (int i = 0; i < 3; ++i)
            copyRow(m_kRotation.m_pEntry[i], NiMatrix3_IDENTITY.m_pEntry[i]);
        NiPoint3 kNormal = m_kXAxis.Cross(m_kYAxis);
        kNormal.Unitize();
        float fWidth = m_fWidth;
        float fHeight = m_fHeight;
        if (m_pkColliderObj) {
            NiTransform kCollider;
            kCollider.m_fScale = 1.0f;
            storeTransform(kCollider, loadTransform(m_pkColliderObj->m_kWorld));
            NiTransform kPSys;
            kPSys.m_fScale = 1.0f;
            storeTransform(kPSys, loadTransform(m_pkManager->m_pkTarget->m_kWorld));
            NiTransform kInvPSys;
            kInvPSys.m_fScale = 1.0f;
            storeTransform(kInvPSys, loadTransform(kPSys).inverse());
            NiTransform kColliderToPSys = compose(kInvPSys, kCollider);
            m_kPosition = kColliderToPSys.m_Translate;
            for (int i = 0; i < 3; ++i)
                copyRow(m_kRotation.m_pEntry[i], kColliderToPSys.m_Rotate.m_pEntry[i]);
            // Q14: Preserve the evaluation order of the first dot product.
            const float xy = m_kRotation.m_pEntry[1].v.x;
            const float nz = kNormal.z;
            kNormal = NiPoint3(kNormal.x * m_kRotation.m_pEntry[0].v.x + kNormal.y * xy + nz * m_kRotation.m_pEntry[2].v.x,
                               kNormal.x * m_kRotation.m_pEntry[0].v.y + kNormal.y * m_kRotation.m_pEntry[1].v.y + nz * m_kRotation.m_pEntry[2].v.y,
                               kNormal.x * m_kRotation.m_pEntry[0].v.z + kNormal.y * m_kRotation.m_pEntry[1].v.z + nz * m_kRotation.m_pEntry[2].v.z);
            kNormal.Unitize();
            fWidth *= kColliderToPSys.m_fScale;
            fHeight *= kColliderToPSys.m_fScale;
            copyTransform(m_kLastColliderTransform, kCollider);
            copyTransform(m_kLastPSysTransform, kPSys);
        }
        fWidth *= 0.5f;
        fHeight *= 0.5f;
        m_fHalfSqScaledWidth = fWidth * fWidth;
        m_fHalfSqScaledHeight = fHeight * fHeight;
        NiPlane kPlane;
        m_kPlane = *NiPlane_ctor_NiPoint3(&kPlane, kNormal, m_kPosition);
    }
    if (m_spNext) m_spNext->SetResolveConstants();
}
}   // namespace ns_NiPSysPlanarCollider_SetResolveConstants
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142af3ab0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysPlanarCollider;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysPlanarCollider()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysPlanarCollider = result;
}

// @f4 0x142af3ad0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysPlanarCollider;

void init_ISQRT_FACTOR_NiPSysPlanarCollider()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysPlanarCollider = result;
}
