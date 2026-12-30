// Functions of bsmain/BSOcclusionPlane in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiMatrix3.h"
#include "NiObject.h"
#include "NiPoint2.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "Setting.h"
#include "shared/Point3.h"
#include "types/NiPlane.h"
#include "types/NiFrustumPlanes.h"
#include "types/BSOcclusionShape.h"
#include "types/BSOcclusionPlane.h"
#include "types/NiRTTI.h"

// @f4 0x141cc9a10  bsmain/BSOcclusionPlane.cpp:89
namespace ns_BSOcclusionPlane_CreateClone {
// BSOcclusionPlane_CreateClone: BSOcclusionPlane, virtual function slot 26 (RTTI).
// Clone an occlusion plane: allocate and construct a new one, copy the
// source data into it, then carry over the pointer field and set the flag.

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void* MemoryManager_Allocate(void* manager, uint32_t size, uint32_t align, bool aligned);
void* BSOcclusionPlane_ctor(void* object);
void BSOcclusionShape_CopyMembers(void* self, void* object, void* arg);

struct BSOcclusionPlane {
    char pad[0x54];
    bool enabled;
    char pad2[0xb];
    void* link;
};

void* BSOcclusionPlane_CreateClone(BSOcclusionPlane* self, void* arCloneData)
{
    if (MemoryManager_Instance_uiinitFence.owningThread != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x130, 0x10, true);
    BSOcclusionPlane* result;
    if (storage)
        result = static_cast<BSOcclusionPlane*>(BSOcclusionPlane_ctor(storage));
    else
        result = 0;

    BSOcclusionShape_CopyMembers(self, result, arCloneData);
    void* link = self->link;
    result->link = link;
    result->enabled = true;
    return result;
}
}   // namespace ns_BSOcclusionPlane_CreateClone

// @f4 0x141cc9ab0  bsmain/BSOcclusionPlane.cpp:101
namespace ns_BSOcclusionPlane_CopyMembers {
struct BSOcclusionPlane;
struct Arg1;

struct BSOcclusionPlane
{
	char pad00[0x60];
	unsigned __int64 kHalfExtents;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x54];
	unsigned char u54;
	char pad55[0xb];
	unsigned __int64 u60;
};

void BSOcclusionShape_CopyMembers();

void BSOcclusionPlane::CopyMembers(Arg1* pDest)
{
	BSOcclusionShape_CopyMembers();
	unsigned __int64 u602 = kHalfExtents;
	pDest->u54 = 1;
	pDest->u60 = u602;
}
}   // namespace ns_BSOcclusionPlane_CopyMembers

// @f4 0x141cc9d20  bsmain/BSOcclusionPlane.cpp:112
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS





static inline __m128 packed(NiPoint3 p) {
    // The cached corners use only the three spatial components.
    __m128 value;
    value.m128_f32[0] = p.x;
    value.m128_f32[1] = p.y;
    value.m128_f32[2] = p.z;
    return value;
}

static inline NiPoint3A subtractOffset(const NiPoint3A &center, NiPoint3 offset) {
    return NiPoint3A(_mm_sub_ps(center, packed(offset)));
}

static inline NiPoint3A addOffset(const NiPoint3A &center, NiPoint3 offset) {
    return NiPoint3A(_mm_add_ps(center, packed(offset)));
}

static inline NiPoint3 rotateOffset(const NiMatrix3 &matrix, const NiPoint3 &point) {
    NiPoint3 result;
    const float xFromWidth = matrix.m_pEntry[0].v.x * point.x;
    result.x = xFromWidth + matrix.m_pEntry[1].v.x * point.y + matrix.m_pEntry[2].v.x * point.z;
    const float yFromWidth = matrix.m_pEntry[0].v.y * point.x;
    result.y = yFromWidth + matrix.m_pEntry[1].v.y * point.y + matrix.m_pEntry[2].v.y * point.z;
    const float zFromWidth = matrix.m_pEntry[0].v.z * point.x;
    result.z = zFromWidth + matrix.m_pEntry[1].v.z * point.y + matrix.m_pEntry[2].v.z * point.z;
    return result;
}

// src: PC_PDB_2019 0x141cc9d20
void BSOcclusionPlane::UpdateVertices() {
    if (bDirtyVertices) {
        NiPoint3 localWidth(kHalfExtents.x, 0.0f, 0.0f);
        NiPoint3 localHeight(0.0f, 0.0f, kHalfExtents.y);
        NiPoint3 width = rotateOffset(kRotation, localWidth);
        NiPoint3 height = rotateOffset(kRotation, localHeight);
        NiPoint3 sum = width + height;
        NiPoint3 difference = width - height;
        kCachedVertices[3] = subtractOffset(kCenter, difference);
        kCachedVertices[2] = subtractOffset(kCenter, sum);
        kCachedVertices[1] = addOffset(kCenter, difference);
        kCachedVertices[0] = addOffset(kCenter, sum);
        bDirtyVertices = false;
    }
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141cc9fa0  bsmain/BSOcclusionPlane.cpp:151
namespace ns_BSOcclusionPlane_GetVertices {
class BSOcclusionPlane;
class NiPoint3;
extern "C" void BSOcclusionPlane_UpdateVertices(void* self);
extern "C" void* imp_memcpy_s;

extern "C" int BSOcclusionPlane_GetVertices(BSOcclusionPlane* self, NiPoint3* apPoints)
{
    BSOcclusionPlane_UpdateVertices(self);
    return reinterpret_cast<int(__cdecl*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(apPoints, 0x30, reinterpret_cast<uint8_t*>(self) + 0xD8, 0x30);
}
}   // namespace ns_BSOcclusionPlane_GetVertices

// @f4 0x141cc9fe0  bsmain/BSOcclusionPlane.cpp:165
namespace ns_BSOcclusionPlane_GetAdjustedVertices {

struct BSOcclusionPlane
{
	char pad00[0xd8];
	NiPoint3 corners[4];	// d8

	void BSOcclusionPlane_UpdateVertices(NiPoint3* out, const NiPoint3& origin);
	void BSOcclusionPlane_GetAdjustedVertices(NiPoint3* out, const NiPoint3& origin);
};

// Refreshes the shape, then writes its four corners relative to origin.
void BSOcclusionPlane::BSOcclusionPlane_GetAdjustedVertices(NiPoint3* apPoints, const NiPoint3& aAdjust)
{
	BSOcclusionPlane_UpdateVertices(apPoints, aAdjust);
	apPoints[0] = corners[0] - aAdjust;
	apPoints[1] = corners[1] - aAdjust;
	apPoints[2] = corners[2] - aAdjust;
	apPoints[3] = corners[3] - aAdjust;
}
}   // namespace ns_BSOcclusionPlane_GetAdjustedVertices

// @f4 0x141cca0f0  bsmain/BSOcclusionPlane.cpp:180
namespace ns_BSOcclusionPlane_UpdateFrustumPlanes {

struct NiPlane {
    NiPoint3 normal;
    float constant;

    NiPlane& operator=(const NiPlane& other) {
        normal.x = other.normal.x;
        normal.y = other.normal.y;
        normal.z = other.normal.z;
        constant = other.constant;
        return *this;
    }
};
NiPlane NiPlane_ctor_NiPoint3_2(const NiPoint3&, const NiPoint3&, const NiPoint3&);

struct NiFrustumPlanes {
    enum Plane { Near, Far, Left, Right, Top, Bottom };
    NiPlane planes[6];
    uint32_t activePlanes, basePlaneStates;
    uint8_t padding[8];
    void DisablePlane(Plane index) { activePlanes &= ~(1u << index); }
};
struct BSOcclusionPlane {
    uint8_t shapeState[0x60];
    float halfExtents[2];
    NiFrustumPlanes frustum;
    NiPoint3 cachedVertices[4];
    bool disabledPlanes[4];

    void UpdateFrustum(const NiPoint3& eye);
};
void BSOcclusionPlane_UpdateVertices(BSOcclusionPlane*);

// src: BSOcclusionPlane RTTI, CommonLibF4 frustum layout and the eye-facing plane construction.
void BSOcclusionPlane::UpdateFrustum(const NiPoint3& akViewPoint)
{
    BSOcclusionPlane_UpdateVertices(this);
    NiPoint3 kPoints[4];
    memcpy_s(kPoints, sizeof(kPoints), cachedVertices, sizeof(cachedVertices));
    frustum.activePlanes = 0x3f;
    NiPlane koccplane = NiPlane_ctor_NiPoint3_2(kPoints[0], kPoints[1], kPoints[2]);
    if (koccplane.normal.Dot(akViewPoint) - koccplane.constant > 0.0f) {
        frustum.planes[NiFrustumPlanes::Near] = NiPlane_ctor_NiPoint3_2(kPoints[1], kPoints[0], kPoints[2]);
        frustum.DisablePlane(NiFrustumPlanes::Far);
        frustum.planes[NiFrustumPlanes::Left] = NiPlane_ctor_NiPoint3_2(kPoints[1], kPoints[0], akViewPoint);
        frustum.planes[NiFrustumPlanes::Right] = NiPlane_ctor_NiPoint3_2(kPoints[3], kPoints[2], akViewPoint);
        frustum.planes[NiFrustumPlanes::Top] = NiPlane_ctor_NiPoint3_2(kPoints[0], kPoints[3], akViewPoint);
        frustum.planes[NiFrustumPlanes::Bottom] = NiPlane_ctor_NiPoint3_2(kPoints[2], kPoints[1], akViewPoint);
    } else {
        frustum.planes[NiFrustumPlanes::Near] = NiPlane_ctor_NiPoint3_2(kPoints[0], kPoints[1], kPoints[2]);
        frustum.DisablePlane(NiFrustumPlanes::Far);
        frustum.planes[NiFrustumPlanes::Left] = NiPlane_ctor_NiPoint3_2(kPoints[0], kPoints[1], akViewPoint);
        frustum.planes[NiFrustumPlanes::Right] = NiPlane_ctor_NiPoint3_2(kPoints[2], kPoints[3], akViewPoint);
        frustum.planes[NiFrustumPlanes::Top] = NiPlane_ctor_NiPoint3_2(kPoints[3], kPoints[0], akViewPoint);
        frustum.planes[NiFrustumPlanes::Bottom] = NiPlane_ctor_NiPoint3_2(kPoints[1], kPoints[2], akViewPoint);
    }

    if (disabledPlanes[0] == true) frustum.DisablePlane(NiFrustumPlanes::Left);
    if (disabledPlanes[1] == true) frustum.DisablePlane(NiFrustumPlanes::Right);
    if (disabledPlanes[2] == true) frustum.DisablePlane(NiFrustumPlanes::Top);
    if (disabledPlanes[3] == true) frustum.DisablePlane(NiFrustumPlanes::Bottom);
}
}   // namespace ns_BSOcclusionPlane_UpdateFrustumPlanes

// @f4 0x141cca3b0  bsmain/BSOcclusionPlane.cpp:241
uint64_t BSOcclusionPlane_UpdateFrustumPlanes();

uint32_t BSOcclusionPlane_GetFrustumPlanes_NiFrustumPlanes(uint64_t self, uint64_t akViewPoint, uint64_t akPlanes)
{
    BSOcclusionPlane_UpdateFrustumPlanes();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x68);
    *reinterpret_cast<uint32_t*>(akPlanes) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(self + 0x6c);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x4) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(self + 0x70);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x8) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(self + 0x74);
    *reinterpret_cast<uint32_t*>(akPlanes + 0xc) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(self + 0x78);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x10) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(self + 0x7c);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x14) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(self + 0x80);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x18) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(self + 0x84);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x1c) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(self + 0x88);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x20) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(self + 0x8c);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x24) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(self + 0x90);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x28) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(self + 0x94);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x2c) = value24;
    const uint32_t value26 = *reinterpret_cast<const uint32_t*>(self + 0x98);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x30) = value26;
    const uint32_t value28 = *reinterpret_cast<const uint32_t*>(self + 0x9c);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x34) = value28;
    const uint32_t value30 = *reinterpret_cast<const uint32_t*>(self + 0xa0);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x38) = value30;
    const uint32_t value32 = *reinterpret_cast<const uint32_t*>(self + 0xa4);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x3c) = value32;
    const uint32_t value34 = *reinterpret_cast<const uint32_t*>(self + 0xa8);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x40) = value34;
    const uint32_t value36 = *reinterpret_cast<const uint32_t*>(self + 0xac);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x44) = value36;
    const uint32_t value38 = *reinterpret_cast<const uint32_t*>(self + 0xb0);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x48) = value38;
    const uint32_t value40 = *reinterpret_cast<const uint32_t*>(self + 0xb4);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x4c) = value40;
    const uint32_t value42 = *reinterpret_cast<const uint32_t*>(self + 0xb8);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x50) = value42;
    const uint32_t value44 = *reinterpret_cast<const uint32_t*>(self + 0xbc);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x54) = value44;
    const uint32_t value46 = *reinterpret_cast<const uint32_t*>(self + 0xc0);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x58) = value46;
    const uint32_t value48 = *reinterpret_cast<const uint32_t*>(self + 0xc4);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x5c) = value48;
    const uint32_t value50 = *reinterpret_cast<const uint32_t*>(self + 0xc8);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x60) = value50;
    const uint32_t value52 = *reinterpret_cast<const uint32_t*>(self + 0xcc);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x64) = value52;
    const uint32_t value54 = *reinterpret_cast<const uint32_t*>(self + 0xd0);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x68) = value54;
    const uint32_t value56 = *reinterpret_cast<const uint32_t*>(self + 0xd4);
    *reinterpret_cast<uint32_t*>(akPlanes + 0x6c) = value56;
    return value56;
}

// @f4 0x141cca4c0  bsmain/BSOcclusionPlane.cpp:252
namespace ns_BSOcclusionPlane_GetFrustumPlanes {
struct BSOcclusionPlane;


struct BSOcclusionPlane
{
	char pad00[0x68];
	NiFrustumPlanes kCachedPlanes;
    void* GetFrustumPlanes();
};

void BSOcclusionPlane_UpdateFrustumPlanes();

void* BSOcclusionPlane::GetFrustumPlanes()
{
	BSOcclusionPlane_UpdateFrustumPlanes();
	return &kCachedPlanes;
}
}   // namespace ns_BSOcclusionPlane_GetFrustumPlanes

// @f4 0x141cca600  bsmain/BSOcclusionPlane.cpp:303
namespace ns_BSOcclusionPlane_WithinAdjustedFrustum {
extern char BSOcclusionShape_kAdjustedViewPlanes[];
extern void BSOcclusionPlane_GetAdjustedVertices(void* object, char* key, void* source);
extern void BSOcclusionShape_TestQuadVisible(void* table, char* key, void* entry);

// src: reasoned name (builds a key from the source, then registers the object's entry at +0x108 under it)
void BSOcclusionPlane_WithinAdjustedFrustum(char* object, void* aViewPos)
{
    char kpoints[0x30];
    BSOcclusionPlane_GetAdjustedVertices(object, kpoints, aViewPos);
    BSOcclusionShape_TestQuadVisible(BSOcclusionShape_kAdjustedViewPlanes, kpoints, object + 0x108);
}
}   // namespace ns_BSOcclusionPlane_WithinAdjustedFrustum

// @f4 0x141cca640  bsmain/BSOcclusionPlane.cpp:321
namespace ns_BSOcclusionPlane_WithinFrustumFullTest {
struct NiPlane {
    NiPoint3 normal;
    float constant;
    float distance(const NiPoint3 &point) const {
        return normal.x * point.x + normal.y * point.y + normal.z * point.z - constant;
    }
};
struct NiFrustumPlanes {
    NiPlane planes[6];
    unsigned active;
};
struct BSOcclusionPlane {
    void *vtable;
    unsigned referenceCount, flags;
    __m128 center;
    float rotation[3][4];
    unsigned identifier;
    bool cornersDirty;
    void *parent;
    float halfWidth, halfHeight;
    NiFrustumPlanes frustum;
    unsigned planeMask;
    void *portal;
    NiPoint3 corners[4];
    bool clippedEdges[4];
    bool WithinFrustumFullTest(const NiFrustumPlanes &frustum);
};
extern void BSOcclusionPlane_UpdateVertices(BSOcclusionPlane *plane);

// src: The BSOcclusionPlane corner cache supplies the four vertices.
bool BSOcclusionPlane::WithinFrustumFullTest(const NiFrustumPlanes &aPlanes) {
    BSOcclusionPlane_UpdateVertices(this);
    NiPoint3 kpoints[4];
    memcpy_s(kpoints, sizeof(kpoints), this->corners, sizeof(kpoints));
    const unsigned &active = aPlanes.active;
    unsigned outside[4];
    outside[0] = outside[1] = outside[2] = outside[3] = 0;
    bool visible = true;
    for (int i = 0; i < 6; ++i) {
        if (active & (1u << i)) {
            bool allOutside = true;
            for (int j = 0; j < 4; ++j) {
                float side = aPlanes.planes[i].distance(kpoints[j]);
                if (side >= 0.0f)
                    allOutside = false;
                else
                    outside[j] |= 1u << i;
            }
            if (allOutside)
                visible = false;
        }
    }
    clippedEdges[0] = (outside[0] & outside[1]) != 0;
    clippedEdges[1] = (outside[2] & outside[3]) != 0;
    clippedEdges[2] = (outside[0] & outside[3]) != 0;
    clippedEdges[3] = (outside[1] & outside[2]) != 0;
    return visible;
}
}   // namespace ns_BSOcclusionPlane_WithinFrustumFullTest

// @f4 0x141cca8a0  bsmain/BSOcclusionPlane.cpp:437
namespace ns_BSOcclusionPlane_CompletelyWithinFrustum {
// Plane: unit normal and distance from the origin (NiPlane).
struct NiPlane
{
    Point3 normal;
    float m_fConstant;  // 0x0c

    float DistanceTo(const Point3& point) const { return normal.x * point.x + normal.y * point.y + normal.z * point.z - m_fConstant; }
    bool IsOnInnerSide(const Point3& point) const { return DistanceTo(point) >= 0.0f; }
};

// Culling frustum: six planes and the mask of the ones in use.
struct NiFrustumPlanes
{
    NiPlane planes[6];
    uint32_t m_uiActivePlanes;  // 0x60
};

// Bounded object whose four corner points are kept up to date on demand.
struct BSOcclusionPlane
{
    uint8_t headerData[0xd8];
    Point3 corners[4];  // 0xd8

    bool BSOcclusionPlane_CompletelyWithinFrustum(const NiFrustumPlanes& frustum);
};

void BSOcclusionPlane_UpdateVertices(BSOcclusionPlane* bounds);

// True when all four corners lie on the inner side of every active plane.
bool BSOcclusionPlane::BSOcclusionPlane_CompletelyWithinFrustum(const NiFrustumPlanes& aPlanes)
{
    BSOcclusionPlane_UpdateVertices(this);
    Point3 kpoints[4];
    memcpy_s(kpoints, sizeof(kpoints), corners, sizeof(kpoints));
    for (int i = 0; i < 6; ++i)
    {
        if (aPlanes.m_uiActivePlanes & (1 << i))
        {
            const NiPlane& plane = aPlanes.planes[i];
            for (int j = 0; j < 4; ++j)
            {
                if (!plane.IsOnInnerSide(kpoints[j]))
                    return false;
            }
        }
    }
    return true;
}
}   // namespace ns_BSOcclusionPlane_CompletelyWithinFrustum

// @f4 0x141ccaf40  bsmain/BSOcclusionPlane.cpp:654
struct BSOcclusionPlane_GetJoinedPlaneType_Struct
{
    uint8_t unk000[0x110];
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
};

extern "C" uint32_t BSOcclusionPlane_GetJoinedPlaneType(BSOcclusionPlane_GetJoinedPlaneType_Struct* self)
{
    if (self->unk110 != 0 || self->unk120 != 0) {
        return 2;
    }
    if (self->unk118 != 0 || self->unk128 != 0) {
        return 1;
    }
    return 0;
}

// @f4 0x141ccaf80  bsmain/BSOcclusionPlane.cpp:75
class BSPortal;

bool BSOcclusionPlane_GetIsPlane(const BSPortal*)
{
    return true;
}

// @f4 0x141ccaf90  bsmain/BSOcclusionPlane.cpp:78
namespace ns_BSOcclusionPlane_GetIsBox {
class BSPortal;

bool BSOcclusionPlane_GetIsBox(const BSPortal*)
{
    return false;
}
}   // namespace ns_BSOcclusionPlane_GetIsBox

// @f4 0x141ccafa0
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* BSOcclusionPlane_scalar_deleting_dtor(void* self, uint8_t flags)
{
    *(void**)self = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, true);
    }
    return self;
}

// @f4 0x141ccb000  bsmain/BSOcclusionPlane.h:50
extern const NiRTTI BSOcclusionPlane_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSOcclusionPlane::GetRTTI() const
{
    return &BSOcclusionPlane_ms_RTTI;
}

// @f4 0x141ccb010  gamebryo/corelibs/nimain/NiMatrix3.inl:181


// NiMatrix3::GetRow  // src: PDB 1.10.155
void NiMatrix3_GetRow_BSOcclusionPlane(NiMatrix3* pThis, unsigned int uiRow, float* pRow)
{
    *pRow = *(&pThis->m_pEntry[0].v.x + uiRow);
    pRow[1] = *(&pThis->m_pEntry[1].v.x + uiRow);
    pRow[2] = *(&pThis->m_pEntry[2].v.x + uiRow);
}

// @f4 0x141ccb030  bsmain/BSOcclusionPlane.h:75
// lea rax, [rcx + 0x60]. // src: reasoned name

void* BSOcclusionPlane_QHalfExtents(void* self)
{
    return (char*)self + 0x60;
}

// @f4 0x142af4ae0  bsmain/BSOcclusionPlane.cpp:27
namespace ns_init_BSOcclusionPlane_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSOcclusionPlane_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSOcclusionPlane type by name.  src: STRING "BSOcclusionPlane"
void init_BSOcclusionPlane_ms_RTTI()
{
    NiRTTI_ctor(&BSOcclusionPlane_ms_RTTI, "BSOcclusionPlane", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSOcclusionPlane_ms_RTTI

// @f4 0x142af4b00  bsmain/BSOcclusionPlane.cpp:32


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFadePortals;   // INISetting "bFadePortals:LOD"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFadePortals();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFadePortals:LOD": registers it with the INISettingCollection.
// src: STRING "bFadePortals:LOD" (the key of the setting at bFadePortals)
void InitINISetting_bFadePortals_LOD()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFadePortals);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bFadePortals);
}

// @f4 0x142bfe620
namespace ns_atexit_bFadePortals {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bFadePortals;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bFadePortals:LOD" (the key of the setting at bFadePortals)
void DestroyINISetting_bFadePortals_LOD()
{
	bFadePortals = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bFadePortals));
	Setting_dtor(&bFadePortals);
}
}   // namespace ns_atexit_bFadePortals

// @f4 0x142bfe660


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fPortalFadeMultiplier;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPortalFadeMultiplier:LOD" (the key of the setting at fPortalFadeMultiplier)
void DestroyINISetting_fPortalFadeMultiplier_LOD()
{
	fPortalFadeMultiplier = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPortalFadeMultiplier));
	Setting_dtor(&fPortalFadeMultiplier);
}
