#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hclTransformSet.h"

extern unsigned long hkMonitorStream_m_instance; // Monitor stream TLS slot.
extern const char str_Et[]; // Monitor stream timer-end command.

class hkMonitorStream
{
public:
    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void addTimer(const char* command)
    {
        if (m_end < m_capacity) {
            TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
            timer->m_command = command;
            timer->m_time = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        unsigned int m_time;
        unsigned int m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacityEnd;
    char* m_capacity;
};

class hclBuffer
{
public:
    struct Component
    {
        signed char m_flags;
        unsigned char unknownComponentData[0x17];
    };

    unsigned char unknownBufferData[0x20];
    Component m_position;
    unsigned char unknownPositionData[0x10];
    Component m_normal;
    Component m_tangent;
};

class hclObjectSpaceDeformer
{
public:
    struct LocalBlockPNT;
    struct LocalBlockUnpackedPNT;
};

namespace hclNSObjectSpaceDeformer
{
struct PackedBlockData;
struct UnpackedBlockData;
struct FloatComponent;
struct SIMDComponent;
struct IgnoreComponent;
}

class hclObjectSpaceSkinOperator : public hkReferencedObject
{
protected:
    template <class Block, class Data, class Position, class Normal, class Tangent, class Bitangent>
    void _executeCpu(const Block* localBlocks, const hclTransformSet& transforms, const hclBuffer& buffer) const;

private:
    unsigned char unknownSkinOperatorData[0x90];
};

class hclObjectSpaceSkinPNTOperator : public hclObjectSpaceSkinOperator
{
public:
    void executeCpu(const hclTransformSet& transforms, const hclBuffer& buffer) const;

private:
    hkArray<hclObjectSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator> m_localPNTs;
    hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator> m_localUnpackedPNTs;
};

// src: PC_PDB_2019 0x141e91870
void hclObjectSpaceSkinPNTOperator::executeCpu(const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const
{
    using namespace hclNSObjectSpaceDeformer;
    typedef hclObjectSpaceDeformer::LocalBlockPNT LocalBlockPNT;
    typedef hclObjectSpaceDeformer::LocalBlockUnpackedPNT LocalBlockUnpackedPNT;

    hkMonitorStream* monitor = hkMonitorStream::getInstancePtr();
    monitor->addTimer("TtObject-Space Skin (PNT)");

    const int simdTangent = bufferOut.m_tangent.m_flags & 1;
    const int format =
        ((bufferOut.m_normal.m_flags & 1) ? 0x10 : 0) + ((bufferOut.m_position.m_flags & 1) ? 0x100 : 0) + simdTangent;

    if (m_localPNTs.getSize() > 0) {
        const LocalBlockPNT* blocks = m_localPNTs.begin();
        switch (format) {
        case 0x100:
            _executeCpu<LocalBlockPNT, PackedBlockData, SIMDComponent, FloatComponent, FloatComponent, IgnoreComponent>(
                blocks, transformSetIn, bufferOut);
            break;
        case 0x110:
            _executeCpu<LocalBlockPNT, PackedBlockData, SIMDComponent, SIMDComponent, FloatComponent, IgnoreComponent>(
                blocks, transformSetIn, bufferOut);
            break;
        case 0x111:
            _executeCpu<LocalBlockPNT, PackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, IgnoreComponent>(
                blocks, transformSetIn, bufferOut);
            break;
        default:
            _executeCpu<LocalBlockPNT, PackedBlockData, FloatComponent, FloatComponent, FloatComponent, IgnoreComponent>(
                blocks, transformSetIn, bufferOut);
            break;
        }
    } else {
        const LocalBlockUnpackedPNT* blocks = m_localUnpackedPNTs.begin();
        switch (format) {
        case 0x100:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, SIMDComponent, FloatComponent, FloatComponent,
                IgnoreComponent>(blocks, transformSetIn, bufferOut);
            break;
        case 0x110:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, SIMDComponent, SIMDComponent, FloatComponent,
                IgnoreComponent>(blocks, transformSetIn, bufferOut);
            break;
        case 0x111:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent,
                IgnoreComponent>(blocks, transformSetIn, bufferOut);
            break;
        default:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, FloatComponent, FloatComponent, FloatComponent,
                IgnoreComponent>(blocks, transformSetIn, bufferOut);
            break;
        }
    }

    monitor->addTimer(str_Et);
}
