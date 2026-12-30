// Q14: Use the constructor-free vector and transform types.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include <intrin.h>
#include "hkAabb16.h"

// src: PC_PDB_2019 0x14176c2c0
// Written after the Havok 2014.1.0 SDK headers for the math and block-stream types; the hknp
// layouts below are the recorded member layouts at their offsets.
// Our names include CompositeTimerScope, expandForSweep, expandMovingAabb, filterHits,
// collectLeaf, decodeLeafShapeTags, the unnamed virtual slots, descriptive enum labels
// and intermediate variables absent from the symbol record.
// Q14: Keep the small helper bodies visible to this caller, including both timer destructors.

class hknpBody;
class hknpShape;
struct hknpCdBody;
struct hknpCdBodyBase;
class hknpCollideTimers;
struct hknpCsContactJacInjector;
struct hknpJacobianConsumer;
struct hknpManifold;
class hknpSimulationThreadContext;
class hknpModifierSharedData;
class hknpInternalCollideSharedData;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
struct hknpCompositeCollisionCache;
struct hknpShapeCollector;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpAabbQuery;
struct hknpCollisionQueryContext;
struct hknpCvxCompositeKeysTimers;
struct hknpReuseContactCacheTimers;
struct hknpQueryAabbTimers;
class hknpTriangleShape;
class hkThreadLocalBlockStreamAllocator;

// Q14: stand-in for the library's relative array (inline accessors)
template <class TRelArrayType> class hkRelArray
{
  public:
    inline TRelArrayType* begin() { return reinterpret_cast<TRelArrayType*>(reinterpret_cast<char*>(this) + m_offset); }

    unsigned short m_size;
    unsigned short m_offset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        QUERY_TYPE_5 = 5
    };
};

struct hknpCollisionCacheDestructReason
{
    enum Enum
    {
        REASON_0 = 0
    };
};

extern hkVector4f xmm_3f8000003f8000003f8000003f800000;

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle)
        : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle)
    {
    }
};

struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& handle)
        : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(handle)
    {
    }
};

class hknpBodyQuality
{
  public:
    int m_priority;
    enum FlagsEnum
    {
        ENABLE_NEIGHBOR_WELDING = 0x80,
        ENABLE_CONTACT_CACHING = 0x400
    };
    hkFlags<FlagsEnum, hkUint32> m_supportedFlags;
    hkFlags<FlagsEnum, hkUint32> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

struct hknpCollisionFlags : public hkFlags<void, int>
{
    __forceinline hknpCollisionFlags() {}
    __forceinline explicit hknpCollisionFlags(const int& flags) : hkFlags<void, int>(flags) {}
};

class hknpSurfaceVelocity;
class hknpMaterial
{
  public:
    const char* m_name;                                              // 00
    hkUint32 m_isExclusive;                                          // 08
    hknpCollisionFlags m_flags;                                      // 0c
    hkUint8 m_triggerType;                                           // 10
    hkUint8 m_triggerManifoldTolerance;                              // 11
    hkHalf m_dynamicFriction;                                        // 12
    hkHalf m_staticFriction;                                         // 14
    hkHalf m_restitution;                                            // 16
    hkUint8 m_frictionCombinePolicy;                                 // 18
    hkUint8 m_restitutionCombinePolicy;                              // 19
    hkHalf m_weldingTolerance;                                       // 1a
    float m_maxContactImpulse;                                       // 1c
    float m_fractionOfClippedImpulseToApply;                         // 20
    hkUint8 m_massChangerCategory;                                   // 24
    hkHalf m_massChangerHeavyObjectFactor;                           // 26
    hkHalf m_softContactForceFactor;                                 // 28
    hkHalf m_softContactDampFactor;                                  // 2a
    hkUint8 m_softContactSeperationVelocity;                         // 2c
    hknpSurfaceVelocity* m_surfaceVelocity;                                         // 30
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance; // 38
    hkUint64 m_userData;                                             // 40
    hkBool m_isShared;                                               // 48
};

class hknpBody
{
  public:
    enum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        DONT_USE_NMP_FLAGS = 0x1400,
        DONT_REUSE_CONTACT_CACHE = 0x2000
    };

    __forceinline const hkTransform& getTransform() const { return m_transform; }

    hkTransform m_transform;                             // 00
    hknpCollisionFlags m_flags;                          // 40
    hkUint32 m_collisionFilterInfo;                      // 44
    const hknpShape* m_shape;                            // 48
    hkAabb16 m_aabb;                                     // 50
    hknpBodyId m_id;                                     // 60
    hknpBodyId m_nextAttachedBodyId;                     // 64
    hkUint32 m_motionId;                                 // 68
    hkUint32 m_broadPhaseId;                             // 6c
    hknpMaterialId m_materialId;                         // 70
    hkUint8 m_qualityId;                                 // 72
    hkUint8 m_timAngle;                                  // 73
    hkUint16 m_maxTimDistance;                           // 74
    hkUint16 m_maxContactDistance;                       // 76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId; // 78
    hkHalf m_radiusOfComCenteredBoundingSphere;          // 7c
    hkUint8 m_spuFlags;                                  // 7e
    hkUint8 m_shapeSizeDiv16;                            // 7f
    hkPackedUnitVector<4> m_motionToBodyRotation;        // 80
    hkUint64 m_userData;                                 // 88
};

// hknpMotion.h
class hknpMotion
{
  public:
    __forceinline const hkVector4& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }

    __forceinline void _getAngularVelocity(hkVector4& angVelWorldOut) const
    {
        angVelWorldOut._setRotatedDir(m_orientation, m_angularVelocity);
    }

    __forceinline void _getPointVelocity(hkVector4Parameter position, hkVector4& velOut) const
    {
        hkVector4 relPos;
        relPos.setSub(position, getCenterOfMassInWorld());
        hkVector4 angVelWorld;
        _getAngularVelocity(angVelWorld);
        hkVector4 vel;
        vel.setCross(angVelWorld, relPos);
        vel.add(m_linearVelocity);
        velOut = vel;
    }

    hkVector4 m_centerOfMassAndMassFactor;         // 00
    hkQuaternion m_orientation;                    // 10
    hkHalf m_inverseInertia[4];                    // 20
    hknpBodyId m_firstAttachedBodyId;              // 28
    hkUint32 m_solverId;                           // 2c
    hkHalf m_linearVelocityCage[3];                // 30
    hkHalf m_integrationFactor;                    // 36
    hkUint16 m_motionPropertiesId;                 // 38
    hkHalf m_maxLinearAccelerationDistancePerStep; // 3a
    hkHalf m_maxRotationToPreventTunneling;        // 3c
    hkUint8 m_cellIndex;                           // 3e
    hkUint8 m_spaceSplitterWeight;                 // 3f
    hkVector4 m_linearVelocity;                    // 40
    hkVector4 m_angularVelocity;                   // 50
    hkVector4 m_previousStepLinearVelocity;        // 60
    hkVector4 m_previousStepAngularVelocity;       // 70
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
};

struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

class hkcdVertex : public hkVector4f
{
  public:
    __forceinline void assign(const hkVector4f& p) { m_quad = p.m_quad; }
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    unsigned int m_key;
    int m_size;
};

class hknpShapeKeyMask;
class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
  public:
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 1,
        IS_CONVEX_POLYTOPE_SHAPE = 2,
        IS_COMPOSITE_SHAPE = 4,
        IS_HEIGHT_FIELD_SHAPE = 8,
        USE_SINGLE_POINT_MANIFOLD = 0x10,
        IS_INTERIOR_TRIANGLE = 0x20,
        SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
        USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
        USE_SMALL_FACE_INDICES = 0x100,
        NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
        SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
        IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
        IS_QUAD_SHAPE = 0x1000
    };
    struct GetShapeKeysConfig
    {
        GetShapeKeysConfig() : m_mask(0), m_levelOfDetail(0) {}
        hknpShapeKeyPath m_parentShapeKeyPath;
        const hknpShapeKeyMask* m_mask;
        int m_levelOfDetail;
    };

    virtual ~hknpShape();
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertexBuffer) const;
    virtual void convertVertexIdsToVertices(const unsigned char* ids, int numIds, hkcdVertex* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, hkcdVertex* vertexBufferOut) const;
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint, const void* gskCache,
                                  bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& queryBody, float maxDistance, int vertexIdOffset,
                                          void* contactPointsOut) const;
    virtual void* createShapeKeyMask() const;
    virtual void unknown098();
    virtual int getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey,
                             const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
    virtual void castRayImpl();
    virtual void queryPointImpl();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& cdBody, int detail) const;

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
  public:
    // Q14: Align both relative arrays themselves so the derived classes keep their recorded offsets.
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
  public:
    struct Face
    {
        unsigned short m_firstIndex;
        unsigned char m_numIndices;
        unsigned char m_minHalfAngle;
    };

    __declspec(align(16)) hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
  public:
    // Q14: stand-in body for the triangle vertex and plane setup
    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
    {
        hkcdVertex* __restrict verts = m_vertices.begin();
        hkVector4f* __restrict planes = m_planes.begin();

        hkVector4f normal;
        hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
        hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
        normal.setXYZ_W(normal, -a.dot<3>(normal));
        normal.mul(invNormalLen);

        verts[0].assign(a);
        verts[1].assign(b);
        verts[2].assign(c);
        verts[3].assign(d);
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(3);

        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
    }
};

struct hknpShapeTagCodec
{
    virtual ~hknpShapeTagCodec();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
                                           const hknpShape* shape, hknpQueryFilterData* filterData) const;
    virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
                        const hknpShape* shape, const hknpShape* shape2, unsigned int key, const hknpShape* shape3,
                        hknpQueryFilterData* filterData) const;
};

// Q14: stand-in for the decoding of a collected leaf's shape tag path; its arguments are read once before the path loop
inline void decodeLeafShapeTags(const hknpShapeTagCodec* codec, const struct hknpShapeTagPathEntry* path, int pathSize,
                                const hknpBody* body, const hknpShape* rootShape, unsigned short shapeTag,
                                const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* shape,
                                hknpQueryFilterData* filterData);

class hknpWeldingModifier;
class hknpCollisionDetector;
class hknpCollisionFilter;
class hknpModifier
{
  public:
    enum FunctionType
    {
        FUNCTION_POST_COMPOSITE_QUERY_AABB = 7,
        FUNCTION_MAX = 10
    };

    virtual void unknown00() = 0;
    virtual void getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback() = 0;
    virtual void manifoldProcessCallback() = 0;
    virtual void manifoldDestroyedCallback() = 0;
    virtual void postContactJacobianSetup() = 0;
    virtual void postContactJacobianReused() = 0;
    virtual void postContactSolve() = 0;
    virtual void postContactImpulseClipped() = 0;
    virtual void postConstraintExport() = 0;
    virtual int postCompositeQueryAabb(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                       const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                                       const hknpShapeQueryInfo& targetShapeInfo, unsigned int* keys, int numKeys,
                                       int keysCapacity) = 0; // 50
};

// hknpConstraintSolver.h
class hknpConstraintSolver : public hkReferencedObject
{
  public:
    virtual void allocateTemps() = 0;
    virtual void solveJacobians() = 0;
    virtual void getContactSolverType() = 0;
    virtual void createInjectors() = 0;
    virtual void destroyInjectors() = 0;
    virtual void bindInjectors() = 0;
    virtual void flushInjectors() = 0;
    virtual void initInjector() = 0;
    virtual void setMergeFriction() = 0;
    virtual void injectJacobian() = 0;
    virtual void initConstants() = 0;
    virtual void hintUsingSameBodies() = 0;
    virtual void flushJacobians(hknpCsContactJacInjector* jacInjector) = 0; // 80
};

// hknpModifierManager.h
class hknpModifierManager
{
  public:
    // Q14: Combine the two material flags and both body flags before adding the global flags.
    __forceinline hknpCollisionFlags getCombinedBodyRootFlags(const hknpMaterial* materials, const hknpCdBodyBase& cdBodyA,
                                                              const hknpCdBodyBase& cdBodyB) const
    {
        hknpCollisionFlags flags(materials[cdBodyB.m_body->m_materialId.value()].m_flags.get() |
                                 materials[cdBodyA.m_body->m_materialId.value()].m_flags.get() |
                                 cdBodyB.m_body->m_flags.get() | cdBodyA.m_body->m_flags.get());
        flags.orWith(m_globalBodyFlags.get());
        return flags;
    }

    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags; // 00
        hknpModifier* m_modifier;           // 08
    };

    struct ModifierEntries
    {
        int m_allEnablingFlags;     // 00
        int m_numModifiers;         // 04
        ModifierEntry m_entries[8]; // 08
    };

    ModifierEntries m_modifiersPerFunction[hknpModifier::FUNCTION_MAX]; // 000
    hknpWeldingModifier* m_neighborWeldingModifier;                     // 550
    hknpWeldingModifier* m_motionWeldingModifier;                       // 558
    hknpWeldingModifier* m_triangleWeldingModifier;                     // 560
    hknpConstraintSolver* m_constraintSolvers[8];                       // 568
    hknpCollisionDetector* m_collisionDetectors[8];                     // 5a8
    hknpCollisionFilter* m_collisionFilter;                             // 5e8
    hknpCollisionFlags m_globalBodyFlags;                               // 5f0
    hkUint8 m_globalBodyFlagCounts[32];                                 // 5f4
};

struct hknpWorld;
struct hknpMotionProperties;
struct hknpDeactivationThreadData;
struct hknpSolverStepInfo;
struct hknpDeactivationStepInfo;
struct hknpSpaceSplitterData;

class hknpInplaceTriangleShape
{
  public:
    // Q14: Align the in-place triangle storage to a vector boundary.
    __declspec(align(16)) hkUint8 m_buffer[240];
};

class hknpSimulationThreadContext
{
  public:
    hkPadSpu<hknpWorld*> m_world;
    hkPadSpu<const hknpBodyQuality*> m_qualities;
    hkPadSpu<unsigned int> m_numQualities;
    hkPadSpu<const hknpMaterial*> m_materials;
    hkPadSpu<unsigned int> m_numMaterials;
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkPadSpu<hknpShapeTagCodec*> m_shapeTagCodec;
    int m_contactSolverType;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hkPadSpu<hknpTriangleShape*> m_triangleShapePrototypes[2];
    hkPadSpu<hknpDeactivationThreadData*> m_deactivationData;
    hkPadSpu<hknpSolverStepInfo*> m_solverStepInfo;
    hkPadSpu<hknpDeactivationStepInfo*> m_deactivationStepInfo;
    hkPadSpu<void*> m_cellIdxToGlobalSolverId;
    hkPadSpu<hknpSpaceSplitterData*> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
};

class hknpModifierSharedData
{
  public:
    hkPadSpu<void*> m_lastFrameContactData;
    hkPadSpu<class hknpSpaceSplitter*> m_spaceSplitter;
    hkPadSpu<hkUint32> m_spaceSplitterSize;
    hkPadSpu<const hknpSolverInfo*> m_solverInfo;
    hkSimdFloat32 m_collisionTolerance;
};

class hknpInternalCollideSharedData : public hknpModifierSharedData
{
  public:
};

class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator
{
};

namespace hkBlockStreamBase
{
class Stream;
class Range;

struct Block
{
    hkUint32 m_numElementsAndBytesUsed;
    int m_blockIndexInStream;
    Block* m_next;
    hkBlockStreamAllocator* m_allocator;
    Stream* m_blockStream;
    enum
    {
        BLOCK_DATA_SIZE = 4064
    };
    hkUint8 m_data[BLOCK_DATA_SIZE];
    __forceinline hkUint8* begin() { return m_data; }
};

class Stream
{
  public:
    hkBlockStreamAllocator* m_allocator;            // 00
    int m_numTotalElements;                         // 08
    Stream* m_blockStreamPpu;                       // 10
    hkBool m_partiallyFreed;                        // 18
    hkBool m_zeroNewBlocks;                         // 19
    hkBool m_isLocked;                              // 1a
    hkBool m_spuWronglySentConsumedBlockStreamBack; // 1b
    hkInplaceArrayAligned16<Block*, 24> m_blocks;   // 20
};

class Reader
{
  public:
    // Q14: stand-in bodies for the block stream reader, consumer and writer accessors
    inline const void* access() { return m_currentByteLocation; }

    const Block* m_currentBlock;
    const char* m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks;
    int m_numElementsToReadInThisBlock;
};

class Consumer : public Reader
{
  public:
    Stream* m_blockStream;
    int m_numElementsToFreeInThisBlock;
    hkThreadLocalBlockStreamAllocator* m_allocator;

    void setToRange(hkThreadLocalBlockStreamAllocator* allocator, Stream* stream, Stream* stream2, const Range* range);

  protected:
    const void* freeAndAdvanceToNewBlock();

  public:
    inline const void* consumeAndAccessNext(int thisElemSize)
    {
        int numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
        const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
        m_numElementsToReadInThisBlock = numElementsToReadInThisBlock;
        if (numElementsToReadInThisBlock > 0)
        {
            m_currentByteLocation = nextLocation;
            return nextLocation;
        }
        else
        {
            return freeAndAdvanceToNewBlock();
        }
    }
};

class RandomAccessConsumer
{
  public:
    Stream* m_blockStream;
    int m_debugOffset;
    hkThreadLocalBlockStreamAllocator* m_allocator;
    Block* m_currentBlock;
    int m_numElementsToFreeInCurrentBlock;

    inline void consume(Block* block, int offset)
    {
        if (block == m_currentBlock)
        {
            ++m_numElementsToFreeInCurrentBlock;
        }
        else
        {
            if (m_currentBlock)
            {
                consumeCurrentBlock();
            }
            m_currentBlock = block;
            m_numElementsToFreeInCurrentBlock = 1;
        }
        m_debugOffset = offset;
    }

  protected:
    void consumeCurrentBlock();

  public:
};

class Writer
{
  public:
    Stream* m_blockStream;
    Block* m_currentBlock;
    int m_currentByteLocation;
    int m_currentBlockNumElems;
    hkThreadLocalBlockStreamAllocator* m_tlAllocator;
    hkBool m_finalized;
    int m_accessSize;

  protected:
    void* allocateAndAccessNewBlock();

  public:
    inline void* reserveBytes(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        if (nextLocation <= Block::BLOCK_DATA_SIZE)
        {
            return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
        }
        else
        {
            return allocateAndAccessNewBlock();
        }
    }
    inline void advance(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        int numElements = m_currentBlockNumElems + 1;
        m_currentByteLocation = nextLocation;
        m_currentBlockNumElems = numElements;
    }
};

class Range
{
  public:
    Block* m_startBlock;
    unsigned short m_startByteLocation;
    unsigned short m_startBlockNumElements;
    int m_numElements;
};
}

struct hknpCollisionCache;

// Q14: Use typed reserve and consume operations over the byte stream.
template <typename T> class hkBlockStream : public hkBlockStreamBase::Stream
{
  public:
    class Consumer : public hkBlockStreamBase::Consumer
    {
      public:
        __forceinline const T* access() { return (const T*)hkBlockStreamBase::Consumer::access(); }
        __forceinline const T* consumeAndAccessNext(int size)
        {
            return (const T*)hkBlockStreamBase::Consumer::consumeAndAccessNext(size);
        }
        __forceinline const T* consumeAndAccessNext(const T* __restrict data)
        {
            return consumeAndAccessNext(data->getSizeInBytes());
        }
    };
    class Writer : public hkBlockStreamBase::Writer
    {
      public:
        template <typename U> __forceinline U* reserve() { return (U*)hkBlockStreamBase::Writer::reserveBytes(sizeof(U)); }
        template <typename U> __forceinline U* reserve(int bytes)
        {
            return (U*)hkBlockStreamBase::Writer::reserveBytes(bytes);
        }
    };
};

class hknpCollisionCacheConsumer : public hkBlockStream<hknpCollisionCache>::Consumer
{
};
class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer
{
};
class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

struct hknpJacobianConsumer : public hkBlockStreamBase::RandomAccessConsumer
{
};

struct hknpCsContactJacInjector
{
};

struct hknpCollisionCacheType
{
    enum Enum
    {
        SET_SHAPE_KEY_A = 2,
        SHAPE_KEY_ARRAY = 6
    };
};

struct hknpCollisionCache
{

    __forceinline void init(hknpCollisionCacheType::Enum type, int bytes)
    {
        m_type = type;
        m_sizeDiv16 = (hkUint8)(bytes >> 4);
        m_scratch = 0;
        m_linearTim = 0;
        m_qualityFlagsOrTriggerFlags.clear();
    }

    __forceinline int getSizeInBytes() const { return m_sizeDiv16 << 4; }

    hknpBodyId m_bodyA;                                                         // 00
    hknpBodyId m_bodyB;                                                         // 04
    hkEnum<hknpCollisionCacheType::Enum, hkUint8> m_type;                       // 08
    hkUint8 m_sizeDiv16;                                                        // 09
    hkUint16 m_scratch;                                                         // 0a
    hkUint16 m_linearTim;                                                       // 0c
    hkFlags<hknpBodyQuality::FlagsEnum, hkUint16> m_qualityFlagsOrTriggerFlags; // 0e
};

struct hknpCompositeCollisionCache : hknpCollisionCache
{
    unsigned int m_numHits;
    unsigned char m_nmpTimeToLive;
    unsigned char m_contactCacheAngularTim;
    unsigned short m_contactCacheLinearTim;
    unsigned char m_levelOfDetail;
    hkBlockStreamBase::Range m_childCacheRange;
};

struct hknpCollisionShapeKeyArrayCache : hknpCollisionCache
{
    int32_t m_capacity;
    int32_t m_numKeys;
    unsigned int m_firstKey;
    static hknpCollisionShapeKeyArrayCache* construct(const unsigned int* keys, int numKeys,
                                                      hknpCollisionCacheWriter* writer);
};

struct hknpGskCollisionCache : hknpCollisionCache
{
    struct Cache
    {
        hkUint8 m_vertexIds[4];
        hkUint8 m_dimAb;
    } m_gskCache;
    hkUint8 m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    hkUint32 m_propertyOffsets;
    hkUint32 m_separatingNormal;
};

struct hknpManifoldCollisionCache : hknpGskCollisionCache
{
    uint32_t m_manifoldSolverInfo;
    uint32_t m_collisionFlags;
    hkBlockStreamBase::Block* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    unsigned short m_friction;
    unsigned short m_staticFrictionExtra;
    unsigned short m_restitution;
    unsigned short m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    uint32_t m_scratch2;
    hkVector4f m_integratedFrictionRhs;
    void fireManifoldDestroyed(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                               const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
                               hknpCollisionCacheDestructReason::Enum reason);
};

struct hknpMotionUtil
{
    static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
                                   const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                   hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out,
                                   hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    explicit hknpQueryFilterData(const hknpBody& body)
        : m_materialId(body.m_materialId), m_collisionFilterInfo(body.m_collisionFilterInfo), m_userData(body.m_userData)
    {
    }

    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionQuery
{
    hkPadSpu<const void*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;

    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hknpAabbQuery() { m_aabb.setEmpty(); }

    hkAabb m_aabb;
};

struct hknpQueryAabbNmpUtil
{
    static bool checkNmpStillValid(const hkAabb& aabb, const hkAabb& other, unsigned char* __restrict data);
};

// src: PC_PDB_2019 0x1417c46a0 hkAabbUtil::calcMinGap
hkSimdFloat32 hknpQueryAabbNmpUtil_calcTIMWithNmp(const hkAabb& innerAabb, const hkAabb& outerAabb);

struct hknpShapeTagPathEntry
{
    unsigned short m_shapeTag;
    const hknpShape* m_parentShape;
    unsigned int m_shapeKey;
    const hknpShape* m_shape;
};

inline void decodeLeafShapeTags(const hknpShapeTagCodec* codec, const hknpShapeTagPathEntry* path, int pathSize,
                                const hknpBody* body, const hknpShape* rootShape, unsigned short shapeTag,
                                const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* shape,
                                hknpQueryFilterData* filterData)
{
    for (int i = 0; i < pathSize; ++i)
    {
        codec->decode(path[i].m_shapeTag, hknpCollisionQueryType::QUERY_TYPE_5, body, rootShape, path[i].m_parentShape,
                      path[i].m_shapeKey, path[i].m_shape, filterData);
    }
    codec->decode(shapeTag, hknpCollisionQueryType::QUERY_TYPE_5, body, rootShape, parentShape, shapeKey, shape,
                  filterData);
}

template <class TTagPathEntry, int TCapacity> class hkFixedInplaceArray
{
  public:
    hkFixedInplaceArray() { m_size = 0; }
    void clear() { m_size = 0; }

    TTagPathEntry m_data[TCapacity];
    int m_size;
};

struct hknpShapeCollector
{
    hknpShapeCollector(hknpTriangleShape* triangleShapePrototype) : m_triangleShapePrototype(triangleShapePrototype) {}

    // Q14: stand-ins for hknpShapeCollector::reset (0x1402808b0) and hknpShapeCollector::prepareShape (0x140280620), inlined twice here
    inline void reset(const hkTransformf& transform, int numTriangles)
    {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.m_key = 0xffffffff;
        m_parentShapeKeyPath.m_size = 0;
        m_transformOut = transform;
        // Q14: Copy the scale before clearing the tag path.
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_shapeTagPath.clear();
        m_flags = 8;
        if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(),
                                                             hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        {
            m_flags |= 4;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(),
                                                       hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                m_flags |= 1;
            }
        }
        for (int i = 0; i < numTriangles; ++i)
        {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index)
    {
        if ((m_flags & 0x10) != 0)
        {
            // Q14: Keep the prototype, vertex index and flags local. The vertex and plane arrays are separate.
            hknpTriangleShape* __restrict triangleShape = m_triangleShapePrototype;
            unsigned short trianglesFlags = m_trianglesFlags[index];
            const int vertexIndex = index * 4;
            triangleShape->_setVertices(m_vertices[vertexIndex], m_vertices[vertexIndex + 1], m_vertices[vertexIndex + 2],
                                        m_vertices[vertexIndex + 3]);

            triangleShape->m_flags.setAll(trianglesFlags);
            triangleShape->m_convexRadius = m_convexRadius;
            triangleShape->m_userData = m_parentShape->m_userData;
            if ((trianglesFlags & hknpShape::IS_QUAD_SHAPE) == 0)
            {
                hkcdVertex* verts = triangleShape->m_vertices.begin();
                verts[3] = verts[0];
            }
            m_shapeOut = triangleShape;
            m_shapeTagOut = m_shapeTags[index];
        }
        else
        {
            m_shapeTagOut = m_shapeTags[0];
        }
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
    {
        // Q14: Initialize scale before the shape pointers, then flags before the radius.
        m_shapeScaleOffset.setZero();
        m_shapeScale = xmm_3f8000003f8000003f8000003f800000;
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext()
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(0), m_targetTriangle(0), m_externallyAllocatedTriangles(1)
    {
    }
    // Q14: Inline the conditional release for the externally supplied triangles.
    __forceinline ~hknpCollisionQueryContext()
    {
        if (!m_externallyAllocatedTriangles)
        {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }

    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpSetShapeKeyACollisionCache : hknpCollisionCache
{
    // In a shape-key record the first body ID holds the key.
    __forceinline unsigned int getShapeKeyA() const { return m_bodyA.valueUnchecked(); }
    __forceinline void setShapeKeyA(unsigned int key) { m_bodyA = hknpBodyId(key); }
    unsigned int m_numHitsShapeKeyA;
    hkUint8 m_nmpTimeToLive;
    hknpMaterialId m_materialIdA;
    hkUint16 m_contactCacheLinearTim;
    hkUint8 m_contactCacheAngularTim;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
    hkAabb m_expandedAABB;
};

class hkMonitorStream
{
  public:
    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;

        __forceinline void setTime() { m_time0 = (TimerValue)__rdtsc(); }

        static __forceinline TimerValue subtract(TimerValue a, TimerValue b)
        {
            if (b > a) // wrap around
            {
                return a + (TimerValue(-1) - b);
            }
            else
            {
                return a - b;
            }
        }

        __forceinline TimerCommand& operator+=(const TimerCommand& rhs)
        {
            m_time0 += rhs.m_time0;
            m_time1 += rhs.m_time1;
            return *this;
        }
    };

    struct MultiTimerCommand
    {
        TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
};

__forceinline void hkAppendScopeToMultiTimer(hkMonitorStream::MultiTimerCommand* multiTimer,
                                             const hkMonitorStream::TimerCommand* scopeTime)
{
    multiTimer->m_timerCommand += *scopeTime;
    ++multiTimer->m_callCount;
}

struct hknpCheckContactCacheTimers
{
    hkMonitorStream::MultiTimerCommand m_checkContactCache; // 00
    hkUint32 m_maxRotationExceeded;                         // 18
    hkUint32 m_maxPositionExceeded;                         // 1c
};

struct hknpReuseContactCacheTimers
{
    hkMonitorStream::MultiTimerCommand m_reuseContactCache; // 00
    hkUint32 m_compositeNumCachesReused;                    // 18
};

struct hknpCvxCvxCollideTimers
{
    hkMonitorStream::MultiTimerCommand m_CvxCvx; // 00
    hkMonitorStream::MultiTimerCommand m_Gsk;    // 18
    hkUint32 m_rerunGskBecauseOfNormal;          // 30
    hkUint32 m_skippedSinceNoPredictedHit;       // 34
};

struct hknpCvxCvxDetectorTimers
{
    hkMonitorStream::MultiTimerCommand m_CvxCvx;     // 00
    hknpCheckContactCacheTimers m_checkCacheTimers;  // 18
    hknpReuseContactCacheTimers m_reuseContactCache; // 38
    hknpCvxCvxCollideTimers m_cvxCvxTimers;          // 58
    hkMonitorStream::MultiTimerCommand m_buildJac;   // 90
};

struct hknpSdfDetectorTimers
{
    hkMonitorStream::MultiTimerCommand m_Sdf;      // 00
    hkMonitorStream::MultiTimerCommand m_buildJac; // 18
};

struct hknpQueryAabbTimers
{
    hkMonitorStream::MultiTimerCommand m_queryAabb; // 00
    hkMonitorStream::MultiTimerCommand m_sort;      // 18
    hkUint32 m_numHits;                             // 30
};

struct hknpCvxCompositeKeysTimers : public hknpCheckContactCacheTimers
{
    hkMonitorStream::MultiTimerCommand m_getData;          // 20
    hkMonitorStream::MultiTimerCommand m_getLeafShapes;    // 38
    hkMonitorStream::MultiTimerCommand m_createNewCache;   // 50
    hknpCvxCvxCollideTimers m_cvxCvxTimers;                // 68
    hkMonitorStream::MultiTimerCommand m_CvxVsPlane;       // a0
    hkMonitorStream::MultiTimerCommand m_buildJac;         // b8
    hkMonitorStream::MultiTimerCommand m_weldingModifier;  // d0
    hkMonitorStream::MultiTimerCommand m_processModifiers; // e8
};

struct hknpCvxCompositeTimers
{
    hkMonitorStream::MultiTimerCommand m_CvxVsComposite;   // 00
    hknpQueryAabbTimers m_queryAabbTimers;                 // 18
    hknpReuseContactCacheTimers m_reuseContactCacheTimers; // 50
    hknpCheckContactCacheTimers m_checkCacheTimers;        // 70
    hknpCvxCompositeKeysTimers m_cvxCompositeKeysTimers;   // 90
};

struct hknpCompositeCompositeTimers
{
    hkMonitorStream::MultiTimerCommand m_CompositeVsComposite;
    hkMonitorStream::MultiTimerCommand m_checkAndQueryAabb;
    hknpQueryAabbTimers m_queryAabbTimers;
    hknpCheckContactCacheTimers m_checkCacheTimers;
    hknpCvxCompositeKeysTimers m_cvxCompositeKeysTimers;
    hknpReuseContactCacheTimers m_reuseContactCacheTimers;
};

class hknpCollideTimers
{
  public:
    hknpCvxCvxDetectorTimers m_cvxCvxTimers;     // 000
    hknpSdfDetectorTimers m_sdfTimers;           // 0a8
    hknpCvxCompositeTimers m_cvxCompositeTimers; // 0d8
    hknpCompositeCompositeTimers m_compositeCompositeTimers;
    hkBool m_enabled;
};

class hkMultiTimerScopeHelper
{
  public:
    __forceinline hkMultiTimerScopeHelper(hkMonitorStream::MultiTimerCommand* timer) : m_timer(timer)
    {
        if (m_timer->m_timerCommand.m_time1 == 0)
        {
            m_scopeTime.setTime();
        }
    }

    __forceinline ~hkMultiTimerScopeHelper()
    {
        if (m_timer->m_timerCommand.m_time1 == 0)
        {
            hkMonitorStream::TimerCommand curTime;
            curTime.setTime();
            curTime.m_time0 = hkMonitorStream::TimerCommand::subtract(curTime.m_time0, m_scopeTime.m_time0);
            curTime.m_time1 = 0;
            hkAppendScopeToMultiTimer(m_timer, &curTime);
        }
    }

    hkMonitorStream::MultiTimerCommand* m_timer;
    hkMonitorStream::TimerCommand m_scopeTime;
};
// Q14: Hold the enclosing timer collection for the outer scope to avoid spilling a subobject pointer.
class CompositeTimerScope
{
  public:
    __forceinline CompositeTimerScope(hknpCollideTimers* timer) : m_timer(timer)
    {
        if (m_timer->m_compositeCompositeTimers.m_CompositeVsComposite.m_timerCommand.m_time1 == 0)
        {
            m_scopeTime.setTime();
        }
    }

    __forceinline ~CompositeTimerScope()
    {
        if (m_timer->m_compositeCompositeTimers.m_CompositeVsComposite.m_timerCommand.m_time1 == 0)
        {
            hkMonitorStream::TimerCommand curTime;
            curTime.setTime();
            curTime.m_time0 = hkMonitorStream::TimerCommand::subtract(curTime.m_time0, m_scopeTime.m_time0);
            curTime.m_time1 = 0;
            hkAppendScopeToMultiTimer(&m_timer->m_compositeCompositeTimers.m_CompositeVsComposite, &curTime);
        }
    }

    hknpCollideTimers* m_timer;
    hkMonitorStream::TimerCommand m_scopeTime;
};
struct hknpConvexCompositeCollisionDetector
{
    static unsigned short getMaximumLinearTim(const hknpSolverInfo* solverInfo, const hknpCdBody* cdBodyA,
                                              const hknpCdBody* cdBodyB);
    static int queryAabbWithNmp(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                                const hknpShapeQueryInfo& shapeInfoA, const hknpShape& shapeIn,
                                const hknpShapeQueryInfo& shapeInfoB, const hknpQueryFilterData& filterData,
                                hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* __restrict aabb,
                                hknpQueryAabbTimers* __restrict timers);
    static void collideConvexWithCompositeKeys(
        const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData, const hknpCdBody& cdBodyA,
        hknpCdBody* __restrict cdBodyB, const unsigned int* keys, int keysStriding, int numKeys,
        hknpCollisionShapeKeyArrayCache* keysCache, hknpCollisionCacheConsumer* __restrict srcChildCacheConsumer,
        hknpCollisionCacheWriter* __restrict childCacheWriter, hknpManifold* __restrict manifoldBuffer,
        hknpJacobianConsumer* __restrict jacobianConsumer, hknpCsContactJacInjector* __restrict jacInjector,
        unsigned short* __restrict tim, unsigned int* __restrict angularTim, hknpCvxCompositeKeysTimers* __restrict timers);
    static void reuseConvexWithComposite(
        const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData, const hknpCdBody& cdBodyA,
        hknpCdBody* __restrict cdBodyB, int numKeys, hknpCollisionCacheConsumer* __restrict consumer,
        hknpCollisionCacheWriter* __restrict writer, hknpJacobianConsumer* __restrict jacobianConsumer,
        hknpCsContactJacInjector* __restrict jacInjector, hknpReuseContactCacheTimers* __restrict timers);
};

struct hknpCompositeCollisionDetector
{
    virtual ~hknpCompositeCollisionDetector();
    virtual void collide(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                         hknpCdBody* cdBodyA, const hknpShape* shapeA, hknpCdBody* cdBodyB, const hknpShape* shapeB,
                         hknpCollisionCache* cache, hknpCsContactJacInjector* jacInjector);
    virtual void destructCollisionCache(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                        hknpCollisionCache* cache, hknpCollisionCacheStream* streamA,
                                        hknpCollisionCacheStream* streamB, hknpCdBodyBase* bodyA, hknpCdBodyBase* bodyB,
                                        hknpCollisionCacheDestructReason::Enum reason);
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                         hknpCollisionCache* cache, hknpCollisionCacheStream* streamA,
                                         hknpCollisionCacheStream* streamB, hknpCdBodyBase* bodyA, hknpCdBodyBase* bodyB,
                                         hknpCollisionCacheDestructReason::Enum reason);
};

struct hknpCompositeCompositeCollisionDetector : hknpCompositeCollisionDetector
{
    // the restrict qualifiers follow the decorated name of the debug info
    virtual void collideWithChildren(
        const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData,
        hknpCdBody* __restrict cdBodyA, const hknpShape* shapeA, hknpCdBody* __restrict cdBodyB, const hknpShape* shapeB,
        hknpCompositeCollisionCache* compositeCdCache, hknpCollisionCacheStream* childCdCacheStream,
        hknpCollisionCacheStream* childCdCacheStreamPpu, hknpCollisionCacheWriter* childCdCacheWriter,
        hknpJacobianConsumer* __restrict jacobianConsumer, hknpCsContactJacInjector* __restrict jacInjector,
        hknpCollideTimers* __restrict collideTimers);
};

// Q14: Pass the first sweep vector by value, halve it in place and update the caller's box.
// Keep the shared length calculation and broadcast the angular expansion with setAll.
static __forceinline void expandForSweep(const hknpBodyQuality& quality, hkVector4f linExpansion0inB,
                                         const hkVector4f& linExpansion1inB, const hkSimdFloat32& angExpansion,
                                         hkAabb& expansionAabb)
{
    hkVector4f ang;
    ang.setAll(angExpansion);
    if (quality.m_requestedFlags.anyIsSet(hknpBodyQuality::ENABLE_NEIGHBOR_WELDING))
    {
        hkVector4f halfLength;
        halfLength.setMul(hkVector4f::getConstant<HK_QUADREAL_INV_2>(), linExpansion0inB.length<3>());
        linExpansion0inB.mul(hkVector4f::getConstant<HK_QUADREAL_INV_2>());
        hkVector4f low = linExpansion0inB;
        low.sub(halfLength);
        hkVector4f high = linExpansion0inB;
        high.add(halfLength);
        high.setMax(high, linExpansion1inB);
        low.setMin(low, linExpansion1inB);
        high.add(ang);
        low.sub(ang);
        expansionAabb.m_min.add(low);
        expansionAabb.m_max.add(high);
    }
    else
    {
        hkVector4f low;
        low.setZero();
        low.setMin(low, linExpansion0inB);
        low.setMin(low, linExpansion1inB);
        low.sub(ang);
        expansionAabb.m_min.add(low);
        hkVector4f high;
        high.setZero();
        high.setMax(high, linExpansion0inB);
        high.setMax(high, linExpansion1inB);
        high.add(ang);
        expansionAabb.m_max.add(high);
    }
}

// Q14: Keep modifier filtering together and index the manager directly on each iteration.
static __forceinline void filterHits(const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData,
                                     const hknpAabbQuery& aabbQuery, const hknpShapeQueryInfo& queryShapeInfo,
                                     const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionFlags enablingFlags,
                                     hkArray<unsigned int, hkContainerHeapAllocator>& hits)
{
    hknpModifierManager* modifierManager = tl.m_modifierManager;
    if (modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_COMPOSITE_QUERY_AABB].m_allEnablingFlags &
        enablingFlags.get())
    {
        int numKeys = hits.getSize();
        int i = 0;
        do
        {
            if (modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_COMPOSITE_QUERY_AABB]
                    .m_entries[i]
                    .m_enablingFlags.anyIsSet(enablingFlags.get()))
            {
                numKeys =
                    modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_COMPOSITE_QUERY_AABB]
                        .m_entries[i]
                        .m_modifier->postCompositeQueryAabb(tl, sharedData, aabbQuery, queryShapeInfo, targetShapeInfo,
                                                            hits.begin(), hits.getSize(), hits.getCapacity());
            }
        } while (++i <
                 modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_COMPOSITE_QUERY_AABB].m_numModifiers);
        hits.setSize(numKeys);
    }
}

// Q14: Isolate the moving case. Copy the center before reading the other motion and scale displacement in place.
static __forceinline void expandMovingAabb(const hknpCdBody* cdBodyA, const hknpCdBody* cdBodyB,
                                           const hknpSolverInfo& solverInfo, const hkAabb& aabb,
                                           const hkVector4f& linExpansion0inB, const hkVector4f& linExpansion1inB,
                                           const hkSimdFloat32& angExpansion, hkAabb& bounds)
{
    hkVector4f centerA = cdBodyA->m_motion->getCenterOfMassInWorld();
    hkVector4f velocityB;
    cdBodyB->m_motion->_getPointVelocity(centerA, velocityB);
    hkVector4f displacement;
    displacement._setRotatedInverseDir(cdBodyB->m_body->m_transform.getRotation(), velocityB);
    displacement.mul(solverInfo.m_deltaTime);
    hkVector4f lin0 = linExpansion0inB;
    lin0.sub(displacement);
    hkVector4f lin1 = linExpansion1inB;
    lin1.sub(displacement);
    hkVector4f ang;
    ang.setAll(angExpansion);
    bounds.m_min.setZero();
    bounds.m_min.setMin(bounds.m_min, lin0);
    bounds.m_min.setMin(bounds.m_min, lin1);
    bounds.m_min.sub(ang);
    bounds.m_min.add(aabb.m_min);
    bounds.m_max.setZero();
    bounds.m_max.setMax(bounds.m_max, lin0);
    bounds.m_max.setMax(bounds.m_max, lin1);
    bounds.m_max.add(ang);
    bounds.m_max.add(aabb.m_max);
}

// Q14: Take the body and root once for reset and collection at both sites.
static __forceinline void collectLeaf(const hknpBody* bodyA, const hknpShape* rootShapeA, const unsigned int& shapeKeyA,
                                      hknpShapeCollector& leafShapeCollector)
{
    leafShapeCollector.reset(bodyA->m_transform, 10);
    rootShapeA->getLeafShapes(&shapeKeyA, 1, &leafShapeCollector);
    leafShapeCollector.prepareShape(0);
}

// src: PC_PDB_2019 0x14176c2c0
void hknpCompositeCompositeCollisionDetector::collideWithChildren(
    const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData, hknpCdBody* __restrict cdBodyA,
    const hknpShape* shapeA, hknpCdBody* __restrict cdBodyB, const hknpShape* shapeB,
    hknpCompositeCollisionCache* compositeCdCache, hknpCollisionCacheStream* childCdCacheStream,
    hknpCollisionCacheStream* childCdCacheStreamPpu, hknpCollisionCacheWriter* childCdCacheWriter,
    hknpJacobianConsumer* __restrict jacobianConsumer, hknpCsContactJacInjector* __restrict jacInjector,
    hknpCollideTimers* __restrict collideTimers)
{
    CompositeTimerScope _multiTimerHelper34(collideTimers);
    const hknpCollisionFlags enablingFlags =
        tl.m_modifierManager->getCombinedBodyRootFlags(tl.m_materials, *cdBodyA, *cdBodyB);
    hkSimdFloat32 collisionTolerance;
    collisionTolerance.setMul(sharedData.m_solverInfo->m_collisionTolerance,
                              hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f linExpansion0inB;
    hkSimdFloat32 angExpansion;
    hkVector4f linExpansion1inB;
    hkSimdFloat32 linExpansion;
    hknpMotionUtil::calcSweepExpansion(cdBodyA->m_body, *cdBodyA->m_motion, collisionTolerance, *sharedData.m_solverInfo,
                                       &linExpansion0inB, &linExpansion1inB, &angExpansion, &linExpansion);
    hkAabb expansionAabb;
    expansionAabb.m_min.setZero();
    expansionAabb.m_max.setZero();
    linExpansion0inB._setRotatedInverseDir(cdBodyB->m_body->m_transform.getRotation(), linExpansion0inB);
    linExpansion1inB._setRotatedInverseDir(cdBodyB->m_body->m_transform.getRotation(), linExpansion1inB);
    expandForSweep(*cdBodyA->m_quality, linExpansion0inB, linExpansion1inB, angExpansion, expansionAabb);
    const unsigned int solverIdB =
        cdBodyB->m_motion->m_solverId; // Q14: the partner motion's solver id is read once, before the child loops
    hknpCollisionQueryContext aabbQueryContext;
    aabbQueryContext.m_shapeTagCodec = tl.m_shapeTagCodec;
    hknpCollisionCacheConsumer childCdCacheConsumer;
    childCdCacheConsumer.setToRange(tl.m_heapAllocator, childCdCacheStream, childCdCacheStreamPpu,
                                    &compositeCdCache->m_childCacheRange);
    hknpShapeCollector leafShapeCollector(tl.m_triangleShapePrototypes[0]);
    // Q14: Prime the cursor before starting the key batches.
    const hknpSetShapeKeyACollisionCache* __restrict current =
        (const hknpSetShapeKeyACollisionCache*)childCdCacheConsumer.access();
    hkInplaceArray<unsigned int, 1024, hkContainerHeapAllocator> hits;
    void* manifoldBuffer = hkMemoryRouter::getInstance().stack().fastBlockAlloc(0x8000);
    hknpQueryFilterData decodedShapeTagData;
    unsigned int shapeKeysA[1024];
    unsigned int previousShapeKey = 0xffffffff;
    int numShapeKeys;
    hknpShape::GetShapeKeysConfig config;
    config.m_levelOfDetail =
        cdBodyA->m_rootShape->selectLevelOfDetail(*sharedData.m_solverInfo, *cdBodyB, compositeCdCache->m_levelOfDetail);
    do
    {
        numShapeKeys = cdBodyA->m_rootShape->getShapeKeys(shapeKeysA, 1024, previousShapeKey, config);
        // Q14: Use a pointer-sized index and refresh the stream cursor in the loop increment.
        for (hkLong shapeKeyIndex = 0; shapeKeyIndex < numShapeKeys;
             ++shapeKeyIndex, current = (const hknpSetShapeKeyACollisionCache*)childCdCacheConsumer.access())
        {
            unsigned int shapeKeyA = shapeKeysA[shapeKeyIndex];
            bool foundChildCache = false; // Q14: Keep the result of the merge for the cache branch.
            while (current != 0)
            {
                // Q14: Test equality first and stop at the first key at or beyond the requested key.
                if (current->getShapeKeyA() == shapeKeyA)
                {
                    foundChildCache = true;
                    break;
                }
                if (current->getShapeKeyA() >= shapeKeyA)
                    break;
                int numHitsOld = current->m_numHitsShapeKeyA;
                current = (const hknpSetShapeKeyACollisionCache*)childCdCacheConsumer.consumeAndAccessNext(current);
                if (current != 0 && current->m_type == hknpCollisionCacheType::SHAPE_KEY_ARRAY)
                {
                    current = (const hknpSetShapeKeyACollisionCache*)childCdCacheConsumer.consumeAndAccessNext(current);
                }
                for (int manifoldIndex = 0; manifoldIndex < numHitsOld; ++manifoldIndex)
                {
                    hknpManifoldCollisionCache* manifoldCache = (hknpManifoldCollisionCache*)current;
                    if (manifoldCache->m_sizeDiv16 > 2)
                    {
                        manifoldCache->fireManifoldDestroyed(tl, sharedData, *cdBodyA, *cdBodyB,
                                                             hknpCollisionCacheDestructReason::REASON_0);
                        if (manifoldCache->m_contactJacobianBlock)
                        {
                            jacobianConsumer->consume(manifoldCache->m_contactJacobianBlock,
                                                      manifoldCache->m_contactJacobianOffset);
                        }
                    }
                    current =
                        (const hknpSetShapeKeyACollisionCache*)childCdCacheConsumer.consumeAndAccessNext(manifoldCache);
                }
            }

            // Q14: The current input, child record and key array occupy separate storage.
            // Use the fixed-size quad copy only for the child record.
            hknpSetShapeKeyACollisionCache* __restrict childEntry;
            if (foundChildCache)
            {
                childEntry = childCdCacheWriter->reserve<hknpSetShapeKeyACollisionCache>();
                hkString::memCpy16NonEmpty(childEntry, current, sizeof(*childEntry) / 16);
                int combinedTim = cdBodyA->m_body->m_maxTimDistance + cdBodyB->m_body->m_maxTimDistance;
                int remainingTim = current->m_linearTim - combinedTim;
                childCdCacheConsumer.consumeAndAccessNext(sizeof(hknpSetShapeKeyACollisionCache));
                if (remainingTim > combinedTim)
                {
                    childEntry->m_linearTim = (unsigned short)remainingTim;
                    if (childEntry->m_numHitsShapeKeyA == 0)
                    {
                        childCdCacheWriter->advance(sizeof(hknpSetShapeKeyACollisionCache));
                        continue;
                    }
                }
                const hknpBody* bodyA = cdBodyA->m_body;
                const hknpShape* rootShapeA = cdBodyA->m_rootShape;
                collectLeaf(bodyA, rootShapeA, shapeKeyA, leafShapeCollector);
            }
            else
            {
                const hknpBody* bodyA = cdBodyA->m_body;
                const hknpShape* rootShapeA = cdBodyA->m_rootShape;
                collectLeaf(bodyA, rootShapeA, shapeKeyA, leafShapeCollector);
                decodedShapeTagData.m_collisionFilterInfo = bodyA->m_collisionFilterInfo;
                decodedShapeTagData.m_materialId = bodyA->m_materialId;
                decodedShapeTagData.m_userData = bodyA->m_userData;
                tl.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::QUERY_TYPE_5, bodyA,
                                                              cdBodyA->m_rootShape, &decodedShapeTagData);
                decodeLeafShapeTags(tl.m_shapeTagCodec, leafShapeCollector.m_shapeTagPath.m_data,
                                    leafShapeCollector.m_shapeTagPath.m_size, bodyA, cdBodyA->m_rootShape,
                                    leafShapeCollector.m_shapeTags[0], leafShapeCollector.m_parentShape, shapeKeyA,
                                    leafShapeCollector.m_shapeOut, &decodedShapeTagData);
                hknpSetShapeKeyACollisionCache* newEntry = childCdCacheWriter->reserve<hknpSetShapeKeyACollisionCache>();
                newEntry->setShapeKeyA(shapeKeyA);
                // Q14: Save the material ID before initializing the new record and clear the timers before storing it.
                const hknpMaterialId materialId = decodedShapeTagData.m_materialId;
                newEntry->init(hknpCollisionCacheType::SET_SHAPE_KEY_A, sizeof(*newEntry));
                newEntry->m_nmpTimeToLive = 0;
                newEntry->m_contactCacheLinearTim = 0;
                newEntry->m_contactCacheAngularTim = 0;
                newEntry->m_materialIdA = materialId;
                newEntry->m_collisionFilterInfo = decodedShapeTagData.m_collisionFilterInfo;
                newEntry->m_userData = decodedShapeTagData.m_userData;
                childEntry = newEntry;
            }

            const hknpShape* leafShape = leafShapeCollector.m_shapeOut;
            const unsigned int* hitKeys = 0;
            // Q14: Carry the stride separately. It is zero for reuse and four for queried keys.
            int hitKeysStriding = 0;
            // Q14: Keep the key-array output independent across the reserve call.
            hknpCollisionShapeKeyArrayCache* __restrict keyCache = 0;
            int numHits;
            // Q14: Read the cached count before validation. A new record has no count until the query replaces it.
            numHits = childEntry->m_numHitsShapeKeyA;
            {
                hkMultiTimerScopeHelper _multiTimerHelper293(
                    &collideTimers->m_compositeCompositeTimers.m_checkAndQueryAabb);
                hknpAabbQuery aabbQuery;
                hkTransformf bTa_child;
                bTa_child.setMulInverseMul(cdBodyB->m_body->m_transform, leafShapeCollector.m_transformOut);
                hkAabb aabb;
                leafShape->calcAabb(bTa_child, aabb);
                if (solverIdB == 0)
                {
                    aabbQuery.m_aabb.m_min.setAdd(aabb.m_min, expansionAabb.m_min);
                    aabbQuery.m_aabb.m_max.setAdd(aabb.m_max, expansionAabb.m_max);
                }
                else
                {
                    expandMovingAabb(cdBodyA, cdBodyB, *sharedData.m_solverInfo, aabb, linExpansion0inB, linExpansion1inB,
                                     angExpansion, aabbQuery.m_aabb);
                }
                if (hknpQueryAabbNmpUtil::checkNmpStillValid(aabbQuery.m_aabb, childEntry->m_expandedAABB,
                                                             &childEntry->m_nmpTimeToLive))
                {
                    if (numHits == 0)
                    {
                        childCdCacheWriter->advance(sizeof(hknpSetShapeKeyACollisionCache));
                        continue;
                    }
                }
                else
                {
                    int detail = cdBodyB->m_rootShape->selectLevelOfDetail(*sharedData.m_solverInfo, *cdBodyA,
                                                                           compositeCdCache->m_levelOfDetail);
                    compositeCdCache->m_levelOfDetail = (unsigned char)detail;
                    aabbQuery.m_filter = tl.m_modifierManager->m_collisionFilter;
                    aabbQuery.m_levelOfDetail = (unsigned char)detail;
                    aabbQuery.m_filterData.m_collisionFilterInfo = childEntry->m_collisionFilterInfo;
                    aabbQuery.m_filterData.m_materialId = childEntry->m_materialIdA;
                    aabbQuery.m_filterData.m_userData = childEntry->m_userData;
                    // Q14: Construct the target filter from the body before the codec overrides it.
                    hknpQueryFilterData targetShapeFilterData(*cdBodyB->m_body);
                    tl.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::QUERY_TYPE_5, cdBodyB->m_body,
                                                                  cdBodyB->m_rootShape, &targetShapeFilterData);
                    hknpShapeQueryInfo queryShapeInfo;
                    queryShapeInfo.m_body = cdBodyA->m_body;
                    queryShapeInfo.m_rootShape = cdBodyA->m_rootShape;
                    queryShapeInfo.m_parentShape = leafShapeCollector.m_parentShape;
                    queryShapeInfo.m_shapeKeyPath.m_key = shapeKeyA;
                    queryShapeInfo.m_shapeKeyPath.m_size = 0x20;
                    queryShapeInfo.m_shapeToWorld = &leafShapeCollector.m_transformOut;
                    hknpShapeQueryInfo targetShapeInfo;
                    targetShapeInfo.m_body = cdBodyB->m_body;
                    targetShapeInfo.m_rootShape = cdBodyB->m_rootShape;
                    targetShapeInfo.m_shapeToWorld = &cdBodyB->m_body->m_transform;
                    hits.setSize(0);
                    numHits = hknpConvexCompositeCollisionDetector::queryAabbWithNmp(
                        &aabbQueryContext, aabbQuery, queryShapeInfo, *cdBodyB->m_rootShape, targetShapeInfo,
                        targetShapeFilterData, &hits, &childEntry->m_expandedAABB,
                        &collideTimers->m_compositeCompositeTimers.m_queryAabbTimers);
                    filterHits(tl, sharedData, aabbQuery, queryShapeInfo, targetShapeInfo, enablingFlags, hits);
                    hitKeys = hits.begin();
                    hitKeysStriding = 4;
                    childEntry->m_numHitsShapeKeyA = numHits;
                    hkSimdFloat32 dist = hknpQueryAabbNmpUtil_calcTIMWithNmp(aabbQuery.m_aabb, childEntry->m_expandedAABB);
                    hkSimdFloat32 linearTim;
                    linearTim.setMul(sharedData.m_solverInfo->m_distanceToLinearTim, dist);
                    linearTim.storeSaturateUint16(&childEntry->m_linearTim);
                }
            }
            childCdCacheWriter->advance(sizeof(hknpSetShapeKeyACollisionCache));
            cdBodyA->m_material = &tl.m_materials.val()[childEntry->m_materialIdA.value()];
            cdBodyA->m_shapeKey = shapeKeyA;
            cdBodyA->m_leafShape = leafShapeCollector.m_shapeOut;
            cdBodyA->m_transform = &leafShapeCollector.m_transformOut;
            if (hitKeys != 0 && numHits != 0)
            {
                keyCache = hknpCollisionShapeKeyArrayCache::construct(hitKeys, numHits, childCdCacheWriter);
            }
            const hknpCollisionCache* keysEntry = childCdCacheConsumer.access();
            if (keysEntry != 0 && keysEntry->m_type == hknpCollisionCacheType::SHAPE_KEY_ARRAY)
            {
                // Q14: Save the byte count across reserve and read the quad count from the old header for the copy.
                const int keysEntrySize = keysEntry->getSizeInBytes();
                if (keyCache == 0 && numHits != 0)
                {
                    keyCache = childCdCacheWriter->reserve<hknpCollisionShapeKeyArrayCache>(keysEntrySize);
                    hkString::memCpy16NonEmpty(keyCache, keysEntry, keysEntry->m_sizeDiv16);
                    childCdCacheWriter->advance(keysEntrySize);
                }
                childCdCacheConsumer.consumeAndAccessNext(keysEntrySize);
            }
            if (hitKeys == 0 &&
                compositeCdCache->m_qualityFlagsOrTriggerFlags.anyIsSet(hknpBodyQuality::ENABLE_CONTACT_CACHING))
            {
                // Q14: Keep both bodies across the timer. Each failed check exits one pass and success skips the fresh collision.
                do
                {
                    const hknpBody* bodyA = cdBodyA->m_body;
                    const hknpBody* bodyB = cdBodyB->m_body;
                    hknpCompositeCompositeTimers& timers = collideTimers->m_compositeCompositeTimers;
                    hkMultiTimerScopeHelper _multiTimerHelper432(&timers.m_checkCacheTimers.m_checkContactCache);
                    int angularTim = childEntry->m_contactCacheAngularTim - bodyB->m_timAngle - bodyA->m_timAngle;
                    if (angularTim <= 0)
                    {
                        ++timers.m_checkCacheTimers.m_maxRotationExceeded;
                        break;
                    }
                    childEntry->m_contactCacheAngularTim = (unsigned char)angularTim;
                    int linearTim = childEntry->m_contactCacheLinearTim - bodyB->m_maxTimDistance - bodyA->m_maxTimDistance;
                    if (linearTim <= 0)
                    {
                        ++timers.m_checkCacheTimers.m_maxPositionExceeded;
                        childEntry->m_contactCacheLinearTim = 0;
                        break;
                    }
                    childEntry->m_contactCacheLinearTim = (unsigned short)linearTim;
                    if ((bodyB->m_flags.get() | bodyA->m_flags.get()) & hknpBody::DONT_REUSE_CONTACT_CACHE)
                        break;
                    hknpConvexCompositeCollisionDetector::reuseConvexWithComposite(
                        tl, sharedData, *cdBodyA, cdBodyB, numHits, &childCdCacheConsumer, childCdCacheWriter,
                        jacobianConsumer, jacInjector, &timers.m_reuseContactCacheTimers);
                    goto nextKey;
                } while (false);
            }
            {
                unsigned int angularTim = 0x32;
                childEntry->m_contactCacheLinearTim =
                    hknpConvexCompositeCollisionDetector::getMaximumLinearTim(sharedData.m_solverInfo, cdBodyA, cdBodyB);
                hknpConvexCompositeCollisionDetector::collideConvexWithCompositeKeys(
                    tl, sharedData, *cdBodyA, cdBodyB, hitKeys, hitKeysStriding, numHits, keyCache, &childCdCacheConsumer,
                    childCdCacheWriter, (hknpManifold*)manifoldBuffer, jacobianConsumer, jacInjector,
                    &childEntry->m_contactCacheLinearTim, &angularTim,
                    &collideTimers->m_compositeCompositeTimers.m_cvxCompositeKeysTimers);
                childEntry->m_contactCacheAngularTim = (unsigned char)angularTim;
            }
        nextKey:
            continue;
        }
        // Only a full batch uses the last slot as the next starting key.
        previousShapeKey = shapeKeysA[1023];
    } while (numShapeKeys == 1024);
    hkMemoryRouter::getInstance().stack().fastBlockFree(manifoldBuffer, 0x8000);
    hits.clearAndDeallocate();
    tl.m_modifierManager->m_constraintSolvers[0]->flushJacobians(jacInjector);
}
