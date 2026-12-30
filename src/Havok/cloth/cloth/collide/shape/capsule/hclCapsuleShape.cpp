// Functions of Havok/cloth/cloth/collide/shape/capsule/hclCapsuleShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141f807b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
extern "C" {
    extern __m128 hkMath_hkSse_floatThree;
    extern __m128 hkMath_hkSse_floatHalf;
}

__m128 hkMath_quadReciprocalSquareRoot_hclCapsuleShape(__m128 input)
{
    __m128 three = hkMath_hkSse_floatThree;
    __m128 half = hkMath_hkSse_floatHalf;

    __m128 rsqrt_val = _mm_rsqrt_ps(input);


    __m128 inv_input = _mm_mul_ps(input, rsqrt_val);
    inv_input = _mm_mul_ps(inv_input, rsqrt_val);


    __m128 diff = _mm_sub_ps(three, inv_input);


    __m128 scale = _mm_mul_ps(half, rsqrt_val);
    __m128 result = _mm_mul_ps(diff, scale);

    return result;
}

// @f4 0x141f807e0  Havok/cloth/cloth/collide/shape/capsule/hclCapsuleShape.cpp:19
namespace ns_hclCapsuleShape_ctor_hkVector4f {
// The class vtable.  src: symbol (??_7hclCapsuleShape@@6B@)
extern "C" char hclCapsuleShape_vftable[];

// Initializes the capsule geometry.  src: traced callee
extern "C" void hclCapsuleShape_init(void* self, void* pCenter, void* pDirection,
                              float fRadius);

// The capsule shape object.  src: RTTI (hclCapsuleShape)
struct hclCapsuleShape {
    void* m_pVTable;            // +0x00
    uint32_t m_uField8;         // +0x08
    uint8_t m_pad0c[4];         // +0x0c
    uint32_t m_uField10;        // +0x10
};

// Builds the capsule shape and returns it.  src: RTTI (hclCapsuleShape)
//
// Binding a reference to the vtable field pins the store order: the vtable
// store then stays after the two field stores, and rbx is saved just before
// the call.
hclCapsuleShape* hclCapsuleShape_ctor_hkVector4f(hclCapsuleShape* self, void* start,
                               void* end, float radius)
{
    void*& pVTable = self->m_pVTable;

    self->m_uField8 = 0xffff0001;
    self->m_uField10 = 2;

    pVTable = hclCapsuleShape_vftable;

    hclCapsuleShape_init(self, start, end, radius);

    return self;
}
}   // namespace ns_hclCapsuleShape_ctor_hkVector4f

// @f4 0x141f80820  Havok/cloth/cloth/collide/shape/capsule/hclCapsuleShape.cpp:26
namespace ns_hclCapsuleShape_init {
// src: PDB 1.10.155 (function name, parameter names)
// src: PDB 1.10.155 (class, member and enum names and layouts of the stand-in types below); the cloth library is not
// in the Havok 2014.1.0 SDK we hold; the vector code is the SDK's hkVector4f (the shared prelude)

// src: PDB 1.10.155 (enum hclShapeType and its values)
enum hclShapeType
{
    HCL_SHAPE_TYPE_SPHERE = 0,
    HCL_SHAPE_TYPE_PLANE = 1,
    HCL_SHAPE_TYPE_CAPSULE = 2,
    HCL_SHAPE_TYPE_TAPERED_CAPSULE = 3,
    HCL_SHAPE_TYPE_CYLINDER = 4,
    HCL_SHAPE_TYPE_CONVEX_HEIGHTFIELD = 5,
    HCL_SHAPE_TYPE_CONNECTED_MESH = 6,
    HCL_SHAPE_TYPE_PLANAR_HEIGHTFIELD = 7,
    HCL_SHAPE_TYPE_DEFORMING_MESH = 8,
    HCL_SHAPE_TYPE_CONVEX_GEOMETRY = 9,
    HCL_SHAPE_TYPE_POINT_CONTACT_PLANES = 10,
    HCL_SHAPE_TYPE_CONVEX_PLANES = 11
};

// src: PDB 1.10.155 (class, base, member m_type)
class hclShape : public hkReferencedObject
{
public:
    hkEnum<hclShapeType, int> m_type;
};

// src: PDB 1.10.155 (class, base, members m_start, m_end, m_dir, m_radius, m_capLenSqrdInv, init)
class hclCapsuleShape : public hclShape
{
protected:
    void init(const hkVector4f& start, const hkVector4f& end, float radius);

public:
    hkVector4f m_start;
    hkVector4f m_end;
    hkVector4f m_dir;
    float m_radius;
    float m_capLenSqrdInv;
};

// a capsule from its two end points and radius: the unit axis and the inverse of the squared axis length are kept
void hclCapsuleShape::init(const hkVector4f& start, const hkVector4f& end, float radius)
{
    m_type = HCL_SHAPE_TYPE_CAPSULE;
    m_start = start;
    m_end = end;
    m_radius = radius;

    m_dir.setSub(m_end, m_start);
    const float capLength = m_dir.normalizeWithLength<3>().getReal();
    m_capLenSqrdInv = 1.0f / (capLength * capLength);
}
}   // namespace ns_hclCapsuleShape_init
