// Functions of gamebryo/corelibs/niparticle/NiPSysSphericalCollider in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include "NiRefObject.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"
#include "shared/RefCounted.h"
#include "shared/NiColorA.h"
#include "types/NiParticleInfo.h"
#include "types/NiRTTI.h"
#include "types/NiPSysSpawnModifier.h"
#include "types/NiPSysColliderManager.h"

// @f4 0x141c79bc0  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:182
struct CloneContext;

struct PhysicsObject {
    uint64_t objectState[9];
    uint32_t shapeFlags;

    void NiPSysCollider_CopyMembers(PhysicsObject* target, CloneContext* context) const;
    void NiPSysSphericalCollider_CopyMembers(PhysicsObject* target, CloneContext* context) const;
};

void PhysicsObject::NiPSysSphericalCollider_CopyMembers(PhysicsObject* target, CloneContext* context) const
{
    NiPSysCollider_CopyMembers(target, context);
    target->shapeFlags = shapeFlags;
}

// @f4 0x141c79bf0  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:218
namespace ns_NiPSysSphericalCollider_LoadBinary {
// NiPSysSphericalCollider::LoadBinary (vtable slot 27): loads the base
// collider data and the collider object link, then the radius (10.0.1.19 and up).

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysSphericalCollider
{
	char pad00[0x48];
	float radius;  // +0x48
};

void NiPSysCollider_LoadBinary(NiPSysSphericalCollider* self, NiStream* stream);

void NiPSysSphericalCollider_LoadBinary(NiPSysSphericalCollider* self, NiStream& kStream)
{
	NiPSysCollider_LoadBinary(self, &kStream);
	NiStream_ReadLinkID(&kStream);
	if (kStream.fileVersion >= 0x0A000113)
		StreamRead(&kStream, &self->radius, 4);
}
}   // namespace ns_NiPSysSphericalCollider_LoadBinary

// @f4 0x141c79c50  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:229
struct Stream{void* NiStream_GetObjectFromLinkID();};struct Controller{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* target;void NiPSysCollider_LinkObject(Stream*);void NiPSysSphericalCollider_LinkObject(Stream*);};void Controller::NiPSysSphericalCollider_LinkObject(Stream* stream){NiPSysCollider_LinkObject(stream);target=stream->NiStream_GetObjectFromLinkID();}

// @f4 0x141c79c90  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:236
void NiPSysCollider_RegisterStreamables();

void NiPSysSphericalCollider_RegisterStreamables(void)
{
    NiPSysCollider_RegisterStreamables();
    return;
}

// @f4 0x141c79ca0  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:241
extern "C" void NiPSysCollider_SaveBinary(void* self);

struct Cls {
    uint8_t unk00[0x40];
    void* unk40;
    uint8_t unk48[0x358];
};

extern "C" void NiPSysSphericalCollider_SaveBinary(Cls* self, void* arg)
{
    NiPSysCollider_SaveBinary(self);
    void** vtbl = *reinterpret_cast<void***>(arg);
    typedef void (*Fn58)(void*, void*);
    reinterpret_cast<Fn58>(vtbl[0x58 / 8])(arg, self->unk40);
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x3a0);
    void** vtbl2 = *reinterpret_cast<void***>(rbx);
    typedef uint64_t (*Fn30)(void*, void*, uint32_t);
    uint64_t result = reinterpret_cast<Fn30>(vtbl2[0x30 / 8])(rbx, reinterpret_cast<uint8_t*>(self) + 0x48, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += result;
}

// @f4 0x141c79d80  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:215
namespace ns_NiPSysSphericalCollider_CreateObject {
extern __declspec(thread) int32_t etMemContextS;
extern char     MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
	}
	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }
	int32_t saved;
};

extern const float real_3f800000;  // 1.0f

struct NiPSysSpawnModifier;
struct NiPSysSphericalCollider;

NiPSysSphericalCollider* InitializeSphericalCollider(NiPSysSphericalCollider* apCollider, float afBounce, bool abSpawnOnCollide, bool abDieOnCollide, NiPSysSpawnModifier* apSpawn, NiAVObject* apObj, float afRadius) throw();

struct NiPSysSphericalColliderFactory
{
	static NiObject* CreateObject();
};

// src: PC_PDB_2019 0x141c79d80 (NiPSysSphericalCollider::CreateObject)
NiObject* NiPSysSphericalColliderFactory::CreateObject()
{
	AllocContext context(62);
	void* mem = MemoryManager::GetSingleton().Allocate(0xE0, 0, false);
	NiObject* result = mem ? reinterpret_cast<NiObject*>(InitializeSphericalCollider(static_cast<NiPSysSphericalCollider*>(mem), real_3f800000, false, false, 0, 0, real_3f800000)) : 0;
	context.Restore();
	return result;
}
}   // namespace ns_NiPSysSphericalCollider_CreateObject

// @f4 0x141c79e50  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:39
namespace ns_NiPSysSphericalCollider_ctor {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiPoint4 {
  float x, y, z, w;
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &p) {
    set(p.x, p.y, p.z, p.w);
    return *this;
  }
};
struct NiMatrix3 {
  NiPoint4 rows[3];
};
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
struct NiPSysSpawnModifier;
struct ColliderRefObject {
  const void *methods;
  unsigned refCount;
};
class NiPSysColliderManager;
struct NiPSysCollider : ColliderRefObject {
  float restitution;
  bool spawnOnCollide, dieOnCollide;
  NiPSysSpawnModifier *spawnModifier;
  NiPoint3 previousPosition;
  float collisionTime;
  NiPSysColliderManager* manager;
  NiPSysCollider *next;
};
struct NiPSysSphericalCollider : NiPSysCollider {
  NiAVObject *colliderObject;
  float radius, radiusSquared, worldRadius;
  NiPoint3 center;
  NiTransform previous, current;
};
extern const NiPoint3 NiPoint3_ZERO;
extern const NiMatrix3 NiMatrix3_ZERO;
extern const void *const NiPSysSphericalCollider_vftable[];
extern void NiPSysCollider_ctor(NiPSysCollider *, float, bool, bool,
                          NiPSysSpawnModifier *);
// src: RTTI identifies the spherical particle collider vtable.
NiPSysSphericalCollider *
InitializeSphericalCollider(NiPSysSphericalCollider *sphere, float fBounce,
                            bool bSpawnOnCollide, bool bDieOnCollide, NiPSysSpawnModifier *pkSpawnModifier,
                            NiAVObject *pkColliderObj, float fRadius) {
  NiPSysCollider_ctor(sphere, fBounce, bSpawnOnCollide, bDieOnCollide, pkSpawnModifier);
  sphere->methods = NiPSysSphericalCollider_vftable;
  sphere->colliderObject = pkColliderObj;
  sphere->radius = 1.0f;
  sphere->radiusSquared = 0.0f;
  sphere->worldRadius = 1.0f;
  sphere->center = NiPoint3_ZERO;
  sphere->previous.m_fScale = 1.0f;
  sphere->current.m_fScale = 1.0f;
  if (fRadius >= 0.0f)
    sphere->radius = fRadius;
  NiPoint3 invalid = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
  sphere->previous.m_Translate = sphere->current.m_Translate = invalid;
  sphere->previous.m_Rotate = sphere->current.m_Rotate = NiMatrix3_ZERO;
  sphere->previous.m_fScale = sphere->current.m_fScale = -FLT_MAX;
  return sphere;
}
}   // namespace ns_NiPSysSphericalCollider_ctor

// @f4 0x141c7a330  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:120
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysSphericalCollider_Update {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


// src: PC_PDB_2019 (class NiParticleInfo, 32 bytes); only what is used here is declared
// Stands for the engine's member-wise NiPoint3::operator= (kept copy 0x1400079e0), which the shared NiPoint3.h does not
// declare; 'a = b' with the header's trivial copy merges the stores and gives different bytes.
inline void AssignMemberwise(NiPoint3& arDst, const NiPoint3& arSrc)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    arDst.z = arSrc.z;
}


// src: PC_PDB_2019 (class NiPSysData, 176 bytes); only what is used here is declared
class NiPSysData
{
public:
    NiParticleInfo* GetParticleInfo() { return m_pkParticleInfo; }

    char cPad00[0x90];
    NiParticleInfo* m_pkParticleInfo;   // 90
};

// src: PC_PDB_2019 (class NiPSysCollider); only what is used here is declared
class NiPSysCollider : public NiRefObject
{
public:
    virtual void Update(float fTime, NiPSysData* pkData, unsigned short usCurParticle, NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors);

    float m_fBounce;               // 10
    char cPad14[0x20 - 0x14];
    NiPoint3 m_kCollisionPoint;    // 20
    char cPad2C[0x40 - 0x2C];
};

// src: PC_PDB_2019 (class NiPSysSphericalCollider, 224 bytes); only what is used here is declared
class NiPSysSphericalCollider : public NiPSysCollider
{
public:
    virtual void Update(float fTime, NiPSysData* pkData, unsigned short usCurParticle, NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors);

    NiAVObject* m_pkColliderObj;   // 40
    float m_fRadius;               // 48
    float m_fScaledRadius;         // 4C
    float m_fRadiusSq;             // 50
    NiPoint3 m_kPosition;          // 54
};

// src: PC_PDB_2019 0x141c7a330
void NiPSysSphericalCollider::Update(float fTime, NiPSysData* pkData, unsigned short usCurParticle, NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors)
{
    NiParticleInfo* pkCurrentParticle = &pkData->GetParticleInfo()[usCurParticle];
    NiPoint3 kNormal = m_kCollisionPoint - m_kPosition;
    kNormal *= 1.0f / m_fScaledRadius;
    float fDot = pkCurrentParticle->m_kVelocity.x * kNormal.x + pkCurrentParticle->m_kVelocity.y * kNormal.y + pkCurrentParticle->m_kVelocity.z * kNormal.z;
    kNormal *= -fDot;
    AssignMemberwise(pkCurrentParticle->m_kVelocity, pkCurrentParticle->m_kVelocity + kNormal);
    AssignMemberwise(pkCurrentParticle->m_kVelocity, pkCurrentParticle->m_kVelocity + kNormal);
    AssignMemberwise(pkCurrentParticle->m_kVelocity, pkCurrentParticle->m_kVelocity * m_fBounce);

    NiPSysCollider::Update(fTime, pkData, usCurParticle, apVerts, apNormals, apColors);
}
}   // namespace ns_NiPSysSphericalCollider_Update
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c7a460  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:138
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_NiPSysSphericalCollider_SetResolveConstants {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct PackedRotation {
  __m128 row[3];

  __m128 rotate(__m128 v) const {
    // Q14: Broadcast the lanes and weight the basis in XYZ order.
    PackedRotation lanes;
    lanes.row[0] = _mm_shuffle_ps(v, v, 0x0);
    lanes.row[1] = _mm_shuffle_ps(v, v, 0x55);
    lanes.row[2] = _mm_shuffle_ps(v, v, 0xaa);
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(lanes.row[0], row[0]);
    weighted.row[1] = _mm_mul_ps(lanes.row[1], row[1]);
    weighted.row[2] = _mm_mul_ps(lanes.row[2], row[2]);
    return _mm_add_ps(_mm_add_ps(weighted.row[1], weighted.row[0]), weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

// Q14: Reuse the packed X axis when rotating the translation.
static inline __m128 Rotate(const __m128& xAxis, const NiPoint4* yz, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(yz[0].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(xAxis, _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(yz[1].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

static inline void InvertTransform(NiTransform &dest, const NiTransform &world) {
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 translation = _mm_load_ps(&world.m_Translate.x);
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), translation);
  const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
  __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
  __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
  __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
  __m128 abLow = _mm_shuffle_ps(a, b, 0x44);
  __m128 abHigh = _mm_shuffle_ps(a, b, 0xee);
  __m128 cdLow = _mm_shuffle_ps(c, fourth, 0x44);
  __m128 cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
  PackedRotation inverse;
  inverse.row[0] = _mm_shuffle_ps(abLow, cdLow, 0x88);
  inverse.row[1] = _mm_shuffle_ps(abLow, cdLow, 0xdd);
  inverse.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
  __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(translation, translation, 0xff));
  __m128 offset = inverse.rotate(negative);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, inverse.row[0]);
  _mm_store_ps(rotation.m_pEntry[1].m_pt, inverse.row[1]);
  _mm_store_ps(rotation.m_pEntry[2].m_pt, inverse.row[2]);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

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
  AffineMatrix product;
  PackedRotation basis = loadTransform(left).rotation;
  PackedRotation input;
  input.row[0] = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
  input.row[1] = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
  product.rotation.row[0] = basis.rotate(input.row[0]);
  input.row[2] = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
  product.rotation.row[1] = basis.rotate(input.row[1]);
  product.rotation.row[2] = basis.rotate(input.row[2]);
  __m128 origin = _mm_load_ps(&left.m_Translate.x);
  __m128 position = _mm_load_ps(&right.m_Translate.x);
  __m128 rotated = Rotate(basis.row[0], &left.m_Rotate.m_pEntry[1], position);
  __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
  __m128 translation = _mm_and_ps(origin, DirectX_g_XMMask3);
  __m128 w = _mm_and_ps(position, DirectX_g_XMMaskW);
  __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
  __m128 composed = _mm_or_ps(w, xyz);
  product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
  NiTransform result;
  _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, product.rotation.row[0]);
  // Q14: Initialize scale between the first two row stores.
  result.m_fScale = 1.0f;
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

extern bool NiTransform_operator_ne(const NiTransform* self, const NiTransform& xform);

class NiParticleSystem : public NiAVObject {};

class NiPSysColliderManager {
public:
    unsigned char modifierState[0x20];
    NiParticleSystem* m_pkTarget;
};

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

class NiPSysSphericalCollider : public NiPSysCollider {
public:
    NiAVObject* m_pkColliderObj;
    float m_fRadius;
    float m_fScaledRadius;
    float m_fRadiusSq;
    NiPoint3 m_kPosition;
    NiTransform m_kLastColliderTransform;
    NiTransform m_kLastPSysTransform;
    virtual void SetResolveConstants();
};

// src: PC_PDB_2019 0x141c7a460
void NiPSysSphericalCollider::SetResolveConstants() {
    if (NiTransform_operator_ne(&m_kLastColliderTransform, m_pkColliderObj->m_kWorld) ||
        NiTransform_operator_ne(&m_kLastPSysTransform, m_pkManager->m_pkTarget->m_kWorld)) {
        NiTransform kCollider;
        kCollider.m_fScale = 1.0f;
        if (m_pkColliderObj)
            copyTransform(kCollider, m_pkColliderObj->m_kWorld);
        else
            kCollider.MakeIdentity();

        NiTransform kPSys;
        kPSys.m_fScale = 1.0f;
        storeTransform(kPSys, loadTransform(m_pkManager->m_pkTarget->m_kWorld));
        NiTransform kInvPSys;
        kInvPSys.m_fScale = 1.0f;
        InvertTransform(kInvPSys, kPSys);
        NiTransform kColliderToPSys = compose(kInvPSys, kCollider);
        m_kPosition = kColliderToPSys.m_Translate;
        m_fScaledRadius = m_fRadius * kColliderToPSys.m_fScale;
        m_fRadiusSq = m_fScaledRadius * m_fScaledRadius;
        copyTransform(m_kLastPSysTransform, kPSys);
        copyTransform(m_kLastColliderTransform, kCollider);
    }
    if (m_spNext)
        m_spNext->SetResolveConstants();
}
}   // namespace ns_NiPSysSphericalCollider_SetResolveConstants
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141c7ab10  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:189
namespace ns_NiPSysSphericalCollider_ProcessClone {
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.


void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysCollider_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysSphericalCollider {
    char pad00[0x40];
    NiObject* m_pkColliderObj;   // +0x40
};

void NiPSysSphericalCollider_ProcessClone(NiPSysSphericalCollider* self, NiCloningProcess& kCloning)
{
    NiPSysCollider_ProcessClone((NiObject*)self, &kCloning);
    NiObject* clone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, clone);
    NiPSysSphericalCollider* dest = (NiPSysSphericalCollider*)clone;
    if (self->m_pkColliderObj) {
        NiObject* fieldClone;
        bool cloned = kCloning.cloneMap.Lookup(self->m_pkColliderObj, fieldClone);
        dest->m_pkColliderObj = cloned ? fieldClone : self->m_pkColliderObj;
    }
}
}   // namespace ns_NiPSysSphericalCollider_ProcessClone

// @f4 0x141c7ac20  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:215
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysSphericalCollider_CreateObject();

void CreateNS_NiPSysSphericalCollider_Create(void)
{
    NiPSysSphericalCollider_CreateObject();
    return;
}

// @f4 0x141c7ac30
namespace ns_NiPSysSphericalCollider_dtor {
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiRefObject {
    void* vtable;
    uint32_t refCount;
    uint32_t pad0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};


extern "C" void NiPSysSphericalCollider_dtor(NiRefObject* self)
{
    RefCounted* obj = static_cast<RefCounted*>(self->unk38);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
        }
    }
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiPSysSphericalCollider_dtor

// @f4 0x141c7ac70
namespace ns_NiPSysSphericalCollider_scalar_deleting_dtor {
// Base of the reference-counted Gamebryo objects: slot 0 destructor, slot 1 DeleteThis.
struct NiPSysCollider
{
    virtual ~NiPSysCollider();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

extern const void* NiRefObject_vftable[];
extern long NiRefObject_ms_uiObjects;

// NiPSysSphericalCollider  // src: RTTI
struct NiPSysSphericalCollider
{
    const void* const* vtable;
    long refCount;
    void* unk10;
    NiPSysSpawnModifier* m_pkSpawnModifier;
    void* unk20;
    void* unk28;
    NiPSysColliderManager* m_pkManager;
    NiPSysCollider* m_spNext_m_pObject;

    NiPSysSphericalCollider* NiPSysSphericalCollider_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: drops the held object, falls back to the NiRefObject state, then frees the block when asked.
NiPSysSphericalCollider* NiPSysSphericalCollider::NiPSysSphericalCollider_scalar_deleting_dtor(uint32_t flags)
{
    NiPSysCollider* held = m_spNext_m_pObject;
    if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0)
        held->DeleteThis();
    vtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_NiPSysSphericalCollider_scalar_deleting_dtor

// @f4 0x141c7acf0  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.h:26
namespace ns_NiPSysSphericalCollider_GetRTTI {
extern const NiRTTI NiPSysSphericalCollider_ms_RTTI;

class NiPSysSphericalCollider {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysSphericalCollider::GetRTTI() const
{
    return &NiPSysSphericalCollider_ms_RTTI;
}
}   // namespace ns_NiPSysSphericalCollider_GetRTTI

// @f4 0x141c7ad00  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.inl:31
struct Object {
    char unk00[0x48];
    float value;  // 48
};

// src: reasoned; stores the value unless it is negative. Name unknown.
void NiPSysSphericalCollider_SetRadius(Object* object, float value)
{
    if (value >= 0.0f) {
        object->value = value;
    }
}

// @f4 0x142af3da0  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysSphericalCollider_ms_RTTI;
extern TypeInfo NiPSysCollider_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysSphericalCollider type by name.  src: STRING "NiPSysSphericalCollider"
void init_NiPSysSphericalCollider_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysSphericalCollider_ms_RTTI, "NiPSysSphericalCollider", &NiPSysCollider_ms_RTTI);
}
