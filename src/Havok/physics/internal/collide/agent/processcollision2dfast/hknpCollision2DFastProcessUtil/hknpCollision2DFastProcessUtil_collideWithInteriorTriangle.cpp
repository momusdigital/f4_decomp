// src: PC_PDB_2019 0x14190f250 and 0x141908560 (collision types and shared helpers)

#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS   // src: Havok 2014.1.0 SDK (HK_DISABLE_MATH_CONSTRUCTORS)
#endif
// src: PC_PDB_2019 hknpCollision2DFastProcessUtil.obj
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCollision2DFastProcessUtil
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"

class hknpShapeSignals;

struct hknpShapeType
{
    enum Enum : int;
};

template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase
{
    struct Block;
}

class hkBlockStreamCommandWriter;
class hkCommand;
class hkRefCountedProperties;
class hkThreadLocalBlockStreamAllocator;
namespace hkcdGsk
{
    struct Cache;
    struct GetClosestPointInput;
    struct GetClosestPointOutput;
}
class hknpBody;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCdBody;
struct hknpCdBodyBase;
class hknpCollisionDetector;
class hknpCollisionFilter;
class hknpCommandGrid;
class hknpConstraintSolver;
struct hknpCsContactJacInjector;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpGskCollisionCache;
struct hknpIdxRange;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpMaterial;
struct hknpMaterialIdBaseDiscriminant;
class hknpModifier;
class hknpModifierManager;
class hknpModifierSharedData;
class hknpMotion;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionProperties;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpShapeTagCodec;
class hknpSimulationThreadContext;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;

namespace hkcdGsk
{
    // src: Havok 2014.1.0 SDK (hkcdGskData.h)
    enum GetClosestPointStatus
    {
        STATUS_OK_NOT_PENTRATING = 0,
        STATUS_OK_PENETRATING = 1,
        STATUS_PD_HEURISTIC_SAMPLING,
        STATUS_PD_OUT_OF_MEMORY,
        STATUS_OK_FLAG,
        STATUS_PD_DISTANCE_TOO_BIG,
        STATUS_PENETRATING,
        STATUS_PD_UNSOLVABLE
    };
}

class hknpCollision2DFastProcessUtil
{
public:
    static int collideWithInteriorTriangle(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hkTransformf& aTb, hkUint32 delayProcessCallback,
        const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpGskCollisionCache* __restrict cache,
        hknpGskCollisionCache* __restrict cacheOnPpu, hknpManifold* __restrict manifoldOut);
};

namespace hkBlockStreamBase
{
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
}

template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
};

namespace hkBlockStreamBase
{
    class Range
    {
    public:
        // src: Havok 2014.1 SDK hkBlockStreamBaseRange.h:66 HK_ALIGN16
        __declspec(align(16)) Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };
}

struct hknpContactSolverType
{
    enum Enum : int;
};

class hknpInplaceTriangleShape
{
public:
    // src: PC_PDB_2019 hknpSimulationThreadContext triangle prototypes at 0x50 and 0x140
    __declspec(align(16)) hkUint8 m_buffer[240];
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld *> m_world;
    hkPadSpu<hknpBodyQuality const *> m_qualities;
    hkPadSpu<hkUint32> m_numQualities;
    hkPadSpu<hknpMaterial const *> m_materials;
    hkPadSpu<hkUint32> m_numMaterials;
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;
    hkPadSpu<hknpModifierManager *> m_modifierManager;
    hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;
    hknpCsContactJacInjector* m_jacInjectors[3];
    hkBlockStream<hkCommand> m_commandBlockStream;
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
    hkPadSpu<hknpCommandGrid *> m_commandGrid;
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
};

struct hknpBodyId : public hkHandle<hkUint32,2147483647,hknpBodyIdBaseDiscriminant>
{
};

struct hknpMotionId : public hkHandle<hkUint32,2147483647,hknpMotionIdBaseDiscriminant>
{
};

class hknpBodyQuality
{
public:
    enum FlagsEnum
    {
        DROP_MANIFOLD_CACHE = 0x1,
        ENABLE_NEIGHBOR_WELDING = 0x80,
        ENABLE_MOTION_WELDING = 0x100,
        ENABLE_TRIANGLE_WELDING = 0x200,
        ANY_WELDING = 0x380
    };
    int m_priority;
    hkFlags<FlagsEnum,hkUint32> m_supportedFlags;
    hkFlags<FlagsEnum,hkUint32> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
    // src: PC_PDB_2019 0x141786560
    static const hknpBodyQuality* combineBodyQualities(const hknpBodyQuality* qA,
        const hknpBodyQuality* qB, hkFlags<FlagsEnum, hkUint32>* flagsOut)
    {
        if (qA->m_priority >= qB->m_priority)
        {
            flagsOut->setAll(qB->m_supportedFlags.get() & qA->m_requestedFlags.get());
            return qA;
        }
        else
        {
            flagsOut->setAll(qB->m_requestedFlags.get() & qA->m_supportedFlags.get());
            return qB;
        }
    }
};

struct hknpCollisionFlags : public hkFlags<void,int>
{
    // src: PC_PDB_2019 (hknpcollisionflags.h:156)
    hknpCollisionFlags() {}
    explicit hknpCollisionFlags(const int& f) : hkFlags<void,int>(f) {}
};

class hknpMaterial
{
public:
    enum CombinePolicy : int;
    enum MassChangerCategory : int;
    enum TriggerType : int;
    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hknpCollisionFlags m_flags;
    hkEnum<TriggerType,hkUint8> m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkEnum<CombinePolicy,hkUint8> m_frictionCombinePolicy;
    hkEnum<CombinePolicy,hkUint8> m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    hkEnum<MassChangerCategory,hkUint8> m_massChangerCategory;
    hkHalf m_massChangerHeavyObjectFactor;
    hkHalf m_softContactForceFactor;
    hkHalf m_softContactDampFactor;
    hkUFloat8 m_softContactSeperationVelocity;
    hknpSurfaceVelocity* m_surfaceVelocity;
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    hkUint64 m_userData;
    hkBool m_isShared;
};

class hknpMotionProperties
{
public:
    enum FlagsEnum : int;
    hkUint32 m_isExclusive;
    hkFlags<FlagsEnum,hkUint32> m_flags;
    float m_gravityFactor;
    float m_timeFactor;
    float m_maxLinearSpeed;
    float m_maxAngularSpeed;
    float m_linearDamping;
    float m_angularDamping;
    float m_solverStabilizationSpeedThreshold;
    float m_solverStabilizationSpeedReduction;
    float m_maxDistSqrd;
    float m_maxRotSqrd;
    float m_invBlockSize;
    short m_pathingUpperThreshold;
    short m_pathingLowerThreshold;
    hkUint8 m_numDeactivationFrequencyPasses;
    hkUint8 m_deactivationVelocityScaleSquare;
    hkUint8 m_minimumPathingVelocityScaleSquare;
    hkUint8 m_spikingVelocityScaleThresholdSquared;
    hkUint8 m_minimumSpikingVelocityScaleSquared;
};

class hknpModifierManager
{
public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };
    struct ModifierEntries
    {
        int m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };
    ModifierEntries m_modifiersPerFunction[10];
    hknpWeldingModifier* m_neighborWeldingModifier;
    hknpWeldingModifier* m_motionWeldingModifier;
    hknpWeldingModifier* m_triangleWeldingModifier;
    hknpConstraintSolver* m_constraintSolvers[8];
    hknpCollisionDetector* m_collisionDetectors[8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hknpCollisionFlags m_globalBodyFlags;
    // src: PC_PDB_2019 0x1416d5d80
    hkUint32 isFunctionRegistered(int functionType, hknpCollisionFlags filter) const
    {
        return m_modifiersPerFunction[functionType].m_allEnablingFlags & filter.get();
    }
    hknpCollisionFlags getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
        const hknpCdBodyBase& cdBodyB) const;
    hknpCollisionFlags getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
        const hknpMotionProperties* motionProperties) const;
    // src: PC_PDB_2019 0x141786580
    __forceinline void fireWeldingModifier(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> flags,
        const hknpCdBody& cdBodyA, hknpCdBody* cdBodyB, hknpManifold* manifolds, int numManifolds);
    hkUint8 m_globalBodyFlagCounts[32];
};

template<class T0> class hkRelArray
{
public:
    const T0& operator[](int index) const
    {
        const T0* ptr = reinterpret_cast<const T0*>(reinterpret_cast<const char*>(this) + m_offset);
        return ptr[index];
    }
    const T0* begin() const
    {
        return reinterpret_cast<const T0*>(reinterpret_cast<const char*>(this) + m_offset);
    }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hkcdVertex : public hkVector4f
{
};

struct hknpCollisionDispatchType
{
    enum Enum : int;
};

// src: CommonLibF4 RE/H/hknpShape.h:42 alignas(0x10), PC_PDB_2019 hknpShape size 0x30
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum : int;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const& transform, hkAabb& aabbOut) const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4f const& direction, hkcdVertex* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(hkUint8 const* ids, int numIds, hkcdVertex* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, hkcdVertex* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4f const& surfacePoint, hkVector4f const& direction,
        hkcdGsk::Cache const* gskCache, bool useB, hkUint32 prevFaceId, hkVector4f& planeOut,
        int& minAngleOut) const;
    // The shape is aligned to 16 bytes. Derived vertex data starts at 0x30.
    __declspec(align(16)) hkFlags<FlagsEnum,hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
    // src: PC_PDB_2019 0x1400690d0
    const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }
    hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };
    // src: PC_PDB_2019 0x140254200 (inlined in computePlanesInA at 0x141910a00)
    void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const
    {
        planeOut = m_planes[faceId];
        minAngleOut = m_faces[faceId].m_minHalfAngle;
    }
    // src: PC_PDB_2019 hknpconvexpolytopeshape.h:65
    const hkVector4f* getPlanes() const { return m_planes.begin(); }
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpModifierSharedData
{
public:
    hkPadSpu<hkBlockStream<char> *> m_lastFrameContactData;
    hkPadSpu<hknpSpaceSplitter *> m_spaceSplitter;
    hkPadSpu<hkUint32> m_spaceSplitterSize;
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;
    hkSimdFloat32 m_collisionTolerance;
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    hkUint32 m_shapeKey;
};

struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

struct hknpBodyQualityId : public hkHandle<hkUint8,255,hknpBodyQualityIdBaseDiscriminant>
{
};

struct hknpMaterialId : public hkHandle<hkUint16,65535,hknpMaterialIdBaseDiscriminant>
{
};

class hknpBody
{
public:
    enum SpuFlagsEnum : int;
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum,hkUint8> m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

struct hknpMotionPropertiesId : public hkHandle<hkUint16,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<hkUint32,2147483647,hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hkPackedUnitVector8
{
    hkUint32 m_packed;
};

namespace hkcdGsk
{
    struct Cache
    {
        hkUint8 m_vertexIds[4];
        hkUint8 m_dimAb;
    };
}

struct hknpCollisionCacheType
{
    enum Enum : int;
};

struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<hknpCollisionCacheType::Enum,hkUint8> m_type;
    hkUint8 m_sizeDiv16;
    union
    {
        struct
        {
            hkUint8 m_edgeWeldingInfo;
            hkUint8 m_propertiesStartOffset;
        } m_gsk;
        struct
        {
            hkUint8 m_state;
        } m_trigger;
        hkUint16 m_data16;
    } m_scratch;
    hkUint16 m_linearTim;
    hkFlags<hknpBodyQuality::FlagsEnum,hkUint16> m_qualityFlagsOrTriggerFlags;
};

struct hknpGskCollisionCache : public hknpCollisionCache
{
    // src: PC_PDB_2019 0x14175a6c0
    bool hasManifoldData() const { return m_sizeDiv16 > 2; }
    hkcdGsk::Cache m_gskCache;
    hkUint8 m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    hkUint32 m_propertyOffsets;
    hkPackedUnitVector8 m_separatingNormal;
    // src: PC_PDB_2019 0x141911e90
    template<typename T>
    T* promoteTo(int sizeOfT)
    {
        T* dst = static_cast<T*>(this);
        hkString::memClear16(&dst->m_manifoldSolverInfo,
            static_cast<int>((sizeOfT + 0x40 - sizeof(hknpGskCollisionCache)) >> 4));
        dst->m_maxImpulse.setMax();
        dst->m_fractionOfClippedImpulseToApply = 0xff;
        dst->m_sizeDiv16 = static_cast<hkUint8>(sizeOfT >> 4);
        dst->m_scratch.m_gsk.m_propertiesStartOffset = static_cast<hkUint8>(sizeOfT >> 4);
        dst->m_propertyOffsets = 0xaaa00;
        return dst;
    }
};

struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType
    {
        TYPE_NORMAL = 0
    };
};

template<int V0> struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;
    hkEnum<hknpManifoldBase::ManifoldType,hkUint8> m_manifoldType;
    hkUint8 m_useIncreasedIterations;
    hkUint8 m_isNewSurface;
    hkUint8 m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    hkUint32 m_shapeKeyA;
    hkUint32 m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : public hknpPaddedManifold<0>
{
};

struct hknpCollisionCacheDestructReason
{
    enum Enum
    {
        OBJECTS_TOO_FAR = 1,
        CACHE_DISABLED = 4
    };
};

struct hknpManifoldSolverInfo
{
    enum FlagsEnum : int;
    hkHalf m_frictionRhsMultiplier;
    hkUint8 m_manifoldIndex;
    hkFlags<FlagsEnum,hkUint8> m_flags;
};

// src: PC_PDB_2019 hknpconvexconvexcollisioncache.inl:369-390
struct hknpContactPointSolverProperties
{
    float m_impulsesAppliedBuffer[4];
    float m_distanceOffset[4];
    float m_prevFrameRhs[4];

    static int getSizeOfBuffer(int numContactPoints)
    {
        return static_cast<int>(HK_NEXT_MULTIPLE_OF(4, numContactPoints) * sizeof(float));
    }
    static int getTotalSize(int numContactPoints)
    {
        // Q14: Sum the three padded buffers separately in storage order.
        const int impulses = getSizeOfBuffer(numContactPoints);
        const int distanceOffsets = getSizeOfBuffer(numContactPoints);
        const int previousRhs = getSizeOfBuffer(numContactPoints);
        return impulses + distanceOffsets + previousRhs;
    }
    // src: PC_PDB_2019 0x1416d4f00
    float* getImpulsesApplied() { return reinterpret_cast<float*>(this); }
    float* getDistanceOffsets(int numContactPoints)
    {
        return hkAddByteOffset(reinterpret_cast<float*>(this), getSizeOfBuffer(numContactPoints));
    }
    float* getPrevFrameRhs(int numContactPoints)
    {
        return hkAddByteOffset(reinterpret_cast<float*>(this), 2 * getSizeOfBuffer(numContactPoints));
    }
    void clear(int numContactPoints)
    {
        hkString::memClear16(this, getTotalSize(numContactPoints) >> 4);
    }
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    // src: PC_PDB_2019 (hknpconvexconvexcollisioncache.inl:119-300)
    int getNumContactPoints() const { return m_numContactPoints; }
    int getPropertyOffset(hkUint8 key) const
    {
        int index = (m_propertyOffsets >> (key << 2)) & 0xf;
        return index * 4;
    }
    int getPropertiesBufferOffset() const { return m_scratch.m_gsk.m_propertiesStartOffset << 4; }
    int getModifierPropertiesSize() const
    {
        int isFull = m_propertyKeysUsed & 1;
        int sizeIfNotFull = HK_NEXT_MULTIPLE_OF(16, getPropertyOffset(0));
        // Q14: Scale the full-cache flag by the 64-byte capacity.
        return sizeIfNotFull * (1 - isFull) + isFull * 64;
    }
    int getSolverPropertiesBufferOffset() const
    {
        // Q14: Evaluate the cache offset and the modifier size separately.
        const int offset = getPropertiesBufferOffset();
        const int modifierSize = getModifierPropertiesSize();
        return offset + modifierSize;
    }
    int getSolverPropertiesSize() const
    {
        return hknpContactPointSolverProperties::getTotalSize(getNumContactPoints());
    }
    // src: PC_PDB_2019 0x1416d52f0 (const accessor, mutable result)
    hknpContactPointSolverProperties* getSolverProperties() const
    {
        return const_cast<hknpContactPointSolverProperties*>(
            reinterpret_cast<const hknpContactPointSolverProperties*>(
                hkAddByteOffset(this, getSolverPropertiesBufferOffset())));
    }
    float* getImpulsesApplied() const
    {
        return getSolverProperties()->getImpulsesApplied();
    }
    float* getDistanceOffsets() const
    {
        return getSolverProperties()->getDistanceOffsets(m_numContactPoints);
    }
    float* getPreviousFrameRhs() const
    {
        return getSolverProperties()->getPrevFrameRhs(m_numContactPoints);
    }
    // src: PC_PDB_2019 0x141915b90
    bool isNew() const { return m_propertyOffsets == 0xaaa00; }
    // src: PC_PDB_2019 0x141913850
    void copySolverProperties(void* dst)
    {
        hkString::memCpy16NonEmpty(dst, getSolverProperties(),
            hknpContactPointSolverProperties::getTotalSize(m_numContactPoints) >> 4);
    }
    // src: PC_PDB_2019 0x1419139b0
    void demoteToCvxCvxCache()
    {
        m_propertyKeysUsed = 0;
        m_propertyOffsets = 0;
        m_scratch.m_gsk.m_propertiesStartOffset = 0;
        m_sizeDiv16 = 2;
    }
    __forceinline void clearSolverProperties() { getSolverProperties()->clear(getNumContactPoints()); }
    __forceinline void setNumContactPoints(int numContactPoints, bool keepImpulses)
    {
        if (keepImpulses)
        {
            const int oldNumContactPoints = m_numContactPoints;
            m_numContactPoints = static_cast<hkUint8>(numContactPoints);
            if (numContactPoints > oldNumContactPoints)
            {
                hkString::memSet4(getImpulsesApplied() + oldNumContactPoints, 0,
                    numContactPoints - oldNumContactPoints);
            }
            hkString::memClear16(getDistanceOffsets(), (HK_NEXT_MULTIPLE_OF(4, numContactPoints) * 8) >> 4);
        }
        else
        {
            m_numContactPoints = static_cast<hkUint8>(numContactPoints);
            clearSolverProperties();
        }
        unsigned int newSize = static_cast<unsigned int>(getSolverPropertiesBufferOffset() +
            getSolverPropertiesSize());
        m_sizeDiv16 = static_cast<hkUint8>(newSize >> 4);
    }
    void setFrictionAndRestitution(hknpMaterial const& x, hknpMaterial const& y);   // src: PC_PDB_2019 0x1418eb400
    void fireManifoldDestroyed(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);   // src: PC_PDB_2019 0x1418eb550
    // src: PC_PDB_2019 0x141787380
    __forceinline void _fireManifoldDestroyed(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
    hknpManifoldSolverInfo m_manifoldSolverInfo;
    hknpCollisionFlags m_collisionFlags;
    hkBlockStreamBase::Block* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    union
    {
        struct CvxCvx
        {
            unsigned short m_contactCacheLinearTim;
            unsigned char m_contactCacheMaxAngTim;
        } m_cvxCvx;
        unsigned int m_generic;
    } m_scratch2;
    hkVector4f m_integratedFrictionRhs;
};

hkcdGsk::GetClosestPointStatus hknpConvexConvexShapeBaseInterfaceGetClosestPoint(
    const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input,
    hkcdGsk::Cache* __restrict cache, hkcdGsk::GetClosestPointOutput& output);   // src: PC_PDB_2019 0x141901bb0

// src: Havok 2014.1.0 SDK (hkcdGskData.h)
namespace hkcdGsk
{
    struct GetClosestPointInput
    {
        GetClosestPointInput()
            :   m_handlePenetration(true)
            ,   m_terminationGrowthRate(1.4f)
        {
            m_coreCollisionTolerance = hkSimdFloat32::getConstant(HK_QUADREAL_MAX);
        }

        hkTransformf m_aTb;
        hkPadSpu<hkUint32> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<hkFloat32> m_terminationGrowthRate;
    };
    struct GetClosestPointOutput
    {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
}
// src: PC_PDB_2019 hknpconvexconvexcollisioncache.h
struct hknpConvexConvexManifoldCollisionCache : public hknpManifoldCollisionCache
{
    hkPackedUnitVector<3> m_normal;
    unsigned short m_faceIndices;
    // src: PC_PDB_2019 0x1419154a0
    int* getVertexMask() { return reinterpret_cast<int*>(m_bestQuad); }
    unsigned char m_bestQuad[4];
    unsigned char m_angularTim;
    unsigned char m_angularTimPadding[1];
    unsigned char m_startPointIndex;
    unsigned short m_contactCacheLinearTim;
};

// src: PC_PDB_2019 hknpmodifier.h
class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput
    {
        hknpManifoldCollisionCache* m_collisionCache;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
        hknpManifold* m_manifold;
    };
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* info);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
        hknpManifold* manifold);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
        hknpManifoldCollisionCache* cache, hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 hknpweldingmodifier.h
class hknpWeldingModifier
{
public:
    struct WeldingInfo
    {
        hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> m_qualityFlags;
    };
    virtual ~hknpWeldingModifier();
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const WeldingInfo& wInfo, const hknpCdBody& cdBodyA,
        const hknpCdBodyBase& cdBodyB, hknpManifold* manifolds, int numManifolds) = 0;
};

extern const hkQuadFloat32 xmm_477fff00477fff00477fff00477fff00;
// src: PC_PDB_2019 (collideWithInteriorTriangle, minusOne[4])
extern __declspec(align(16)) const int minusOne[4];

// src: PC_PDB_2019 0x141912fa0
struct hknpMotionUtil
{
    static int calcAngleAndConvertToAngularTIM(const hkVector4f& a, const hkVector4f& b)
    {
        hkVector4f cross;
        cross.setCross(a, b);
        hkSimdFloat32 len = cross.length<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        hkSimdFloat32 f = hkSimdFloat32::fromFloat(510.0f / 3.14159265358979f);
        len.mul(f);
        int result;
        len.storeSaturateInt32(&result);
        return result;
    }

    // src: PC_PDB_2019 hknpmotionutil.inl:50-53
    static void convertDistanceToLinearTIM(const hknpSolverInfo& solverInfo,
        const hkSimdFloat32& deltaDist, hkUint16& linearTimOut)
    {
        hkSimdFloat32 linearTim = deltaDist * solverInfo.m_distanceToLinearTim;
        hkSimdFloat32 zero;
        zero.setZero();
        linearTim.setMax(linearTim, zero);
        linearTim.setMin(linearTim, hkSimdFloat32::convert(xmm_477fff00477fff00477fff00477fff00));
        int linearTimInt;
        linearTim.storeSaturateInt32(&linearTimInt);
        linearTimOut = static_cast<hkUint16>(linearTimInt);
    }
};

struct hknpCvxCollisionProcessHelper
{
// src: PC_PDB_2019 hknpcvxcollisionprocesshelper.inl:39
    static int calcAngTim(const int minAngle, hkVector4fParameter plane, hkVector4fParameter normal)
    {
        int minRotation = hknpMotionUtil::calcAngleAndConvertToAngularTIM(plane, normal);
        int allowedRotation = minAngle - minRotation;
        int finTIM = hkMath::max2(minAngle >> 2, allowedRotation) + (minAngle >> 2);
        return finTIM;
    }
};

namespace
{
    // src: PC_PDB_2019 0x141911d30
    template<int V>
    inline hknpCollisionFlags _getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
        const hknpCdBodyBase& cdBodyB)
    {
        return hknpCollisionFlags(
            cdBodyA.m_material->m_flags.get() |
            cdBodyA.m_body->m_flags.get() |
            cdBodyB.m_body->m_flags.get() |
            cdBodyB.m_material->m_flags.get());
    }
}
// src: PC_PDB_2019 0x141915230
inline hknpCollisionFlags hknpModifierManager::getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
    const hknpCdBodyBase& cdBodyB) const
{
    return hknpCollisionFlags(_getCombinedBodyFlags<0>(cdBodyA, cdBodyB).get() | m_globalBodyFlags.get());
}
inline hknpCollisionFlags hknpModifierManager::getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
    const hknpCdBodyBase& cdBodyB, const hknpMotionProperties* motionProperties) const
{
    return hknpCollisionFlags(
        (motionProperties[cdBodyA.m_motion->m_motionPropertiesId.value()].m_flags.get() |
         motionProperties[cdBodyB.m_motion->m_motionPropertiesId.value()].m_flags.get()) |
        getCombinedBodyFlags(cdBodyA, cdBodyB).get());
}
__forceinline void hknpModifierManager::fireWeldingModifier(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> flags,
    const hknpCdBody& cdBodyA, hknpCdBody* cdBodyB, hknpManifold* manifolds, int numManifolds)
{
    hknpModifierManager* modifierMgr = tl.m_modifierManager;
    if (flags.anyIsSet(hknpBodyQuality::ANY_WELDING))
    {
        hknpWeldingModifier* weldingModifier = 0;
        if (flags.anyIsSet(hknpBodyQuality::ENABLE_NEIGHBOR_WELDING))
        {
            weldingModifier = modifierMgr->m_neighborWeldingModifier;
        }
        else if (flags.anyIsSet(hknpBodyQuality::ENABLE_MOTION_WELDING))
        {
            weldingModifier = modifierMgr->m_motionWeldingModifier;
        }
        else if (flags.anyIsSet(hknpBodyQuality::ENABLE_TRIANGLE_WELDING))
        {
            weldingModifier = modifierMgr->m_triangleWeldingModifier;
        }
        hknpWeldingModifier::WeldingInfo wInfo;
        wInfo.m_qualityFlags = flags;
        weldingModifier->postMeshCollideCallback(tl, sharedData, wInfo, cdBodyA, *cdBodyB, manifolds, numManifolds);
    }
}
__forceinline void hknpManifoldCollisionCache::_fireManifoldDestroyed(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
    hknpCollisionCacheDestructReason::Enum reason)
{
    const hknpCollisionFlags enabledModifiers = m_collisionFlags;
    if (tl.m_modifierManager->isFunctionRegistered(0, enabledModifiers))
    {
        const hknpModifierManager::ModifierEntries& modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[0];
        int uniqueIterator = 0;
        do
        {
            if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.anyIsSet(enabledModifiers.get()))
            {
                modifiersPerFunction.m_entries[uniqueIterator].m_modifier->manifoldDestroyedCallback(tl, sharedData,
                    cdBodyA, cdBodyB, this, reason);
            }
        }
        while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
    }
}

// src: PC_PDB_2019 0x141910db0
// Set up the manifold and run its callbacks, or demote the cache if there are no contacts.
static __forceinline int setupManifoldAndCvxManifoldCache(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
    unsigned int delayProcessCallback, int numContactPoints,
    hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, hknpGskCollisionCache* cacheOnPpu,
    int cacheQualityFlags, hknpManifold* __restrict manifoldOut, int numManifoldsGenerated)
{
    if (numContactPoints)
    {
        manifoldOut->m_collisionCache = manifoldCache;
        manifoldOut->m_materialB = cdBodyB.m_material;
        manifoldOut->m_shapeKeyA = cdBodyA.m_shapeKey;
        manifoldOut->m_shapeKeyB = cdBodyB.m_shapeKey;
        manifoldOut->m_collisionCacheInMainMemory = manifoldCache;
        manifoldOut->m_useIncreasedIterations =
            static_cast<hkUint8>((static_cast<hkUint32>(cacheQualityFlags) >> 6) & 1);
        manifoldOut->m_manifoldType = hknpManifoldBase::TYPE_NORMAL;
        manifoldOut->m_comAOffset.setZero();
        manifoldOut->m_comBOffset.setZero();
        manifoldOut->m_invInertiaAndMassFactorA.setConstant<HK_QUADREAL_1>();
        manifoldOut->m_invInertiaAndMassFactorB.setConstant<HK_QUADREAL_1>();
        manifoldOut->m_isNewManifold = 0;

        numManifoldsGenerated++;

        const hknpCollisionFlags combinedBodyAndMaterialFlags = tl.m_modifierManager->getCombinedBodyFlags(cdBodyA,
            cdBodyB, tl.m_motionProperties);

        if (manifoldCache->isNew())
        {
            // First manifold in this cache.
            manifoldCache->m_propertyOffsets = 0;
            manifoldOut->m_isNewSurface = 1;
            manifoldOut->m_isNewManifold = 1;
            manifoldCache->m_collisionFlags = combinedBodyAndMaterialFlags;
            manifoldCache->setFrictionAndRestitution(*cdBodyA.m_material, *cdBodyB.m_material);

            hknpModifier::ManifoldCreatedCallbackInput callbackInput;
            callbackInput.m_manifold = manifoldOut;
            callbackInput.m_collisionCache = manifoldCache;
            callbackInput.m_collisionCacheInMainMemory = manifoldCache;
            if (tl.m_modifierManager->isFunctionRegistered(0, combinedBodyAndMaterialFlags))
            {
                const hknpModifierManager::ModifierEntries& modifiersPerFunction =
                    tl.m_modifierManager->m_modifiersPerFunction[0];
                int uniqueIterator = 0;
                do
                {
                    if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.anyIsSet(
                        combinedBodyAndMaterialFlags.get()))
                    {
                        hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                        modifier->manifoldCreatedCallback(tl, sharedData, cdBodyA, cdBodyB, &callbackInput);
                    }
                }
                while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
            }

            if (manifoldCache->m_qualityFlagsOrTriggerFlags.anyIsSet(hknpBodyQuality::DROP_MANIFOLD_CACHE))
            {
                // Skip the solve for a trigger volume.
                manifoldOut->m_collisionCache = 0;
                manifoldOut->m_collisionCacheInMainMemory = 0;
                manifoldCache->fireManifoldDestroyed(tl, sharedData, cdBodyA, cdBodyB,
                    hknpCollisionCacheDestructReason::CACHE_DISABLED);
                manifoldCache->demoteToCvxCvxCache();
                return numManifoldsGenerated;
            }
        }

        if (!delayProcessCallback)
        {
            const hknpBodyQuality* qA = cdBodyA.m_quality;
            const hknpBodyQuality* qB = cdBodyB.m_quality;
            hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> combinedBodyQuality;
            hknpBodyQuality::combineBodyQualities(qA, qB, &combinedBodyQuality);
            combinedBodyQuality.clear(hknpBodyQuality::ENABLE_NEIGHBOR_WELDING |
                hknpBodyQuality::ENABLE_TRIANGLE_WELDING);
            // src: PC_PDB_2019 0x141786580 (B is a mutable pointer)
            // The welding callback reads B by const reference.
            tl.m_modifierManager->fireWeldingModifier(tl, sharedData, combinedBodyQuality, cdBodyA,
                const_cast<hknpCdBody*>(&cdBodyB), manifoldOut, 1);

            if (tl.m_modifierManager->isFunctionRegistered(1, combinedBodyAndMaterialFlags))
            {
                const hknpModifierManager::ModifierEntries& modifiersPerFunction =
                    tl.m_modifierManager->m_modifiersPerFunction[1];
                int uniqueIterator = 0;
                do
                {
                    if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.anyIsSet(
                        combinedBodyAndMaterialFlags.get()))
                    {
                        hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                        modifier->manifoldProcessCallback(tl, sharedData, cdBodyA, cdBodyB, manifoldOut);
                    }
                }
                while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
            }
        }
    }
    else
    {
        if (!manifoldCache->isNew())
        {
            manifoldCache->_fireManifoldDestroyed(tl, sharedData, cdBodyA, cdBodyB,
                hknpCollisionCacheDestructReason::OBJECTS_TOO_FAR);
        }
        manifoldCache->demoteToCvxCvxCache();
    }
    return numManifoldsGenerated;
}

// src: PC_PDB_2019 0x1419152c0
// Find the most distant plane, four planes at a time.
class hknpConvexShapeUtil
{
public:
    static __forceinline void getSupportingFace(const hkVector4f* __restrict planes, int numFaces,
        hkVector4fParameter surfacePoint, int& faceIdA)
    {
        hkVector4f pA;
        pA.setXYZ_W(surfacePoint, hkSimdFloat32::getConstant<HK_QUADREAL_1>());

        const int numFacesAminus4 = numFaces - 4;
        hkVector4f bestDotA;
        hkVector4fUtil::dot4_4vs4(planes[numFacesAminus4], pA, planes[numFacesAminus4 + 1], pA,
            planes[numFacesAminus4 + 2], pA, planes[numFacesAminus4 + 3], pA, bestDotA);

        hkIntVector curIndices = hkIntVector::getConstant<HK_QUADINT_0123>();
        hkIntVector stepIndices;
        stepIndices.splatImmediate32<4>();
        hkIntVector bestIndicesA;
        bestIndicesA.setAll(numFacesAminus4);
        bestIndicesA.setAddU32(bestIndicesA, curIndices);

        for (int i = 0; i < numFacesAminus4; i += 4)
        {
            hkVector4f curDot;
            hkVector4fUtil::dot4_4vs4(planes[0], pA, planes[1], pA, planes[2], pA, planes[3], pA, curDot);
            planes += 4;
            hkVector4fComparison comp = bestDotA.less(curDot);
            bestDotA.setSelect(comp, curDot, bestDotA);
            bestIndicesA.setSelect(comp, curIndices, bestIndicesA);
            curIndices.setAddU32(curIndices, stepIndices);
        }
        faceIdA = bestIndicesA.getComponentAtVectorMax(bestDotA);
    }
};

// src: PC_PDB_2019 0x141914f40
// Reuse a valid quad or select both ends of an edge and its two extremes.
static __forceinline int findBestQuad(hkUint8* __restrict selectedVertices, const int numSelectedVertices,
    int* __restrict selectedMaskInOut, const int closestPoint, hkSimdFloat32Parameter collisionAccuracy,
    const hkcdVertex* __restrict vertices, const int numVertices, const hkSimdFloat32* __restrict distances,
    hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, hkVector4fParameter planeA,
    const hkTransformf& transformA)
{
    const int startPointIndex = selectedVertices[closestPoint];
    const int prevStartPointIndex = manifoldCache->m_startPointIndex;
    const int prevSelectedMask = *manifoldCache->getVertexMask();
    hkSimdFloat32 minDistWithAccuracy;
    minDistWithAccuracy.setAdd(distances[startPointIndex], collisionAccuracy);
    if (prevStartPointIndex != 0xff && (prevSelectedMask & *selectedMaskInOut) == prevSelectedMask)
    {
        if (distances[prevStartPointIndex].isLess(minDistWithAccuracy))
        {
            *selectedMaskInOut = prevSelectedMask;
            int n = 0;
            for (int index = 0, indexMask = 1; n < 4; ++index, indexMask <<= 1)
            {
                if (prevSelectedMask & indexMask)
                {
                    selectedVertices[n++] = static_cast<hkUint8>(index);
                }
            }
            return prevStartPointIndex;
        }
    }

    hkMath::swap(selectedVertices[0], selectedVertices[closestPoint]);

    hkVector4f p0 = vertices[startPointIndex];

    hkSimdFloat32 maxDist = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    int furthestPoint = -1;
    // Q14: Keep the int result index separate from the pointer-width walk.
    int i = 1;
    for (ptrdiff_t index = i; index < numSelectedVertices; index++, i++)
    {
        hkVector4f diff;
        diff.setSub(vertices[selectedVertices[index]], p0);
        hkSimdFloat32 distance = diff.lengthSquared<3>();
        if (distance.isGreater(maxDist))
        {
            maxDist = distance;
            furthestPoint = i;
        }
    }
    hkMath::swap(selectedVertices[1], selectedVertices[furthestPoint]);

    hkVector4f edge;
    edge.setSub(vertices[selectedVertices[1]], p0);
    hkVector4f tangent;
    tangent.setCross(edge, planeA);

    hkSimdFloat32 minValue = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 maxValue = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    int minIndex = -1;
    int maxIndex = -1;
    hkSimdFloat32 minDistance = distances[startPointIndex];
    // Q14: Use a pointer-width counter for the second search.
    for (ptrdiff_t j = 2; j < numSelectedVertices; j++)
    {
        int index = selectedVertices[j];
        hkVector4f p0pi;
        p0pi.setSub(vertices[index], p0);
        hkSimdFloat32 tangentDot = p0pi.dot<3>(tangent);
        hkSimdFloat32 value = tangentDot / (distances[index] - minDistance + collisionAccuracy);
        if (value.isLess(minValue))
        {
            minValue = value;
            minIndex = index;
        }
        if (value.isGreater(maxValue))
        {
            maxValue = value;
            maxIndex = index;
        }
    }
    selectedVertices[2] = static_cast<hkUint8>(minIndex);
    selectedVertices[3] = static_cast<hkUint8>(maxIndex);
    *selectedMaskInOut = (1 << selectedVertices[0]) | (1 << selectedVertices[1]) |
        (1 << selectedVertices[2]) | (1 << selectedVertices[3]);
    return startPointIndex;
}

// src: PC_PDB_2019 0x14190f250
int hknpCollision2DFastProcessUtil::collideWithInteriorTriangle(hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData, hkTransformf const& aTb, unsigned int delayProcessCallback,
    hknpCdBody const& cdBodyA, hknpCdBody const& cdBodyB, hknpGskCollisionCache* __restrict cache,
    hknpGskCollisionCache* __restrict cacheOnPpu, hknpManifold* __restrict manifoldOut)
{
    const hknpConvexPolytopeShape& shapeA = *static_cast<const hknpConvexPolytopeShape*>(cdBodyA.m_leafShape);
    const hknpConvexPolytopeShape& shapeB = *static_cast<const hknpConvexPolytopeShape*>(cdBodyB.m_leafShape);
    hknpConvexConvexManifoldCollisionCache* cvxCache;

    int numContactPoints;
    manifoldOut->m_numPoints = 0;
    manifoldOut->m_isNewSurface = 0;

    hkUint32 origFaceIdA = hkUint32(-1);
    hkUint32 faceIdA;

    const hknpBody& bodyA = *cdBodyA.m_body;
    const hknpBody& bodyB = *cdBodyB.m_body;

    // Express triangle B as a quad in A space and compute its edge planes.
    hkVector4f normalInA;
    hkTransformf edgePlanesInA;
    {
        const hkcdVertex* verticesB = shapeB.getVertices().begin();
        // Q14: Expand the first vertex transform into rotation and translation.
        hkVector4f vA;
        vA._setRotatedDir(aTb.getRotation(), verticesB[0]);
        vA.add(aTb.getTranslation());
        hkVector4f vB;
        vB._setTransformedPos(aTb, verticesB[1]);
        hkVector4f vC;
        vC._setTransformedPos(aTb, verticesB[2]);
        hkVector4f vD;
        vD._setTransformedPos(aTb, verticesB[3]);
        hkVector4fUtil::computeQuadEdgePlanes(vA, vB, vC, vD, &normalInA, &edgePlanesInA);
    }

    hkVector4f velOffsetOfEdgePlanes;
    {
        hkVector4f relVel;
        relVel.setSub(cdBodyA.m_motion->m_linearVelocity, cdBodyB.m_motion->m_linearVelocity);
        hkVector4f relVelInA;
        relVelInA._setRotatedInverseDir(cdBodyA.m_transform->getRotation(), relVel);
        hkVector4f relMovementOfA;
        relMovementOfA.setMul(relVelInA, sharedData.m_solverInfo->m_deltaTime);
        velOffsetOfEdgePlanes._setRotatedDir(edgePlanesInA.getRotation(), relMovementOfA);
    }

    hkVector4f planeAinA;

    if (cache->hasManifoldData())
    {
        cvxCache = static_cast<hknpConvexConvexManifoldCollisionCache*>(cache);
        faceIdA = cvxCache->m_faceIndices;
        origFaceIdA = faceIdA;
        int minAngleA;
        shapeA.getFaceInfo(faceIdA, planeAinA, minAngleA);
        int angularTim = cvxCache->m_angularTim - bodyB.m_timAngle - bodyA.m_timAngle;
        if (angularTim > 0)
        {
            cvxCache->m_angularTim = static_cast<hkUint8>(angularTim);
            goto FACE_INTERSECT;
        }
    }
    else
    {
        cvxCache = cache->promoteTo<hknpConvexConvexManifoldCollisionCache>(
            static_cast<int>(sizeof(hknpConvexConvexManifoldCollisionCache)));
        cvxCache->m_startPointIndex = 0xff;
    }

    {
        // Q14: Use a local __restrict pointer for the solver scale. The solver belongs to the
        // shared context and cannot overlap the support direction allocated by this call.
        const hknpSolverInfo* __restrict solverInfo = sharedData.m_solverInfo;
        const hkSimdFloat32 linearTimToDistance = solverInfo->m_linearTimToDistance;
        // Q14: Bind each radius before the SIMD load.
        const float& convexRadiusA = shapeA.m_convexRadius;
        hkSimdFloat32 radiusA;
        radiusA.load<1>(&convexRadiusA);
        const float& convexRadiusB = shapeB.m_convexRadius;
        hkSimdFloat32 radiusB;
        radiusB.load<1>(&convexRadiusB);

        hkSimdFloat32 maxPointDistanceForNextFrameA;
        maxPointDistanceForNextFrameA.setFromUint16(bodyA.m_maxContactDistance);
        hkSimdFloat32 maxPointDistanceForNextFrameB;
        maxPointDistanceForNextFrameB.setFromUint16(bodyB.m_maxContactDistance);
        hkSimdFloat32 maxPointDistanceForNextFrame;
        maxPointDistanceForNextFrame.setMul(maxPointDistanceForNextFrameA + maxPointDistanceForNextFrameB,
            linearTimToDistance);
        hkSimdFloat32 coreCollisionTolerance = maxPointDistanceForNextFrame + (radiusB + radiusA);

        hkVector4f reverseNormalB_A;
        reverseNormalB_A.setNeg<4>(normalInA);

        hkcdVertex referencePointA_A;
        shapeA.getSupportingVertex(normalInA, &referencePointA_A);
        hkcdVertex collisionPointA_A;
        shapeA.getSupportingVertex(reverseNormalB_A, &collisionPointA_A);

        hkSimdFloat32 dist = normalInA.dot4xyz1(collisionPointA_A);
        hkSimdFloat32 centerDistance = normalInA.dot4xyz1(referencePointA_A);
        centerDistance = centerDistance + dist * hkSimdFloat32::getConstant<HK_QUADREAL_2>();
        if (dist > coreCollisionTolerance || centerDistance.isLessZero())
        {
            hkSimdFloat32 distance = dist - coreCollisionTolerance;
            distance.setMax(distance, -centerDistance);
            hknpMotionUtil::convertDistanceToLinearTIM(*sharedData.m_solverInfo, distance, cache->m_linearTim);
            numContactPoints = 0;
            goto END_OF_FUNCTION;
        }

        cache->m_linearTim = 0;

        hkSimdFloat32 minimumSupportShift;
        minimumSupportShift.setFromFloat(0.001f);
        hkSimdFloat32 clampedDistance;
        clampedDistance.setMin(dist, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        hkSimdFloat32 supportShift = minimumSupportShift - clampedDistance;

        hkVector4f normalWorld;
        normalWorld._setRotatedDir(cdBodyA.m_transform->getRotation(), normalInA);
        hkVector4f nearestOnBinA;
        nearestOnBinA.setSubMul(collisionPointA_A, normalInA, dist);
        hkVector4f nearestOnBinWs;
        nearestOnBinWs._setTransformedPos(*cdBodyA.m_transform, nearestOnBinA);

        hkVector4f nearestOnAinA = collisionPointA_A;
        nearestOnAinA.subMul(supportShift + radiusA, normalInA);

        manifoldOut->m_gskPosition.setXYZ_W(nearestOnBinWs, dist);

        // getSupportingFace writes an int, while the face ID in this routine is unsigned.
        int supportingFace;
        hknpConvexShapeUtil::getSupportingFace(shapeA.getPlanes(), shapeA.m_faces.m_size, nearestOnAinA, supportingFace);
        faceIdA = static_cast<hkUint32>(supportingFace);

        int minAngleA;
        shapeA.hknpConvexPolytopeShape::getFaceInfo(faceIdA, planeAinA, minAngleA);
        cvxCache->m_normal.pack(normalWorld);
        cvxCache->m_angularTim = static_cast<hkUint8>(hknpCvxCollisionProcessHelper::calcAngTim(minAngleA, planeAinA,
            normalInA));

        cvxCache->m_faceIndices = static_cast<hkUint16>(faceIdA);
    }

FACE_INTERSECT:
    {
        hkVector4f planeAinAMem;
        hkcdVertex vAInMemory[16];
        int numVerticesA = shapeA.getFaceVertices(faceIdA, planeAinAMem, vAInMemory);

        // Select the vertices of face A inside the quad edge planes.
        hkUint8 selectedVertices[16];
        hkSimdFloat32 vertexDistanceToPlane[16];
        int numSelectedVertices = 0;
        int newMask = 0;
        hkSimdFloat32 minEdgeDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        hkSimdFloat32 minDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        int closestPoint = -1;
        // Q14: Start the output pointer on a nonempty face and advance the mask before the index.
        int bit = 1, index = 0;
        if (index < numVerticesA)
        {
            hkUint8* selectedVertex = selectedVertices;
            for (; index < numVerticesA; bit += bit, ++index)
            {
                hkVector4f p = vAInMemory[index];
                hkSimdFloat32 vdtop = normalInA.dot4xyz1(p);
                hkSimdFloat32 absVdtop;
                absVdtop.setAbs(vdtop);

                hkVector4f tolerance;
                tolerance.setAll(absVdtop * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() +
                    hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
                hkVector4f edgeDistances0;
                edgeDistances0._setTransformedPos(edgePlanesInA, p);
                hkVector4f edgeDistances1;
                edgeDistances1.setAdd(edgeDistances0, velOffsetOfEdgePlanes);
                hkVector4f edgeDistances;
                edgeDistances.setMin(edgeDistances0, edgeDistances1);
                vertexDistanceToPlane[index] = vdtop;

                if (edgeDistances.allLess<4>(tolerance))
                {
                    if (vdtop.isLess(minDistance))
                    {
                        minDistance = vdtop;
                        closestPoint = numSelectedVertices;
                    }
                    newMask |= bit;
                    *selectedVertex = static_cast<hkUint8>(index);
                    ++numSelectedVertices;
                    ++selectedVertex;
                }
                else
                {
                    minEdgeDistance.setMin(minEdgeDistance, edgeDistances.horizontalMax<4>());
                }
            }
        }

        cvxCache->m_scratch2.m_cvxCvx.m_contactCacheMaxAngTim = 0x33;

        // The original reads before testing the count. With no selection closestPoint is -1,
        // so this reads before the array. The cache then gets 0xff.
        int startVertex = selectedVertices[closestPoint];
        if (numSelectedVertices > 4)
        {
            startVertex = findBestQuad(selectedVertices, numSelectedVertices, &newMask, closestPoint,
                sharedData.m_solverInfo->m_collisionAccuracy, vAInMemory, numVerticesA, vertexDistanceToPlane,
                cvxCache, planeAinA, *cdBodyA.m_transform);
            numSelectedVertices = 4;
            cvxCache->m_scratch2.m_cvxCvx.m_contactCacheMaxAngTim = 5;
        }
        cvxCache->m_startPointIndex = (numSelectedVertices == 4) ? static_cast<hkUint8>(startVertex) :
            static_cast<hkUint8>(0xff);

        // Q14: Copy the final contact count before testing for an empty manifold.
        numContactPoints = numSelectedVertices;
        if (numContactPoints == 0)
        {
            hknpMotionUtil::convertDistanceToLinearTIM(*sharedData.m_solverInfo, minEdgeDistance,
                cvxCache->m_linearTim);
        }
        else
        {
            hkSimdFloat32 radiusA;
            radiusA.load<1>(&shapeA.m_convexRadius);
            hkSimdFloat32 radiusB;
            radiusB.load<1>(&shapeB.m_convexRadius);
            hkSimdFloat32 radiusSum = radiusA + radiusB;
            int oldMask = *cvxCache->getVertexMask();

            manifoldOut->m_numPoints = numSelectedVertices;

            hkSimdFloat32 closestDist = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            for (int i = 0; i < numSelectedVertices; i++)
            {
                int index = selectedVertices[i];
                hkVector4f pos;
                pos.setSubMul(vAInMemory[index], normalInA, vertexDistanceToPlane[index] - radiusB);
                hkSimdFloat32 dist = vertexDistanceToPlane[index] - radiusSum;
                hkVector4f posWs;
                posWs._setTransformedPos(*cdBodyA.m_transform, pos);
                manifoldOut->m_positions[i] = posWs;
                closestDist.setMin(dist, closestDist);
                dist.store<1>(&manifoldOut->m_distances[i]);
            }
            closestDist.store<1>(&manifoldOut->m_minimumDistance);

            int numContactPointsPadded = (numSelectedVertices + 3) & ~3;
            for (int i = numSelectedVertices; i < numContactPointsPadded; i++)
            {
                manifoldOut->m_positions[i] = manifoldOut->m_positions[0];
                manifoldOut->m_distances[i] = manifoldOut->m_distances[0];
            }

            hkVector4f normalWs;
            normalWs._setRotatedDir(cdBodyA.m_transform->getRotation(), normalInA);
            manifoldOut->m_normal = normalWs;
            manifoldOut->m_weldNormal = normalWs;
            manifoldOut->m_numVerticesOfQuad = 0;

            if (origFaceIdA != faceIdA)
            {
                *cvxCache->getVertexMask() = newMask;
                cvxCache->setNumContactPoints(numSelectedVertices, true);
                manifoldOut->m_isNewSurface = 1;
            }
            else if (newMask != oldMask)
            {
                *cvxCache->getVertexMask() = newMask;

                // Move the solver properties of surviving points to their new slots.
                __declspec(align(16)) hkUint8 indexToOldPropertyIndex[16];
                hkString::memCpy16<16>(indexToOldPropertyIndex, minusOne);
                {
                    int oldNum = 0;
                    int index = 0;
                    for (int bit = 1; oldMask; bit += bit, index++)
                    {
                        if (oldMask & bit)
                        {
                            oldMask -= bit;
                            indexToOldPropertyIndex[index] = static_cast<hkUint8>(oldNum++);
                        }
                    }
                }

                __declspec(align(16)) char propertyBuffer[192];
                cvxCache->copySolverProperties(propertyBuffer);

                // Q14: Capture the previous count once before computing both offsets.
                const int oldNumContactPoints = cvxCache->getNumContactPoints();
                hknpContactPointSolverProperties* oldProperties =
                    reinterpret_cast<hknpContactPointSolverProperties*>(propertyBuffer);
                const float* oldDistanceOffset = oldProperties->getDistanceOffsets(oldNumContactPoints);
                const float* oldPrevFrameRhs = oldProperties->getPrevFrameRhs(oldNumContactPoints);

                cvxCache->setNumContactPoints(numSelectedVertices, false);

                float* newImpulses = cvxCache->getImpulsesApplied();
                float* newDistanceOffset = cvxCache->getDistanceOffsets();
                float* newPrevFrameRhs = cvxCache->getPreviousFrameRhs();

                for (int i = 0; i < numSelectedVertices; i++)
                {
                    int oldPropIndex = indexToOldPropertyIndex[selectedVertices[i]];
                    if (oldPropIndex != 0xff)
                    {
                        newImpulses[i] = oldProperties->getImpulsesApplied()[oldPropIndex];
                        newDistanceOffset[i] = oldDistanceOffset[oldPropIndex];
                        newPrevFrameRhs[i] = oldPrevFrameRhs[oldPropIndex];
                    }
                }
            }
        }
    }

END_OF_FUNCTION:
    int numManifoldsGenerated = 0;
    numManifoldsGenerated = setupManifoldAndCvxManifoldCache(tl, sharedData, cdBodyA, cdBodyB,
        delayProcessCallback, numContactPoints, cvxCache, cacheOnPpu, cvxCache->m_qualityFlagsOrTriggerFlags.get(),
        manifoldOut, numManifoldsGenerated);
    return numManifoldsGenerated;
}
