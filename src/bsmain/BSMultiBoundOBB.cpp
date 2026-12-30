// Functions of bsmain/BSMultiBoundOBB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "NiPoint3A.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <cstring>
#include "NiTransform.h"
#include <intrin.h>
#include "shared/ConstructedObject.h"

// @f4 0x141cac9c0  bsmain/BSMultiBoundOBB.cpp:45
namespace ns_BSMultiBoundOBB_CreateClone {
struct NiObject;

struct NiObject
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSMultiBoundOBB_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundAABB_ctor(NiObject*);
void BSMultiBoundOBB_CopyMembers(unsigned __int64, NiObject*, unsigned __int64);

NiObject* BSMultiBoundOBB_CreateClone(unsigned __int64 auiArg0, unsigned __int64 arCloneData)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	NiObject* r1 = static_cast<NiObject*>(MemoryManager_Instance_cbuffer.Allocate(0x70, 0x10, true));
	NiObject* v0;
	if (r1)
	{
	BSMultiBoundAABB_ctor(r1);
	r1->pVtable = BSMultiBoundOBB_vftable;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	BSMultiBoundOBB_CopyMembers(auiArg0, v0, arCloneData);
	return v0;
}
}   // namespace ns_BSMultiBoundOBB_CreateClone

// @f4 0x141caca50  bsmain/BSMultiBoundOBB.cpp:57
namespace ns_BSMultiBoundOBB_CopyMembers {
struct NiMatrix3 {
    uint32_t mode;
    float x;
    float y;
    float z;
};

struct ShapeBase {
    uint8_t unk00[0x40];
};

struct BSMultiBoundOBB : ShapeBase {
    NiMatrix3 Axis;
    NiMatrix3 second;
    NiMatrix3 third;
    void CopyMembers(BSMultiBoundOBB* destination) const;
};

inline void CopyVector(NiMatrix3* destination, const NiMatrix3* source) {
    uint32_t mode = source->mode;
    float x = source->x;
    float y = source->y;
    float z = source->z;
    destination->mode = mode;
    destination->x = x;
    destination->y = y;
    destination->z = z;
}

void BSMultiBoundAABB_CopyMembers(const BSMultiBoundOBB* source, BSMultiBoundOBB* destination);

// Copies the shape into destination: the base part first, then the three weighted vectors.
void BSMultiBoundOBB::CopyMembers(BSMultiBoundOBB* pDest) const {
    BSMultiBoundAABB_CopyMembers(this, pDest);
    uint32_t mode = Axis.mode;
    float z = Axis.z;
    float y = Axis.y;
    float x = Axis.x;
    pDest->Axis.mode = mode;
    pDest->Axis.x = x;
    pDest->Axis.y = y;
    pDest->Axis.z = z;
    CopyVector(&pDest->second, &second);
    CopyVector(&pDest->third, &third);
}
}   // namespace ns_BSMultiBoundOBB_CopyMembers

// @f4 0x141cacaf0  bsmain/BSMultiBoundOBB.cpp:72
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;

    void BSMultiBoundOBB_LoadBinary(Arg* arg);
};

void BSMultiBoundAABB_LoadBinary(Owner* owner, Arg* arg);
void NiMatrix3_LoadBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::BSMultiBoundOBB_LoadBinary(Arg* arg)
{
    BSMultiBoundAABB_LoadBinary(this, arg);
    NiMatrix3_LoadBinary(&member, arg);
}

// @f4 0x141cacb30  bsmain/BSMultiBoundOBB.cpp:83
void BSMultiBoundAABB_LinkObject();

void BSMultiBoundOBB_LinkObject(void)
{
    BSMultiBoundAABB_LinkObject();
    return;
}

// @f4 0x141cacb40  bsmain/BSMultiBoundOBB.cpp:95
unsigned char BSMultiBoundAABB_RegisterStreamables();

bool BSMultiBoundOBB_RegisterStreamables()
{
    unsigned char result = BSMultiBoundAABB_RegisterStreamables();
    return result != 0;
}

// @f4 0x141cacb60  bsmain/BSMultiBoundOBB.cpp:109
namespace ns_BSMultiBoundOBB_SaveBinary {
// Writes an oriented multi-bound: its axis-aligned data, then its rotation.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiMatrix3.h (three rows of four floats).
class NiMatrix3
{
public:
    void NiMatrix3_SaveBinary(NiStream& stream);   // writes the matrix

    float entry[3][4];
};

// src: RTTI (BSMultiBoundAABB)
class BSMultiBoundAABB
{
public:
    void BSMultiBoundAABB_SaveBinary(NiStream& stream);   // BSMultiBoundAABB::SaveBinary, the base class's own

    unsigned char unknown000[0x40];
};

// src: RTTI (BSMultiBoundOBB); the field as the NIF format names it (NifTools nif.xml).
class BSMultiBoundOBB : public BSMultiBoundAABB
{
public:
    void BSMultiBoundOBB_SaveBinary(NiStream& stream);

    NiMatrix3 rotation;
};

void BSMultiBoundOBB::BSMultiBoundOBB_SaveBinary(NiStream& arStream)
{
    BSMultiBoundAABB::BSMultiBoundAABB_SaveBinary(arStream);
    rotation.NiMatrix3_SaveBinary(arStream);
}
}   // namespace ns_BSMultiBoundOBB_SaveBinary

// @f4 0x141cacba0  bsmain/BSMultiBoundOBB.cpp:121
namespace ns_BSMultiBoundOBB_IsEqual {
// Compares this oriented multi-bound box with another object: equal as boxes (the base class's test) and with equal
// rotations (NiMatrix3_operator_eq).
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiMatrix3.h (three rows of four floats)
class NiMatrix3
{
public:
    bool NiMatrix3_operator_eq(const NiMatrix3& other) const;   // whether the two matrices are equal

    float entry[3][4];
};

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();
};

// src: RTTI (BSMultiBoundAABB; NiObject's line first)
class BSMultiBoundAABB : public NiObject
{
public:
    bool BSMultiBoundAABB_IsEqual(NiObject* object);   // BSMultiBoundAABB::IsEqual (src: CommonLibF4 NiObject.h, slot 1F)

    unsigned char unknown008[0x38];
};

// src: RTTI (BSMultiBoundOBB; BSMultiBoundAABB first); the field as the NIF format names it (NifTools nif.xml)
class BSMultiBoundOBB : public BSMultiBoundAABB
{
public:
    bool IsEqual(NiObject* object);   // src: CommonLibF4 NiObject.h (NiObject slot 1F; vtable from the f4decomp symbol map)

    NiMatrix3 rotation;   // 40
};

bool BSMultiBoundOBB::IsEqual(NiObject* apObject)
{
    bool equal = BSMultiBoundAABB_IsEqual(apObject);
    if (equal)
        equal = rotation.NiMatrix3_operator_eq(static_cast<BSMultiBoundOBB*>(apObject)->rotation);
    return equal;
}
}   // namespace ns_BSMultiBoundOBB_IsEqual

// @f4 0x141cacbe0  bsmain/BSMultiBoundOBB.cpp:138
namespace ns_BSMultiBoundOBB_CreateObject {
struct MemoryManager;
struct NiObject {
    const void* const* dispatch;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const BSMultiBoundOBB_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void BSMultiBoundAABB_ctor(NiObject* bound);

NiObject* BSMultiBoundOBB_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    auto* bound = static_cast<NiObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 16, true));
    if (bound) {
        BSMultiBoundAABB_ctor(bound);
        bound->dispatch = BSMultiBoundOBB_vftable;
        return bound;
    }
    return nullptr;
}
}   // namespace ns_BSMultiBoundOBB_CreateObject

// @f4 0x141cacc50  bsmain/BSMultiBoundOBB.cpp:34
// Base constructor of the object.
void BSMultiBoundAABB_ctor(ConstructedObject* object);

extern const char BSMultiBoundOBB_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSMultiBoundOBB_ctor(ConstructedObject* object)
{
    BSMultiBoundAABB_ctor(object);
    object->vtable = &BSMultiBoundOBB_vftable;
    return object;
}

// @f4 0x141cacc80  bsmain/BSMultiBoundOBB.cpp:169
class BSMultiBoundOBB;

unsigned int BSMultiBoundOBB_QType(const BSMultiBoundOBB*)
{
    return 0x2u;
}

// @f4 0x141cacc90  bsmain/BSMultiBoundOBB.cpp:180
namespace ns_BSMultiBoundOBB_GetVertices {
struct BoxCorner {
  float x, y, z;
  BoxCorner &operator*=(float factor) {
    x *= factor;
    y *= factor;
    z *= factor;
    return *this;
  }
  BoxCorner(const BoxCorner &p) : x(p.x), y(p.y), z(p.z) {}
  void operator+=(const BoxCorner &p) {
    x += p.x;
    y += p.y;
    z += p.z;
  }
  void operator-=(const BoxCorner &p) {
    x -= p.x;
    y -= p.y;
    z -= p.z;
  }
  BoxCorner(float xValue, float yValue, float zValue)
      : x(xValue), y(yValue), z(zValue) {}
  BoxCorner &operator=(const BoxCorner &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct BoxVector {
  BoxCorner value;
  float w;
};
struct BSMultiBoundOBB {
  unsigned char baseObject[0x20];
  BoxVector center;
  BoxVector halfExtents;
  BoxVector axes[3];
};

// src: reasoned from the eight corners and RTTI-identified BSMultiBoundOBB
// callers
void GetOrientedBoxCorners(const BSMultiBoundOBB &box, BoxCorner *apPoints) {
  BoxCorner xAxis =
      BoxCorner(box.axes[0].value.x, box.axes[0].value.y, box.axes[0].value.z);
  xAxis *= box.halfExtents.value.x;
  BoxCorner yAxis =
      BoxCorner(box.axes[1].value.x, box.axes[1].value.y, box.axes[1].value.z);
  yAxis *= box.halfExtents.value.y;
  BoxCorner zAxis =
      BoxCorner(box.axes[2].value.x, box.axes[2].value.y, box.axes[2].value.z);
  zAxis *= box.halfExtents.value.z;
  BoxCorner positive = box.center.value;
  positive += xAxis;
  BoxCorner negative = box.center.value;
  negative -= xAxis;
  BoxCorner sum = zAxis;
  sum += yAxis;
  BoxCorner difference = yAxis;
  difference -= zAxis;
  apPoints[0] = positive;
  apPoints[0] += sum;
  apPoints[1] = positive;
  apPoints[1] += difference;
  apPoints[2] = positive;
  apPoints[2] -= difference;
  apPoints[3] = positive;
  apPoints[3] -= sum;
  apPoints[4] = negative;
  apPoints[4] += sum;
  apPoints[5] = negative;
  apPoints[5] += difference;
  apPoints[6] = negative;
  apPoints[6] -= difference;
  apPoints[7] = negative;
  apPoints[7] -= sum;
}
}   // namespace ns_BSMultiBoundOBB_GetVertices

// @f4 0x141cad5c0  bsmain/BSMultiBoundOBB.cpp:399
namespace ns_BSMultiBoundOBB_WithinFrustum {

class NiPlane {
public:
    enum Side { OnPlane, Positive, Negative };

    Side WhichSide(const NiPoint3& point) const {
        const float distance = normal.Dot(point) - constant;
        if (!(distance >= 0.0f))
            return Negative;
        if (distance > 0.0f)
            return Positive;
        return OnPlane;
    }

private:
    NiPoint3 normal;
    float constant;
};

class NiFrustumPlanes {
public:
    NiPlane planes[6];
    unsigned int activePlanes;
};

struct BoxCorner {
    NiPoint3 point;
};

struct BSMultiBoundAABB {
    virtual ~BSMultiBoundAABB();
    unsigned char shapeBase[0x18];
    NiPoint3 center;
    unsigned int centerPadding;
    NiPoint3 halfExtents;
};

struct BSMultiBoundOBB : BSMultiBoundAABB {
    virtual bool WithinFrustum(const NiFrustumPlanes& frustum) const;
};

void GetOrientedBoxCorners(const BSMultiBoundOBB& bound, BoxCorner* corners);

// src: PC_PDB_2019 0x141cad5c0
bool BSMultiBoundOBB::WithinFrustum(const NiFrustumPlanes& aPlanes) const {
    BoxCorner kboxpoints[8];
    GetOrientedBoxCorners(*this, kboxpoints);

    bool visible = true;
    unsigned int planeBit = 1;
    int cornerStep = 1;
    int firstCorner = 0;
    uint32_t depthBits;
    std::memcpy(&depthBits, &halfExtents.z, sizeof(depthBits));
    if (depthBits == 0) {
        cornerStep = 2;
        firstCorner = 1;
    }
    const int64_t start = firstCorner;
    const int64_t step = cornerStep;
    for (int plane = 0; plane < 6 && visible; ++plane, planeBit <<= 1) {
        if (aPlanes.activePlanes & planeBit) {
            bool allOutside = true;
            for (int64_t corner = start; corner < 8 && allOutside; corner += step)
                allOutside = aPlanes.planes[plane].WhichSide(kboxpoints[corner].point) == NiPlane::Negative;
            visible = !allOutside;
        }
    }
    return visible;
}
}   // namespace ns_BSMultiBoundOBB_WithinFrustum

// @f4 0x141cad790  bsmain/BSMultiBoundOBB.cpp:481
namespace ns_BSMultiBoundOBB_IntersectPlane {

enum PlaneSide
{
    NO_SIDE,
    POSITIVE_SIDE,
    NEGATIVE_SIDE
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    PlaneSide WhichSide(const NiPoint3& kPoint) const
    {
        float fDistance = m_kNormal * kPoint - m_fConstant;
        if (!(fDistance >= 0.0f))
            return NEGATIVE_SIDE;
        return fDistance > 0.0f ? POSITIVE_SIDE : NO_SIDE;
    }
};

class BSMultiBoundOBB
{
public:
    virtual bool IntersectPlane(const NiPlane& aPlane) const;
    void GetVertices(NiPoint3* apVertices) const;
};

// src: PC_PDB_2019 0x141cad790
bool BSMultiBoundOBB::IntersectPlane(const NiPlane& aPlane) const
{
    NiPoint3 kboxpoints[8];
    GetVertices(kboxpoints);
    PlaneSide eFirstSide = aPlane.WhichSide(kboxpoints[0]);
    for (int i = 1; i < 8; ++i)
    {
        PlaneSide eSide = aPlane.WhichSide(kboxpoints[i]);
        if (eSide != eFirstSide)
            return true;
    }
    return false;
}
}   // namespace ns_BSMultiBoundOBB_IntersectPlane

// @f4 0x141cada30  bsmain/BSMultiBoundOBB.cpp:587
namespace ns_BSMultiBoundOBB_MoveToWorld {
class BSMultiBoundOBB;

struct VTable
{
    void* unk00[0x30];
    void (*transform)(BSMultiBoundOBB* object, NiPoint3A* point);
};

struct BoundBase { virtual ~BoundBase(); };
class BSMultiBoundOBB : public BoundBase
{
public:
    virtual bool MoveToWorld(const NiTransform& akWorld);

    uint8_t unk08[0x18];
    NiPoint3A Center;
    NiPoint3A HalfExtents;
    NiMatrix3 Axis;
};

static_assert(offsetof(BSMultiBoundOBB, Center) == 0x20, "aligned bound center");
struct Splat3
{
    __m128 x;
    __m128 y;
    __m128 z;
};

struct Tail
{
    float y;
    float z;
    float w;
    const Tail& operator=(const NiPoint4& t) { y = t.v.y; z = t.v.z; w = t.v.w; return *this; }
};

// src: PC_PDB_2019 0x141cada30
bool BSMultiBoundOBB::MoveToWorld(const NiTransform& akWorld)
{
    __m128 v = _mm_load_ps(&Center.x);
    __m128 t = _mm_load_ps(&akWorld.m_Translate.x);

    __m128 vy = _mm_shuffle_ps(v, v, 0x55);
    __m128 vx = _mm_shuffle_ps(v, v, 0x00);
    __m128 vz = _mm_shuffle_ps(v, v, 0xaa);

    vy = _mm_mul_ps(vy, _mm_load_ps(&akWorld.m_Rotate.m_pEntry[1].v.x));
    vx = _mm_mul_ps(vx, _mm_load_ps(&akWorld.m_Rotate.m_pEntry[0].v.x));
    vz = _mm_mul_ps(vz, _mm_load_ps(&akWorld.m_Rotate.m_pEntry[2].v.x));

    vy = _mm_add_ps(vy, vx);
    vy = _mm_add_ps(vy, vz);
    __m128 scaleValue = _mm_shuffle_ps(t, t, 0xff);
    vy = _mm_mul_ps(vy, scaleValue);
    vy = _mm_add_ps(vy, t);

    __m128 result = vy;
    VTable* vtable = *reinterpret_cast<VTable**>(this);
    vtable->transform(this, reinterpret_cast<NiPoint3A*>(&result));

    __m128 scale = _mm_set_ps1(akWorld.m_fScale);
    __m128 scaled = _mm_load_ps(&HalfExtents.x);
    scaled = _mm_mul_ps(scaled, scale);
    _mm_store_ss(&HalfExtents.x, scaled);
    __m128 scaledY = _mm_shuffle_ps(scaled, scaled, 0x55);
    __m128 scaledZ = _mm_shuffle_ps(scaled, scaled, 0xaa);
    _mm_store_ss(&HalfExtents.y, scaledY);
    _mm_store_ss(&HalfExtents.z, scaledZ);

    __m128 c0 = _mm_load_ps(&Axis.m_pEntry[0].v.x);
    __m128 c1 = _mm_load_ps(&Axis.m_pEntry[1].v.x);
    __m128 a0 = _mm_load_ps(&akWorld.m_Rotate.m_pEntry[0].v.x);
    __m128 a1 = _mm_load_ps(&akWorld.m_Rotate.m_pEntry[1].v.x);
    __m128 a2 = _mm_load_ps(&akWorld.m_Rotate.m_pEntry[2].v.x);

    Splat3 sp0 = { _mm_shuffle_ps(c0, c0, 0x00), _mm_shuffle_ps(c0, c0, 0x55), _mm_shuffle_ps(c0, c0, 0xaa) };
    __m128 c0x = sp0.x;
    __m128 c0y = sp0.y;
    __m128 c0z = sp0.z;
    __m128 c1y = _mm_shuffle_ps(c1, c1, 0x55);
    __m128 c1x = _mm_shuffle_ps(c1, c1, 0x00);
    c0x = _mm_mul_ps(c0x, a0);
    c1y = _mm_mul_ps(c1y, a1);
    c0z = _mm_mul_ps(c0z, a2);
    c0y = _mm_mul_ps(c0y, a1);
    __m128 new0 = _mm_add_ps(c0y, c0x);
    __m128 c1z = _mm_shuffle_ps(c1, c1, 0xaa);
    new0 = _mm_add_ps(new0, c0z);
    __m128 c2 = _mm_load_ps(&Axis.m_pEntry[2].v.x);
    _mm_store_ss(&Axis.m_pEntry[0].v.x, new0);
    c1x = _mm_mul_ps(c1x, a0);
    c1z = _mm_mul_ps(c1z, a2);
    __m128 new1 = _mm_add_ps(c1y, c1x);
    __m128 c2x = _mm_shuffle_ps(c2, c2, 0x00);
    new1 = _mm_add_ps(new1, c1z);
    __m128 c2y = _mm_shuffle_ps(c2, c2, 0x55);
    c2x = _mm_mul_ps(c2x, a0);
    __m128 c2z = _mm_shuffle_ps(c2, c2, 0xaa);
    _mm_store_ss(&Axis.m_pEntry[1].v.x, new1);
    c2z = _mm_mul_ps(c2z, a2);
    c2y = _mm_mul_ps(c2y, a1);
    __m128 new2 = _mm_add_ps(c2y, c2x);
    __m128 new0Y = _mm_shuffle_ps(new0, new0, 0x55);
    new2 = _mm_add_ps(new2, c2z);
    __m128 new0Z = _mm_shuffle_ps(new0, new0, 0xaa);
    __m128 new0W = _mm_shuffle_ps(new0, new0, 0xff);
    NiPoint4 tmp0;
    _mm_store_ps(&tmp0.v.x, new0);
    *reinterpret_cast<Tail*>(&Axis.m_pEntry[0].v.y) = tmp0;

    __m128 new1Y = _mm_shuffle_ps(new1, new1, 0x55);
    __m128 new1Z = _mm_shuffle_ps(new1, new1, 0xaa);
    __m128 new1W = _mm_shuffle_ps(new1, new1, 0xff);
    _mm_store_ss(&Axis.m_pEntry[1].v.y, new1Y);
    _mm_store_ss(&Axis.m_pEntry[1].v.z, new1Z);
    _mm_store_ss(&Axis.m_pEntry[1].v.w, new1W);

    __m128 new2Y = _mm_shuffle_ps(new2, new2, 0x55);
    _mm_store_ss(&Axis.m_pEntry[2].v.x, new2);
    __m128 new2Z = _mm_shuffle_ps(new2, new2, 0xaa);
    __m128 new2W = _mm_shuffle_ps(new2, new2, 0xff);
    _mm_store_ss(&Axis.m_pEntry[2].v.y, new2Y);
    _mm_store_ss(&Axis.m_pEntry[2].v.z, new2Z);
    _mm_store_ss(&Axis.m_pEntry[2].v.w, new2W);

    return true;
}
}   // namespace ns_BSMultiBoundOBB_MoveToWorld

// @f4 0x141cadbd0  bsmain/BSMultiBoundOBB.cpp:141
namespace ns_CreateNS_BSMultiBoundOBB_Create {
struct NiObject;

struct NiObject
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSMultiBoundOBB_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundAABB_ctor(NiObject*);

NiObject* CreateNS_BSMultiBoundOBB_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	NiObject* r1 = static_cast<NiObject*>(MemoryManager_Instance_cbuffer.Allocate(0x70, 0x10, true));
	if (r1)
	{
	BSMultiBoundAABB_ctor(r1);
	r1->pVtable = BSMultiBoundOBB_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_CreateNS_BSMultiBoundOBB_Create

// @f4 0x142af4640  bsmain/BSMultiBoundOBB.cpp:28
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundOBB_ms_RTTI;
extern TypeInfo BSMultiBoundAABB_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundOBB type by name.  src: STRING "BSMultiBoundOBB"
void init_BSMultiBoundOBB_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundOBB_ms_RTTI, "BSMultiBoundOBB", &BSMultiBoundAABB_ms_RTTI);
}
