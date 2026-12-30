// Functions of Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

// @f4 0x141780250  Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier.cpp:312
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpNeighborWeldingModifier_postMeshCollideCallback {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *command;
        unsigned time, time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    void timer(const char *name) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *entry = m_end;
            entry->command = name;
            entry->time = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const struct hknpShape *m_shape;
    hkAabb16 m_aabb;
    unsigned m_id, m_nextAttachedBodyId, m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
};
struct hknpMotion;
class hknpMaterial {
  public:
    const char *m_name;
    unsigned m_isExclusive, m_flags;
    unsigned char m_triggerType, m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction, m_staticFriction, m_restitution;
    unsigned char m_frictionCombinePolicy, m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    char m_contactParameters[52];
};
struct hknpShape {
    char m_referenceAndFlags[20];
    float m_convexRadius;
};
struct hknpTriangleShape;
struct hknpCdBodyBase {
    const hknpBody *m_body;
    const hknpBodyQuality *m_quality;
    const hknpMotion *m_motion;
    const hknpShape *m_rootShape;
    const hknpMaterial *m_material;
    unsigned m_shapeKey;
};
class hknpWorld;
class hknpSimulationThreadContext {
  public:
    const hknpWorld* m_world;
    const hknpBodyQuality *m_qualities;
    int m_numQualities;
    const hknpMaterial *m_materials;
    char m_threadState[528];
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeCollector {
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned m_flags;
    const hknpShape *m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    char m_shapeTagPath[256];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10], m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
    hknpShapeCollector(hknpTriangleShape *prototype) : m_numShapeTags(0) {
        m_triangleShapePrototype = prototype;
    }
};
namespace hkcdGsk {
struct Cache {
    unsigned char m_vertexIds[4], m_dimAb;
    int getDimB() const { return m_dimAb & 3; }
    const unsigned char *idsB() const { return m_vertexIds + (m_dimAb >> 6); }
};
}
struct hknpManifoldCollisionCache {
    unsigned m_bodies[2];
    unsigned char m_type, m_sizeDiv16, m_scratch, m_properties;
    unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
    hkcdGsk::Cache m_gskCache;
};
struct hknpManifoldBase : hkcdManifold4 {};
template <int N> struct hknpPaddedManifold : hknpManifoldBase {
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial *m_materialB;
    unsigned m_shapeKeyA, m_shapeKeyB;
    hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
struct hknpManifold : hknpPaddedManifold<0> {};
namespace hknpWeldingUtil {
struct ManifoldData {
    hkVector4f m_triangleNormal, m_normal, m_gskPosition;
    float m_distance;
    unsigned char m_dimB;
    hkBool m_isTriangleOrQuad;
    hknpManifold *m_manifold;
    unsigned short m_weldedBy;
};
}
extern const float real_3d4ccccd;
class hkcdWeldingUtil {
  public:
    struct MotionWeldConfig {
        hkTransformf m_transformA;
        const hkcdVertex *m_verticesA;
        int m_numVerticesA;
        const void *m_shapeA;
        hkVector4f m_velocityDirection, m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity, m_maxAllowedTotalCastDistance, m_gskDistance, m_extraConvexRadius,
            m_allowedApproachingVelocity;
        hkTransformf m_aTb;
        const hkcdVertex *m_verticesB;
        int m_numVerticesB;
        const void *m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };
    struct Config {
        float m_radiusA, m_tolerance;
        Config(float radius) : m_radiusA(radius), m_tolerance(real_3d4ccccd) {}
    };
};
template <class T> class hkFixedArray {
  public:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;
    hkFixedArray(T *data, int size) : m_data(data), m_size(size) {}
    T *begin() const { return m_data; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    hkLocalBuffer(int size) : hkFixedArray<T>(hkAllocateStack<T>(size), size) {}
    ~hkLocalBuffer() throw() { hkDeallocateStack(this->begin(), int(this->m_size)); }
};
extern const unsigned char LOOKUP_EDGE_BITS_FROM_TWO_VERTICES[2][4][4], LOOKUP_EDGE_BITS_FROM_SINGLE_VERTEX[2][4];
// Setup receives the buffer descriptor. Cleanup uses the original allocation even if setup changes it.
// Motion setup returns a failure code and has no unwind path here.
extern hkResult setupMotionWeldConfigBodyA(const hknpSolverInfo *__restrict solverInfo, const hknpCdBody &cdBodyA,
                              const hknpCdBodyBase &cdBodyB, const hkSimdFloat32 &accuracy,
                              hkFixedArray<hkcdVertex> *vertexBufferA,
                              hkcdWeldingUtil::MotionWeldConfig &configOut) throw();
// Welding completes before both stack buffers are released on the normal path.
extern void hknpWeldingUtil_neighborWeld(hknpManifold *manifolds, hknpWeldingUtil::ManifoldData *extraDatas,
                          int manifoldStriding, int numManifolds, const hknpCdBody &cdBodyA,
                          const hknpCdBodyBase &cdBodyB, hknpShapeCollector *leafShapeCollector,
                          const hkcdWeldingUtil::Config &config,
                          hkcdWeldingUtil::MotionWeldConfig *motionConfig) throw();

struct hknpWeldingModifier {
    struct WeldingInfo {
        hkFlags<hknpBodyQuality::FlagsEnum, unsigned> m_qualityFlags;
    };
};
class hknpModifierSharedData {
  public:
    const void *m_simulationData[3];
    const hknpSolverInfo *m_solverInfo;
};
class hknpNeighborWeldingModifier {
  public:
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &,
                                         const hknpWeldingModifier::WeldingInfo &, const hknpCdBody &,
                                         const hknpCdBodyBase &, hknpManifold *__restrict, int);
};

// src: PC_PDB_2019 0x141780250
void hknpNeighborWeldingModifier::postMeshCollideCallback(
    const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData,
    const hknpWeldingModifier::WeldingInfo &wInfo, const hknpCdBody &cdBodyA, const hknpCdBodyBase &cdBodyB,
    hknpManifold *__restrict manifolds, int numManifolds) {
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    monitor.timer("TtNeighborWelding");
    {
        const hkSimdFloat32 toleranceA = hkSimdFloat32::fromHalf(cdBodyA.m_material->m_weldingTolerance);
        const hkSimdFloat32 toleranceB = hkSimdFloat32::fromHalf(cdBodyB.m_material->m_weldingTolerance);
        const hkSimdFloat32 rootTolerance =
            hkSimdFloat32::fromHalf(tl.m_materials[cdBodyB.m_body->m_materialId].m_weldingTolerance);
        hkSimdFloat32 combined;
        combined.setMax(toleranceA, toleranceB);
        hkSimdFloat32 accuracy;
        accuracy.setMax(combined, rootTolerance);
        const hkSimdFloat32 tolerance = accuracy;
        const hknpSolverInfo *solverInfo = sharedData.m_solverInfo;
        hkLocalBuffer<hknpWeldingUtil::ManifoldData> extraDatas(128);
        hknpShapeCollector leafShapeCollector(tl.m_triangleShapePrototypes[0]);
        const hknpManifold *manifoldIt = manifolds;
        hknpWeldingUtil::ManifoldData *dataIt = extraDatas.begin();
        hkLong remaining = numManifolds;
        if (remaining > 0) {
            do {
                const hknpManifold &manifold = *manifoldIt;
                hknpWeldingUtil::ManifoldData &data = *dataIt;
                const hkVector4f contactNormal = manifold.m_normal;
                const hkVector4f position = manifold.m_gskPosition;
                const hknpManifoldCollisionCache &cache = *manifold.m_collisionCache;
                data.m_normal = contactNormal;
                data.m_gskPosition = position;
                const int dimB = manifold.m_collisionCache->m_gskCache.getDimB();
                const int vertices = manifold.m_numVerticesOfQuad;
                data.m_dimB = dimB;
                if (!vertices) {
                    data.m_triangleNormal.setZero();
                    data.m_isTriangleOrQuad = 0;
                } else {
                    data.m_triangleNormal = manifold.m_weldNormal;
                    data.m_isTriangleOrQuad = 1;
                    const int edgeFlags = cache.m_scratch;
                    if (edgeFlags && dimB < 3) {
                        const int quad = vertices == 4;
                        if (dimB == 2) {
                            const unsigned char *ids = cache.m_gskCache.idsB();
                            if (edgeFlags & LOOKUP_EDGE_BITS_FROM_TWO_VERTICES[quad][ids[0]][ids[1]])
                                data.m_normal = data.m_triangleNormal;
                        } else {
                            const int id =
                                manifold.m_collisionCache->m_gskCache
                                    .m_vertexIds[manifold.m_collisionCache->m_gskCache.m_dimAb >> 6];
                            if (edgeFlags & LOOKUP_EDGE_BITS_FROM_SINGLE_VERTEX[quad][id])
                                data.m_normal = data.m_triangleNormal;
                        }
                    }
                }
                hkSimdFloat32 alignment = data.m_normal.dot<3>(data.m_triangleNormal);
                if (alignment.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
                                        hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>())) {
                    data.m_dimB = 3;
                    data.m_normal = data.m_triangleNormal;
                } else if (data.m_dimB == 3 &&
                           alignment.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_0>())) {
                    data.m_dimB = 0;
                }
                (position.getComponent<3>() -
                 (tolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_7>()) * alignment)
                    .store<1>(&data.m_distance);
                ++dataIt;
                ++manifoldIt;
            } while (--remaining);
        }
        hkLocalBuffer<hkcdVertex> vertexStorage(256);
        hkFixedArray<hkcdVertex> vertexBufferA(vertexStorage.begin(), 256);
        hkcdWeldingUtil::MotionWeldConfig motionWeldConfig;
        unsigned useMotionWelding = wInfo.m_qualityFlags.get(hknpBodyQuality::ENABLE_MOTION_WELDING);
        if (useMotionWelding) {
            hkResult result =
                setupMotionWeldConfigBodyA(solverInfo, cdBodyA, cdBodyB, accuracy, &vertexBufferA, motionWeldConfig);
            if (result == HK_FAILURE)
                useMotionWelding = 0;
        }
        hkcdWeldingUtil::Config config(cdBodyA.m_leafShape->m_convexRadius);
        tolerance.store<1>(&config.m_tolerance);
        hknpWeldingUtil_neighborWeld(manifolds, extraDatas.begin(), sizeof(hknpManifold), numManifolds, cdBodyA, cdBodyB,
                      &leafShapeCollector, config, useMotionWelding ? &motionWeldConfig : 0);
    }
    monitor.timer(str_Et);
}
}   // namespace ns_hknpNeighborWeldingModifier_postMeshCollideCallback
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141780710  Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier.cpp:347
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMotionWeldingModifier_postMeshCollideCallback {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" const char str_Et[];
extern "C" const char str_TtMotionWelding[];
extern "C" hkSimdFloat32 g_vectorfConstants_18_m128_f32_0;
extern "C" hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" unsigned hkMonitorStream_m_instance;

struct hkMonitorStream
{
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_pad;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;

    inline void add(const char* name)
    {
        TimerCommand* h = (TimerCommand*)m_end;
        if (m_end < (char*)m_capacityMinus16)
        {
            h->m_commandAndMonitor = name;
            h->m_time0 = (unsigned int)__rdtsc();
            m_end = (char*)&h[1];
        }
    }
};


struct VertexBuffer
{
    hkcdVertex* m_data;
    int m_capacity;
};

struct StackVertices
{
    hkcdVertex* m_data;

    inline StackVertices()
    {
        m_data = (hkcdVertex*)hkMemoryRouter::getInstance().stack().fastBlockAlloc(256 * sizeof(hkcdVertex));
    }

    inline ~StackVertices()
    {
        hkMemoryRouter::getInstance().stack().fastBlockFree(m_data, 256 * sizeof(hkcdVertex));
    }
};

struct hknpShapeCollector
{
    inline hknpShapeCollector(void* dispatcher) : m_flags(-1), m_count(0), m_numHits(0)
    {
        m_dispatcher = dispatcher;
    }

    char m_pad0[0x68];
    void* m_dispatcher;
    char m_pad70[8];
    int m_flags;
    int m_count;
    char m_pad80[0x100];
    int m_numHits;
    char m_pad184[0xacc];
};

__declspec(align(16)) struct MotionWeldConfig
{
    char m_data[0x140];
};

struct hknpMaterial
{
    char m_pad0[0x1a];
    hkHalf m_maxLinearAccelerationDistancePerStep;
    char m_pad1c[0x34];
};

struct hknpShape
{
    char m_pad0[0x14];
    float m_convexRadius;
};

struct hknpBody
{
    char m_pad0[0x70];
    unsigned short m_materialId;
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    char m_pad8[0x10];
    const hknpShape* m_shape;
    const hknpMaterial* m_quality;
};

struct hknpCdBody : public hknpCdBodyBase
{
};

struct CollisionCache
{
    char m_pad0[0x10];
    char m_gskCache[1];
};

// The four contact positions, updated as the columns of an outer product.
struct Mat
{
    hkVector4f c[4];

    inline void addOuter(const hkVector4f& d, const hkVector4f& v)
    {
        hkVector4f t0; t0.setAddMul(c[0], v, d.getComponent<0>());
        hkVector4f t1; t1.setAddMul(c[1], v, d.getComponent<1>());
        c[0] = t0;
        c[1] = t1;
        hkVector4f t2; t2.setAddMul(c[2], v, d.getComponent<2>());
        hkVector4f t3; t3.setAddMul(c[3], v, d.getComponent<3>());
        c[2] = t2;
        c[3] = t3;
    }
};

__declspec(align(16)) struct hknpManifold
{
    int m_numPoints;
    float m_distance;
    hkVector4f m_normal;
    hkVector4f m_gravity;
    hkVector4f m_distances;
    Mat m_positions;
    hkVector4f m_unk80;
    unsigned char m_manifoldType;
    char m_pad91[0x17];
    CollisionCache* m_collisionCache;
    char m_padB0[0x50];
};

class hknpSimulationThreadContext
{
public:
    char m_pad0[0x18];
    const hknpMaterial* m_motions;
    char m_pad20[0x218];
    void* m_dispatcher;
};



hkResult setupMotionWeldConfigBodyA(const void* solverInfo, const hknpCdBody& cdBodyA, const hknpCdBodyBase& cdBodyB,
                       const hkSimdFloat32& accuracy, VertexBuffer* vertexBufferA, MotionWeldConfig& config) throw();
int hknpWeldingUtil_setupMotionWeldConfigBodyB(const hknpCdBody& cdBodyA, const hknpCdBodyBase& cdBodyB, const hknpManifold& manifold,
                  const hkSimdFloat32& accuracy, MotionWeldConfig* config, hkcdVertex* vertexBufferB,
                  hknpShapeCollector* collector) throw();
__declspec(noalias) hkResult hkcdWeldingUtil_motionWeldCvxVsCvx(const MotionWeldConfig& config, const char* cache, hkVector4f* weldedNormal) throw();

inline bool setupBodyA(const void* solverInfo, const hknpCdBody& cdBodyA, const hknpCdBodyBase& cdBodyB,
                              const hkSimdFloat32& accuracy, hkcdVertex* vertices, MotionWeldConfig& config)
{
    VertexBuffer vertexBufferA = { vertices, 256 };
    return setupMotionWeldConfigBodyA(solverInfo, cdBodyA, cdBodyB, accuracy, &vertexBufferA, config).m_enum == 0;
}

class hknpMotionWeldingModifier
{
public:
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                         const hknpWeldingModifier::WeldingInfo& wInfo, const hknpCdBody& cdBodyA,
                                         const hknpCdBodyBase& cdBodyB, hknpManifold* __restrict manifolds, int numManifolds);
};

// src: PC_PDB_2019 0x141780710
void hknpMotionWeldingModifier::postMeshCollideCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                                        const hknpWeldingModifier::WeldingInfo& wInfo, const hknpCdBody& cdBodyA,
                                                        const hknpCdBodyBase& cdBodyB, hknpManifold* __restrict manifolds, int numManifolds)
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    stream->add(str_TtMotionWelding);

    hkSimdFloat32 accuracyA; accuracyA.setFromHalf(cdBodyA.m_quality->m_maxLinearAccelerationDistancePerStep);
    hkSimdFloat32 accuracyB; accuracyB.setFromHalf(cdBodyB.m_quality->m_maxLinearAccelerationDistancePerStep);
    hkSimdFloat32 accuracyAB; accuracyAB.setMax(accuracyA, accuracyB);
    hkSimdFloat32 motionAccuracy; motionAccuracy.setFromHalf(tl.m_motions[cdBodyB.m_body->m_materialId].m_maxLinearAccelerationDistancePerStep);
    hkSimdFloat32 accuracy; accuracy.setMax(accuracyAB, motionAccuracy);

    {
        StackVertices stackA;
        MotionWeldConfig config;
        if (setupBodyA(sharedData.m_solverInfo, cdBodyA, cdBodyB, accuracy, stackA.m_data, config))
        {
            StackVertices vertexBufferB;
            hknpShapeCollector leafShapeCollector(tl.m_dispatcher);

            for (int i = 0; i < numManifolds; i++)
            {
                hknpManifold& manifold = manifolds[i];
                hkSimdFloat32 distance; distance.setFromFloat(manifold.m_distance);

                if (hknpWeldingUtil_setupMotionWeldConfigBodyB(cdBodyA, cdBodyB, manifold, accuracy, &config, vertexBufferB.m_data, &leafShapeCollector) == 0)
                {
                    hkVector4f weldedNormal = manifold.m_normal;
                    hkResult result = hkcdWeldingUtil_motionWeldCvxVsCvx(config, manifold.m_collisionCache->m_gskCache, &weldedNormal);
                    if (result.m_enum == 0)
                    {
                        hkVector4f minDistance = g_vectorfConstants_33_m128_f32_0;
                        hkVector4f radius; radius.setAll(cdBodyA.m_shape->m_convexRadius);
                        const hkSimdFloat32 dot = weldedNormal.dot<3>(manifold.m_normal);
                        hkVector4f delta;
                        delta.setAddMul(manifold.m_normal, weldedNormal, -dot);
                        hkSimdFloat32 absDot; absDot.setAbs(dot);

                        const int numPoints = manifold.m_numPoints;
                        if (numPoints > 0)
                        {
                            hkVector4f* distances = &manifold.m_distances;
                            for (int j = 0; j < numPoints; j += 4, distances++)
                            {
                                hkVector4f d;
                                d.setAdd(*distances, radius);
                                manifold.m_positions.addOuter(d, delta);
                                d.mul(absDot);
                                d.setSub(d, radius);
                                minDistance.setMin(minDistance, d);
                                *distances = d;
                            }
                        }

                        const hkSimdFloat32 m = minDistance.horizontalMin<4>();
                        _mm_store_ss(&manifold.m_distance, m.m_real);
                        manifold.m_normal = weldedNormal;
                    }
                }

                if (distance.isGreater(accuracy * g_vectorfConstants_18_m128_f32_0))
                {
                    manifold.m_manifoldType = 2;
                }
            }
        }
    }

    stream->add(str_Et);
}
}   // namespace ns_hknpMotionWeldingModifier_postMeshCollideCallback
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
