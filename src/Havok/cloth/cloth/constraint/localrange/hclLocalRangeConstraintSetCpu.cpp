// Functions of Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/NoOffsetCalc.h"
#include "shared/hclFloatVectorAccessor.h"
#include "shared/hclConstraintSet.h"
#include "types/hclVectorBuffer.h"
#include "types/hclSimdVectorAccessor.h"
#include "types/hclBufferUsageTracker.h"
#include "enums/hclConstraintSetType.h"

// @f4 0x141f85330  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:36
extern void* hclLocalRangeConstraintSet_vftable[]; // ??_7hclLocalRangeConstraintSet@@6B@

void hclConstraintSet_ctor_hclConstraintSetType(void* object, int type); // base constructor

#pragma pack(push, 4)
// src: RTTI (Havok cloth hclLocalRangeConstraintSet)
struct LocalHclLocalRangeConstraintSet
{
    LocalHclLocalRangeConstraintSet* hclLocalRangeConstraintSet_ctor(); // constructor

    void**   vtable;   // 0x00
    uint8_t  unk08[0x18];
    struct Settings
    {
        void Init()
        {
            flags = 0x80000000;
            unk00 = NULL;
            unk08 = 0;
        }

        void*    unk00; // 0x20
        uint32_t unk08; // 0x28
        uint32_t flags; // 0x2c
        uint8_t  unk10[4];
        float    scale; // 0x34
        float    unk18; // 0x38
    } settings;
};
#pragma pack(pop)

LocalHclLocalRangeConstraintSet* LocalHclLocalRangeConstraintSet::hclLocalRangeConstraintSet_ctor()
{
    hclConstraintSet_ctor_hclConstraintSetType(this, HCL_CONSTRAINTSET_LOCAL_RANGE);
    vtable = hclLocalRangeConstraintSet_vftable;
    settings.Init();
    settings.scale = 1.0f;
    settings.unk18 = 0.0f;
    return this;
}

// @f4 0x141f85380  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:42
namespace ns_hclLocalRangeConstraintSet_dtor {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct Range
{
    char data[0x10];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

class hclConstraintSet_dtor_
{
public:
    virtual ~hclConstraintSet_dtor_() throw();
    char pad08[0x20 - 8];
};

class hclLocalRangeConstraintSet : public hclConstraintSet_dtor_
{
public:
    virtual ~hclLocalRangeConstraintSet() throw();

    hkArray<Range> ranges;    // 0x20
};

hclLocalRangeConstraintSet::~hclLocalRangeConstraintSet() throw()
{
    ranges.clearAndDeallocate();
}
}   // namespace ns_hclLocalRangeConstraintSet_dtor

// @f4 0x141f853f0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:191
unsigned char* hclLocalRangeConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f85400  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:203
namespace ns_hclLocalRangeConstraintSet_getBufferUsage {
struct hclBufferUsage {enum Component {Position=0,Normal=1};};
enum hclConstraintSetType {UnknownConstraintSet=0};
class hclLocalRangeConstraintSet:public hclConstraintSet {
public:
    struct LocalConstraint {unsigned short m_particleIndex,m_referenceVertex;float m_maximumDistance,m_maxNormalDistance,m_minNormalDistance;};
    hkArray<LocalConstraint,hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    virtual void getBufferUsage(hclBufferUsageTracker& tracker)const;
};
// src: PC_PDB_2019 0x141f85400
void hclLocalRangeConstraintSet::getBufferUsage(hclBufferUsageTracker& tracker)const {
    for(int i=0;i<m_localConstraints.getSize();++i) {
        const LocalConstraint& constraint=m_localConstraints[i];
        tracker.flagVertexRead(m_referenceMeshBufferIdx,constraint.m_referenceVertex,hclBufferUsage::Position);
        tracker.flagVertexRead(m_referenceMeshBufferIdx,constraint.m_referenceVertex,hclBufferUsage::Normal);
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_getBufferUsage

// @f4 0x141f85490  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:197
class hclLocalRangeConstraintSet;

unsigned int hclLocalRangeConstraintSet_spuElfsSupported(const hclLocalRangeConstraintSet*)
{
    return 0x1u;
}

// @f4 0x141f854a0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:89
namespace ns_hclLocalRangeConstraintSet_apply {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long slot);

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
extern const char str_TtLocal_Range_Constraints[];

class hclSimClothInstance;
class hclClothInstance;
struct hclBuffer;

struct hkMonitorStreamEntry {
    const char* m_commandAndMonitor;
    unsigned int m_time;
};

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


struct hclTriangleBuffer {
    const void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned char m_use16BitsIndices;
    char m_pad[2];
};

struct hclBuffer {
    char m_pad0[0x10];
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    char m_pad1[0xB0];
    unsigned int m_currentShadowIndex;
};

struct hclVector4fArray {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclBufferArray {
    hclBuffer** m_data;
    int m_size;
    int m_capacityAndFlags;
    hclBuffer* operator[](int index) const { return m_data[index]; }
};

class hclSimClothInstance {
public:
    char m_pad0[0x18];
    hclVector4fArray m_particlePositions;
    hclVector4fArray m_particlePositionsPrevious;
};

class hclClothInstance {
public:
    char m_pad0[0x30];
    hclBufferArray m_buffers;
};

void hclLocalRangeConstraintSet_applyCpu_P_hclFloatVectorAccessor_EmptyFunctor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_P_hclFloatVectorAccessor_PreserveVelocityFunctor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_P_hclSimdVectorAccessor_EmptyFunctor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_P_hclSimdVectorAccessor_PreserveVelocityFunctor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_EmptyFunctor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_PreserveVelocityFunctor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_hclSimdVectorAccessor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_EmptyFunctor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_PreserveVelocityFunctor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_hclFloatVectorAccessor(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);


class hclLocalRangeConstraintSet : public hclConstraintSet {
public:
    enum ShapeType { SHAPE_SPHERE, SHAPE_CAPSULE };
    struct LocalConstraint {};
    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    float m_stiffness;
    ShapeType m_shapeType;
    hkBool m_applyNormalComponent;

    virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;
};

__forceinline hkVector4f makeStiffnessVector(float value)
{
    hkVector4f result;
    result.setAll(value);
    return result;
}

// src: PC_PDB_2019 0x141f854a0
void hclLocalRangeConstraintSet::apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const
{
    (void)index;
    if (constraintStiffness > 0.0f) {
        hclBuffer* buffer = clothInstance->m_buffers[(int)clothInstance->m_buffers[(int)m_referenceMeshBufferIdx]->m_currentShadowIndex];
        hkVector4f* positions = simClothInstance->m_particlePositions.m_data;
        hkVector4f* previous = simClothInstance->m_particlePositionsPrevious.m_data;
        hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
        if (stream->m_end < stream->m_capacityMinus16) {
            hkMonitorStreamEntry* entry = (hkMonitorStreamEntry*)stream->m_end;
            entry->m_commandAndMonitor = str_TtLocal_Range_Constraints;
            entry->m_time = (unsigned int)__rdtsc();
            stream->m_end = (char*)(entry + 1);
        }
        bool positionsUseSimd = (buffer->m_positions.m_flags & 1) != 0;
        bool hasNormals = m_applyNormalComponent && buffer->m_normals.m_bufferStart != nullptr;
        bool normalsUseSimd = hasNormals && (buffer->m_normals.m_flags & 1) != 0;
        if (hasNormals) {
            if (positionsUseSimd) {
                if (normalsUseSimd) {
                    if (preserveVelocity) {
                        hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_PreserveVelocityFunctor(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                    } else {
                        hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_EmptyFunctor(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                    }
                } else if (preserveVelocity) {
                    hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_hclFloatVectorAccessor(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                } else {
                    hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                }
            } else if (normalsUseSimd) {
                if (preserveVelocity) {
                    hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_hclSimdVectorAccessor(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                } else {
                    hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                }
            } else if (preserveVelocity) {
                hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_PreserveVelocityFunctor(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
            } else {
                hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_EmptyFunctor(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
            }
        } else {
            if (positionsUseSimd) {
                if (preserveVelocity) {
                    hclLocalRangeConstraintSet_applyCpu_P_hclSimdVectorAccessor_PreserveVelocityFunctor(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
                } else {
                    hclLocalRangeConstraintSet_applyCpu_P_hclSimdVectorAccessor_EmptyFunctor(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
                }
            } else if (preserveVelocity) {
                hclLocalRangeConstraintSet_applyCpu_P_hclFloatVectorAccessor_PreserveVelocityFunctor(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
            } else {
                hclLocalRangeConstraintSet_applyCpu_P_hclFloatVectorAccessor_EmptyFunctor(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
            }
        }
        if (stream->m_end < stream->m_capacityMinus16) {
            hkMonitorStreamEntry* entry = (hkMonitorStreamEntry*)stream->m_end;
            entry->m_commandAndMonitor = str_Et;
            entry->m_time = (unsigned int)__rdtsc();
            stream->m_end = (char*)(entry + 1);
        }
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_apply

// @f4 0x141f856c0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclSimdVectorAccessor_PreserveVelocityFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform) and
// between two planes along that vertex's normal.


class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation moves the previous position with the particle, so that the
    // velocity of the particle survives the constraint.
    class PreserveVelocityFunctor;
}

// The accessor names how the reference vertices are read (one aligned hkVector4f per vertex).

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

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f856c0
template <>
void _executeLocalRangePN<hclSimdVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)indexOffset;

    const hkUint16 refVertex = localConstraint.m_referenceVertex;

    // Byte offsets of the two vertices inside their buffers (64 bit products of the stride and the vertex).
    // Q14: the offsets are named here and the same product is written again at each load below; the
    // compiler reuses the product, and this spelling puts it in the first slot of the addressing mode.
    const hkUint8 posStride = referenceBuffer.m_positions.m_stride;
    const hkUlong posOffset = (hkUlong)posStride * (hkUlong)refVertex;
    const hkVector4f meshPosition = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_positions.m_bufferStart + (hkUlong)posStride * (hkUlong)refVertex);

    // Q14: statement order is what gives each value the game's register (the particle index and its
    // position are read before the reference position is transformed, the normal vertex, the three
    // distances and the velocity follow the transform): referenceBuffer in rbx, particlePositions in
    // rdi, particle index in rcx, both stride products in r10 and r9, the vertex in r11.
    const hkUint32 particleIndex = localConstraint.m_particleIndex;

    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(meshPosition, worldPosition);

    const hkUlong nrmOffset = (hkUlong)referenceBuffer.m_normals.m_stride * (hkUlong)refVertex;
    const hkVector4f meshNormal = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_normals.m_bufferStart
        + (hkUlong)referenceBuffer.m_normals.m_stride * (hkUlong)refVertex);

    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    // Q14: broadcast on the SIMD register directly: through load<1> the compiler drops the rdi home slot.
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.m_real = _mm_set1_ps(localConstraint.m_minNormalDistance);

    const hkVector4f& position = particlePositions[particleIndex];
    hkVector4f velocity;
    velocity.setSub(position, particlePrevPositions[particleIndex]);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(meshNormal, worldNormal);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 penetration;
    penetration.setMin((maxDistance - length) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 alignment = direction.dot3(worldNormal);

    // Distance of the pulled particle along the normal: the direction is a unit vector, so its alignment
    // with the normal is scaled by the distance the particle ends up at.
    // Q14: the last terms are written on the SIMD registers directly; the SDK wrappers add temporaries that
    // move the copy of the direction made for the dot product.
    hkSimdFloat32 newLength;
    newLength.m_real = _mm_add_ps(penetration.m_real, length.m_real);
    const hkSimdFloat32 normalDistance = alignment * newLength;

    // Push the particle back between the two planes: toward the normal when it is below the minimum
    // distance, against it when it is above the maximum.
    const __m128 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>().m_real;
    hkVector4f maxCorrection;
    maxCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_real, normalDistance.m_real), zero),
                                      worldNormal.m_quad);
    hkVector4f minCorrection;
    minCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(normalDistance.m_real, minNormalDistance.m_real), zero),
                                      worldNormal.m_quad);

    // The corrected position replaces the particle and, shifted by its velocity, its previous position.
    direction.mul(penetration);
    direction.add(position);
    direction.sub(minCorrection);
    direction.add(maxCorrection);
    particlePositions[particleIndex] = direction;
    direction.sub(velocity);
    particlePrevPositions[particleIndex] = direction;
}
}   // namespace ns_executeLocalRangePN_hclSimdVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f858d0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:87
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePNCylinder_hclSimdVectorAccessor_PreserveVelocityFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* uiUnknown00;
    unsigned int uiUnknown08;
    unsigned char uiUnknown0C;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 uiUnknown00;
        hkUint16 uiUnknown02;
        hkFloat32 uiUnknown04;
        hkFloat32 uiUnknown08;
        hkFloat32 uiUnknown0C;
    };
};

struct hclSimdVectorAccessor;

class hclConstraintSet
{
public:
    class PreserveVelocityFunctor;
};

template<class PositionAccessor, class NormalAccessor, class OffsetCalc, class Functor>
void _executeLocalRangePNCylinder(hkVector4f*, hkVector4f*,
                          const hclLocalRangeConstraintSet::LocalConstraint&, const hclBuffer&,
                          hkUint16, const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f858d0
typedef hclLocalRangeConstraintSet::LocalConstraint LocalRangeRecord;
static_assert(offsetof(LocalRangeRecord, uiUnknown00)==0,"particle");
static_assert(offsetof(LocalRangeRecord, uiUnknown02)==2,"reference");
static_assert(offsetof(LocalRangeRecord, uiUnknown04)==4,"radius");
static_assert(offsetof(LocalRangeRecord, uiUnknown08)==8,"upper");
static_assert(offsetof(LocalRangeRecord, uiUnknown0C)==12,"lower");
static_assert(offsetof(hclBuffer,m_positions)==16,"positions");
static_assert(offsetof(hclBuffer,m_normals)==56,"normals");
static_assert(offsetof(hclVectorBuffer,m_stride)==12,"stride field");
static_assert(offsetof(hclBuffer,m_worldFromMesh)==128,"matrix");
static_assert(sizeof(hkVector4f)==16,"row size");
template<>
void _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const hkUint16 referenceVertex = localConstraint.uiUnknown02;
    const hkUint8 posStride = referenceBuffer.m_positions.m_stride;
    const hkUint8 normalStride = referenceBuffer.m_normals.m_stride;
    const hkUint16 particleIndex = localConstraint.uiUnknown00;

    const hkVector4f referencePosition = *reinterpret_cast<const hkVector4f*>(
        static_cast<const char*>(referenceBuffer.m_positions.m_bufferStart) + hkUlong(posStride) * hkUlong(referenceVertex));
    const hkVector4f referenceNormal = *reinterpret_cast<const hkVector4f*>(
        static_cast<const char*>(referenceBuffer.m_normals.m_bufferStart) + hkUlong(normalStride) * hkUlong(referenceVertex));

    hkVector4f radius;
    radius.setAll(localConstraint.uiUnknown04);
    const hkVector4f col0 = referenceBuffer.m_worldFromMesh.getColumn<0>();
    const hkVector4f col1 = referenceBuffer.m_worldFromMesh.getColumn<1>();
    const hkVector4f col2 = referenceBuffer.m_worldFromMesh.getColumn<2>();

    hkVector4f center;
    center.setAddMul(referenceBuffer.m_worldFromMesh.getColumn<3>(),
                     col0, referencePosition.getComponent<0>());
    // Q14: Broadcast the limits between the first and remaining center terms.
    hkVector4f upperLimit;
    upperLimit.setAll(localConstraint.uiUnknown08);
    hkVector4f lowerLimit;
    lowerLimit.setAll(localConstraint.uiUnknown0C);
    center.addMul(col1, referencePosition.getComponent<1>());
    center.addMul(col2, referencePosition.getComponent<2>());

    const hkVector4f originalPosition = particlePositions[particleIndex];

    hkVector4f velocity;
    velocity.setSub(originalPosition, particlePositionsPrev[particleIndex]);
    hkVector4f axis;
    axis.setMul(col1, referenceNormal.getComponent<1>());
    axis.addMul(col0, referenceNormal.getComponent<0>());
    axis.addMul(col2, referenceNormal.getComponent<2>());

    hkVector4f fromCenter;
    fromCenter.setSub(originalPosition, center);
    const hkSimdFloat32 axialDistance = fromCenter.dot<3>(axis);

    hkVector4f closestPoint;
    closestPoint.m_quad = _mm_add_ps(center.m_quad, _mm_mul_ps(axialDistance.m_real, axis.m_quad));
    hkVector4f radialDirection;
    radialDirection.setSub(originalPosition, closestPoint);
    radialDirection.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 radialDistance = radialDirection.fastNormalizeWithLength3();

    const hkQuadFloat32& zero = g_vectorfConstants[HK_QUADREAL_0];
    hkVector4f upperCorrection;
    upperCorrection.setSub(upperLimit, axialDistance);
    upperCorrection.m_quad = _mm_min_ps(upperCorrection.m_quad, zero);
    upperCorrection.mul(axis);

    hkVector4f lowerCorrection;
    lowerCorrection.setAll(axialDistance);
    lowerCorrection.setSub(lowerCorrection, lowerLimit);
    lowerCorrection.m_quad = _mm_min_ps(lowerCorrection.m_quad, zero);
    lowerCorrection.mul(axis);

    radius.setSub(radius, radialDistance);
    radius.mul(constraintStiffness);
    radius.m_quad = _mm_min_ps(radius.m_quad, zero);
    radius.mul(radialDirection);
    radius.add(originalPosition);
    radius.sub(lowerCorrection);
    radius.add(upperCorrection);
    particlePositions[particleIndex] = radius;
    radius.sub(velocity);
    particlePositionsPrev[particleIndex] = radius;
}
}   // namespace ns_executeLocalRangePNCylinder_hclSimdVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f85ac0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclSimdVectorAccessor_EmptyFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform) and
// between two planes along that vertex's normal.


class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation adds nothing: the type is only the tag of the instantiation.
    class EmptyFunctor;
}

// The accessor names how the reference vertices are read (one aligned hkVector4f per vertex).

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

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f85ac0
template <>
void _executeLocalRangePN<hclSimdVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)particlePrevPositions;
    (void)indexOffset;

    // Q14: the three distances are broadcast after the two vertex loads, and the particle index and its
    // position are read before the position is transformed; this statement order is what gives each value
    // the game's register (positions pointer in r11, index in rcx, matrix columns 0 and 1 in xmm5 and xmm3).
    const hkUint16 refVertex = localConstraint.m_referenceVertex;
    const hkVector4f meshPosition = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_positions.m_bufferStart + (hkUlong)referenceBuffer.m_positions.m_stride * (hkUlong)refVertex);
    const hkVector4f meshNormal = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_normals.m_bufferStart + (hkUlong)referenceBuffer.m_normals.m_stride * (hkUlong)refVertex);
    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    hkVector4f position = particlePositions[particleIndex];

    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(meshPosition, worldPosition);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(meshNormal, worldNormal);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 penetration;
    penetration.setMin((maxDistance - length) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 alignment = direction.dot3(worldNormal);
    position.addMul(direction, penetration);

    // Distance of the pulled particle along the normal: the direction is a unit vector, so its alignment
    // with the normal is scaled by the distance the particle ends up at.
    // Q14: the last terms are written on the SIMD registers directly; the SDK wrappers add temporaries that
    // move the copy of the direction made for the dot product.
    hkSimdFloat32 newLength;
    newLength.m_real = _mm_add_ps(penetration.m_real, length.m_real);
    const hkSimdFloat32 normalDistance = alignment * newLength;

    // Push the particle back between the two planes: toward the normal when it is below the minimum
    // distance, against it when it is above the maximum.
    const __m128 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>().m_real;
    hkVector4f maxCorrection;
    maxCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_real, normalDistance.m_real), zero),
                                      worldNormal.m_quad);
    hkVector4f minCorrection;
    minCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(normalDistance.m_real, minNormalDistance.m_real), zero),
                                      worldNormal.m_quad);

    position.sub(minCorrection);
    position.add(maxCorrection);
    particlePositions[particleIndex] = position;
}
}   // namespace ns_executeLocalRangePN_hclSimdVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f85ca0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:87
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePNCylinder_hclSimdVectorAccessor_EmptyFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hclTriangleBuffer {
    const void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
};

class hclLocalRangeConstraintSet {
public:
    struct LocalConstraint {
        unsigned short m_particleIndex;
        unsigned short m_referenceVertex;
        float m_maximumDistance;
        float m_maxNormalDistance;
        float m_minNormalDistance;
    };
};

struct hclSimdVectorAccessor;
class hclConstraintSet {
public:
    class EmptyFunctor;
};

template<class PositionAccessor, class NormalAccessor, class OffsetCalc, class Functor>
void _executeLocalRangePNCylinder(hkVector4f*, hkVector4f*,
    const hclLocalRangeConstraintSet::LocalConstraint&, const hclBuffer&,
    unsigned short, const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f85ca0
template<>
void _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclSimdVectorAccessor,
    NoOffsetCalc, hclConstraintSet::EmptyFunctor>(hkVector4f* particlePositions,
    hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const size_t vertex = localConstraint.m_referenceVertex;
    const hclVectorBuffer& positions = referenceBuffer.m_positions;
    const hclVectorBuffer& normals = referenceBuffer.m_normals;
    const hkVector4f position = *reinterpret_cast<const hkVector4f*>(
        static_cast<const char*>(positions.m_bufferStart) + vertex * positions.m_stride);
    const hkVector4f normal = *reinterpret_cast<const hkVector4f*>(
        static_cast<const char*>(normals.m_bufferStart) + vertex * normals.m_stride);

    hkVector4f radius;
    radius.setAll(localConstraint.m_maximumDistance);
    hkVector4f maximum;
    maximum.setAll(localConstraint.m_maxNormalDistance);
    hkVector4f minimum;
    minimum.setAll(localConstraint.m_minNormalDistance);
    hkVector4f center;
    referenceBuffer.m_worldFromMesh.transformPosition(position, center);
    hkVector4f particle = particlePositions[localConstraint.m_particleIndex];

    hkVector4f delta;
    delta.setSub(particle, center);
    hkVector4f axis;
    referenceBuffer.m_worldFromMesh.transformDirection(normal, axis);
    hkVector4f height;
    height.setDot<3>(delta, axis);
    hkVector4f closest;
    closest.setAddMul(center, height, axis);
    hkVector4f radial;
    radial.setSub(particle, closest);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = radial.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkVector4f distance;
    distance.setAll(length);
    hkVector4f radialCorrection;
    radialCorrection.setSub(radius, distance);
    radialCorrection.mul(constraintStiffness);
    radialCorrection.setMin(radialCorrection, hkVector4f::getConstant<HK_QUADREAL_0>());
    particle.addMul(radialCorrection, radial);
    hkVector4f minCorrection;
    minCorrection.setSub(height, minimum);
    minCorrection.setMin(minCorrection, hkVector4f::getConstant<HK_QUADREAL_0>());
    particle.subMul(minCorrection, axis);
    hkVector4f maxCorrection;
    maxCorrection.setSub(maximum, height);
    maxCorrection.setMin(maxCorrection, hkVector4f::getConstant<HK_QUADREAL_0>());
    particle.addMul(maxCorrection, axis);
    particlePositions[localConstraint.m_particleIndex] = particle;
}
}   // namespace ns_executeLocalRangePNCylinder_hclSimdVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f85e70  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclSimdVectorAccessor_hclFloatVectorAccessor_PreserveVelocityFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct NoOffsetCalc;

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

namespace hclConstraintSet
{
    class PreserveVelocityFunctor;
}

struct hclSimdVectorAccessor;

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

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f85e70
template <>
void _executeLocalRangePN<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)indexOffset;

    const hkUint16 refVertex = localConstraint.m_referenceVertex;

    const hkUint8 posStride = referenceBuffer.m_positions.m_stride;
    // Q14: the stride product is named and written again at the load so it stays in the addressing mode.
    const hkUlong posOffset = (hkUlong)posStride * (hkUlong)refVertex;
    const hkVector4f meshPosition = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_positions.m_bufferStart + (hkUlong)posStride * (hkUlong)refVertex);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;

    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(meshPosition, worldPosition);

    const int nrmOffset = int(referenceBuffer.m_normals.m_stride) * int(refVertex);
    hkVector4f meshNormal;
    // Q14: the normal vertex is read with an unaligned load, as its buffer stride allows.
    meshNormal.m_quad = _mm_loadu_ps(reinterpret_cast<const float*>(referenceBuffer.m_normals.m_bufferStart + nrmOffset));

    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    hkSimdFloat32 minNormalDistance;
    // Q14: broadcast on the SIMD register directly; load<1> would spill the particle pointer.
    minNormalDistance.m_real = _mm_set1_ps(localConstraint.m_minNormalDistance);

    const hkVector4f& position = particlePositions[particleIndex];
    hkVector4f velocity;
    velocity.setSub(position, particlePrevPositions[particleIndex]);

    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(meshNormal, worldNormal);

    hkSimdFloat32 penetration;
    penetration.setMin((maxDistance - length) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 alignment = worldNormal.dot3(direction);

    hkSimdFloat32 newLength;
    // Q14: add on the SIMD registers directly; the SDK wrapper changes the temporaries around the dot product.
    newLength.m_real = _mm_add_ps(penetration.m_real, length.m_real);
    const hkSimdFloat32 normalDistance = alignment * newLength;

    const hkSimdFloat32 zeroSimd = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    hkSimdFloat32 maxPush;
    maxPush.setSub(maxNormalDistance, normalDistance);
    maxPush.setMin(maxPush, zeroSimd);
    hkVector4f maxCorrection;
    maxCorrection.setMul(maxPush, worldNormal);
    hkSimdFloat32 minPush;
    minPush.setSub(normalDistance, minNormalDistance);
    minPush.setMin(minPush, zeroSimd);
    hkVector4f minCorrection;
    minCorrection.setMul(minPush, worldNormal);

    direction.mul(penetration);
    direction.add(position);
    direction.sub(minCorrection);
    direction.add(maxCorrection);
    particlePositions[particleIndex] = direction;
    direction.sub(velocity);
    particlePrevPositions[particleIndex] = direction;
}
}   // namespace ns_executeLocalRangePN_hclSimdVectorAccessor_hclFloatVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86280  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform) and
// between two planes along that vertex's normal.

struct NoOffsetCalc;

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation adds nothing: the type is only the tag of the instantiation.
    class EmptyFunctor;
}

// The accessors name how the reference vertices are read: the position as one aligned hkVector4f per
// vertex, the normal as four floats at a byte offset.
struct hclSimdVectorAccessor;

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

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86280
template <>
void _executeLocalRangePN<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)particlePrevPositions;
    (void)indexOffset;

    // Q14: the three distances are broadcast after the two vertex loads, and the particle index and its
    // position are read before the position is transformed; this statement order is what gives each value
    // the game's register (positions pointer in r11, index in rcx, matrix columns 0 and 1 in xmm5 and xmm3).
    const hkUint16 refVertex = localConstraint.m_referenceVertex;
    const hkVector4f meshPosition = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_positions.m_bufferStart + (hkUlong)referenceBuffer.m_positions.m_stride * (hkUlong)refVertex);
    hkVector4f meshNormal;
    meshNormal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_normals.m_bufferStart + (int)(referenceBuffer.m_normals.m_stride * refVertex)));
    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    hkVector4f position = particlePositions[particleIndex];

    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(meshPosition, worldPosition);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(meshNormal, worldNormal);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 penetration;
    penetration.setMin((maxDistance - length) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 alignment = direction.dot3(worldNormal);
    position.addMul(direction, penetration);

    // Distance of the pulled particle along the normal: the direction is a unit vector, so its alignment
    // with the normal is scaled by the distance the particle ends up at.
    // Q14: the last terms are written on the SIMD registers directly; the SDK wrappers add temporaries that
    // move the copy of the direction made for the dot product.
    hkSimdFloat32 newLength;
    newLength.m_real = _mm_add_ps(penetration.m_real, length.m_real);
    const hkSimdFloat32 normalDistance = alignment * newLength;

    // Push the particle back between the two planes: toward the normal when it is below the minimum
    // distance, against it when it is above the maximum.
    const __m128 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>().m_real;
    hkVector4f maxCorrection;
    maxCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_real, normalDistance.m_real), zero),
                                      worldNormal.m_quad);
    hkVector4f minCorrection;
    minCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(normalDistance.m_real, minNormalDistance.m_real), zero),
                                      worldNormal.m_quad);

    position.sub(minCorrection);
    position.add(maxCorrection);
    particlePositions[particleIndex] = position;
}
}   // namespace ns_executeLocalRangePN_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86630  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclFloatVectorAccessor_hclSimdVectorAccessor_PreserveVelocityFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform) and
// between two planes along that vertex's normal.

// The accessors name how the reference vertices are read: the position as four floats at a byte
// offset, the normal as one aligned hkVector4f per vertex.
struct hclSimdVectorAccessor;

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

class hclConstraintSet
{
public:
    // The functor of this instantiation keeps the particle's velocity: the previous position is
    // moved with the particle. The type is only the tag of the instantiation.
    class PreserveVelocityFunctor;
};

// Vertex buffer of the reference mesh: elements of fixed size starting at a byte offset.
struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;      // 0x00
    hkUint32 m_numElements;            // 0x08
    hkUint8 m_stride;                  // 0x0C
    hkUint32 m_flags;                  // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;         // 0x00
    hkUint32 m_numElements;            // 0x08
    hkUint8 m_stride;                  // 0x0C
    hkBool m_use16BitsIndices;         // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;       // 0x10
    hclTriangleBuffer m_triangles;     // 0x28
    hclVectorBuffer m_normals;         // 0x38
    hclVectorBuffer m_tangents;        // 0x50
    hclVectorBuffer m_biTangents;      // 0x68
    hkMatrix4f m_worldFromMesh;        // 0x80
    hkMatrix4f m_meshFromWorld;        // 0xC0
    hkUint32 m_currentShadowIndex;     // 0x100
};

template <class PositionAccessor, class NormalAccessor, class OffsetCalc, class VelocityFunctor>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86630
template <>
void _executeLocalRangePN<hclFloatVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc,
                          hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)indexOffset;

    // Q14: this statement order is what gives each value the game's register and schedule: the
    // reference vertex first, then the three distances in the order of the structure, and the
    // previous position's velocity read before the direction is formed.
    const int referenceVertex = localConstraint.m_referenceVertex;
    const hclVectorBuffer& positions = referenceBuffer.m_positions;
    const hclVectorBuffer& normals = referenceBuffer.m_normals;
    const hkMatrix4f& worldFromMesh = referenceBuffer.m_worldFromMesh;

    // Reference vertex in mesh space: four floats at a byte offset (16 bit vertex index times the stride).
    const hkFloat32* positionSource = hkAddByteOffsetConst(
        reinterpret_cast<const hkFloat32*>(positions.m_bufferStart),
        positions.m_stride * (hkUint16)referenceVertex);
    hkVector4f referencePosition;
    referencePosition.m_quad = _mm_loadu_ps(positionSource);

    hkSimdFloat32 maximumDistance;
    maximumDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkVector4f maxNormalDistance;
    maxNormalDistance.setAll(localConstraint.m_maxNormalDistance);
    hkVector4f minNormalDistance;
    minNormalDistance.setAll(localConstraint.m_minNormalDistance);

    // Reference normal in mesh space: one aligned vector per vertex.
    const hkVector4f referenceNormal = *reinterpret_cast<const hkVector4f*>(
        normals.m_bufferStart + (hkUlong)normals.m_stride * (hkUlong)referenceVertex);

    // Reference vertex in world space.
    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(referencePosition, worldPosition);

    const hkUint16 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f& position = particlePositions[particleIndex];

    // The particle's velocity of this step.
    // Q14: the 1-iteration loop around the velocity is shaped for the bytes: it forms a block
    // boundary before the direction, which keeps the matrix columns where the game has them
    // (column 0 folded into both products, column 1 in a register) and the particle's position,
    // direction and velocity in the game's registers.
    hkVector4f velocity;
    for (int i = 0; i < 1; ++i)
    {
        velocity.setSub(position, particlePrevPositions[particleIndex]);
    }

    // Direction from the reference position to the particle, epsilon so that it is never zero; its
    // approximate length and unit vector (12 bit reciprocal square root, zero when the squared
    // length is not positive).
    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 distance = direction.fastNormalizeWithLength3();

    // Reference normal in world space.
    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(referenceNormal, worldNormal);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    const hkVector4f& zero = hkVector4f::getZero();
    hkSimdFloat32 correction;
    correction.setSub(maximumDistance, distance);
    correction.mul(constraintStiffness);
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    // Alignment of the direction with the normal.
    const hkSimdFloat32 alignment = direction.dot<3>(worldNormal);

    // Distance of the pulled particle along the normal: the direction is a unit vector, so its
    // alignment with the normal is scaled by the distance the particle ends up at.
    // Q14: written on the SIMD registers directly; the SDK wrappers add a temporary that moves the
    // copy of the direction made for the dot product.
    hkVector4f normalDistance;
    normalDistance.m_quad = _mm_add_ps(correction.m_real, distance.m_real);
    normalDistance.mul(alignment);

    // Push the particle back between the two planes: toward the normal when it is below the minimum
    // distance, against it when it is above the maximum.
    // Q14: the last terms are written on the SIMD registers directly (same reason as above).
    hkVector4f aboveMaximum;
    aboveMaximum.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_quad, normalDistance.m_quad), zero.m_quad),
                                      worldNormal.m_quad);
    hkVector4f belowMinimum;
    belowMinimum.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(normalDistance.m_quad, minNormalDistance.m_quad), zero.m_quad),
                                     worldNormal.m_quad);

    // The corrected position, and the previous position moved along so that the velocity is kept.
    direction.mul(correction);
    direction.add(position);
    direction.sub(belowMinimum);
    direction.add(aboveMaximum);
    particlePositions[particleIndex] = direction;
    direction.sub(velocity);
    particlePrevPositions[particleIndex] = direction;
}
}   // namespace ns_executeLocalRangePN_hclFloatVectorAccessor_hclSimdVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86830  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:87
namespace ns_executeLocalRangePNCylinder_hclFloatVectorAccessor_hclSimdVectorAccessor_PreserveVelocityFunctor {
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

// src: PC_PDB_2019 0x141f86830
template<>
void _executeLocalRangePNCylinder<hclFloatVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    unsigned short /*indexOffset*/, const hkSimdFloat32& constraintStiffness)
{
    const hkUint16 referenceVertex = localConstraint.m_referenceVertex;
    hkSimdFloat32 maximumDistance;
    maximumDistance.setFromFloat(localConstraint.m_maximumDistance);

    // Float-accessor position load (32-bit stride offset, unaligned load) and
    // SIMD-accessor normal load (64-bit stride offset, aligned hkVector4f).
    hkVector4f referencePosition;
    referencePosition.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_positions.m_bufferStart + referenceVertex * referenceBuffer.m_positions.m_stride));
    const hkVector4f referenceNormal = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_normals.m_bufferStart + static_cast<hkUlong>(referenceVertex) * referenceBuffer.m_normals.m_stride);

    // Q14: load<1> after the reference vertex fetches keeps referencePosition in xmm1
    // and m_worldFromMesh col1 in xmm2 while preserving the rbx/r10/r11 GPR layout.
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);

    hkVector4f center;
    referenceBuffer.m_worldFromMesh.transformPosition(referencePosition, center);

    // Q14: particleIndex is read after the reference vertex transform so the index stays in
    // rcx with particlePositions saved in rbx.
    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f position = particlePositions[particleIndex];
    hkVector4f velocity;
    velocity.setSub(position, particlePositionsPrev[particleIndex]);

    hkVector4f axis;
    referenceBuffer.m_worldFromMesh.transformDirection(referenceNormal, axis);

    hkVector4f displacement;
    displacement.setSub(position, center);
    const hkSimdFloat32 axialDistance = displacement.dot<3>(axis);

    // Q14: direct _mm_add_ps/_mm_mul_ps puts axialDistance first in the multiply so the
    // copy into xmm0 takes axialDistance (xmm4) rather than axis (xmm8).
    hkVector4f projection;
    projection.m_quad = _mm_add_ps(_mm_mul_ps(axialDistance.m_real, axis.m_quad), center.m_quad);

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
}   // namespace ns_executeLocalRangePNCylinder_hclFloatVectorAccessor_hclSimdVectorAccessor_PreserveVelocityFunctor

// @f4 0x141f86a20  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct NoOffsetCalc;

// src: Related local range constraint specialization and field usage.
class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

namespace hclConstraintSet
{
    class EmptyFunctor;
}

struct hclSimdVectorAccessor;

// src: Related local range constraint specialization and buffer field usage.
struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86a20
template <>
void _executeLocalRangePN<hclFloatVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)particlePrevPositions;
    (void)indexOffset;

    const hkUint16 referenceVertex = localConstraint.m_referenceVertex;
    const hkUint8* normalBase = referenceBuffer.m_normals.m_bufferStart;
    const size_t normalOffset = referenceBuffer.m_normals.m_stride * static_cast<size_t>(referenceVertex);

    const hkUint32 positionOffset = static_cast<hkUint32>(referenceVertex) * referenceBuffer.m_positions.m_stride;
    const hkFloat32* meshPosition = reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_positions.m_bufferStart + static_cast<hkInt32>(positionOffset));
    hkVector4f n;
    n.m_quad = _mm_loadu_ps(meshPosition);

    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    hkVector4f m;
    m.m_quad = *reinterpret_cast<const hkQuadFloat32*>(normalBase + normalOffset);

    hkVector4f transformedPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(n, transformedPosition);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    // Q14: Copy the reference position after obtaining the particle index.
    const hkVector4f refPos = transformedPosition;

    hkVector4f delta;
    delta.setSub(particlePositions[particleIndex], refPos);
    delta.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = delta.fastNormalizeWithLength3();

    hkVector4f transformedNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(m, transformedNormal);

    hkSimdFloat32 distanceError;
    distanceError.setMin((maxDistance - length) * constraintStiffness,
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    const hkSimdFloat32 dotLength = delta.dot3(transformedNormal);

    delta.setAddMul(particlePositions[particleIndex], delta, distanceError);

    // Q14: Compute the normal limits from the packed distance values directly.
    hkSimdFloat32 newLength;
    newLength.m_real = _mm_add_ps(distanceError.m_real, length.m_real);
    const hkSimdFloat32 dotTerm = dotLength * newLength;

    const __m128 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>().m_real;
    hkVector4f maxCorr;
    maxCorr.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_real, dotTerm.m_real), zero),
                                transformedNormal.m_quad);
    hkVector4f minCorr;
    minCorr.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(dotTerm.m_real, minNormalDistance.m_real), zero),
                                transformedNormal.m_quad);

    delta.sub(minCorr);
    delta.add(maxCorr);
    particlePositions[particleIndex] = delta;
}
}   // namespace ns_executeLocalRangePN_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86c00  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:87
namespace ns_executeLocalRangePNCylinder_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor {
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
    __forceinline hclFloatVectorAccessor(const hclBufferRange& r, int i) : m_data((const hkUint8*)r.m_bufferStart + r.m_stride * i) {}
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
    __forceinline void get(hkVector4f& v) const
    {
        v.m_quad = m_data->m_quad;
    }
};

template <typename PositionAccessor, typename NormalAccessor, typename OffsetCalc, typename ConstraintFunctor>
void _executeLocalRangePNCylinder(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86c00
template <>
void _executeLocalRangePNCylinder<hclFloatVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const hkUint16 referenceVertex = localConstraint.m_referenceVertex;
    const hkMatrix3f& rotation = referenceBuffer.m_worldFromMesh.getRotation();

    hclFloatVectorAccessor positionAccessor(referenceBuffer.m_positions, referenceVertex);
    hclSimdVectorAccessor normalAccessor(referenceBuffer.m_normals, referenceVertex);

    hkSimdFloat32 minNormalDistance; minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkVector4f localPosition = positionAccessor.get();
    hkSimdFloat32 maximumDistance; maximumDistance.load<1>(&localConstraint.m_maximumDistance);
    hkVector4f localNormal; normalAccessor.get(localNormal);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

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
    hkVector4f particle = particlePositions[particleIndex];
    hkVector4f referenceNormal; referenceNormal._setRotatedDir(rotation, localNormal);

    hkVector4f delta; delta.setSub(particle, referencePosition);
    const hkSimdFloat32 normalDistance = delta.dot<3>(referenceNormal);

    // Q14: the original multiplies the broadcast distance into the normal and adds the position in one step
    hkVector4f projected; projected.m_quad = _mm_add_ps(_mm_mul_ps(normalDistance.m_real, referenceNormal.m_quad), referencePosition.m_quad);
    hkVector4f radial; radial.setSub(particle, projected);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 radialLengthSquared = radial.lengthSquared3();
    const hkSimdFloat32 radialInvLength = radialLengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(radialInvLength);
    const hkSimdFloat32 radialDistance = radialLengthSquared * radialInvLength;

    hkSimdFloat32 radialError; radialError.setMin((maximumDistance - radialDistance) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 minError; minError.setMin(normalDistance - minNormalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 maxError; maxError.setMin(maxNormalDistance - normalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f result; result.setAddMul(particle, radial, radialError);
    result.subMul(referenceNormal, minError);
    result.addMul(referenceNormal, maxError);
    particlePositions[particleIndex] = result;
}
}   // namespace ns_executeLocalRangePNCylinder_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor

// @f4 0x141f86dd0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclFloatVectorAccessor_PreserveVelocityFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hclTriangleBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};


class hclConstraintSet
{
public:
    class PreserveVelocityFunctor;
};

template <class PositionAccessor, class NormalAccessor, class OffsetCalc, class Functor>
void _executeLocalRangePN(hkVector4f*, hkVector4f*,
    const hclLocalRangeConstraintSet::LocalConstraint&, const hclBuffer&, hkUint16,
    const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f86dd0
template <>
void _executeLocalRangePN<hclFloatVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc,
    hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)indexOffset;
    const int referenceVertex = localConstraint.m_referenceVertex;
    const hclVectorBuffer& positions = referenceBuffer.m_positions;
    const hclVectorBuffer& normals = referenceBuffer.m_normals;
    const hkMatrix4f& worldFromMesh = referenceBuffer.m_worldFromMesh;
    const hkFloat32* positionSource = hkAddByteOffsetConst(
        static_cast<const hkFloat32*>(positions.m_bufferStart), positions.m_stride * referenceVertex);
    const hkFloat32* normalSource = hkAddByteOffsetConst(
        static_cast<const hkFloat32*>(normals.m_bufferStart), normals.m_stride * referenceVertex);

    hkVector4f referencePosition;
    referencePosition.m_quad = _mm_loadu_ps(positionSource);
    hkSimdFloat32 maximumDistance;
    maximumDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkVector4f minNormalDistance;
    minNormalDistance.setAll(localConstraint.m_minNormalDistance);
    hkVector4f maxNormalDistance;
    maxNormalDistance.setAll(localConstraint.m_maxNormalDistance);
    hkVector4f referenceNormal;
    referenceNormal.m_quad = _mm_loadu_ps(normalSource);

    hkVector4f worldPosition;
    worldFromMesh.transformPosition(referencePosition, worldPosition);

    const hkUint16 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f& position = particlePositions[particleIndex];

    // Q14: 1-iteration loop around velocity capture forms a pre-RA block boundary before direction
    // so col0 folds into the xmm6 hole and pos/dir/vel color into xmm9/xmm10/xmm11.
    hkVector4f velocity;
    for (int i = 0; i < 1; ++i)
    {
        velocity.setSub(position, particlePrevPositions[particleIndex]);
    }

    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 distance = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    worldFromMesh.transformDirection(referenceNormal, worldNormal);

    const hkVector4f& zero = hkVector4f::getZero();
    hkSimdFloat32 correction;
    correction.setSub(maximumDistance, distance);
    correction.mul(constraintStiffness);
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    const hkSimdFloat32 alignment = worldNormal.dot<3>(direction);
    // Q14: direct _mm_add_ps preserves movaps xmm0, xmm13; addps xmm0, xmm4 without a convert temporary.
    hkVector4f normalDistance;
    normalDistance.m_quad = _mm_add_ps(correction.m_real, distance.m_real);
    normalDistance.mul(alignment);

    hkVector4f aboveMaximum;
    aboveMaximum.setSub(maxNormalDistance, normalDistance);
    aboveMaximum.setMin(aboveMaximum, zero);
    aboveMaximum.mul(worldNormal);

    hkVector4f belowMinimum;
    belowMinimum.setSub(normalDistance, minNormalDistance);
    belowMinimum.setMin(belowMinimum, zero);
    belowMinimum.mul(worldNormal);

    direction.mul(correction);
    direction.add(position);
    direction.sub(belowMinimum);
    direction.add(aboveMaximum);
    particlePositions[particleIndex] = direction;
    direction.sub(velocity);
    particlePrevPositions[particleIndex] = direction;
}
}   // namespace ns_executeLocalRangePN_hclFloatVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86fd0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:87
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePNCylinder_hclFloatVectorAccessor_PreserveVelocityFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern hkVector4f g_vectorfConstants_2_m128_f32_0;
extern hkVector4f g_vectorfConstants_35_m128_f32_0;

struct LocalLC {
    uint16_t index;
    uint16_t stride;
    float o0;
    float o1;
    float o2;
};

struct LocalRB {
    uint8_t pad0[0x10];
    const uint8_t* t1;
    uint8_t pad18[4];
    uint8_t i1;
    uint8_t pad1d[0x1b];
    const uint8_t* t2;
    uint8_t pad40[4];
    uint8_t i2;
    uint8_t pad45[0x3b];
    hkMatrix4f mat;
};

// src: PC_PDB_2019 0x141f86fd0
void executeLocalRangePNCylinder_hclFloatVectorAccessor_PreserveVelocityFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const LocalLC* localConstraint,
                   const LocalRB* referenceBuffer, uint32_t indexOffset, const hkVector4f* constraintStiffness)
{
    int stride = localConstraint->stride;
    const float* s1 = (const float*)(referenceBuffer->t1 + (int)referenceBuffer->i1 * stride);
    const float* s2 = (const float*)(referenceBuffer->t2 + (int)referenceBuffer->i2 * stride);

    hkVector4f n;
    n.m_quad = _mm_loadu_ps(s1);
    hkVector4f o0;
    o0.setAll(localConstraint->o0);
    hkVector4f o1;
    o1.setAll(localConstraint->o1);
    hkVector4f o2;
    o2.setAll(localConstraint->o2);
    hkVector4f m;
    m.m_quad = _mm_loadu_ps(s2);


    hkVector4f xn;
    xn.setAddMul(referenceBuffer->mat.getColumn<3>(), referenceBuffer->mat.getColumn<0>(), n.getComponent<0>());
    const hkMatrix4f* matPtr = &referenceBuffer->mat;
    xn.addMul(matPtr->getColumn<1>(), n.getComponent<1>());
    xn.addMul(referenceBuffer->mat.getColumn<2>(), n.getComponent<2>());

    unsigned idx = localConstraint->index;
    hkVector4f pos;
    pos = particlePositions[idx];
    hkVector4f vel;
    vel.setSub(pos, particlePositionsPrev[idx]);

    hkVector4f xm;
    xm.setMul(matPtr->getColumn<1>(), m.getComponent<1>());
    xm.addMul(referenceBuffer->mat.getColumn<0>(), m.getComponent<0>());
    xm.addMul(referenceBuffer->mat.getColumn<2>(), m.getComponent<2>());

    hkVector4f dir;
    dir.setSub(pos, xn);
    hkSimdFloat32 dot;
    dot = dir.dot<3>(xm);

    hkVector4f projected;
    projected.m_quad = _mm_add_ps(xn.m_quad, _mm_mul_ps(xm.m_quad, dot.m_real));
    hkVector4f delta;
    delta.setSub(pos, projected);
    delta.add(g_vectorfConstants_35_m128_f32_0);
    hkSimdFloat32 len;
    len = delta.fastNormalizeWithLength3();

    hkVector4f a1;
    a1.setSub(o1, dot);
    a1.setMin(a1, g_vectorfConstants_2_m128_f32_0);
    a1.mul(xm);

    hkVector4f a2;
    a2.setAll(dot);
    a2.setSub(a2, o2);
    a2.setMin(a2, g_vectorfConstants_2_m128_f32_0);
    a2.mul(xm);

    hkVector4f result;
    result.setSub(o0, len);
    result.mul(*constraintStiffness);
    result.setMin(result, g_vectorfConstants_2_m128_f32_0);
    result.mul(delta);
    result.add(pos);
    result.sub(a2);
    result.add(a1);
    particlePositions[idx] = result;
    result.sub(vel);
    particlePositionsPrev[idx] = result;
}
}   // namespace ns_executeLocalRangePNCylinder_hclFloatVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f871c0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclFloatVectorAccessor_EmptyFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

namespace hclConstraintSet
{
    class EmptyFunctor;
}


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

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f871c0
template <>
void _executeLocalRangePN<hclFloatVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)particlePrevPositions;
    (void)indexOffset;

    const int refVertex = localConstraint.m_referenceVertex;
    const hkFloat32* meshPosition = reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_positions.m_bufferStart + (int)(referenceBuffer.m_positions.m_stride * refVertex));
    const hkFloat32* meshNormal = reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_normals.m_bufferStart + (int)(referenceBuffer.m_normals.m_stride * refVertex));

    hkVector4f n;
    n.m_quad = _mm_loadu_ps(meshPosition);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkVector4f m;
    m.m_quad = _mm_loadu_ps(meshNormal);

    hkVector4f transformedPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(n, transformedPosition);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    // Q14: Copying transformedPosition after reading particleIndex places the folded
    // particlePositions[particleIndex] CSE web in xmm9 and delta in xmm10, matching the original.
    const hkVector4f refPos = transformedPosition;

    hkVector4f delta;
    delta.setSub(particlePositions[particleIndex], refPos);
    delta.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = delta.fastNormalizeWithLength3();

    hkVector4f transformedNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(m, transformedNormal);

    hkSimdFloat32 distanceError;
    distanceError.setMin((maxDistance - length) * constraintStiffness,
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    const hkSimdFloat32 dotLength = delta.dot3(transformedNormal);

    delta.setAddMul(particlePositions[particleIndex], delta, distanceError);

    // Q14: Direct SSE intrinsics avoid hkSimdFloat32::convert temporaries, keeping newLength
    // in xmm0 (movaps xmm0, xmm12; addps xmm0, xmm4) and the early dot3 copy (movaps xmm1, xmm10).
    hkSimdFloat32 newLength;
    newLength.m_real = _mm_add_ps(distanceError.m_real, length.m_real);
    const hkSimdFloat32 dotTerm = dotLength * newLength;

    const __m128 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>().m_real;
    hkVector4f maxCorr;
    maxCorr.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_real, dotTerm.m_real), zero),
                                transformedNormal.m_quad);
    hkVector4f minCorr;
    minCorr.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(dotTerm.m_real, minNormalDistance.m_real), zero),
                                transformedNormal.m_quad);

    delta.sub(minCorr);
    delta.add(maxCorr);
    particlePositions[particleIndex] = delta;
}
}   // namespace ns_executeLocalRangePN_hclFloatVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f873a0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:87
namespace ns_executeLocalRangePNCylinder_hclFloatVectorAccessor_EmptyFunctor {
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
    __forceinline hclFloatVectorAccessor(const hclBufferRange& r, int i) : m_data((const hkUint8*)r.m_bufferStart + r.m_stride * i) {}
    __forceinline void get(hkVector4f& v) const
    {
        v.m_quad = _mm_loadu_ps((const float*)m_data);
    }
};

template <typename PositionAccessor, typename NormalAccessor, typename OffsetCalc, typename ConstraintFunctor>
void _executeLocalRangePNCylinder(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f873a0
template <>
void _executeLocalRangePNCylinder<hclFloatVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int referenceVertex = localConstraint.m_referenceVertex;
    const hkMatrix3f& rotation = referenceBuffer.m_worldFromMesh.getRotation();

    hclFloatVectorAccessor positionAccessor(referenceBuffer.m_positions, referenceVertex);
    hclFloatVectorAccessor normalAccessor(referenceBuffer.m_normals, referenceVertex);

    hkVector4f localPosition; positionAccessor.get(localPosition);

    hkSimdFloat32 maximumDistance; maximumDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    hkVector4f localNormal; normalAccessor.get(localNormal);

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
}   // namespace ns_executeLocalRangePNCylinder_hclFloatVectorAccessor_EmptyFunctor

// @f4 0x141f87730  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:146
namespace ns_executeLocalRangeP_hclFloatVectorAccessor_PreserveVelocityFunctor {
// The two constants of the local range constraint: HK_QUADREAL_EPS (added to the direction before it is
// normalised) and HK_QUADREAL_0 (the correction is never a push).
extern "C" const hkQuadReal g_vectorfConstants_35_m128_f32_0;
extern "C" const hkQuadReal g_vectorfConstants_2_m128_f32_0;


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

namespace hclConstraintSet
{
    // The functor of this instantiation keeps the particle's velocity when the constraint moves it:
    // velocity = position - prevPosition before the correction, prevPosition = position - velocity after it.
    // The bytes show that work written out in the body of _executeLocalRangeP, so the type is only the tag.
    struct PreserveVelocityFunctor {};
}


// A cloth buffer: reference vertices at m_data, m_stride bytes apart, in mesh space; m_transform places them in world space.
struct hclBuffer
{
    void* m_owner;
    void* m_buffer;
    const hkUint8* m_data;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkVector4f m_reserved[6];
    hkMatrix4f m_transform;

    // Q14: the reference vertex is read through an inlined member taking the vertex pointer; the pointer itself
    // is formed by the caller (see _executeLocalRangeP), which is what fixes the register of the loaded vertex.
    __forceinline void getPosition(const hkFloat32* referenceVertex, hkVector4f& referencePosition) const
    {
        hkVector4f vertex; vertex.load<4, HK_IO_NATIVE_ALIGNED>(referenceVertex);
        m_transform.transformPosition(vertex, referencePosition);
    }
};

// Q14: the particle's position and its velocity are fetched by two plain inline helpers that the compiler
// inlines late (argument 1 is the particle index, the buffers follow); this is what puts the index in rcx
// and the positions pointer in r11, as in the game's code. They are declared before their use.
inline void fetchLocalRange(hkUint32 particleIndex, hkVector4f* particlePositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                            const hclBuffer& referenceBuffer, hkVector4f* particlePrevPositions, hkVector4f& position)
{
    position = particlePositions[particleIndex];
}

inline void fetchVelocity(int particleIndex, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkVector4f* particlePositions, const hkVector4f& position, hkVector4f& velocity)
{
    velocity.setSub(position, particlePrevPositions[particleIndex]);
}

template <typename taBufferAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangeP(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                         const hclBuffer& referenceBuffer, const taOffsetCalc& indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f87730
template <>
void _executeLocalRangeP<hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, const NoOffsetCalc& indexOffset, const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkUint16 referenceIndex = localConstraint.m_referenceVertex;
    const hkFloat32* referenceVertex = reinterpret_cast<const hkFloat32*>(referenceBuffer.m_data + referenceIndex * referenceBuffer.m_stride);
    const hkUlong particleIndex = localConstraint.m_particleIndex;
    hkVector4f position; hkVector4f velocity;
    fetchLocalRange(localConstraint.m_particleIndex, particlePositions, localConstraint, referenceBuffer, particlePrevPositions, position);
    fetchVelocity(localConstraint.m_particleIndex, particlePrevPositions, localConstraint, referenceBuffer, particlePositions, position, velocity);
    hkVector4f referencePosition; referenceBuffer.getPosition(referenceVertex, referencePosition);
    hkVector4f direction; direction.setSub(position, referencePosition);
    direction.add(hkVector4f::getConstant(HK_QUADREAL_EPS));
    const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
    const hkSimdFloat32 invLength = lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    direction.mul(invLength);
    const hkSimdFloat32 length = invLength * lengthSquared;
    hkSimdFloat32 correction = maxDistance - length;
    correction = correction * constraintStiffness;
    correction.m_real = _mm_min_ps(correction.m_real, g_vectorfConstants_2_m128_f32_0);
    position.addMul(correction, direction);
    particlePositions[particleIndex] = position;
    particlePrevPositions[particleIndex].setSub(position, velocity);
}
}   // namespace ns_executeLocalRangeP_hclFloatVectorAccessor_PreserveVelocityFunctor

// @f4 0x141f87820  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.cxx:146
namespace ns_executeLocalRangeP_hclFloatVectorAccessor_EmptyFunctor {
// src: PC_PDB_2019

class hclConstraintSet
{
public:
    class EmptyFunctor;
};

// src: PC_PDB_2019 for the type, reasoned names for its members.
class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        uint16_t m_particleIndex;
        uint16_t m_referenceVertexIndex;
        float m_maxDistance;
    };
};

// src: RTTI for the type, inferred layout and reasoned names for accessed members.
class hclBuffer : public hkReferencedObject
{
public:
    const char* m_positionData;
    uint32_t m_unknown18;
    uint8_t m_positionStride;
    uint64_t m_unknown20;
    uint64_t m_unknown28;
    uint64_t m_unknown30;
    uint64_t m_unknown38;
    uint64_t m_unknown40;
    uint64_t m_unknown48;
    uint64_t m_unknown50;
    uint64_t m_unknown58;
    uint64_t m_unknown60;
    uint64_t m_unknown68;
    uint64_t m_unknown70;
    uint64_t m_unknown78;
    hkMatrix4f m_transform;
};

template <class VectorAccessor, class IndexOffset, class VelocityFunctor>
void _executeLocalRangeP(hkVector4f*, hkVector4f*,
                         const hclLocalRangeConstraintSet::LocalConstraint&,
                         const hclBuffer&, const IndexOffset&, const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f87820
template <>
void _executeLocalRangeP<hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* /*particlePrevPositions*/,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, const NoOffsetCalc& /*indexOffset*/,
    const hkSimdFloat32& constraintStiffness)
{
    const int referenceByteOffset = localConstraint.m_referenceVertexIndex * referenceBuffer.m_positionStride;
    const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(localConstraint.m_maxDistance);
    hkVector4f referencePosition;
    referencePosition.load<4, HK_IO_NATIVE_ALIGNED>(
        reinterpret_cast<const float*>(referenceBuffer.m_positionData + referenceByteOffset));
    referenceBuffer.m_transform.transformPosition(referencePosition, referencePosition);

    const int particleIndex = localConstraint.m_particleIndex;
    hkVector4f separation;
    separation.setSub(particlePositions[particleIndex], referencePosition);
    separation.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 distance = separation.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkSimdFloat32 correction = (maxDistance - distance) * constraintStiffness;
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    particlePositions[particleIndex].addMul(separation, correction);
}
}   // namespace ns_executeLocalRangeP_hclFloatVectorAccessor_EmptyFunctor

// @f4 0x141f878f0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:78
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_P_hclFloatVectorAccessor_EmptyFunctor {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

enum hclConstraintSetType
{
    HCL_CONSTRAINT_SET_TYPE_INVALID = 0
};


class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    enum ShapeType
    {
        SHAPE_STADIUM = 0
    };

    struct LocalConstraint
    {
        unsigned short m_particleIndex;
        unsigned short m_referenceVertex;
        float m_maximumDistance;
        float m_maxNormalDistance;
        float m_minNormalDistance;
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    float m_stiffness;
    hkEnum<ShapeType, unsigned int> m_shapeType;
    hkBool m_applyNormalComponent;
};

extern const __m128 g_vectorfConstants_35_m128_f32_0;
extern const __m128 g_vectorfConstants_2_m128_f32_0;
// Variadic only to stop MSVC inlining it under /Ob2 (it is bound to the game's function at 0x141f87820).
static void executeLocalRangeP_hclFloatVectorAccessor_EmptyFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness, ...)
{
    const int refVertex = localConstraint.m_referenceVertex;
    const int pi = localConstraint.m_particleIndex;
    __m128 md = _mm_set1_ps(localConstraint.m_maximumDistance);
    __m128 r = _mm_loadu_ps((const float*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(r, r, 0), referenceBuffer.m_worldFromMesh.getColumn<0>().m_quad);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), referenceBuffer.m_worldFromMesh.getColumn<1>().m_quad);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(r, r, 0xaa), referenceBuffer.m_worldFromMesh.getColumn<2>().m_quad);
    x = _mm_add_ps(x, referenceBuffer.m_worldFromMesh.getColumn<3>().m_quad);
    x = _mm_add_ps(_mm_add_ps(x, y), z);
    __m128 d = _mm_add_ps(_mm_sub_ps(particlePositions[pi].m_quad, x), g_vectorfConstants_35_m128_f32_0);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 l = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0)), _mm_shuffle_ps(sq, sq, 0xaa));
    __m128 mask = _mm_cmple_ps(l, _mm_setzero_ps());
    __m128 inv = _mm_andnot_ps(mask, _mm_rsqrt_ps(l));
    d = _mm_mul_ps(d, inv);
    __m128 e = _mm_sub_ps(md, _mm_mul_ps(inv, l));
    e = _mm_min_ps(_mm_mul_ps(e, constraintStiffness.m_real), g_vectorfConstants_2_m128_f32_0);
    particlePositions[pi].m_quad = _mm_add_ps(_mm_mul_ps(e, d), particlePositions[pi].m_quad);
}

// src: PC_PDB_2019 0x141f878f0
void hclLocalRangeConstraintSet_applyCpu_P_hclFloatVectorAccessor_EmptyFunctor(
    const hclLocalRangeConstraintSet* self,
    hkVector4f* particlePositions,
    hkVector4f* particlePositionsPrev,
    const hclBuffer& referenceBuffer,
    const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 lrStiffness;
    lrStiffness.m_real = _mm_set1_ps(_mm_cvtss_f32(constraintStiffness.m_real) * self->m_stiffness);

    unsigned short oc = 0;
    for (int i = 0; i < self->m_localConstraints.getSize(); ++i)
    {
        const hclLocalRangeConstraintSet::LocalConstraint& lc = self->m_localConstraints[i];
        executeLocalRangeP_hclFloatVectorAccessor_EmptyFunctor(
            particlePositions,
            particlePositionsPrev,
            lc,
            referenceBuffer,
            oc,
            lrStiffness);
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_P_hclFloatVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87980  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:78
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_P_hclFloatVectorAccessor_PreserveVelocityFunctor {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif



struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};



class hclConstraintSet : public hkReferencedObject
{
public:
    class PreserveVelocityFunctor
    {
    };

    hkStringPtr m_name;
    hkEnum<int, unsigned int> m_type;
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        unsigned short m_particleIndex;
        unsigned short m_referenceVertex;
        float m_maximumDistance;
        float m_maxNormalDistance;
        float m_minNormalDistance;
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    float m_stiffness;

    template<class Accessor, class Functor>
    void _applyCpu_P(hkVector4f*, hkVector4f*, const hclBuffer&, const hkSimdFloat32&) const;
};

extern const __m128 g_vectorfConstants_35_m128_f32_0;
extern const __m128 g_vectorfConstants_2_m128_f32_0;
// Variadic only to stop MSVC inlining it under /Ob2 (it is bound to the game's function at 0x141f87730).
static void executeLocalRangeP_hclFloatVectorAccessor_PreserveVelocityFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness, ...)
{
    const int refVertex = localConstraint.m_referenceVertex;
    const int pi = localConstraint.m_particleIndex;
    __m128 md = _mm_set1_ps(localConstraint.m_maximumDistance);
    __m128 r = _mm_loadu_ps((const float*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    __m128 pos = particlePositions[pi].m_quad;
    __m128 vel = _mm_sub_ps(pos, particlePositionsPrev[pi].m_quad);
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(r, r, 0), referenceBuffer.m_worldFromMesh.getColumn<0>().m_quad);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), referenceBuffer.m_worldFromMesh.getColumn<1>().m_quad);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(r, r, 0xaa), referenceBuffer.m_worldFromMesh.getColumn<2>().m_quad);
    x = _mm_add_ps(x, referenceBuffer.m_worldFromMesh.getColumn<3>().m_quad);
    x = _mm_add_ps(_mm_add_ps(x, y), z);
    __m128 d = _mm_add_ps(_mm_sub_ps(pos, x), g_vectorfConstants_35_m128_f32_0);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 l = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0)), _mm_shuffle_ps(sq, sq, 0xaa));
    __m128 mask = _mm_cmple_ps(l, _mm_setzero_ps());
    __m128 inv = _mm_andnot_ps(mask, _mm_rsqrt_ps(l));
    d = _mm_mul_ps(d, inv);
    __m128 e = _mm_sub_ps(md, _mm_mul_ps(inv, l));
    e = _mm_min_ps(_mm_mul_ps(e, constraintStiffness.m_real), g_vectorfConstants_2_m128_f32_0);
    __m128 np = _mm_add_ps(pos, _mm_mul_ps(e, d));
    particlePositions[pi].m_quad = np;
    particlePositionsPrev[pi].m_quad = _mm_sub_ps(np, vel);
}

// src: PC_PDB_2019 0x141f87980
template<>
void hclLocalRangeConstraintSet::_applyCpu_P<hclFloatVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness;
    { __m128 t = _mm_mul_ss(constraintStiffness.m_real, _mm_load_ss(&m_stiffness)); lrStiffness.m_real = _mm_shuffle_ps(t, t, 0); }

    unsigned short oc = 0;
    for (int i = 0; i < m_localConstraints.getSize(); ++i)
    {
        const hclLocalRangeConstraintSet::LocalConstraint& lc = m_localConstraints[i];
        executeLocalRangeP_hclFloatVectorAccessor_PreserveVelocityFunctor(particlePositions, particlePositionsPrev, lc, referenceBuffer, oc, lrStiffness);
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_P_hclFloatVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87a20  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:78
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_P_hclSimdVectorAccessor_EmptyFunctor {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

enum hclConstraintSetType
{
    HCL_CONSTRAINT_SET_TYPE_INVALID = 0
};

class hclConstraintSet : public hkReferencedObject
{
public:
    class EmptyFunctor
    {
    };

    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, unsigned int> m_type;
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    enum ShapeType
    {
        SHAPE_STADIUM = 0
    };

    struct LocalConstraint
    {
        unsigned short m_particleIndex;
        unsigned short m_referenceVertex;
        float m_maximumDistance;
        float m_maxNormalDistance;
        float m_minNormalDistance;
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    float m_stiffness;
    hkEnum<ShapeType, unsigned int> m_shapeType;
    hkBool m_applyNormalComponent;
};

extern const __m128 g_vectorfConstants_35_m128_f32_0;
extern const __m128 g_vectorfConstants_2_m128_f32_0;
// Variadic only to stop MSVC inlining it under /Ob2 (it is bound to the game's function at 0x141f87820).
static void executeLocalRangeP_hclSimdVectorAccessor_EmptyFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness, ...)
{
    const int refVertex = localConstraint.m_referenceVertex;
    const int pi = localConstraint.m_particleIndex;
    __m128 md = _mm_set1_ps(localConstraint.m_maximumDistance);
    __m128 r = _mm_loadu_ps((const float*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(r, r, 0), referenceBuffer.m_worldFromMesh.getColumn<0>().m_quad);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), referenceBuffer.m_worldFromMesh.getColumn<1>().m_quad);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(r, r, 0xaa), referenceBuffer.m_worldFromMesh.getColumn<2>().m_quad);
    x = _mm_add_ps(x, referenceBuffer.m_worldFromMesh.getColumn<3>().m_quad);
    x = _mm_add_ps(_mm_add_ps(x, y), z);
    __m128 d = _mm_add_ps(_mm_sub_ps(particlePositions[pi].m_quad, x), g_vectorfConstants_35_m128_f32_0);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 l = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0)), _mm_shuffle_ps(sq, sq, 0xaa));
    __m128 mask = _mm_cmple_ps(l, _mm_setzero_ps());
    __m128 inv = _mm_andnot_ps(mask, _mm_rsqrt_ps(l));
    d = _mm_mul_ps(d, inv);
    __m128 e = _mm_sub_ps(md, _mm_mul_ps(inv, l));
    e = _mm_min_ps(_mm_mul_ps(e, constraintStiffness.m_real), g_vectorfConstants_2_m128_f32_0);
    particlePositions[pi].m_quad = _mm_add_ps(_mm_mul_ps(e, d), particlePositions[pi].m_quad);
}

// src: PC_PDB_2019 0x141f878f0
void hclLocalRangeConstraintSet_applyCpu_P_hclSimdVectorAccessor_EmptyFunctor(
    const hclLocalRangeConstraintSet* self,
    hkVector4f* particlePositions,
    hkVector4f* particlePositionsPrev,
    const hclBuffer& referenceBuffer,
    const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 lrStiffness;
    lrStiffness.m_real = _mm_set1_ps(_mm_cvtss_f32(constraintStiffness.m_real) * self->m_stiffness);

    unsigned short oc = 0;
    for (int i = 0; i < self->m_localConstraints.getSize(); ++i)
    {
        const hclLocalRangeConstraintSet::LocalConstraint& lc = self->m_localConstraints[i];
        executeLocalRangeP_hclSimdVectorAccessor_EmptyFunctor(
            particlePositions,
            particlePositionsPrev,
            lc,
            referenceBuffer,
            oc,
            lrStiffness);
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_P_hclSimdVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87ab0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:78
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_P_hclSimdVectorAccessor_PreserveVelocityFunctor {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif



struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};



class hclConstraintSet : public hkReferencedObject
{
public:
    class PreserveVelocityFunctor
    {
    };

    hkStringPtr m_name;
    hkEnum<int, unsigned int> m_type;
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        unsigned short m_particleIndex;
        unsigned short m_referenceVertex;
        float m_maximumDistance;
        float m_maxNormalDistance;
        float m_minNormalDistance;
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    float m_stiffness;

    template<class Accessor, class Functor>
    void _applyCpu_P(hkVector4f*, hkVector4f*, const hclBuffer&, const hkSimdFloat32&) const;
};

extern const __m128 g_vectorfConstants_35_m128_f32_0;
extern const __m128 g_vectorfConstants_2_m128_f32_0;
// Variadic only to stop MSVC inlining it under /Ob2 (it is bound to the game's function at 0x141f87730).
static void executeLocalRangeP_hclSimdVectorAccessor_PreserveVelocityFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness, ...)
{
    const int refVertex = localConstraint.m_referenceVertex;
    const int pi = localConstraint.m_particleIndex;
    __m128 md = _mm_set1_ps(localConstraint.m_maximumDistance);
    __m128 r = _mm_loadu_ps((const float*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    __m128 pos = particlePositions[pi].m_quad;
    __m128 vel = _mm_sub_ps(pos, particlePositionsPrev[pi].m_quad);
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(r, r, 0), referenceBuffer.m_worldFromMesh.getColumn<0>().m_quad);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), referenceBuffer.m_worldFromMesh.getColumn<1>().m_quad);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(r, r, 0xaa), referenceBuffer.m_worldFromMesh.getColumn<2>().m_quad);
    x = _mm_add_ps(x, referenceBuffer.m_worldFromMesh.getColumn<3>().m_quad);
    x = _mm_add_ps(_mm_add_ps(x, y), z);
    __m128 d = _mm_add_ps(_mm_sub_ps(pos, x), g_vectorfConstants_35_m128_f32_0);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 l = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0)), _mm_shuffle_ps(sq, sq, 0xaa));
    __m128 mask = _mm_cmple_ps(l, _mm_setzero_ps());
    __m128 inv = _mm_andnot_ps(mask, _mm_rsqrt_ps(l));
    d = _mm_mul_ps(d, inv);
    __m128 e = _mm_sub_ps(md, _mm_mul_ps(inv, l));
    e = _mm_min_ps(_mm_mul_ps(e, constraintStiffness.m_real), g_vectorfConstants_2_m128_f32_0);
    __m128 np = _mm_add_ps(pos, _mm_mul_ps(e, d));
    particlePositions[pi].m_quad = np;
    particlePositionsPrev[pi].m_quad = _mm_sub_ps(np, vel);
}

// src: PC_PDB_2019 0x141f87ab0
template<>
void hclLocalRangeConstraintSet::_applyCpu_P<hclSimdVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness;
    { __m128 t = _mm_mul_ss(constraintStiffness.m_real, _mm_load_ss(&m_stiffness)); lrStiffness.m_real = _mm_shuffle_ps(t, t, 0); }

    unsigned short oc = 0;
    for (int i = 0; i < m_localConstraints.getSize(); ++i)
    {
        const hclLocalRangeConstraintSet::LocalConstraint& lc = m_localConstraints[i];
        executeLocalRangeP_hclSimdVectorAccessor_PreserveVelocityFunctor(particlePositions, particlePositionsPrev, lc, referenceBuffer, oc, lrStiffness);
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_P_hclSimdVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87b50  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:48
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_EmptyFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class EmptyFunctor
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the
// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).
static void executeLocalRangePN_hclFloatVectorAccessor_EmptyFunctor(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
}

static void executeLocalRangePNCylinder_hclFloatVectorAccessor_EmptyFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];
    const hkVector4f pos = posRef;
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);
    radial.sub(refPos);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    posRef = newPos;
}

// src: PC_PDB_2019 0x141f87b50
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::EmptyFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                executeLocalRangePN_hclFloatVectorAccessor_EmptyFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                executeLocalRangePNCylinder_hclFloatVectorAccessor_EmptyFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87c30  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:48
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_PreserveVelocityFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer

{

    void* m_bufferStart;

    unsigned int m_numElements;

    unsigned char m_stride;

    unsigned int m_flags;

};

struct hclTriangleBuffer

{

    void* m_bufferStart;

    unsigned int m_numElements;

    unsigned char m_stride;

};

class hclBuffer : public hkReferencedObject

{

public:

    hclVectorBuffer m_positions;

    hclTriangleBuffer m_triangles;

    hclVectorBuffer m_normals;

    hclVectorBuffer m_tangents;

    hclVectorBuffer m_biTangents;

    hkMatrix4f m_worldFromMesh;

    hkMatrix4f m_meshFromWorld;

    unsigned int m_currentShadowIndex;

};

class hclConstraintSet : public hkReferencedObject

{

public:

    hkStringPtr m_name;

    hkUint32 m_type;

    class PreserveVelocityFunctor

    {

    };

};

class hclLocalRangeConstraintSet : public hclConstraintSet

{

public:

    struct LocalConstraint

    {

        hkUint16 m_particleIndex;

        hkUint16 m_referenceVertex;

        hkFloat32 m_maximumDistance;

        hkFloat32 m_maxNormalDistance;

        hkFloat32 m_minNormalDistance;

    };

    enum ShapeType

    {

        SHAPE_SPHERE = 0,

        SHAPE_CYLINDER = 1

    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;

    unsigned int m_referenceMeshBufferIdx;

    hkFloat32 m_stiffness;

    hkEnum<ShapeType, hkUint32> m_shapeType;

    hkBool m_applyNormalComponent;

private:

    template<class PosAccessor, class PrevAccessor, class Functor>

    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;

};

// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the

// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).

static void executeLocalRangePN_hclFloatVectorAccessor_PreserveVelocityFunctor(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)

{

    const int refVertex = localConstraint.m_referenceVertex;

    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));

    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));

    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);

    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);

    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];

    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);

    hkVector4f diff; diff.setSub(pos, refPos);

    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());

    const hkSimdFloat32 len2 = diff.lengthSquared<3>();

    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);

    diff.mul(invLen);

    const hkSimdFloat32 dist = invLen * len2;

    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;

    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);

    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);

    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    newPos.subMul(refNormal, under);

    newPos.addMul(refNormal, over);

    pos = newPos;

}

static void executeLocalRangePNCylinder_hclFloatVectorAccessor_PreserveVelocityFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)

{

    const int refVertex = localConstraint.m_referenceVertex;

    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));

    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);

    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));

    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);

    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];

    const hkVector4f pos = posRef;

    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);

    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);

    hkVector4f diff; diff.setSub(pos, refPos);

    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);

    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);

    radial.sub(refPos);

    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());

    const hkSimdFloat32 len2 = radial.lengthSquared<3>();

    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    radial.mul(invLen);

    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);

    newPos.subMul(refNormal, under);

    newPos.addMul(refNormal, over);

    posRef = newPos;

}

// src: PC_PDB_2019 0x141f87c30

template<>

void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const

{

    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)

    {

        case SHAPE_SPHERE:

        {

            for (int i = 0; i < m_localConstraints.getSize(); i++)

            {

                const LocalConstraint& localConstraint = m_localConstraints[i];

                executeLocalRangePN_hclFloatVectorAccessor_PreserveVelocityFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);

            }

            break;

        }

        case SHAPE_CYLINDER:

        {

            for (int i = 0; i < m_localConstraints.getSize(); i++)

            {

                const LocalConstraint& localConstraint = m_localConstraints[i];

                executeLocalRangePNCylinder_hclFloatVectorAccessor_PreserveVelocityFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);

            }

            break;

        }

    }

}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87d10  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:48
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PortedFunctor
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the
// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).
static void executeLocalRangePN_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
}

static void executeLocalRangePNCylinder_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];
    const hkVector4f pos = posRef;
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);
    radial.sub(refPos);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    posRef = newPos;
}

// src: PC_PDB_2019 0x141f87d10
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PortedFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                executeLocalRangePN_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                executeLocalRangePNCylinder_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_hclSimdVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87df0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:48
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_hclSimdVectorAccessor {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PortedFunctor
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the
// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).
static void executeLocalRangePN_hclFloatVectorAccessor_hclSimdVectorAccessor_PreserveVelocityFunctor(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
}

static void executeLocalRangePNCylinder_hclFloatVectorAccessor_hclSimdVectorAccessor_PreserveVelocityFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];
    const hkVector4f pos = posRef;
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);
    radial.sub(refPos);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    posRef = newPos;
}

// src: PC_PDB_2019 0x141f87df0
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PortedFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                executeLocalRangePN_hclFloatVectorAccessor_hclSimdVectorAccessor_PreserveVelocityFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                executeLocalRangePNCylinder_hclFloatVectorAccessor_hclSimdVectorAccessor_PreserveVelocityFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclFloatVectorAccessor_hclSimdVectorAccessor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87ed0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:48
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_EmptyFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PortedFunctor
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the
// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).
static void executeLocalRangePN_hclSimdVectorAccessor_EmptyFunctor(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
}

static void executeLocalRangePNCylinder_hclSimdVectorAccessor_EmptyFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];
    const hkVector4f pos = posRef;
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);
    radial.sub(refPos);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    posRef = newPos;
}

// src: PC_PDB_2019 0x141f87ed0
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PortedFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                executeLocalRangePN_hclSimdVectorAccessor_EmptyFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                executeLocalRangePNCylinder_hclSimdVectorAccessor_EmptyFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f87fb0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:48
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_PreserveVelocityFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclSimdVectorAccessor
{
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PreserveVelocityFunctor
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// _executeLocalRangePN<hclSimdVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>:
// the sphere constraint on one particle. The functor keeps the particle's velocity: the previous position moves with
// the new one (prev = prev - pos + newPos, i.e. the old velocity is kept).
static void executeLocalRangePN_hclSimdVectorAccessor_PreserveVelocityFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f prev; prev.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)(particlePositionsPrev + localConstraint.m_particleIndex));
    hkVector4f velocity; velocity.setSub(pos, prev);
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
    hkVector4f newPrev; newPrev.setSub(newPos, velocity);
    particlePositionsPrev[localConstraint.m_particleIndex] = newPrev;
}

// _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>:
// the cylinder constraint on one particle (the distance is measured from the axis through the reference vertex along
// its normal), with the same velocity preservation as the sphere version.
static void executeLocalRangePNCylinder_hclSimdVectorAccessor_PreserveVelocityFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f prev; prev.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)(particlePositionsPrev + localConstraint.m_particleIndex));
    hkVector4f velocity; velocity.setSub(pos, prev);
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setAddMul(refPos, refNormal, normalDist);
    radial.setSub(pos, radial);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
    hkVector4f newPrev; newPrev.setSub(newPos, velocity);
    particlePositionsPrev[localConstraint.m_particleIndex] = newPrev;
}

// src: PC_PDB_2019 0x141f87fb0
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclSimdVectorAccessor, hclSimdVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                executeLocalRangePN_hclSimdVectorAccessor_PreserveVelocityFunctor(particlePositions, particlePositionsPrev, m_localConstraints[i], referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                executeLocalRangePNCylinder_hclSimdVectorAccessor_PreserveVelocityFunctor(particlePositions, particlePositionsPrev, m_localConstraints[i], referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f880a0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:48
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PortedFunctor
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the
// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).
static void executeLocalRangePN_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
}

static void executeLocalRangePNCylinder_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];
    const hkVector4f pos = posRef;
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);
    radial.sub(refPos);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    posRef = newPos;
}

// src: PC_PDB_2019 0x141f880a0
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PortedFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                executeLocalRangePN_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                executeLocalRangePNCylinder_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_hclFloatVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f88180  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu.cpp:48
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_hclFloatVectorAccessor {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclSimdVectorAccessor
{
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PreserveVelocityFunctor
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// _executeLocalRangePN<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>:
// the sphere constraint on one particle. The functor keeps the particle's velocity: the previous position moves with
// the new one (prev = prev - pos + newPos, i.e. the old velocity is kept).
static void executeLocalRangePN_hclSimdVectorAccessor_hclFloatVectorAccessor_PreserveVelocityFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    hkVector4f& prev = particlePositionsPrev[localConstraint.m_particleIndex];
    hkVector4f newPrev; newPrev.setSub(prev, pos);
    pos = newPos;
    newPrev.add(newPos);
    prev = newPrev;
}

// _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>:
// the cylinder constraint on one particle (the distance is measured from the axis through the reference vertex along
// its normal), with the same velocity preservation as the sphere version.
static void executeLocalRangePNCylinder_hclSimdVectorAccessor_hclFloatVectorAccessor_PreserveVelocityFunctor(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setAddMul(refPos, refNormal, normalDist);
    radial.setSub(pos, radial);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    hkVector4f& prev = particlePositionsPrev[localConstraint.m_particleIndex];
    hkVector4f newPrev; newPrev.setSub(prev, pos);
    pos = newPos;
    newPrev.add(newPos);
    prev = newPrev;
}

// src: PC_PDB_2019 0x141f88180
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclSimdVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                executeLocalRangePN_hclSimdVectorAccessor_hclFloatVectorAccessor_PreserveVelocityFunctor(particlePositions, particlePositionsPrev, m_localConstraints[i], referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                executeLocalRangePNCylinder_hclSimdVectorAccessor_hclFloatVectorAccessor_PreserveVelocityFunctor(particlePositions, particlePositionsPrev, m_localConstraints[i], referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_applyCpu_PN_hclSimdVectorAccessor_hclFloatVectorAccessor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
