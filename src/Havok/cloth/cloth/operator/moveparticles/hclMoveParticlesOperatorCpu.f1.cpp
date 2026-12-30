// Functions of Havok/cloth/cloth/operator/moveparticles/hclMoveParticlesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclOperator.h"

// @f4 0x141eb1c30  Havok/cloth/cloth/operator/moveparticles/hclMoveParticlesOperatorCpu.cpp:96
extern unsigned hkMonitorStream_m_instance;   // the TLS slot holding this thread's hkMonitorStream

// --- Havok cloth types of the operator (layouts from the game's PDB, 1.10.155) ---

struct hclVectorBuffer
{
    void* m_bufferStart;           // 0x00
    unsigned int m_numElements;    // 0x08
    unsigned __int8 m_stride;      // 0x0C
    unsigned int m_flags;          // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;     // 0x00
    unsigned int m_numElements;    // 0x08
    unsigned __int8 m_stride;      // 0x0C
    hkBool m_use16BitsIndices;     // 0x0D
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
    unsigned int m_currentShadowIndex;  // 0x100
};

class hclSimClothData : public hkReferencedObject
{
public:
    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned int m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
        hkBool m_transferMotionEnabled;
    };

    struct ParticleData;   // not read here

    OverridableSimulationInfo m_simulationInfo;                           // 0x10
    hkStringPtr m_name;                                                   // 0x30
    hkArray<ParticleData, hkContainerHeapAllocator> m_particleDatas;      // 0x38
    hkArray<unsigned short, hkContainerHeapAllocator> m_fixedParticles;   // 0x48
};

class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;                                      // 0x10
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;          // 0x18
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;  // 0x28
};


class hclMoveParticlesOperator : public hclOperator
{
public:
    struct VertexParticlePair
    {
        unsigned __int16 m_vertexIndex;     // 0x00
        unsigned __int16 m_particleIndex;   // 0x02
    };

    void _execute_simd(hclSimClothInstance* simClothInstance, hclBuffer const& referenceMesh) const;

    hkArray<VertexParticlePair, hkContainerHeapAllocator> m_vertexParticlePairs;   // 0x20
    unsigned int m_simClothIndex;                                                 // 0x30
    unsigned int m_refBufferIdx;                                                  // 0x34
};

// The game's Havok monitor stream, whose timer commands bracket the operator body: the write pointer may not reach the
// last 16 bytes of the buffer, and a timer command is the command name, its start and its end time.
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        unsigned int m_time0;
        unsigned int m_time1;

        void setTime() { m_time0 = static_cast<unsigned int>(__rdtsc()); }
    };

    char* m_start;                          // 0x00
    char* m_end;                            // 0x08
    char* m_capacity;                       // 0x10
    char* m_capacityMinus16;                // 0x18
    bool m_isBufferAllocatedOnTheHeap;      // 0x20

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
};

// src: PC_PDB_2019 0x141eb1c30
void hclMoveParticlesOperator::_execute_simd(hclSimClothInstance* simClothInstance, const hclBuffer& referenceMesh) const
{
    {
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* command =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            command->m_commandAndMonitor = "TtMove Some Particles SIMD";
            command->setTime();
            stream.m_end = reinterpret_cast<char*>(command + 1);
        }
    }

    if (simClothInstance->m_simClothData->m_fixedParticles.getSize() == 0)
    {
        for (int i = 0; i < m_vertexParticlePairs.getSize(); ++i)
        {
            const VertexParticlePair& pair = m_vertexParticlePairs[i];
            const hkVector4f& meshPosition = *reinterpret_cast<const hkVector4f*>(
                static_cast<const char*>(referenceMesh.m_positions.m_bufferStart) +
                pair.m_vertexIndex * referenceMesh.m_positions.m_stride);

            hkVector4f position;
            referenceMesh.m_worldFromMesh.transformPosition(meshPosition, position);

            simClothInstance->m_particlePositionsPrevious[pair.m_particleIndex] = position;
            simClothInstance->m_particlePositions[pair.m_particleIndex] = position;
        }
    }
    else
    {
        for (int i = 0; i < m_vertexParticlePairs.getSize(); ++i)
        {
            const VertexParticlePair& pair = m_vertexParticlePairs[i];
            const hkVector4f& meshPosition = *reinterpret_cast<const hkVector4f*>(
                static_cast<const char*>(referenceMesh.m_positions.m_bufferStart) +
                pair.m_vertexIndex * referenceMesh.m_positions.m_stride);

            hkVector4f position;
            referenceMesh.m_worldFromMesh.transformPosition(meshPosition, position);

            simClothInstance->m_particlePositionsPrevious[pair.m_particleIndex] =
                simClothInstance->m_particlePositions[pair.m_particleIndex];
            simClothInstance->m_particlePositions[pair.m_particleIndex] = position;
        }
    }

    {
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* command =
                reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            command->m_commandAndMonitor = "Et";
            command->setTime();
            stream.m_end = reinterpret_cast<char*>(command + 1);
        }
    }
}
