// Functions of Havok/cloth/cloth/classes/reflections/hclPlaneShapeReflection in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclPlaneShapeReflection
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
extern "C" { extern const __declspec(align(16)) int hkVector4fComparison_maskToComparison_hclPlaneShapeReflection[16*4]; }

// @f4 0x141dff570  Havok/cloth/cloth/collide/shape/plane/hclPlaneShape.inl:63
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hclPlaneShape_createTransformedShape {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclPlaneShapeReflection

#define HK_DISABLE_MATH_CONSTRUCTORS

class hclPlaneShape {
public:
    hclPlaneShape(const hkVector4f& planeEquation);
};

struct Obj {
    char pad[0x20];
    hkVector4f m_planeEquation;

    hclPlaneShape* hclPlaneShape_createTransformedShape(const hkTransformf& t, void* mem) const;
};

hclPlaneShape* Obj::hclPlaneShape_createTransformedShape(const hkTransformf& transform, void* buffer) const {
    hkVector4f planeEquation;
    planeEquation._setRotatedDir(transform.getRotation(), m_planeEquation);
    hkSimdFloat32 d = m_planeEquation.getComponent(3) - planeEquation.dot<3>(transform.getTranslation());
    planeEquation(3) = d.getReal();
    if (buffer) {
        return new (buffer) hclPlaneShape(planeEquation);
    }
    return 0;
}
}   // namespace ns_hclPlaneShape_createTransformedShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141dff610  Havok/cloth/cloth/collide/shape/plane/hclPlaneShape.h:45
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hclPlaneShape_createTransformedShapeVirtual {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclPlaneShapeReflection

#define HK_DISABLE_MATH_CONSTRUCTORS

class hclPlaneShape {
public:
    hclPlaneShape(const hkVector4f& planeEquation);
};

struct Obj {
    char pad[0x20];
    hkVector4f m_planeEquation;

    hclPlaneShape* hclPlaneShape_createTransformedShape(const hkTransformf& t, void* mem) const;
};

hclPlaneShape* Obj::hclPlaneShape_createTransformedShape(const hkTransformf& transform, void* buffer) const {
    hkVector4f transformedPlane;
    transformedPlane._setRotatedDir(transform.getRotation(), m_planeEquation);
    hkSimdFloat32 d = m_planeEquation.getComponent(3) - transformedPlane.dot<3>(transform.getTranslation());
    transformedPlane(3) = d.getReal();
    if (buffer) {
        return new (buffer) hclPlaneShape(transformedPlane);
    }
    return 0;
}
}   // namespace ns_hclPlaneShape_createTransformedShapeVirtual
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
