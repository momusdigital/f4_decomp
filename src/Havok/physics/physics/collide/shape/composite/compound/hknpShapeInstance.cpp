// Functions of Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hknpCollisionTypes.h"

// @f4 0x141659a30  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.cpp:40
namespace ns_hknpShapeInstance_setShape {
// src: PC_PDB_2019 0x141659a30
// void hknpShapeInstance::setShape(hknpShape const* shape) (Havok/Physics/.../Compound/hknpShapeInstance.cpp):
// takes a reference on the new shape, releases the old one, and keeps the value the shape reports (virtual slot 5)
// in the w lane of the transform's third column, encoded as a 24-bit int (| 0x3f000000).


// src: Havok (hknpShape, reduced)
class hknpShape : public hkReferencedObject
{
public:
    // Reasoned: the per-instance value a compound shape keeps for this shape (virtual slot 5).
    virtual void calcSize() const;
    virtual int getInstanceValue() const;
};




// src: PC_PDB_2019 (hknpShapeInstance)
struct hknpShapeInstance
{
    void setShape(const hknpShape* shape);

    hkTransformf m_transform;           // 00
    hkVector4f m_scale;                 // 40
    hkRefPtr<const hknpShape> m_shape;  // 50
};

void hknpShapeInstance::setShape(const hknpShape* shape)
{
    m_shape = shape;
    if (shape)
        m_transform.getColumn(2).setInt24W(shape->getInstanceValue());
    else
        m_transform.getColumn(2).setInt24W(0);
}
}   // namespace ns_hknpShapeInstance_setShape

// @f4 0x141659af0  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.cpp:53
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpShapeInstance_setTransform {
#define g_vectorfConstants g_vectorfConstants_2
struct hknpShapeInstance {
 hkTransformf m_transform;hkVector4f m_scale;void* m_shape;
 unsigned short m_shapeTag,m_destructionTag;unsigned char m_padding[30];
 void setTransform(hkTransformf const&);
};
// src: PC_PDB_2019 0x141659af0
void hknpShapeInstance::setTransform(hkTransformf const& transform){
 int flags=m_transform.getRotation().getColumn<0>().getInt24W();
 int metadata=m_transform.getRotation().getColumn<2>().getInt24W();
 int userData=m_transform.getTranslation().getInt24W();
 m_transform=transform;
 flags&=~6;
 if(!transform.getTranslation().equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) flags|=2;
 if(!transform.getRotation().isApproximatelyEqual(hkMatrix3f::getIdentity(),0.001f)) flags|=4;
 m_transform.getRotation().getColumn<0>().setInt24W(flags);
 m_transform.getRotation().getColumn<2>().setInt24W(metadata);
 m_transform.getTranslation().setInt24W(userData);
}
}   // namespace ns_hknpShapeInstance_setTransform
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141659bc0  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.cpp:75
namespace ns_hknpShapeInstance_setScale {
// src: PC_PDB_2019 0x141659bc0

extern "C" const __m128 g_vectorfConstants_3_m128_f32_0;


class hknpShape {
public:
    enum ScaleMode {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1,
    };
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    char pad[0x30];

    void setScale(const hkVector4f& scale, hknpShape::ScaleMode mode);
};

void hknpShapeInstance::setScale(const hkVector4f& scale, hknpShape::ScaleMode mode) {
    int flags = m_transform.m_rotation.m_col0.getInt24W();
    flags &= ~0x38;

    hkVector4f one;
    one.m_quad = g_vectorfConstants_3_m128_f32_0;

    __m128 cmp1 = _mm_cmpneq_ps(scale.m_quad, one.m_quad);
    if (_mm_movemask_ps(cmp1) & 7) {
        flags |= 8;
    }

    __m128 zero = _mm_setzero_ps();
    __m128 cmp2 = _mm_cmplt_ps(scale.m_quad, zero);
    int mask = _mm_movemask_ps(cmp2) & 7;

    switch (mask) {
    case 1:
    case 2:
    case 4:
    case 7:
        flags |= 0x10;
        break;
    }

    if (mode == hknpShape::SCALE_SURFACE) {
        flags |= 0x20;
    }

    m_scale.setXYZ_W(scale, one);
    m_transform.m_rotation.m_col0.setInt24W(flags);
}
}   // namespace ns_hknpShapeInstance_setScale

// @f4 0x141659c40  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.cpp:16
namespace ns_hknpShapeInstance_getFullTransform {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkTransformf {
    __m128 unknown000;
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
};

struct hknpShapeInstance {
    __m128 unknown000;
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
    __m128 unknown040;
    void getFullTransform(hkTransformf& transform) const;
};

void hknpShapeInstance::getFullTransform(hkTransformf& transformOut) const
{
    transformOut.unknown000 = _mm_mul_ps(_mm_shuffle_ps(unknown040, unknown040, 0), unknown000);
    transformOut.unknown010 = _mm_mul_ps(_mm_shuffle_ps(unknown040, unknown040, 0x55), unknown010);
    transformOut.unknown020 = _mm_mul_ps(_mm_shuffle_ps(unknown040, unknown040, 0xaa), unknown020);
    transformOut.unknown030 = unknown030;
}
}   // namespace ns_hknpShapeInstance_getFullTransform

// @f4 0x141659c80  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.cpp:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    void getFullTransformInverse(hkTransformf& transformOut) const;
};
// src: PC_PDB_2019 0x141659c80
void hknpShapeInstance::getFullTransformInverse(hkTransformf& transformOut) const {
    hkVector4f inverseScale; inverseScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(m_scale);
    hkMatrix3f inverseRotation; inverseRotation._setTranspose(m_transform.getRotation());
    transformOut.getRotation().getColumn<0>().setMul(inverseScale, inverseRotation.getColumn<0>());
    transformOut.getRotation().getColumn<1>().setMul(inverseScale, inverseRotation.getColumn<1>());
    transformOut.getRotation().getColumn<2>().setMul(inverseScale, inverseRotation.getColumn<2>());
    hkVector4f translation; translation._setRotatedDir(transformOut.getRotation(), m_transform.getTranslation());
    transformOut.getTranslation().setNeg<3>(translation);
}

#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141659d20  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.cpp:102
namespace ns_hknpShapeInstance_calculateAabb {

class hkRefCountedProperties;
class hknpShapeSignals;
class hknpConvexShape;

template <class T>
class hkRelArray
{
public:
    const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
    hkUint16 getSize() const { return m_size; }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
public:
    enum ScaleMode : int;
    enum DispatchType { DISPATCH_CONVEX = 1 };
    enum FlagsEnum { IS_CONVEX = 1 };

    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;

    hkReal getConvexRadius() const { return m_convexRadius; }
    DispatchType getDispatchType() const { return m_dispatchType; }
    const hkFlags<FlagsEnum, hkUint16>& getFlags() const { return m_flags; }

private:
    hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<DispatchType, hkUint8> m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_remainingShapeState[8];
};

class hknpConvexShape : public hknpShape
{
public:
    const hkcdVertex* getVertices() const { return m_vertices.begin(); }
    hkUint16 getVertexCount() const { return m_vertices.getSize(); }

private:
    hkRelArray<hkcdVertex> m_vertices;
};

struct hknpShapeUtil
{
    static void calcScalingParameters(hknpShapeType::Enum type, const hkcdVertex* __restrict vertices, int vertexCount,
                                      hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scale,
                                      hkReal* __restrict convexRadius, hkVector4f* __restrict offset);
};

struct hknpShapeInstance
{
    void calculateAabb(hkAabb& aabb) const;

private:
    enum Flags { HAS_SCALE = 8 };

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
};

// src: PC_PDB_2019 0x141659d20
void hknpShapeInstance::calculateAabb(hkAabb& aabbOut) const
{
    const hkUint32 flags = m_transform.getColumn<0>().getQuad().m128_u32[3];
    hkReal radius = m_shape->getConvexRadius();
    hkVector4f scale = m_scale;
    hkTransformf fullTransform;
    fullTransform.setTranslation(m_transform.getTranslation());

    if ((flags & HAS_SCALE) && m_shape->getDispatchType() == hknpShape::DISPATCH_CONVEX)
    {
        const hknpConvexShape* convexShape = m_shape->getFlags().get(hknpShape::IS_CONVEX)
                                                ? static_cast<const hknpConvexShape*>(m_shape)
                                                : 0;
        const hknpShape::ScaleMode scaleMode = static_cast<hknpShape::ScaleMode>(~(flags >> 5) & 1);
        hkVector4f offset;
        hknpShapeUtil::calcScalingParameters(convexShape->getType(), convexShape->getVertices(),
                                             convexShape->getVertexCount(), scaleMode, &scale, &radius,
                                             &offset);
        offset.setRotatedDir(m_transform.getRotation(), offset);
        fullTransform.getTranslation().add(offset);
    }

    fullTransform.getColumn(0).setMul(scale.getComponent<0>(), m_transform.getColumn<0>());
    fullTransform.getColumn(1).setMul(scale.getComponent<1>(), m_transform.getColumn<1>());
    fullTransform.getColumn(2).setMul(scale.getComponent<2>(), m_transform.getColumn<2>());
    m_shape->calcAabb(fullTransform, aabbOut);
    radius -= m_shape->getConvexRadius();
    aabbOut.expandBy(hkSimdFloat32::fromFloat(radius));
}
}   // namespace ns_hknpShapeInstance_calculateAabb

// @f4 0x141659ea0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hknpShape_operator_assign_hknpShapeInstance {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141659ea0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpShape_operator_assign_hknpShapeInstance
