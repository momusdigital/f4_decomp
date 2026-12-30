// Functions of Umbra/AABB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <float.h>
#include <emmintrin.h>
#include <stdlib.h>
#include <intrin.h>
#include <math.h>
#include "shared/Point3.h"

// @f4 0x1428a2e20
namespace ns_Umbra_AABB_ctor_Vector3 {
struct Segment
{
    Point3 start;
    Point3 end;
};

Segment* Umbra_AABB_ctor_Vector3(Segment* segment, const Point3* start, const Point3* end)
{
    segment->start.x = 0.0f;
    segment->start.y = 0.0f;
    segment->start.z = 0.0f;
    segment->end.x = 0.0f;
    segment->end.y = 0.0f;
    segment->end.z = 0.0f;

    segment->start.x = start->x;
    segment->start.y = start->y;
    segment->start.z = start->z;

    segment->end.x = end->x;
    segment->end.y = end->y;
    segment->end.z = end->z;

    return segment;
}
}   // namespace ns_Umbra_AABB_ctor_Vector3

// @f4 0x1428a2e60
namespace ns_Umbra_AABB_ctor {
struct Bounds {
    float min[3];
    float max[3];
};

// Resets to an empty box (min at +FLT_MAX, max at -FLT_MAX).
Bounds* Umbra_AABB_ctor(Bounds* bounds)
{
    bounds->min[0] = 3.402823466e+38f;
    bounds->min[1] = 3.402823466e+38f;
    bounds->min[2] = 3.402823466e+38f;
    bounds->max[0] = -3.402823466e+38f;
    bounds->max[1] = -3.402823466e+38f;
    bounds->max[2] = -3.402823466e+38f;
    return bounds;
}
}   // namespace ns_Umbra_AABB_ctor

// @f4 0x1428a4240
namespace ns_Umbra_AABB_getMax {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* Umbra_AABB_getMax(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace ns_Umbra_AABB_getMax

// @f4 0x1428a4250
void* Umbra_AABB_getMin(void* self) {
    return self;
}

// @f4 0x1428a8ae0
namespace ns_Umbra_AABB_operator_assign {
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* Umbra_AABB_operator_assign(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}
}   // namespace ns_Umbra_AABB_operator_assign

// @f4 0x1428af080
namespace ns_Umbra_AABB_grow {
template<class T> __forceinline const T& MinOf(const T& left, const T& right) {
    return left <= right ? left : right;
}

template<class T> __forceinline const T& MaxOf(const T& left, const T& right) {
    return left >= right ? left : right;
}

struct NiPoint3 {
    __forceinline NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    __forceinline void SetMin(const NiPoint3& point) {
        *this = NiPoint3(MinOf(x, point.x), MinOf(y, point.y), MinOf(z, point.z));
    }
    __forceinline void SetMax(const NiPoint3& point) {
        *this = NiPoint3(MaxOf(x, point.x), MaxOf(y, point.y), MaxOf(z, point.z));
    }

    float x;
    float y;
    float z;
};

struct NiBound3 {
    void Umbra_AABB_grow(const NiPoint3& point);

    NiPoint3 minimum;
    NiPoint3 maximum;
};

// Grows the box to contain point.
void NiBound3::Umbra_AABB_grow(const NiPoint3& point) {
    minimum.SetMin(point);
    maximum.SetMax(point);
}
}   // namespace ns_Umbra_AABB_grow

// @f4 0x1428ec6b0
namespace ns_Umbra_AABB_getFaceRect {
// A rectangle: the lower and upper bound on each of two axes.
struct Rectangle {
    int32_t lowerFirst;
    int32_t lowerSecond;
    int32_t upperFirst;
    int32_t upperSecond;
};

// A box: the lower and upper bound on each of three axes.
struct Box {
    Rectangle Umbra_AABB_getFaceRect(int32_t face) const;

    int32_t lower[3];
    int32_t upper[3];
};

// The box seen along the axis of one of its six faces: the bounds on the two axes that follow the face's own.
Rectangle Box::Umbra_AABB_getFaceRect(int32_t face) const
{
    int32_t axis = face >> 1;

    Rectangle rectangle;
    rectangle.lowerFirst = lower[(axis + 1) % 3];
    rectangle.lowerSecond = lower[(axis + 2) % 3];
    rectangle.upperFirst = upper[(axis + 1) % 3];
    rectangle.upperSecond = upper[(axis + 2) % 3];
    return rectangle;
}
}   // namespace ns_Umbra_AABB_getFaceRect

// @f4 0x14291d5e0
namespace ns_Umbra_AABB_getPlaneEq {
extern const float real_bf800000;
extern const float real_3f800000;

struct Vec3
{
    float x, y, z;
};

struct Quat
{
    float v[4];
};

Quat* Umbra_AABB_getPlaneEq(Vec3* axes, Quat* out, int flags)
{
    int index = (flags >> 1) & 3;
    int flip = flags & 1;
    const Vec3* src = flip ? axes + 1 : axes;
    float tmp[3];
    tmp[0] = src->x;
    tmp[1] = src->y;
    tmp[2] = src->z;
    float value = tmp[index];
    out->v[0] = 0.0f;
    out->v[1] = 0.0f;
    out->v[2] = 0.0f;
    out->v[3] = 0.0f;
    out->v[index] = flip ? real_bf800000 : real_3f800000;
    out->v[3] = flip ? value : -value;
    return out;
}
}   // namespace ns_Umbra_AABB_getPlaneEq

// @f4 0x14291d720
namespace ns_Umbra_AABB_getSideQuad {
// Face -> corner-index table (6 faces x 4 corners).
extern const unsigned int Umbra_AABB_getSideQuad_data[];

struct UmbraVec3
{
    float x, y, z;
    UmbraVec3() {}
    UmbraVec3(float a, float b, float c) : x(a), y(b), z(c) {}
};

struct UmbraAABB
{
    UmbraVec3 mn, mx;
    // Corner i: bit 0 picks max x, bit 1 max y, bit 2 max z.
    UmbraVec3 GetCorner(unsigned int i) const
    {
        return UmbraVec3((i & 1) ? mx.x : mn.x, (i & 2) ? mx.y : mn.y, (i & 4) ? mx.z : mn.z);
    }
};

// src: reasoned name (Umbra visibility library): the four corners of one face of a box.
void UmbraAABBGetFaceCorners(const UmbraAABB* box, int face, UmbraVec3* out)
{
    for (int k = 0; k < 4; k++)
        out[k] = box->GetCorner(Umbra_AABB_getSideQuad_data[face * 4 + k]);
}
}   // namespace ns_Umbra_AABB_getSideQuad

// @f4 0x14291d860
// Does nothing (an empty override or callback).
void Umbra_AABB_validateBounds()
{
}
