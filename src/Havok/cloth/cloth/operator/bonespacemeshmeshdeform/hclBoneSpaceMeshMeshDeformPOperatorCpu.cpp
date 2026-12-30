// Functions of Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141eb42e0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPOperatorCpu.cpp:15
extern "C" {
    extern void* hclBoneSpaceMeshMeshDeformPOperator_vftable[];
    void __fastcall hclBoneSpaceMeshMeshDeformOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_operator_assign_char(void* dst, const char* s);
}

struct Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x88];
    Base(uint32_t id) { hclBoneSpaceMeshMeshDeformOperator_ctor(this, id); }
};

struct Mid : public Base {
    Mid(uint32_t id) : Base(id) {
        vtbl = hclBoneSpaceMeshMeshDeformPOperator_vftable;
    }
};

struct LocalOp : public Mid {
    Arr a1;
    Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    LocalOp();
};

LocalOp::LocalOp() : Mid(0x1a) {
    hkStringPtr_operator_assign_char(nameSlot, "Bone-Space Mesh Mesh Deform Operator (P)");
}

// @f4 0x141eb4350  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPOperatorCpu.cpp:20
namespace ns_hclBoneSpaceMeshMeshDeformPOperator_dtor {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

// A heap block of 256-byte items; the top bit of capacity marks storage that must not be freed.
struct HeapArray {
    void* items;            // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

struct hclBoneSpaceMeshMeshDeformPOperator {
    const void* vtable;     // 0x00
    uint8_t blockAlloc[0x90];
    HeapArray m_localPs;   // 0x98 (size at 0xa0, capacity at 0xa4)
    HeapArray m_localUnpackedPs;    // 0xa8
};

extern const char hclBoneSpaceMeshMeshDeformPOperator_vftable;
extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hclBoneSpaceMeshMeshDeformOperator_dtor(hclBoneSpaceMeshMeshDeformPOperator* self);

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

static inline void Release(HeapArray* array)
{
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->bufFree(array->items, (capacity & 0x3fffffff) * 256);
    array->items = 0;
    array->capacity = 0x80000000;
}

void hclBoneSpaceMeshMeshDeformPOperator_dtor(hclBoneSpaceMeshMeshDeformPOperator* self)
{
    self->vtable = &hclBoneSpaceMeshMeshDeformPOperator_vftable;
    Release(&self->m_localUnpackedPs);
    Release(&self->m_localPs);
    hclBoneSpaceMeshMeshDeformOperator_dtor(self);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPOperator_dtor

// @f4 0x141eb4410  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPOperatorCpu.cpp:25
class hclBoneSpaceMeshMeshDeformPOperator;

unsigned int hclBoneSpaceMeshMeshDeformPOperator_spuElfsSupported(const hclBoneSpaceMeshMeshDeformPOperator*)
{
    return 1u;
}

// @f4 0x141eb4420  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPOperatorCpu.cpp:30
void hclBoneSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclBoneSpaceMeshMeshDeformPOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclBoneSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141eb4440  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPOperatorCpu.cpp:82
namespace ns_hclBoneSpaceMeshMeshDeformPOperator_getBufferUsage {
struct hclBufferUsageRecorder;
// The deformer embedded in the operator.
struct hclBoneSpaceDeformer
{
    uint8_t data[0x40];
};

void hclBufferUsageTracker_flagTrianglesRead(hclBufferUsageRecorder* recorder, uint32_t bufferIndex);
void hclBufferUsageTracker_flagAllVerticesRead(hclBufferUsageRecorder* recorder, uint32_t bufferIndex, uint32_t flags);
void hclBoneSpaceDeformer_flagVerticesWritten(hclBoneSpaceDeformer* deformer, hclBufferUsageRecorder* recorder, uint32_t bufferIndex,
                   uint32_t flags);

// Cloth operator that deforms one mesh by another in bone space (hclBoneSpaceMeshMeshDeformPOperator).
struct hclBoneSpaceMeshMeshDeformPOperator
{
    uint8_t header[0x20];
    uint32_t inputBufferIndex;   // 0x20
    uint32_t outputBufferIndex;  // 0x24
    uint8_t pad28[0x18];
    hclBoneSpaceDeformer boneSpaceDeformer;  // 0x40

    void getBufferUsage(hclBufferUsageRecorder* recorder);
};

// Records which buffers the operator reads and writes.
void hclBoneSpaceMeshMeshDeformPOperator::getBufferUsage(hclBufferUsageRecorder* tracker)
{
    hclBufferUsageTracker_flagTrianglesRead(tracker, inputBufferIndex);
    hclBufferUsageTracker_flagAllVerticesRead(tracker, inputBufferIndex, 0);
    hclBoneSpaceDeformer_flagVerticesWritten(&boneSpaceDeformer, tracker, outputBufferIndex, 0);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPOperator_getBufferUsage

// @f4 0x141eb4490  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPOperatorCpu.cpp:45
namespace ns_hclBoneSpaceMeshMeshDeformPOperator_executeCpu {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The TLS slot of the per-thread hkMonitorStream.
extern unsigned long hkMonitorStream_m_instance;

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    unsigned int m_time0;
    unsigned int m_time1;

    void setTime() { m_time0 = static_cast<unsigned int>(__rdtsc()); }
};

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void timerCommand(const char* command) {
        if (m_end < m_capacityMinus16) {
            hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(m_end);
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};



class hclVectorBuffer {
public:
    enum {
        FLAG_ALIGNED = 0x1
    };

    void* m_bufferStart;
    int m_bufferStride;
    int m_unknown0C;
    unsigned char m_flags;
};


class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
};

struct hclBoneSpaceDeformer {
    struct LocalBlockP {};
    struct LocalBlockUnpackedP {};
};

namespace hclNSBoneSpaceDeformer {
struct PackedBlockData {};
struct UnpackedBlockData {};
struct FloatComponent {};
struct SIMDComponent {};
struct IgnoreComponent {};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceMeshMeshDeformOperator {
public:
    virtual ~hclBoneSpaceMeshMeshDeformOperator();

protected:
    template <class LOCAL_BLOCK, class BLOCK_DATA, class P_COMPONENT, class N_COMPONENT, class T_COMPONENT, class B_COMPONENT>
    void _executeCpu(const LOCAL_BLOCK* localBlocks, const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
};

class hclBoneSpaceMeshMeshDeformPOperator : public hclBoneSpaceMeshMeshDeformOperator {
public:
    void executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;

    hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator> m_localPs;
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator> m_localUnpackedPs;
};

// src: PC_PDB_2019 0x141eb4490
void hclBoneSpaceMeshMeshDeformPOperator::executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const {
    using namespace hclNSBoneSpaceDeformer;

    hkMonitorStream& mStream = hkMonitorStream::getInstance();
    mStream.timerCommand("TtBone-Space Mesh Mesh Deform (P)");

    if (m_localPs.getSize() > 0) {
        if (bufferOut.m_positions.m_flags & hclVectorBuffer::FLAG_ALIGNED) {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockP, PackedBlockData, SIMDComponent, IgnoreComponent, IgnoreComponent,
                        IgnoreComponent>(m_localPs.begin(), inputMesh, bufferOut);
        } else {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockP, PackedBlockData, FloatComponent, IgnoreComponent, IgnoreComponent,
                        IgnoreComponent>(m_localPs.begin(), inputMesh, bufferOut);
        }
    } else {
        if (bufferOut.m_positions.m_flags & hclVectorBuffer::FLAG_ALIGNED) {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, SIMDComponent, IgnoreComponent,
                        IgnoreComponent, IgnoreComponent>(m_localUnpackedPs.begin(), inputMesh, bufferOut);
        } else {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, FloatComponent, IgnoreComponent,
                        IgnoreComponent, IgnoreComponent>(m_localUnpackedPs.begin(), inputMesh, bufferOut);
        }
    }

    mStream.timerCommand("Et");
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPOperator_executeCpu
