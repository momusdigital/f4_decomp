// Functions of Havok/cloth/cloth/collide/shape/convexheightfield/hclConvexHeightFieldShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "types/hclShape.h"

// @f4 0x141f83ce0  Havok/cloth/cloth/collide/shape/convexheightfield/hclConvexHeightFieldShape.cpp:28
namespace ns_hclConvexHeightFieldShape_dtor {
// Data references bound by address: the two vtables and the shared allocator.
extern uint64_t hclConvexHeightFieldShape_vftable;  // ??_7hclConvexHeightFieldShape@@6B@  (src: RTTI)
extern uint64_t hkBaseObject_vftable;  // ??_7hkBaseObject@@6B@  (src: RTTI)
extern uint64_t hkContainerHeapAllocator_s_alloc;  // shared allocator object

typedef void (*DeallocateFn)(void* self, void* block, uint32_t size);

// The vtable slot is observed with an ordered view while the object is live.
union VTableSlot {
    uint64_t plain;
    volatile uint64_t ordered;
};

// hclConvexHeightFieldShape layout, fields named at their offsets.  src: RTTI.
struct hclConvexHeightFieldShape {
    VTableSlot vtable;       // 0x00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* block;             // 0x30
    uint32_t m_heights_m_size;        // 0x38
    volatile uint32_t flags; // 0x3c
};

// Release the owned block when present, then restore the base-object state.  src: RTTI.
void hclConvexHeightFieldShape_dtor(hclConvexHeightFieldShape* self)
{
    uint64_t base_vt = (uint64_t)&hkBaseObject_vftable;
    self->vtable.ordered = (uint64_t)&hclConvexHeightFieldShape_vftable;
    uint32_t f = self->flags;
    self->m_heights_m_size = 0;
    if ((int32_t)f >= 0) {
        void* b = self->block;
        DeallocateFn* vt = (DeallocateFn*)hkContainerHeapAllocator_s_alloc;
        void* a = (void*)&hkContainerHeapAllocator_s_alloc;
        uint32_t n = f & 0x3fffffff;
        vt[4](a, b, n);
    }
    self->block = 0;
    self->flags = 0x80000000;
    self->vtable.plain = base_vt;
}
}   // namespace ns_hclConvexHeightFieldShape_dtor

// @f4 0x141f83d50  Havok/cloth/cloth/collide/shape/convexheightfield/hclConvexHeightFieldShape.cpp:39
namespace ns_hclConvexHeightFieldShape_setResolution {
// src: PC_PDB_2019 0x141f83d50 (function name, parameter names)
// src: PDB 1.10.155 (class, member and method names and layouts of the stand-in types below); the cloth library is
// not in the Havok 2014.1.0 SDK we hold, hkArray::setSize is (the shared prelude)


// src: PDB 1.10.155 (class, members m_res, m_resIncBorder, m_heights and m_faces, setResolution)
class hclConvexHeightFieldShape : public hclShape
{
public:
    void setResolution(int res);

    unsigned short m_res;
    unsigned short m_resIncBorder;
    unsigned char unknown01c[4];
    unsigned char unknown020[0x10];
    hkArray<unsigned char, hkContainerHeapAllocator> m_heights;
    int m_faces[6];
    unsigned char unknown058[8];
    unsigned char unknown060[0x50];
};

// a square grid of heights with a border on each of the six faces
void hclConvexHeightFieldShape::setResolution(int res)
{
    m_res = static_cast<unsigned short>(res);
    m_resIncBorder = static_cast<unsigned short>(res + 2);

    m_heights.setSize(m_resIncBorder * m_resIncBorder * 6);
    for (int face = 0; face < 6; face++)
    {
        m_faces[face] = m_resIncBorder * m_resIncBorder * face;
    }
}
}   // namespace ns_hclConvexHeightFieldShape_setResolution

// @f4 0x141f83e50  Havok/cloth/cloth/collide/shape/convexheightfield/hclConvexHeightFieldShape.cpp:76
namespace ns_hclConvexHeightFieldShape_createTransformedShape {
class hclConvexHeightFieldShape;
extern "C" void hkString_memCpy(void* dst, void* src, uint32_t size);
extern "C" void hkTransformf_setMulMulInverse(void* dst, void* src, void* arg);

struct hclShapeBufferStorage {
    uint8_t unk00[0x60];
    uint8_t unk60[0x40];
};

extern "C" hclShapeBufferStorage* hclConvexHeightFieldShape_createTransformedShape(void* src, void* transform, hclShapeBufferStorage* buffer)
{
    hkString_memCpy(buffer, src, 0xb0);
    uint8_t localToMap[0x40];
    __m128* s = reinterpret_cast<__m128*>(buffer->unk60);
    __m128* d = reinterpret_cast<__m128*>(localToMap);
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    hkTransformf_setMulMulInverse(buffer->unk60, localToMap, transform);
    return buffer;
}
}   // namespace ns_hclConvexHeightFieldShape_createTransformedShape

// @f4 0x141f83ec0  Havok/cloth/cloth/collide/shape/convexheightfield/hclConvexHeightFieldShape.cpp:213
namespace ns_hclConvexHeightFieldShape_getClosestPoint {
// src: PDB 1.10.155
class hclConvexHeightFieldShape
{
public:
    void getClosestPoint(const hkVector4f& localPos, const hkSimdFloat32& particleRadius,
                         unsigned short particleIndex, hkVector4f& pointOnSurface,
                         hkVector4f& normal, hkSimdFloat32& signedDistance) const;

};

// src: PC_PDB_2019 0x141f84130
void hclConvexHeightFieldShape_getClosestPointWithDist(const hclConvexHeightFieldShape* shape, const hkVector4f& localPos,
                   float particleRadius, hkVector4f& pointOnSurface, const hkVector4f& normal);

// src: PC_PDB_2019 0x141f83ec0
void hclConvexHeightFieldShape::getClosestPoint(const hkVector4f& localPos,
                                                const hkSimdFloat32& particleRadius,
                                                unsigned short particleIndex,
                                                hkVector4f& pointOnSurface,
                                                hkVector4f& normal,
                                                hkSimdFloat32& signedDistance) const
{
    hclConvexHeightFieldShape_getClosestPointWithDist(this, localPos, particleRadius, pointOnSurface, normal);

    __m128 delta = _mm_mul_ps(_mm_sub_ps(localPos.m_quad, pointOnSurface.m_quad), normal.m_quad);
    __m128 xy = _mm_add_ps(_mm_shuffle_ps(delta, delta, 0x55), _mm_shuffle_ps(delta, delta, 0x00));
    signedDistance.m_real = _mm_add_ps(xy, _mm_shuffle_ps(delta, delta, 0xaa));
}
}   // namespace ns_hclConvexHeightFieldShape_getClosestPoint

// @f4 0x141f83f30  Havok/cloth/cloth/collide/shape/convexheightfield/hclConvexHeightFieldShape.cpp:223
namespace ns_hclConvexHeightFieldShape_getClosestPoint4 {
// src: PC_PDB_2019 0x141f83f30
// Havok/Cloth/Cloth/Collide/Shape/ConvexHeightfield/hclConvexHeightFieldShape.cpp

class hclConvexHeightFieldShape
{
public:
	void getClosestPoint4(hkVector4f const* const localPos, hkVector4f const& particleRadii,
	                      unsigned short const* const particleIndices, hkVector4f* const pointOnSurface,
	                      hkVector4f* const normal, hkVector4f& signedDistance) const;
};

extern "C" void hclConvexHeightFieldShape_getClosestPoint(hclConvexHeightFieldShape const* self, hkVector4f const& localPos,
                              hkSimdFloat32 const& radius, unsigned short index,
                              hkVector4f& pointOnSurface, hkVector4f& normal, hkVector4f& dist);

void hclConvexHeightFieldShape::getClosestPoint4(hkVector4f const* const localPos, hkVector4f const& particleRadii,
	unsigned short const* const particleIndices, hkVector4f* const pointOnSurface, hkVector4f* const normal,
	hkVector4f& signedDistance) const
{
	hkVector4f dist[4];
	hkSimdFloat32 radius(particleRadii.m_quad.m128_f32[0]);

	hclConvexHeightFieldShape_getClosestPoint(this, localPos[0], radius, particleIndices[0], pointOnSurface[0], normal[0], dist[0]);
	radius.setFromFloat(particleRadii.m_quad.m128_f32[1]);
	hclConvexHeightFieldShape_getClosestPoint(this, localPos[1], radius, particleIndices[1], pointOnSurface[1], normal[1], dist[1]);
	radius.setFromFloat(particleRadii.m_quad.m128_f32[2]);
	hclConvexHeightFieldShape_getClosestPoint(this, localPos[2], radius, particleIndices[2], pointOnSurface[2], normal[2], dist[2]);
	radius.setFromFloat(particleRadii.m_quad.m128_f32[3]);
	hclConvexHeightFieldShape_getClosestPoint(this, localPos[3], radius, particleIndices[3], pointOnSurface[3], normal[3], dist[3]);

	float* sd = (float*)&signedDistance;
	hkVector4f d0 = dist[0];
	hkVector4f d2 = dist[2];
	signedDistance.m_quad.m128_f32[0] = d0.m_quad.m128_f32[0];
	signedDistance.m_quad.m128_f32[2] = d2.m_quad.m128_f32[0];
	hkVector4f d1 = dist[1];
	signedDistance.m_quad.m128_f32[1] = d1.m_quad.m128_f32[0];
	_mm_store_ss(sd + 3, _mm_load_ps((const float*)&dist[3]));
}
}   // namespace ns_hclConvexHeightFieldShape_getClosestPoint4

// @f4 0x141f840b0  Havok/cloth/cloth/collide/shape/convexheightfield/hclConvexHeightFieldShape.cpp:89
struct Transform
{
	__m128 m_row00;
	__m128 m_row10;
	__m128 m_row20;
	__m128 m_translation;

	void hkTransformf_setMulMulInverse(const void* a_source, const void* a_frame);
};

struct FadeSource
{
	__m128 m_quad00;
	__m128 m_quad10;
	__m128 m_quad20;
	__m128 m_quad30;
	__m128 m_quad40;
	__m128 m_quad50;
	__m128 m_frame60;
	__m128 m_quad70;
	__m128 m_quad80;
	__m128 m_quad90;
	float m_unkA0;
	float m_unkA4;
	float m_unkA8;
	float m_range;
};

struct PositionAndRadius
{
	__m128 m_position;
	__m128 m_radiusSquared;
};

PositionAndRadius& hclConvexHeightFieldShape_BoundingVolume_ctor(PositionAndRadius& a_result, FadeSource* a_source, const __m128& a_radius, const void* a_input)
{
	Transform transform;
	transform.hkTransformf_setMulMulInverse(a_input, &a_source->m_frame60);
	a_result.m_position = transform.m_translation;
	float radius = _mm_cvtss_f32(a_radius) + 255.0f / a_source->m_range;
	a_result.m_radiusSquared = _mm_set1_ps(radius * radius);
	return a_result;
}

// @f4 0x141f84710  Havok/cloth/cloth/collide/shape/convexheightfield/hclConvexHeightFieldShape.cpp:136
extern const unsigned char hkVector4Comparison_maskToLastIndex_2[16];  // src: reasoned name, last set component
extern const __m128 xmm_3f0000003f0000003f0000003f000000;  // src: reasoned name, half scale
extern const __m128 magicQuad_hclConvexHeightFieldShape;  // src: PC_PDB_2019, magicQuad


// src: PC_PDB_2019 0x141f84710
class hclConvexHeightFieldShape : public hclShape
{
protected:
    void _resolve(const hkVector4f& mapSpaceDir, unsigned int& faceIndex,
                  unsigned int& x, unsigned int& y, float& fx, float& fy) const;

    unsigned short m_res;
    unsigned short m_resIncBorder;
    hkVector4f m_floatCorrectionOffset;
    hkArray<unsigned char, hkContainerHeapAllocator> m_heights;
    int m_faces[6];
    hkTransformf m_localToMapTransform;
    hkVector4f m_localToMapScale;
};

// src: PC_PDB_2019 0x141f84710
void hclConvexHeightFieldShape::_resolve(
    const hkVector4f& mapSpaceDir, unsigned int& faceIndex,
    unsigned int& x, unsigned int& y, float& fx, float& fy) const
{
    const int table[6] = {0, 2, 4, 1, 3, 5};
    hkVector4f absDir;
    absDir.setAbs(mapSpaceDir);
    // Q14: Keep the two maximum reductions and the comparison mask explicit.
    hkVector4f absY;
    absY.setBroadcast<1>(absDir);
    hkVector4f absX;
    absX.setBroadcast<0>(absDir);
    hkVector4f maxXY;
    maxXY.setMax(absY, absX);
    hkVector4f absZ;
    absZ.setBroadcast<2>(absDir);
    hkVector4f maxAbs;
    maxAbs.setMax(absZ, maxXY);
    hkVector4fComparison isMax = absDir.greaterEqual(maxAbs);
    const hkVector4fComparison xyzMask =
        hkVector4fComparison::convert(_mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0)));
    isMax.setAnd(isMax, xyzMask);
    const unsigned int axis = hkVector4Comparison_maskToLastIndex_2[isMax.getMask()];

    const __m128 zero = _mm_setzero_ps();
    if (mapSpaceDir.m_quad.m128_f32[axis] < _mm_cvtss_f32(zero))
        faceIndex = (table + 3)[axis];
    else
        faceIndex = table[axis];

    hkVector4f direction = mapSpaceDir;
    const float component = mapSpaceDir.m_quad.m128_f32[axis];
    const __m128 magnitude = hkMath::quadFabs(_mm_load_ss(&component));
    if (_mm_ucomineq_ss(magnitude, zero))
        direction.m_quad = _mm_mul_ps(direction.m_quad, _mm_set1_ps(1.0f / _mm_cvtss_f32(magnitude)));

    // Convert the projected direction to heightfield coordinates.
    hkVector4f position;
    // Q14: Initialize the offset vector before adding the projected direction.
    position.set(1.0f, 1.0f, 1.0f, 0.0f);
    position.add(direction);
    position.m_quad = _mm_mul_ps(position.m_quad, xmm_3f0000003f0000003f0000003f000000);
    position.mul(m_localToMapScale);

    // The bias places the cell coordinates in the mantissas.
    // Q14: Keep the bias and position operand order.
    const __m128i biased = _mm_castps_si128(_mm_add_ps(magicQuad_hclConvexHeightFieldShape, position.m_quad));
    const unsigned int cellX = static_cast<unsigned short>(biased.m128i_u32[0] >> 6);
    const unsigned int cellY = static_cast<unsigned short>(biased.m128i_u32[1] >> 6);
    const unsigned int cellZ = static_cast<unsigned short>(biased.m128i_u32[2] >> 6);
    hkVector4f cells;
    cells.set(static_cast<float>(cellX), static_cast<float>(cellY), static_cast<float>(cellZ), _mm_cvtss_f32(zero));

    hkVector4f remains;
    remains.setSub(position, cells);

    switch (axis)
    {
    case 0:
        x = cellZ;
        y = cellY;
        fx = remains(2);
        fy = remains(1);
        break;
    case 1:
        x = cellX;
        y = cellZ;
        fx = remains(0);
        fy = remains(2);
        break;
    case 2:
        x = cellX;
        y = cellY;
        fx = remains(0);
        fy = remains(1);
        break;
    }
}
