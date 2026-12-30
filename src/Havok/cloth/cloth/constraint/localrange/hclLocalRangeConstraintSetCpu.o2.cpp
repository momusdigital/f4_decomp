// Functions of Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/hclFloatVectorAccessor.h"
#include "shared/NoOffsetCalc.h"

// @f4 0x141f86080  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:87
namespace ns_executeLocalRangePNCylinder_hclSimdVectorAccessor_hclFloatVectorAccessor_PreserveVelocityFunctor {
// Local-range cylinder constraint kernel: projects a cloth particle back onto the
// surface of a cylinder centred at a reference mesh vertex along its world-space normal,
// clamping radial distance (scaled by constraintStiffness) and axial bounds while
// preserving the particle's pre-correction velocity.

struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;       // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkUint32 m_flags;                   // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;          // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkBool m_use16BitsIndices;          // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
    hclVectorBuffer m_tangents;         // 0x50
    hclVectorBuffer m_biTangents;       // 0x68
    hkMatrix4f m_worldFromMesh;         // 0x80
    hkMatrix4f m_meshFromWorld;         // 0xC0
    hkUint32 m_currentShadowIndex;      // 0x100
};

struct hclSimdVectorAccessor;

class hclConstraintSet
{
public:
    class PreserveVelocityFunctor;
};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkFloat32 m_maximumDistance;    // 0x04
        hkFloat32 m_maxNormalDistance;  // 0x08
        hkFloat32 m_minNormalDistance;  // 0x0C
    };
};

template<class PositionAccessor, class NormalAccessor, class OffsetCalc, class VelocityFunctor>
void _executeLocalRangePNCylinder(hkVector4f*, hkVector4f*, const hclLocalRangeConstraintSet::LocalConstraint&,
                                  const hclBuffer&, unsigned short, const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f86080
template<>
void _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const hkUint16 referenceVertex = localConstraint.m_referenceVertex;

    // Q14: the first distance is read with load<1>, not setFromFloat: both are movss + shufps,
    // but setFromFloat here makes the compiler drop the rbx home-slot save (push rbx instead).
    hkSimdFloat32 maximumDistance;
    maximumDistance.load<1>(&localConstraint.m_maximumDistance);

    // SIMD-accessor position fetch (64-bit stride offset, aligned hkVector4f) and
    // float-accessor normal fetch (32-bit stride offset, unaligned 4-float load).
    const hkVector4f referencePosition = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_positions.m_bufferStart + static_cast<hkUlong>(referenceVertex) * referenceBuffer.m_positions.m_stride);
    hkVector4f referenceNormal;
    referenceNormal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_normals.m_bufferStart + referenceVertex * referenceBuffer.m_normals.m_stride));

    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);

    // Q14: the particle index is read after the reference vertex transform, not before: read
    // earlier, the compiler keeps the reference buffer in r9 and saves only rbx (push rbx),
    // whereas the game stores rbx in its home slot and pushes rdi for the particle positions.
    hkVector4f center;
    referenceBuffer.m_worldFromMesh.transformPosition(referencePosition, center);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f position = particlePositions[particleIndex];
    hkVector4f velocity;
    velocity.setSub(position, particlePositionsPrev[particleIndex]);

    hkVector4f axis;
    referenceBuffer.m_worldFromMesh.transformDirection(referenceNormal, axis);

    hkVector4f displacement;
    displacement.setSub(position, center);
    const hkSimdFloat32 axialDistance = displacement.dot<3>(axis);

    hkVector4f projection;
    projection.setAddMul(center, axis, axialDistance);

    hkVector4f radialDirection;
    radialDirection.setSub(position, projection);
    radialDirection.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 radialDistance = radialDirection.fastNormalizeWithLength3();

    hkSimdFloat32 upperError = maxNormalDistance - axialDistance;
    upperError.setMin(upperError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f upperCorrection;
    upperCorrection.setMul(upperError, axis);

    hkSimdFloat32 lowerError = axialDistance - minNormalDistance;
    lowerError.setMin(lowerError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f lowerCorrection;
    lowerCorrection.setMul(lowerError, axis);

    hkSimdFloat32 radialError = (maximumDistance - radialDistance) * constraintStiffness;
    radialError.setMin(radialError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f result;
    result.setMul(radialError, radialDirection);
    result.add(position);
    result.sub(lowerCorrection);
    result.add(upperCorrection);

    particlePositions[particleIndex] = result;
    result.sub(velocity);
    particlePositionsPrev[particleIndex] = result;
}
}   // namespace ns_executeLocalRangePNCylinder_hclSimdVectorAccessor_hclFloatVectorAccessor_PreserveVelocityFunctor

// @f4 0x141f86460  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:87
namespace ns_executeLocalRangePNCylinder_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor {
struct hclBufferRange
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    unsigned long long m_unk20;
};

struct hclBuffer
{
    void* m_vtable;
    unsigned long long m_unk08;
    hclBufferRange m_positions;
    hclBufferRange m_normals;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    void* m_unk78;
    hkTransformf m_worldFromMesh;
};

struct hclLocalRangeConstraintSet
{
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

struct hclConstraintSet
{
    struct EmptyFunctor {};
};


struct hclFloatVectorAccessor
{
    const hkUint8* m_data;
    __forceinline hclFloatVectorAccessor(const hclBufferRange& r, int i) : m_data((const hkUint8*)r.m_bufferStart + i * r.m_stride) {}
    __forceinline hkVector4f get() const
    {
        hkVector4f v;
        v.m_quad = _mm_loadu_ps((const float*)m_data);
        return v;
    }
};

struct hclSimdVectorAccessor
{
    const hkVector4f* m_data;
    __forceinline hclSimdVectorAccessor(const hclBufferRange& r, hkUint64 i)
        : m_data((const hkVector4f*)((const hkUint8*)r.m_bufferStart + r.m_stride * i)) {}
    __forceinline hkVector4f get() const
    {
        return *m_data;
    }
};

template <typename PositionAccessor, typename NormalAccessor, typename OffsetCalc, typename ConstraintFunctor>
void _executeLocalRangePNCylinder(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86460
template <>
void _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const hkUint16 referenceVertex = localConstraint.m_referenceVertex;
    const hkMatrix3f& rotation = referenceBuffer.m_worldFromMesh.getRotation();

    hclSimdVectorAccessor positionAccessor(referenceBuffer.m_positions, referenceVertex);
    hclFloatVectorAccessor normalAccessor(referenceBuffer.m_normals, referenceVertex);

    hkVector4f localPosition = positionAccessor.get();
    hkVector4f localNormal = normalAccessor.get();

    hkSimdFloat32 maximumDistance; maximumDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);

    hkVector4f referencePosition;
    {
        hkVector4f b0; b0.setBroadcast<0>(localPosition);
        hkVector4f b1; b1.setBroadcast<1>(localPosition);
        hkVector4f b2; b2.setBroadcast<2>(localPosition);
        referencePosition.setAddMul(referenceBuffer.m_worldFromMesh.getTranslation(), rotation.getColumn<0>(), b0);
        referencePosition.addMul(rotation.getColumn<1>(), b1);
        referencePosition.addMul(rotation.getColumn<2>(), b2);
    }
    const int particleIndex = localConstraint.m_particleIndex;
    const hkVector4f particle = particlePositions[particleIndex];
    hkVector4f referenceNormal; referenceNormal._setRotatedDir(rotation, localNormal);

    hkVector4f delta; delta.setSub(particle, referencePosition);
    const hkSimdFloat32 normalDistance = delta.dot<3>(referenceNormal);

    hkVector4f projected; projected.setAddMul(referencePosition, referenceNormal, normalDistance);
    hkVector4f radial; radial.setSub(particle, projected);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 radialDistance = radial.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkSimdFloat32 radialError; radialError.setMin((maximumDistance - radialDistance) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 minError; minError.setMin(normalDistance - minNormalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 maxError; maxError.setMin(maxNormalDistance - normalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f result; result.setAddMul(particle, radial, radialError);
    result.subMul(referenceNormal, minError);
    result.addMul(referenceNormal, maxError);
    particlePositions[particleIndex] = result;
}
}   // namespace ns_executeLocalRangePNCylinder_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor

// @f4 0x141f87570  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:146
namespace ns_executeLocalRangeP_hclSimdVectorAccessor_PreserveVelocityFunctor {
// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform).


class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // particle the constraint acts on
        hkUint16 m_referenceVertex;     // vertex of the reference buffer the sphere is centred on
        hkReal m_maximumDistance;       // radius of the sphere
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation preserves the particle's velocity across the constraint
    // correction (velocity = position - prevPosition before, prevPosition = position - velocity after).
    struct PreserveVelocityFunctor {};
}

// The accessor names how the reference vertices are read (aligned hkVector4f per vertex).
struct hclSimdVectorAccessor {};

struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;       // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkUint32 m_flags;                   // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;          // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkBool m_use16BitsIndices;          // 0x0D
};

// A cloth buffer: reference vertices at m_positions (+0x10), m_worldFromMesh (+0x80) places them in world space.
class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
    hclVectorBuffer m_tangents;         // 0x50
    hclVectorBuffer m_biTangents;       // 0x68
    hkMatrix4f m_worldFromMesh;         // 0x80
    hkMatrix4f m_meshFromWorld;         // 0xC0
    hkUint32 m_currentShadowIndex;      // 0x100
};

template <typename taVectorAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangeP(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                         const hclBuffer& referenceBuffer, hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f87570
template <>
void _executeLocalRangeP<hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    const hkUlong referenceVertex = localConstraint.m_referenceVertex;
    const hkUlong refOffset = referenceVertex * referenceBuffer.m_positions.m_stride;
    const hkVector4f refVertex = *reinterpret_cast<const hkVector4f*>(refOffset + referenceBuffer.m_positions.m_bufferStart);

    // Q14: the particle index and its position are read after the reference vertex statement and the index is
    // kept in a 32 bit local that the stores reuse; this puts the index in rcx with the positions
    // pointer copied to r11, as in the game's code.
    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    hkVector4f position = particlePositions[particleIndex];
    hkVector4f velocity;
    velocity.setSub(position, particlePrevPositions[particleIndex]);

    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refVertex, refPos);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, refPos);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
    const hkSimdFloat32 invLength =
        lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    const hkSimdFloat32 length = invLength * lengthSquared;
    direction.mul(invLength);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 correction = (maxDistance - length) * constraintStiffness;
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    position.addMul(correction, direction);
    particlePositions[particleIndex] = position;
    particlePrevPositions[particleIndex].setSub(position, velocity);
}
}   // namespace ns_executeLocalRangeP_hclSimdVectorAccessor_PreserveVelocityFunctor

// @f4 0x141f87660  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:146
namespace ns_executeLocalRangeP_hclSimdVectorAccessor_EmptyFunctor {
// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform).


class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // particle the constraint acts on
        hkUint16 m_referenceVertex;     // vertex of the reference buffer the sphere is centred on
        hkReal m_maximumDistance;       // radius of the sphere
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation adds nothing: the particle is moved, its previous position is left alone.
    // The type is only the tag of the instantiation.
    struct EmptyFunctor {};
}

// The accessor names how the particle positions are read (one hkVector4f per particle).
struct hclSimdVectorAccessor {};

// A cloth buffer: reference vertices at m_data, m_stride bytes apart, in mesh space; m_transform places them in world space.
class hclBuffer
{
public:
    void* m_owner;
    void* m_buffer;
    const hkUint8* m_data;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkVector4f m_reserved[6];
    hkMatrix4f m_transform;
};

template <typename taVectorAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangeP(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                         const hclBuffer& referenceBuffer, hkUint32 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f87660
template <>
void _executeLocalRangeP<hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint32 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    const hkUlong referenceVertex = localConstraint.m_referenceVertex;
    const hkUlong refOffset = referenceVertex * referenceBuffer.m_stride;
    const hkVector4f refVertex = *reinterpret_cast<const hkVector4f*>(refOffset + referenceBuffer.m_data);

    // Q14: the particle index and its position are read after the reference vertex statement and the index is
    // kept in a 32 bit local that the store reuses; this is what puts the index in rcx with the positions
    // pointer copied to r10, as in the game's code.
    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f position = particlePositions[particleIndex];

    hkVector4f refPos; referenceBuffer.m_transform.transformPosition(refVertex, refPos);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, refPos);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
    const hkSimdFloat32 invLength =
        lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    const hkSimdFloat32 length = invLength * lengthSquared;
    hkVector4f unitDirection;
    unitDirection.setMul(direction, invLength);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 correction = (maxDistance - length) * constraintStiffness;
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    particlePositions[particleIndex].addMul(correction, unitDirection);
}
}   // namespace ns_executeLocalRangeP_hclSimdVectorAccessor_EmptyFunctor
