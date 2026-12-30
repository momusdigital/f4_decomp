// Functions of Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141ebf1d0  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:45
extern unsigned long hkMonitorStream_m_instance;

struct hkMonitorStreamState
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hkMonitorTimerCommand
{
    const char* m_commandAndMonitor;
    unsigned int m_time;
    unsigned int m_pad;
};

__forceinline void hkMonitorTimer(const char* command)
{
    hkMonitorStreamState* stream = static_cast<hkMonitorStreamState*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorTimerCommand* h = reinterpret_cast<hkMonitorTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = command;
        h->m_time = static_cast<unsigned int>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

template <typename T>
class hkLocalBuffer
{
public:
    __forceinline hkLocalBuffer(int size) : m_data(hkAllocateStack<T>(size)), m_size(size) {}
    __forceinline ~hkLocalBuffer() { hkDeallocateStack<T>(m_data, m_size); }
    T* m_data;
    int m_size;
};

struct hclCollisionTriangles
{
    struct Triangle
    {
        hkVector4f m_vertices[3];
    };
    char m_base[0x10];
    Triangle* m_triangles;
    int m_numTriangles;
    hkAabb m_aabb;
};

struct hclCollisionConvexes
{
    struct Convex
    {
        char m_planes[0x50];
        hkAabb m_aabb;
    };
    char m_base[0x10];
    Convex* m_convexes;
    int m_numConvexes;
    hkAabb m_aabb;
};

struct hclPlanesShape
{
    char m_base[0x18];
    hkVector4f* m_planes;
};

struct hclCollidable
{
    char m_base[0x88];
    hclPlanesShape* m_shape;
};

struct hclSimClothData
{
    char m_base[0x148];
    int m_numParticles;
};

class hclSimClothInstance
{
public:
    bool isLandscapeCollisionEnabled() const;

    char m_base[0x10];
    const hclSimClothData* m_simClothData;
    char m_particles[0x78];
    hkAabb m_landscapeCollisionParticlesAabb;
    char m_constraints[0x40];
    hclCollidable* m_landscapePlanes;
    hclCollisionTriangles* m_landscapeTriangles;
    hclCollisionConvexes* m_landscapeConvexes;
};

struct hclLandscapeUtil
{
    static void computeContactPlanesBegin(const hclSimClothInstance* __restrict simClothInstance, const hkAabb& aabb, hkVector4f* __restrict contactPlanes, hkLocalBuffer<hkAabb16>& particleAabbs, int& numActiveParticles);
    static void computeContactPlanesAddTriangles(const hclSimClothInstance* __restrict simClothInstance, const hclCollisionTriangles::Triangle* __restrict triangles, int numTriangles, hkLocalBuffer<hkAabb16>& particleAabbs, int numActiveParticles, hkVector4f* __restrict contactPlanes);
    static void computeContactPlanesAddConvex(const hclSimClothInstance* __restrict simClothInstance, const hclCollisionConvexes::Convex* convex, hkLocalBuffer<hkAabb16>& particleAabbs, int numActiveParticles, hkVector4f* __restrict contactPlanes);
    static void computeContactPlanesEnd(const hclSimClothInstance* __restrict simClothInstance, hkVector4f* __restrict contactPlanes);
};

class hclSimulateOperator
{
public:
    void _computeContactPlanesCpu(hclSimClothInstance* simClothInstance, hkVector4f* contactPlanes) const;
    void _releaseStuckParticlesCpu(hclSimClothInstance* simClothInstance, hkVector4f* contactPlanes) const;
};

// src: PC_PDB_2019 0x141ebf1d0
void hclSimulateOperator::_computeContactPlanesCpu(hclSimClothInstance* simClothInstance, hkVector4f* contactPlanes) const
{
    if (!simClothInstance->isLandscapeCollisionEnabled())
        return;

    hkMonitorTimer("TtcomputeContactPlanes");

    hclCollisionTriangles* triangles = simClothInstance->m_landscapeTriangles;
    hclCollisionConvexes* convexes = simClothInstance->m_landscapeConvexes;
    simClothInstance->m_landscapePlanes->m_shape->m_planes = contactPlanes;

    {
        const int numParticles = simClothInstance->m_simClothData->m_numParticles + 4;
        hkLocalBuffer<hkAabb16> particleAabbs(numParticles);
        int numActiveParticles;

        const bool hasTriangles = triangles && !triangles->m_aabb.isEmpty() && triangles->m_numTriangles != 0;
        const bool hasConvexes = convexes && !convexes->m_aabb.isEmpty() && convexes->m_numConvexes != 0;

        hkAabb aabb;
        aabb.setEmpty();
        if (hasTriangles)
            aabb.includeAabb(triangles->m_aabb);
        if (hasConvexes)
            aabb.includeAabb(convexes->m_aabb);

        hclLandscapeUtil::computeContactPlanesBegin(simClothInstance, aabb, contactPlanes, particleAabbs, numActiveParticles);

        if (numActiveParticles > 0)
        {
            if (hasTriangles)
            {
                hkMonitorTimer("TtcollideTriangles");
                int remaining = triangles->m_numTriangles;
                const hclCollisionTriangles::Triangle* triangle = triangles->m_triangles;
                while (remaining > 0)
                {
                    const int batch = remaining < 0xfff0 ? remaining : 0xfff0;
                    hclLandscapeUtil::computeContactPlanesAddTriangles(simClothInstance, triangle, batch, particleAabbs, numActiveParticles, contactPlanes);
                    remaining -= batch;
                    triangle += batch;
                }
                hkMonitorTimer("Et");
            }
            if (hasConvexes)
            {
                hkMonitorTimer("TtcollideConvexes");
                const hclCollisionConvexes::Convex* convex = convexes->m_convexes;
                const hclCollisionConvexes::Convex* end = convex + convexes->m_numConvexes;
                for (; convex != end; ++convex)
                {
                    if (simClothInstance->m_landscapeCollisionParticlesAabb.overlaps(convex->m_aabb))
                        hclLandscapeUtil::computeContactPlanesAddConvex(simClothInstance, convex, particleAabbs, numActiveParticles, contactPlanes);
                }
                hkMonitorTimer("Et");
            }
        }
    }

    hclLandscapeUtil::computeContactPlanesEnd(simClothInstance, contactPlanes);
    hkMonitorTimer("Et");

    hkMonitorTimer("TtreleaseStuckParticlesCpu");
    _releaseStuckParticlesCpu(simClothInstance, contactPlanes);
    hkMonitorTimer("Et");
}
