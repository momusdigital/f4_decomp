// Functions of Havok/cloth/cloth/simcloth/hclSimClothInstance in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141ddab90  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:481
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclSimClothInstance_updateAabbs {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;
extern const char str_TtUpdate_AABBs[];
extern const char str_Et[];
extern const __m128 xmm_3f0000003f0000003f0000003f000000;
extern const __m128 xmm_3fc000003fc000003fc000003fc00000;

// src: hk2014_1_0_r1 hkMonitorStream.h/.inl (no shared header)
struct LocalHkMonitorStream
{
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
        void setTime() { m_time0 = static_cast<unsigned int>(__rdtsc()); }
    };

    TimerCommand* getEnd() { return m_end; }
    TimerCommand* getCapacityMinus16() { return m_capacityMinus16; }
    bool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    void setEnd(TimerCommand* ptr) { m_end = ptr; }

    char* m_start;
    TimerCommand* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;
};

class hclSimClothData
{
public:
    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned int m_subSteps;
        unsigned char m_pinchDetectionEnabled;
        unsigned char m_landscapeCollisionEnabled;
        unsigned char m_transferMotionEnabled;
        unsigned char unk1f;
    };

    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };

    hkReferencedObject unk00;
    OverridableSimulationInfo m_simulationInfo;
    const char* m_name;
    hkArray<ParticleData, hkContainerHeapAllocator> m_particleDatas;
    hkArray<int, hkContainerHeapAllocator> m_fixedParticles;
    hkArray<int, hkContainerHeapAllocator> m_triangleIndices;
    hkArray<int, hkContainerHeapAllocator> m_triangleFlips;
    float m_totalMass;
    int unk7c;
    int m_collidableTransformMap_m_transformSetIndex;
    int unk84;
    int unk88;
    int unk8c;
    int m_collidableTransformMap_m_transformIndices_m_size;
    int m_collidableTransformMap_m_transformIndices_m_capacityAndFlags;
    int unk98;
    int unk9c;
    int m_collidableTransformMap_m_offsets_m_size;
    int m_collidableTransformMap_m_offsets_m_capacityAndFlags;
    hkArray<int, hkContainerHeapAllocator> m_perInstanceCollidables;
    hkArray<int, hkContainerHeapAllocator> m_staticConstraintSets;
    hkArray<int, hkContainerHeapAllocator> m_antiPinchConstraintSets;
    hkArray<int, hkContainerHeapAllocator> m_simClothPoses;
    hkArray<int, hkContainerHeapAllocator> m_actions;
    hkArray<int, hkContainerHeapAllocator> m_staticCollisionMasks;
};

class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;

    const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;

    // src: PC_PDB_2019 0x141ddab90
    void updateAabbs();
};

// src: PC_PDB_2019 0x141ddab90
void hclSimClothInstance::updateAabbs()
{
    LocalHkMonitorStream* stream = static_cast<LocalHkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->memoryAvailable())
    {
        LocalHkMonitorStream::TimerCommand* command = stream->getEnd();
        command->m_commandAndMonitor = str_TtUpdate_AABBs;
        command->setTime();
        stream->setEnd(command + 1);
    }

    hkAabb particlesAabb;
    hkAabb landscapeAabb;
    hkAabb collisionAabb;
    particlesAabb.setEmpty();
    collisionAabb.setEmpty();
    landscapeAabb.setEmpty();

    const int numParticles = m_particlePositions.getSize();
    const hkVector4f* positions = m_particlePositions.begin();
    const hkVector4f* previousPositions = m_particlePositionsPrevious.begin();
    __m128 scaleHalf = xmm_3f0000003f0000003f0000003f000000;
    __m128 scaleFar = xmm_3fc000003fc000003fc000003fc00000;
    const hclSimClothData::ParticleData* particleDatas = m_simClothData->m_particleDatas.begin();
    const int* collisionMasks = m_simClothData->m_staticCollisionMasks.begin();

    for (int index = 0; index < numParticles; ++index)
    {
        __m128 position = positions->m_quad;
        const int collisionMask = *collisionMasks;
        particlesAabb.m_min.m_quad = _mm_min_ps(particlesAabb.m_min.m_quad, position);
        particlesAabb.m_max.m_quad = _mm_max_ps(particlesAabb.m_max.m_quad, position);
        if (collisionMask != 0 || 0.0f != particleDatas->m_invMass)
        {
            __m128 previousPosition = previousPositions->m_quad;
            __m128 delta = _mm_sub_ps(position, previousPosition);
            __m128 scaledHalf = _mm_mul_ps(delta, scaleHalf);
            __m128 scaledFar = _mm_mul_ps(delta, scaleFar);
            __m128 candidateHalf = _mm_add_ps(scaledHalf, previousPosition);
            __m128 candidateFar = _mm_add_ps(scaledFar, previousPosition);

            collisionAabb.m_min.m_quad = _mm_min_ps(collisionAabb.m_min.m_quad, candidateHalf);
            collisionAabb.m_max.m_quad = _mm_max_ps(collisionAabb.m_max.m_quad, candidateHalf);
            collisionAabb.m_min.m_quad = _mm_min_ps(collisionAabb.m_min.m_quad, candidateFar);
            collisionAabb.m_max.m_quad = _mm_max_ps(collisionAabb.m_max.m_quad, candidateFar);
            if (collisionMask < 0)
            {
                landscapeAabb.m_min.m_quad = _mm_min_ps(landscapeAabb.m_min.m_quad, candidateHalf);
                landscapeAabb.m_max.m_quad = _mm_max_ps(landscapeAabb.m_max.m_quad, candidateHalf);
                landscapeAabb.m_min.m_quad = _mm_min_ps(landscapeAabb.m_min.m_quad, candidateFar);
                landscapeAabb.m_max.m_quad = _mm_max_ps(landscapeAabb.m_max.m_quad, candidateFar);
            }
        }
        ++positions;
        ++previousPositions;
        ++particleDatas;
        ++collisionMasks;
    }

    const hclSimClothData::OverridableSimulationInfo& simulationInfo = getSimulationInfo();
    hkVector4f tolerance;
    tolerance.setAll(simulationInfo.m_collisionTolerance);

    m_particlesAabb.m_min = particlesAabb.m_min;
    m_particlesAabb.m_max = particlesAabb.m_max;

    landscapeAabb.m_max.setAdd(landscapeAabb.m_max, tolerance);
    landscapeAabb.m_min.setSub(landscapeAabb.m_min, tolerance);
    collisionAabb.m_max.setAdd(collisionAabb.m_max, tolerance);
    collisionAabb.m_min.setSub(collisionAabb.m_min, tolerance);

    m_landscapeCollisionParticlesAabb.m_min = landscapeAabb.m_min;
    m_landscapeCollisionParticlesAabb.m_max = landscapeAabb.m_max;
    m_collisionParticlesAabb.m_min = collisionAabb.m_min;
    m_collisionParticlesAabb.m_max = collisionAabb.m_max;

    if (stream->memoryAvailable())
    {
        LocalHkMonitorStream::TimerCommand* command = stream->getEnd();
        command->m_commandAndMonitor = str_Et;
        command->setTime();
        stream->setEnd(command + 1);
    }
}
}   // namespace ns_hclSimClothInstance_updateAabbs
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ddad80  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:361
namespace ns_hclSimClothInstance_overrideSimulationInfo {
// Havok cloth instance: copies the simulation settings into its own small settings block
// (allocated on first use), masks the optional flags by what the cloth setup supports and
// derives the per-step damping factor.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* p, int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    hkMemoryAllocator* allocator;  // +0x58
};

struct hkBool {
    char value;
    hkBool(bool b) { value = (char)b; }
    operator bool() const { return value != 0; }
};

struct OverridableSimulationInfo {
    __m128 gravity;           // +0x00
    float m_globalDampingPerSecond;            // +0x10
    float m_collisionTolerance;          // +0x14
    int32_t m_subSteps;       // +0x18
    hkBool m_pinchDetectionEnabled;           // +0x1c
    hkBool m_landscapeCollisionEnabled;       // +0x1d
    hkBool m_transferMotionEnabled;         // +0x1e
    uint8_t unk1f;
};

struct hclSimClothData {
    uint8_t unk00[0x2c];
    char m_simulationInfo_m_pinchDetectionEnabled;          // +0x2c
    char m_simulationInfo_m_landscapeCollisionEnabled;      // +0x2d
    char m_simulationInfo_m_transferMotionEnabled;        // +0x2e
    uint8_t unk2f[0x111];
    char m_landscapeCollisionData_m_pinchDetectionEnabled;    // +0x140
};

struct hclCollidable {
    uint8_t unk00[0x80];
    char m_pinchDetectionEnabled;             // +0x80
};

OverridableSimulationInfo* hclSimClothData_OverridableSimulationInfo_ctor(void* mem);

struct hclSimClothInstance {
    uint8_t unk00[0x10];
    hclSimClothData* setup;        // +0x10
    uint8_t unk18[0xd8];
    hclCollidable* collider;  // +0xf0
    uint8_t unkF8[0x10];
    float timeStep;           // +0x108
    float dampingFactor;      // +0x10c
    uint8_t unk110[0xc8];
    OverridableSimulationInfo* settings;    // +0x1d8
    void overrideSimulationInfo(const OverridableSimulationInfo* src);
};

void hclSimClothInstance::overrideSimulationInfo(const OverridableSimulationInfo* simulationInfo)
{
    if (!settings) {
        ThreadMemory* tm = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* mem = tm->allocator->BlockAlloc(0x20);
        settings = mem ? hclSimClothData_OverridableSimulationInfo_ctor(mem) : 0;
    }
    settings->gravity = simulationInfo->gravity;
    settings->m_collisionTolerance = simulationInfo->m_collisionTolerance;
    settings->m_globalDampingPerSecond = simulationInfo->m_globalDampingPerSecond;
    settings->m_subSteps = simulationInfo->m_subSteps;
    settings->m_landscapeCollisionEnabled = !setup->m_simulationInfo_m_landscapeCollisionEnabled ? hkBool(false) : simulationInfo->m_landscapeCollisionEnabled;
    settings->m_pinchDetectionEnabled = !setup->m_simulationInfo_m_pinchDetectionEnabled ? hkBool(false) : simulationInfo->m_pinchDetectionEnabled;
    settings->m_transferMotionEnabled = !setup->m_simulationInfo_m_transferMotionEnabled ? hkBool(false) : simulationInfo->m_transferMotionEnabled;
    if (collider)
        collider->m_pinchDetectionEnabled = (setup->m_landscapeCollisionData_m_pinchDetectionEnabled != 0) & (settings->m_pinchDetectionEnabled.value != 0);
    if (timeStep != 0.0f) {
        float d = settings->m_globalDampingPerSecond;
        if (d >= 1.0f)
            dampingFactor = 0.0f;
        else if (d == 0.0f)
            dampingFactor = 1.0f;
        else
            dampingFactor = powf(1.0f - d, timeStep);
    }
}
}   // namespace ns_hclSimClothInstance_overrideSimulationInfo

// @f4 0x141ddaf50  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:423
namespace ns_hclSimClothInstance_resetSimulationInfo {
// Havok cloth instance: drops its own settings block and falls back to the cloth setup's values.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* p, int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    hkMemoryAllocator* allocator;  // +0x58
};


struct OverridableSimulationInfo {
    __m128 gravity;           // +0x00
    float m_globalDampingPerSecond;            // +0x10
    float m_collisionTolerance;          // +0x14
    int32_t m_subSteps;       // +0x18
    hkBool collide;           // +0x1c
    hkBool selfCollide;       // +0x1d
    hkBool landscape;         // +0x1e
    uint8_t unk1f;
};

struct hclSimClothData {
    uint8_t unk00[0x20];
    float m_simulationInfo_m_globalDampingPerSecond;            // +0x20
    uint8_t unk24[0x8];
    char m_simulationInfo_m_pinchDetectionEnabled;          // +0x2c
    char m_simulationInfo_m_landscapeCollisionEnabled;      // +0x2d
    char m_simulationInfo_m_transferMotionEnabled;        // +0x2e
    uint8_t unk2f[0x111];
    char m_landscapeCollisionData_m_pinchDetectionEnabled;    // +0x140
};

struct hclCollidable {
    uint8_t unk00[0x80];
    char m_pinchDetectionEnabled;             // +0x80
};

OverridableSimulationInfo* hclSimClothData_OverridableSimulationInfo_ctor(void* mem);

struct hclSimClothInstance {
    uint8_t unk00[0x10];
    hclSimClothData* setup;        // +0x10
    uint8_t unk18[0xd8];
    hclCollidable* collider;  // +0xf0
    uint8_t unkF8[0x10];
    float timeStep;           // +0x108
    float dampingFactor;      // +0x10c
    uint8_t unk110[0xc8];
    OverridableSimulationInfo* settings;    // +0x1d8
    void resetSimulationInfo();
};

void hclSimClothInstance::resetSimulationInfo()
{
    OverridableSimulationInfo* s = settings;
    if (s) {
        ThreadMemory* tm = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tm->allocator->BlockFree(s, 0x20);
        settings = 0;
        if (collider)
            collider->m_pinchDetectionEnabled = (setup->m_landscapeCollisionData_m_pinchDetectionEnabled != 0) & (setup->m_simulationInfo_m_pinchDetectionEnabled != 0);
        if (timeStep != 0.0f) {
            float d = setup->m_simulationInfo_m_globalDampingPerSecond;
            if (d >= 1.0f)
                dampingFactor = 0.0f;
            else if (d == 0.0f)
                dampingFactor = 1.0f;
            else
                dampingFactor = powf(1.0f - d, timeStep);
        }
    }
}
}   // namespace ns_hclSimClothInstance_resetSimulationInfo
