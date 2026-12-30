// Functions of Havok/cloth/cloth/operator/moveparticles/hclMoveParticlesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/hclOperator.h"

// @f4 0x141eb1ae0  Havok/cloth/cloth/operator/moveparticles/hclMoveParticlesOperatorCpu.cpp:28
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
};

extern unsigned char hclOperator_vftable[];
extern unsigned char hclMoveParticlesOperator_vftable[];
void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

void* hclMoveParticlesOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    (&apArg1->m18)[0] = 0xb;
    apArg1->m0 = hclMoveParticlesOperator_vftable;
    apArg1->m2c = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Move Some Particles");
    return apArg1;
}

// @f4 0x141eb1b50  Havok/cloth/cloth/operator/moveparticles/hclMoveParticlesOperatorCpu.cpp:140
class hclMoveParticlesOperator;

unsigned int hclMoveParticlesOperator_spuElfsSupported(const hclMoveParticlesOperator*)
{
    return 1u;
}

// @f4 0x141eb1b60  Havok/cloth/cloth/operator/moveparticles/hclMoveParticlesOperatorCpu.cpp:146
struct Bool {
    char value;
    Bool(bool b) : value(b) {}
};

struct Buffer {
    char unused0[0x20];
    int count;
};

struct Context {
    char unused0[0x20];
    Buffer** buffers;
};

struct LocalHclMoveParticlesOperator {
    char unused0[0x30];
    int bufferIndex;
    Bool hclMoveParticlesOperator_spuSupported(const Context* context) const;
};

// src: RTTI (slot 4 of hclMoveParticlesOperator's vtable); the function's name is not known. Answers (as a one-byte
// boolean by value) whether the operator's buffer has at most 0x400 particles.
Bool LocalHclMoveParticlesOperator::hclMoveParticlesOperator_spuSupported(const Context* context) const
{
    if (context->buffers[bufferIndex]->count > 0x400) {
        return Bool(false);
    }
    return Bool(true);
}

// @f4 0x141eb1b90  Havok/cloth/cloth/operator/moveparticles/hclMoveParticlesOperatorCpu.cpp:161
namespace ns_hclMoveParticlesOperator_getBufferUsage {
struct ClothBufferUsage;

struct VertexParticlePair {
    uint16_t particleIndex;
    uint16_t otherIndex;
};

struct hclMoveParticlesOperator {
    char unknown0[0x20];
    const VertexParticlePair* mappings;
    int mappingCount;
    char unknown1[8];
    uint32_t bufferIndex;

    void getBufferUsage(ClothBufferUsage* usage);
};

void hclBufferUsageTracker_flagVertexRead(ClothBufferUsage* usage, uint32_t bufferIndex,
                   int particleIndex, int category);

void hclMoveParticlesOperator::getBufferUsage(ClothBufferUsage* tracker)
{
    for (int i = 0; i < mappingCount; ++i) {
        hclBufferUsageTracker_flagVertexRead(tracker, bufferIndex, mappings[i].particleIndex, 0);
    }
}
}   // namespace ns_hclMoveParticlesOperator_getBufferUsage

// @f4 0x141eb1c00  Havok/cloth/cloth/operator/moveparticles/hclMoveParticlesOperatorCpu.cpp:170
class hclMoveParticlesOperator;

// src: RTTI (slot 8 of hclMoveParticlesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclMoveParticlesOperator_getTransformSetUsage(hclMoveParticlesOperator* object)
{
}

// @f4 0x141eb1c10  Havok/cloth/cloth/operator/moveparticles/hclMoveParticlesOperatorCpu.cpp:33
void hclMoveParticlesOperator_execute_simd(void* first, void* second, const char* record);
void hclMoveParticlesOperator_execute_float(void* first, void* second, const char* record);

// Dispatches on bit 0 of the record's flags (+0x20): hclMoveParticlesOperator_execute_simd when it is set, hclMoveParticlesOperator_execute_float otherwise.
void hclMoveParticlesOperator_executeCpu(void* first, void* second, const char* record)
{
    if (record[0x20] & 1) {
        hclMoveParticlesOperator_execute_simd(first, second, record);
    } else {
        hclMoveParticlesOperator_execute_float(first, second, record);
    }
}

// @f4 0x141eb1e10  Havok/cloth/cloth/operator/moveparticles/hclMoveParticlesOperatorCpu.cpp:51
namespace ns_hclMoveParticlesOperator_execute_float {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long tlsIndex);
extern "C" unsigned long hkMonitorStream_m_instance;
extern "C" const char str_Et[];
extern "C" const char str_TtMove_Some_Particles[];

class hkMonitorStream
{
public:
    struct TimerEntry // name guessed
    {
        const char* uiUnknown00; // meaning unknown
        hkUint32 uiUnknown08; // meaning unknown
    };

    TimerEntry* uiUnknown00; // meaning unknown
    TimerEntry* uiUnknown08; // meaning unknown
    TimerEntry* uiUnknown10; // meaning unknown
    TimerEntry* uiUnknown18; // meaning unknown
};

struct hclVectorBuffer
{
    const char* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
    hkUint8 uiUnknown0C; // meaning unknown
    hkUint32 uiUnknown10; // meaning unknown
};

struct hclTriangleBuffer
{
    const void* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
    hkUint16 uiUnknown0C; // meaning unknown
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

class hclSimClothData : public hkReferencedObject
{
public:
    struct OverridableSimulationInfo
    {
        hkVector4f uiUnknown00; // meaning unknown
        float uiUnknown10; // meaning unknown
    };

    struct ParticleData;
    OverridableSimulationInfo uiUnknown10; // meaning unknown
    hkStringPtr uiUnknown30; // meaning unknown
    hkArray<ParticleData> uiUnknown38; // meaning unknown
    hkArray<hkUint16> uiUnknown48; // meaning unknown
};

class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
};


class hclMoveParticlesOperator : public hclOperator
{
    struct VertexParticlePair
    {
        hkUint16 uiUnknown00; // meaning unknown
        hkUint16 uiUnknown02; // meaning unknown
    };
    hkArray<VertexParticlePair> m_vertexParticlePairs;

protected:
    void _execute_float(hclSimClothInstance* simClothInstance, const hclBuffer& referenceMesh) const;
};

// src: PC_PDB_2019 0x141eb1e10
void hclMoveParticlesOperator::_execute_float(hclSimClothInstance* simClothInstance, const hclBuffer& referenceMesh) const
{
    hkMonitorStream* monitor = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    hkMonitorStream::TimerEntry* cursor = monitor->uiUnknown08;
    if (cursor < monitor->uiUnknown18)
    {
        cursor->uiUnknown00 = str_TtMove_Some_Particles;
        cursor->uiUnknown08 = static_cast<hkUint32>(__rdtsc());
        monitor->uiUnknown08 = cursor + 1;
    }

    const hkMatrix4f& transform = referenceMesh.m_worldFromMesh;
    const hkArray<VertexParticlePair>& pairs = m_vertexParticlePairs;
    hkArray<hkVector4f>& previous = simClothInstance->m_particlePositionsPrevious;
    const hclVectorBuffer& positions = referenceMesh.m_positions;
    if (simClothInstance->m_simClothData->uiUnknown48.getSize() == 0)
    {
        for (int i = 0; i < pairs.getSize(); ++i)
        {
            const VertexParticlePair& pair = pairs[i];
            const int offset = pair.uiUnknown00 * positions.uiUnknown0C;
            const float* src = reinterpret_cast<const float*>(positions.uiUnknown00 + offset);
            hkVector4f result;
            result.load<4, HK_IO_BYTE_ALIGNED>(src);
            transform.transformPosition(result, result);
            simClothInstance->m_particlePositions[pair.uiUnknown02] = result;
            previous[pair.uiUnknown02] = result;
        }
    }
    else
    {
        for (int i = 0; i < pairs.getSize(); ++i)
        {
            const VertexParticlePair& pair = pairs[i];
            const int offset = pair.uiUnknown00 * positions.uiUnknown0C;
            const float* src = reinterpret_cast<const float*>(positions.uiUnknown00 + offset);
            hkVector4f result;
            result.load<4, HK_IO_BYTE_ALIGNED>(src);
            transform.transformPosition(result, result);
            previous[pair.uiUnknown02] = simClothInstance->m_particlePositions[pair.uiUnknown02];
            simClothInstance->m_particlePositions[pair.uiUnknown02] = result;
        }
    }
    monitor = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    cursor = monitor->uiUnknown08;
    if (cursor < monitor->uiUnknown18)
    {
        cursor->uiUnknown00 = str_Et;
        cursor->uiUnknown08 = static_cast<hkUint32>(__rdtsc());
        monitor->uiUnknown08 = cursor + 1;
    }
}
}   // namespace ns_hclMoveParticlesOperator_execute_float
