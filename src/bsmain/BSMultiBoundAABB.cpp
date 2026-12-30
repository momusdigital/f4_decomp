// Functions of bsmain/BSMultiBoundAABB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <DirectXMath.h>
#include "NiRefObject.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stddef.h>
#include "NiBound.h"
#include "NiObject.h"
#include "types/NiStream.h"
#include "types/NiPlane.h"
#include "types/BSMultiBoundShape.h"
#include "types/NiFrustumPlanes.h"

// @f4 0x141cab970  bsmain/BSMultiBoundAABB.cpp:51
namespace ns_BSMultiBoundAABB_CreateClone {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Clone;struct Transform {unsigned x,y,z,w;};
struct BSMultiBoundAABB {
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
virtual void QType();
virtual void QMultiBoundRadius();
virtual void slot42();
virtual void slot43();
virtual void WithinFrustum();
virtual void CompletelyWithinFrustum();
virtual void GetNiBound();
virtual void GetPointWithin();
virtual void SetTransform(const Transform*);void* field8;void* field10;void* field18;Transform transform;unsigned field30,field34,field38;BSMultiBoundAABB* BSMultiBoundAABB_ctor();void BSMultiBoundShape_CopyMembers(BSMultiBoundAABB*,Clone*);BSMultiBoundAABB* BSMultiBoundAABB_CreateClone(Clone*);};
BSMultiBoundAABB* BSMultiBoundAABB::BSMultiBoundAABB_CreateClone(Clone* arCloneData){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);BSMultiBoundAABB* result=(BSMultiBoundAABB*)MemoryManager_Instance_cbuffer.Allocate(0x40,16,true);if(result)result=result->BSMultiBoundAABB_ctor();else result=0;BSMultiBoundShape_CopyMembers(result,arCloneData);result->SetTransform(&transform);result->field30=field30;result->field34=field34;result->field38=field38;return result;}
}   // namespace ns_BSMultiBoundAABB_CreateClone

// @f4 0x141caba20  bsmain/BSMultiBoundAABB.cpp:63
namespace ns_BSMultiBoundAABB_CopyMembers {
extern "C" void BSMultiBoundShape_CopyMembers(void* self);

struct VTable {
    uint64_t unk_field_1[48];
    void (*func180)(void* self, void* arg);
};

struct BSMultiBoundAABB {
    uint64_t unk_field_2[6];
    uint32_t HalfExtents_x;
    uint32_t HalfExtents_y;
    uint32_t HalfExtents_z;
};

extern "C" void BSMultiBoundAABB_CopyMembers(BSMultiBoundAABB* self, void* pDest)
{
    BSMultiBoundShape_CopyMembers(self);
    VTable* vt = *reinterpret_cast<VTable**>(pDest);
    vt->func180(pDest, reinterpret_cast<uint8_t*>(self) + 0x20);
    BSMultiBoundAABB* o = reinterpret_cast<BSMultiBoundAABB*>(pDest);
    o->HalfExtents_x = self->HalfExtents_x;
    o->HalfExtents_y = self->HalfExtents_y;
    o->HalfExtents_z = self->HalfExtents_z;
}
}   // namespace ns_BSMultiBoundAABB_CopyMembers

// @f4 0x141caba70  bsmain/BSMultiBoundAABB.cpp:79
namespace ns_BSMultiBoundAABB_LoadBinary {
// Reads an axis-aligned multi-bound: its base shape data, then its position and its extent.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (BSMultiBoundShape)
class BSMultiBoundShape
{
public:
    void LoadBinary(NiStream& stream);   // BSMultiBoundShape::LoadBinary, the base class's own

    unsigned char unknown000[0x20];
};

// src: RTTI (BSMultiBoundAABB); its fields as the NIF format names them (NifTools nif.xml).
class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    void LoadBinary(NiStream& stream);

    NiPoint3 position;
    unsigned char unknown02C[0x4];
    NiPoint3 extent;
};

void BSMultiBoundAABB::LoadBinary(NiStream& arStream)
{
    BSMultiBoundShape::LoadBinary(arStream);
    position.LoadBinary(arStream);
    extent.LoadBinary(arStream);
}
}   // namespace ns_BSMultiBoundAABB_LoadBinary

// @f4 0x141cabab0  bsmain/BSMultiBoundAABB.cpp:91
void BSMultiBoundShape_LinkObject();

void BSMultiBoundAABB_LinkObject(void)
{
    BSMultiBoundShape_LinkObject();
    return;
}

// @f4 0x141cabac0  bsmain/BSMultiBoundAABB.cpp:103
unsigned char BSMultiBoundShape_RegisterStreamables();

bool BSMultiBoundAABB_RegisterStreamables()
{
    unsigned char result = BSMultiBoundShape_RegisterStreamables();
    return result != 0;
}

// @f4 0x141cabae0  bsmain/BSMultiBoundAABB.cpp:117
namespace ns_BSMultiBoundAABB_SaveBinary {
struct BSMultiBoundAABB;


struct Member30_Object
{
	char data[0x8];
};

struct BSMultiBoundAABB
{
	char pad00[0x20];
	NiPoint3A Center;
	Member30_Object HalfExtents;
};

void BSMultiBoundShape_SaveBinary();
void NiPoint3_SaveBinary(void*, unsigned __int64);

void BSMultiBoundAABB_SaveBinary(BSMultiBoundAABB* apThis, unsigned __int64 arStream)
{
	BSMultiBoundShape_SaveBinary();
	NiPoint3_SaveBinary(&apThis->Center, arStream);
	NiPoint3_SaveBinary(&apThis->HalfExtents, arStream);
}
}   // namespace ns_BSMultiBoundAABB_SaveBinary

// @f4 0x141cabbb0  bsmain/BSMultiBoundAABB.cpp:147
namespace ns_BSMultiBoundAABB_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct NiObject
{
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0x10, true);
    }
    char data[0x40];
};

NiObject* BSMultiBoundAABB_ctor(void* memory);

NiObject* BSMultiBoundAABB_CreateObject()
{
    void* memory = new NiObject;
    if (memory)
        return BSMultiBoundAABB_ctor(memory);
    return 0;
}
}   // namespace ns_BSMultiBoundAABB_CreateObject

// @f4 0x141cabc10  bsmain/BSMultiBoundAABB.cpp:37
namespace ns_BSMultiBoundAABB_ctor {
struct BSMultiBoundAABB;

struct BSMultiBoundAABB
{
	void** pVtable;
	char pad08[0x18];
	float Center_x;
	float Center_y;
	float Center_z;
	char pad2c[0x4];
	float HalfExtents_x;
	float HalfExtents_y;
	float HalfExtents_z;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern void* BSMultiBoundAABB_vftable[];
void BSMultiBoundShape_ctor();

BSMultiBoundAABB* BSMultiBoundAABB_ctor(BSMultiBoundAABB* apThis)
{
	BSMultiBoundShape_ctor();
	apThis->pVtable = BSMultiBoundAABB_vftable;
	apThis->Center_x = NiPoint3_ZERO;
	apThis->Center_y = NiPoint3_ZERO_y;
	apThis->Center_z = NiPoint3_ZERO_z;
	apThis->HalfExtents_x = NiPoint3_ZERO;
	float v0 = NiPoint3_ZERO_y;
	apThis->HalfExtents_y = v0;
	apThis->HalfExtents_z = NiPoint3_ZERO_z;
	return apThis;
}
}   // namespace ns_BSMultiBoundAABB_ctor

// @f4 0x141cabc90  bsmain/BSMultiBoundAABB.cpp:179
class BSMultiBoundAABB;

unsigned int BSMultiBoundAABB_QType(const BSMultiBoundAABB*)
{
    return 0x1u;
}

// @f4 0x141cabca0  bsmain/BSMultiBoundAABB.cpp:41
// src: REASONED copies the observed fields in order.
void CopyDword0To20And4To24And8To28(uint32_t* dest, const uint32_t* src) {
    dest[8] = src[0];
    dest[9] = src[1];
    dest[10] = src[2];
}

// @f4 0x141cabcc0  bsmain/BSMultiBoundAABB.cpp:191
namespace ns_BSMultiBoundAABB_GetVertices {
// src: PC_PDB_2019 (BSMultiBoundShape; only its size matters here)
class BSMultiBoundShape
{
public:
    virtual ~BSMultiBoundShape();

    unsigned char pad_0008[0x20 - 0x8];
};

// src: PC_PDB_2019 (BSMultiBoundAABB: an axis-aligned box given by its centre and half extents, 0x40 bytes)
class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    void GetVertices(NiPoint3* apPoints) const;

    NiPoint3A Center;        // +0x20
    NiPoint3A HalfExtents;   // +0x30
};

// BSMultiBoundAABB::GetVertices: writes the box's eight corners.
// src: PC_PDB_2019 0x141cabcc0
void BSMultiBoundAABB::GetVertices(NiPoint3* apPoints) const
{
    float fMaxX = Center.x + HalfExtents.x;
    float fMinX = Center.x - HalfExtents.x;
    float fMaxY = Center.y + HalfExtents.y;
    float fMinY = Center.y - HalfExtents.y;
    float fMaxZ = Center.z + HalfExtents.z;
    float fMinZ = Center.z - HalfExtents.z;

    apPoints[0].x = fMaxX;
    apPoints[0].y = fMaxY;
    apPoints[0].z = fMaxZ;
    apPoints[1].x = fMaxX;
    apPoints[1].y = fMaxY;
    apPoints[1].z = fMinZ;
    apPoints[2].x = fMaxX;
    apPoints[2].y = fMinY;
    apPoints[2].z = fMaxZ;
    apPoints[3].x = fMaxX;
    apPoints[3].y = fMinY;
    apPoints[3].z = fMinZ;
    apPoints[4].x = fMinX;
    apPoints[4].y = fMaxY;
    apPoints[4].z = fMaxZ;
    apPoints[5].x = fMinX;
    apPoints[5].y = fMaxY;
    apPoints[5].z = fMinZ;
    apPoints[6].x = fMinX;
    apPoints[6].y = fMinY;
    apPoints[6].z = fMaxZ;
    apPoints[7].x = fMinX;
    apPoints[7].y = fMinY;
    apPoints[7].z = fMinZ;
}
}   // namespace ns_BSMultiBoundAABB_GetVertices

// @f4 0x141cabd90  bsmain/BSMultiBoundAABB.cpp:270
namespace ns_BSMultiBoundAABB_CheckBound_NiBound {
// src: PC_PDB_2019 0x141cabd90

using namespace DirectX;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class BSMultiBoundShape
{
public:
    enum BSMBIntersectResult { None, Partial, ContainsTarget };
    virtual BSMBIntersectResult CheckBound(const NiBound&) const;
private:
    unsigned char state[0x10];
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    virtual BSMBIntersectResult CheckBound(const NiBound& aTargetBound) const;
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};
static_assert(sizeof(BSMultiBoundAABB) == 0x40, "BSMultiBoundAABB layout");

inline XMVECTOR RepeatXInW(FXMVECTOR v)
{
    XMVECTORI32 lanes = {v.m128_i32[0], v.m128_i32[1], v.m128_i32[2], v.m128_i32[0]};
    return lanes.v;
}

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundAABB::CheckBound(const NiBound& aTargetBound) const
{
    XMVECTOR extents = _mm_loadu_ps(reinterpret_cast<const float*>(&HalfExtents));
    XMVECTOR bound = _mm_loadu_ps(reinterpret_cast<const float*>(&aTargetBound));
    XMVECTOR radius = XMVectorSplatW(bound);
    XMVECTOR center = _mm_loadu_ps(reinterpret_cast<const float*>(&Center));
    XMVECTOR offset = XMVectorAbs(XMVectorSubtract(bound, center));

    XMVECTOR inner = XMVectorSubtract(offset, XMVectorSubtract(extents, radius));
    XMVECTOR outer = XMVectorSubtract(offset, XMVectorAdd(extents, radius));
    inner = RepeatXInW(inner);
    outer = RepeatXInW(outer);
    uint32_t innerFlags = XMVector4GreaterR(inner, XMVectorZero());
    uint32_t outerFlags = XMVector4GreaterR(outer, XMVectorZero());
    if ((innerFlags & XM_CRMASK_CR6FALSE) != 0)
        return ContainsTarget;
    return (outerFlags & XM_CRMASK_CR6FALSE) != 0 ? Partial : None;
}
}   // namespace ns_BSMultiBoundAABB_CheckBound_NiBound

// @f4 0x141cac0d0  bsmain/BSMultiBoundAABB.cpp:656
namespace ns_BSMultiBoundAABB_WithinFrustum {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};






class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    virtual bool WithinFrustum(const NiFrustumPlanes& aPlanes) const;
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

// src: PC_PDB_2019 0x141cac0d0
bool BSMultiBoundAABB::WithinFrustum(const NiFrustumPlanes& aPlanes) const
{
    const float hiX = Center.x + HalfExtents.x;
    const float loX = Center.x - HalfExtents.x;
    const float hiY = Center.y + HalfExtents.y;
    const float loY = Center.y - HalfExtents.y;
    const float hiZ = Center.z + HalfExtents.z;
    const float loZ = Center.z - HalfExtents.z;
    NiPoint3 kboxpoints[8];
    kboxpoints[0].x = hiX;
    kboxpoints[0].y = hiY;
    kboxpoints[0].z = hiZ;
    kboxpoints[1].x = hiX;
    kboxpoints[1].y = hiY;
    kboxpoints[1].z = loZ;
    kboxpoints[2].x = hiX;
    kboxpoints[2].y = loY;
    kboxpoints[2].z = hiZ;
    kboxpoints[3].x = hiX;
    kboxpoints[3].y = loY;
    kboxpoints[3].z = loZ;
    kboxpoints[4].x = loX;
    kboxpoints[4].y = hiY;
    kboxpoints[4].z = hiZ;
    kboxpoints[5].x = loX;
    kboxpoints[5].y = hiY;
    kboxpoints[5].z = loZ;
    kboxpoints[6].x = loX;
    kboxpoints[6].y = loY;
    kboxpoints[6].z = hiZ;
    kboxpoints[7].x = loX;
    kboxpoints[7].y = loY;
    kboxpoints[7].z = loZ;

    bool inside = true;
    int step = 1;
    unsigned int mask = 1;
    int first = 0;
    unsigned int heightBits;
    memcpy(&heightBits, &HalfExtents.z, sizeof(heightBits));
    if (heightBits == 0) {
        step = 2;
        first = 1;
    }

    for (int i = 0; i < 6 && inside; ++i, mask <<= 1) {
        if (aPlanes.m_uiActivePlanes & mask) {
            bool allBehind = true;
            for (int j = first; j < 8 && allBehind; j += step) {
                const NiPoint3& point = kboxpoints[j];
                const NiPlane& plane = aPlanes.m_akCullingPlanes[i];
                const NiPoint3& normal = plane.m_kNormal;
                const float distance = point.x * normal.x + point.y * normal.y + point.z * normal.z - plane.m_fConstant;
                const int side = !(distance >= 0.0f) ? 2 : (distance > 0.0f ? 1 : 0);
                allBehind = side == 2;
            }
            inside = !allBehind;
        }
    }
    return inside;
}
}   // namespace ns_BSMultiBoundAABB_WithinFrustum

// @f4 0x141cac2a0  bsmain/BSMultiBoundAABB.cpp:562
namespace ns_BSMultiBoundAABB_WithinPlanes {
namespace DirectX {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
}



extern const __m128 xmm_000000004f800000000000004f800000;
extern const __m128 xmm_bf8000003f800000bf8000003f800000;
extern const __m128 xmm_bf800000bf8000003f8000003f800000;
extern const __m128 xmm_bf800000bf800000bf800000bf800000;

class __declspec(align(16)) BSMultiBoundAABB : public BSMultiBoundShape {
public:
  __declspec(align(16)) NiPoint3A Center;
  NiPoint3A HalfExtents;
  bool WithinPlanes(const DirectX::XMFLOAT4A *apPlanes) const;
};

static inline __m128 Load3(const NiPoint3 &p) {
  __m128 x = _mm_load_ss(&p.x);
  __m128 y = _mm_load_ss(&p.y);
  __m128 z = _mm_load_ss(&p.z);
  return _mm_movelh_ps(_mm_unpacklo_ps(x, y), z);
}

struct PlaneIterator {
  const DirectX::XMFLOAT4A* planes;
  unsigned index;
  __m128 Get() const { return _mm_load_ps(&planes[index].x); }
  void Advance() { ++index; }
};

// src: PC_PDB_2019 0x141cac2a0
bool BSMultiBoundAABB::WithinPlanes(const DirectX::XMFLOAT4A *apPlanes) const {
  __m128 xCorners[2];
  __m128 selection[2];
  __m128 extentLane[3];
  __m128 centerLane[3];
  __m128 zero = _mm_setzero_ps();
  __m128 extents = Load3(HalfExtents);
  __m128 center = Load3(Center);
  __m128 flat = _mm_cmpeq_ps(extents, zero);

  extentLane[2] = _mm_shuffle_ps(extents, extents, 0xaa);
  extentLane[1] = _mm_shuffle_ps(extents, extents, 0x55);
  extentLane[0] = _mm_shuffle_ps(extents, extents, 0);
  __m128 yDelta = _mm_mul_ps(extentLane[1], xmm_bf800000bf8000003f8000003f800000);
  __m128 zDelta = _mm_mul_ps(extentLane[2], xmm_bf8000003f800000bf8000003f800000);

  centerLane[2] = _mm_shuffle_ps(center, center, 0xaa);
  centerLane[1] = _mm_shuffle_ps(center, center, 0x55);
  centerLane[0] = _mm_shuffle_ps(center, center, 0);
  __m128 yCorners = _mm_add_ps(yDelta, centerLane[1]);
  __m128 zCorners = _mm_add_ps(zDelta, centerLane[2]);
  xCorners[0] = _mm_add_ps(centerLane[0], extentLane[0]);
  xCorners[1] = _mm_sub_ps(centerLane[0], extentLane[0]);

  // Apply the corner mask only when the Z half-extent is zero.
  selection[0] = _mm_and_ps(_mm_shuffle_ps(flat, flat, 0xaa), xmm_000000004f800000000000004f800000);
  selection[1] = _mm_and_ps(selection[0], xmm_bf800000bf800000bf800000bf800000);

  PlaneIterator it = {apPlanes, 0};
  for (; it.index < 6; it.Advance()) {
    __m128 plane = it.Get();
    __m128 pz = _mm_shuffle_ps(plane, plane, 0xaa);
    __m128 pw = _mm_shuffle_ps(plane, plane, 0xff);
    __m128 px = _mm_shuffle_ps(plane, plane, 0);
    __m128 py = _mm_shuffle_ps(plane, plane, 0x55);

    __m128 yz = _mm_add_ps(zero, _mm_mul_ps(zCorners, pz));
    yz = _mm_add_ps(yz, _mm_mul_ps(yCorners, py));
    __m128 hi = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(px, xCorners[0]), yz), pw);
    hi = _mm_or_ps(_mm_andnot_ps(selection[0], hi), selection[1]);
    __m128 lo = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(px, xCorners[1]), yz), pw);
    lo = _mm_or_ps(_mm_andnot_ps(selection[0], lo), selection[1]);
    if (_mm_movemask_ps(_mm_cmplt_ps(hi, zero)) == 0xf &&
        _mm_movemask_ps(_mm_cmplt_ps(lo, zero)) == 0xf)
      return false;
  }
  return true;
}
}   // namespace ns_BSMultiBoundAABB_WithinPlanes

// @f4 0x141cac500  bsmain/BSMultiBoundAABB.cpp:772
namespace ns_BSMultiBoundAABB_GetNiBound {
struct BSMultiBoundAABB
{
    uint8_t unknown000[0x20];
    uint32_t Center_x;
    uint32_t Center_y;
    uint32_t Center_z;
    uint8_t unknown02c[4];
    __m128 vector030;
};

struct NiBound
{
    uint32_t m_kCenter_x;
    uint32_t m_kCenter_y;
    uint32_t m_kCenter_z;
    float m_fRadius;
};

extern __m128 DirectX_g_XMInfinity;

void BSMultiBoundAABB_GetNiBound(const BSMultiBoundAABB* object, NiBound& aBound)
{
    __m128 sum = object->vector030;
    sum = _mm_mul_ps(sum, sum);
    __m128 scratch = _mm_shuffle_ps(sum, sum, 0x66);
    sum = _mm_add_ss(sum, scratch);
    scratch = _mm_shuffle_ps(scratch, scratch, 0x55);
    sum = _mm_add_ss(sum, scratch);
    sum = _mm_shuffle_ps(sum, sum, 0);
    scratch = _mm_sqrt_ps(sum);
    __m128 mask = _mm_load_ps((const float*)&DirectX_g_XMInfinity);
    aBound.m_kCenter_x = object->Center_x;
    aBound.m_kCenter_y = object->Center_y;
    aBound.m_kCenter_z = object->Center_z;
    _mm_store_ss(&aBound.m_fRadius, _mm_and_ps(_mm_cmpneq_ps(mask, scratch), scratch));
}
}   // namespace ns_BSMultiBoundAABB_GetNiBound

// @f4 0x141cac900  bsmain/BSMultiBoundAABB.cpp:150
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundAABB_ctor(unsigned __int64);

void CreateNS_BSMultiBoundAABB_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x40, 0x10, true);
	if (r1)
	{
	BSMultiBoundAABB_ctor(r1);
	return;
	}
}

// @f4 0x141cac980  WindowsKits/8.0/include/um/directxmathvector.inl:1230
__m128 DirectX_XMVectorSwizzle(uint64_t V, uint64_t E0, uint64_t E1, uint64_t E2, uint64_t E3)
{
    __m128 vectorValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(V + (static_cast<uint64_t>(static_cast<uint32_t>(E0)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1)) = value61;
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(V + (static_cast<uint64_t>(static_cast<uint32_t>(E1)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 4) = value151;
    const uint32_t value251 = *reinterpret_cast<const uint32_t*>(V + (static_cast<uint64_t>(static_cast<uint32_t>(E2)) * 4));
    const uint32_t value321 = *reinterpret_cast<const uint32_t*>(V + (static_cast<uint64_t>(static_cast<uint32_t>(E3)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 8) = value251;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 12) = value321;
    const __m128 value431 = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uintptr_t>(&vectorValue1)));
    return value431;
}

// @f4 0x142af4620  bsmain/BSMultiBoundAABB.cpp:31
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundAABB_ms_RTTI;
extern TypeInfo BSMultiBoundShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundAABB type by name.  src: STRING "BSMultiBoundAABB"
void init_BSMultiBoundAABB_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundAABB_ms_RTTI, "BSMultiBoundAABB", &BSMultiBoundShape_ms_RTTI);
}
