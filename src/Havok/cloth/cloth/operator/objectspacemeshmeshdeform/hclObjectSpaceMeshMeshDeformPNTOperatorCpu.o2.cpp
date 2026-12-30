// Functions of Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <limits.h>
#include <intrin.h>
#include "types/hclBufferUsage.h"

// @f4 0x141eb95c0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTOperatorCpu.cpp:15
extern "C" {
    extern void* hclObjectSpaceMeshMeshDeformPNTOperator_vftable[];
    void __fastcall hclObjectSpaceMeshMeshDeformOperator_ctor(void* p, uint32_t id);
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
    uint8_t nameSlot[0x98];
    Base(uint32_t id) { hclObjectSpaceMeshMeshDeformOperator_ctor(this, id); }
};

struct Mid : public Base {
    Mid(uint32_t id) : Base(id) {
        vtbl = hclObjectSpaceMeshMeshDeformPNTOperator_vftable;
    }
};

struct LocalOp : public Mid {
    Arr a1;
    Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    LocalOp();
};

LocalOp::LocalOp() : Mid(0x20) {
    hkStringPtr_operator_assign_char(nameSlot, "Object-Space Mesh Mesh Deform Operator (PNT)");
}

// @f4 0x141eb9630  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTOperatorCpu.cpp:20
namespace ns_hclObjectSpaceMeshMeshDeformPNTOperator_dtor {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* buffer, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* buffer, int32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hclObjectSpaceMeshMeshDeformPNTOperator_vftable[];

struct DeformOperator
{
    const void* const* dispatch;
    unsigned char operatorState[0xa0];
};
void hclObjectSpaceMeshMeshDeformOperator_dtor(DeformOperator* op);

template <class Entry>
struct DeformationBuffer
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void ClearAndDeallocate()
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
        {
            hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
            heap->BufferFree(entries, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Entry)));
        }
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct PositionNormalBlock { float values[96]; };
struct PositionNormalTangentBlock { float values[192]; };

struct hclObjectSpaceMeshMeshDeformPNTOperator : DeformOperator
{
    DeformationBuffer<PositionNormalBlock> positionNormalBlocks;
    DeformationBuffer<PositionNormalTangentBlock> positionNormalTangentBlocks;

    void hclObjectSpaceMeshMeshDeformPNTOperator_dtor();
};

void hclObjectSpaceMeshMeshDeformPNTOperator::hclObjectSpaceMeshMeshDeformPNTOperator_dtor()
{
    dispatch = hclObjectSpaceMeshMeshDeformPNTOperator_vftable;
    positionNormalTangentBlocks.ClearAndDeallocate();
    positionNormalBlocks.ClearAndDeallocate();
    hclObjectSpaceMeshMeshDeformOperator_dtor(this);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPNTOperator_dtor

// @f4 0x141eb96f0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTOperatorCpu.cpp:25
class hclObjectSpaceMeshMeshDeformPNTOperator;

unsigned int hclObjectSpaceMeshMeshDeformPNTOperator_spuElfsSupported(const hclObjectSpaceMeshMeshDeformPNTOperator*)
{
    return 0x1u;
}

// @f4 0x141eb9700  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTOperatorCpu.cpp:30
void hclObjectSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclObjectSpaceMeshMeshDeformPNTOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclObjectSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141eb9720  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTOperatorCpu.cpp:98
struct UsageCollector;
// Register the read usage of a buffer, and its usage by component.
void hclBufferUsageTracker_flagTrianglesRead(UsageCollector* collector, uint32_t buffer);
void hclBufferUsageTracker_flagAllVerticesRead(UsageCollector* collector, uint32_t buffer, uint32_t component);
// Register one output component of the deform.
void hclObjectSpaceDeformer_flagVerticesWritten(void* deformer, UsageCollector* collector, uint32_t buffer, uint32_t component);

// Stand-in for hclObjectSpaceMeshMeshDeformPNTOperator.
struct MeshDeformOperator {
    char pad00[0x20];
    uint32_t inputBuffer;   // 20
    uint32_t outputBuffer;  // 24
    char pad28[0x28];
    char deformer[0x10];    // 50

    void hclObjectSpaceMeshMeshDeformPNTOperator_getBufferUsage(UsageCollector* collector);
};

// src: RTTI - hclObjectSpaceMeshMeshDeformPNTOperator, virtual function slot 7: register buffer usage
// (input buffer, then position, normal and tangent of the output buffer).
void MeshDeformOperator::hclObjectSpaceMeshMeshDeformPNTOperator_getBufferUsage(UsageCollector* collector)
{
    hclBufferUsageTracker_flagTrianglesRead(collector, inputBuffer);
    hclBufferUsageTracker_flagAllVerticesRead(collector, inputBuffer, hclBufferUsage::COMPONENT_POSITION);
    hclObjectSpaceDeformer_flagVerticesWritten(deformer, collector, outputBuffer, hclBufferUsage::COMPONENT_POSITION);
    hclObjectSpaceDeformer_flagVerticesWritten(deformer, collector, outputBuffer, hclBufferUsage::COMPONENT_NORMAL);
    hclObjectSpaceDeformer_flagVerticesWritten(deformer, collector, outputBuffer, hclBufferUsage::COMPONENT_TANGENT);
}

// @f4 0x141eb97b0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTOperatorCpu.cpp:46
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

struct ProfileEntry
{
    const char* name;
    uint32_t cycles;
};

struct ProfileContext
{
    uint64_t unk00;
    ProfileEntry* writePos;
    uint64_t unk10;
    ProfileEntry* endPos;

    void Push(const char* name)
    {
        ProfileEntry* entry = writePos;
        if (entry < endPos)
        {
            entry->name = name;
            uint32_t t = (uint32_t)__rdtsc();
            ProfileEntry* next = entry + 1;
            entry->cycles = t;
            writePos = next;
        }
    }
};

struct MeshObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    void* unkA8;
    int32_t unkB0;
    uint32_t unkB4;
    void* unkB8;
};

struct FlagsObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int8_t unk20;
    uint8_t unk21;
    uint16_t unk22;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    int8_t unk48;
    uint8_t unk49;
    uint16_t unk4A;
    uint32_t unk4C;
    uint64_t unk50;
    uint64_t unk58;
    int8_t unk60;
};

extern uint32_t hkMonitorStream_m_instance;
extern const char str_Et[];

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_FloatComponent(MeshObject* mesh, void* data, void* arg2, FlagsObject* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_IgnoreComponent(MeshObject* mesh, void* data, void* arg2, FlagsObject* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclObjectSpaceMesh(MeshObject* mesh, void* data, void* arg2, FlagsObject* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclObjectSpaceMesh_2(MeshObject* mesh, void* data, void* arg2, FlagsObject* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_FloatComponent(MeshObject* mesh, void* data, void* arg2, FlagsObject* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_SIMDComponent_IgnoreComponent(MeshObject* mesh, void* data, void* arg2, FlagsObject* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTOperatorC(MeshObject* mesh, void* data, void* arg2, FlagsObject* arg3);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTOperatorC_2(MeshObject* mesh, void* data, void* arg2, FlagsObject* arg3);

void hclObjectSpaceMeshMeshDeformPNTOperator_executeCpu(MeshObject* mesh, void* inputMesh, FlagsObject* bufferOut)
{
    ProfileContext* context = (ProfileContext*)TlsGetValue(hkMonitorStream_m_instance);
    context->Push("TtObject-Space Mesh Mesh Deform (PNT)");

    unsigned code = (bufferOut->unk48 & 1) << 4;
    code += (bufferOut->unk20 & 1) << 8;
    code += bufferOut->unk60 & 1;

    if (mesh->unkB0 > 0)
    {
        void* data = mesh->unkA8;
        switch (code)
        {
        case 0x100:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclObjectSpaceMesh_2(mesh, data, inputMesh, bufferOut);
            break;
        case 0x110:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclObjectSpaceMesh(mesh, data, inputMesh, bufferOut);
            break;
        case 0x111:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_IgnoreComponent(mesh, data, inputMesh, bufferOut);
            break;
        default:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_FloatComponent(mesh, data, inputMesh, bufferOut);
            break;
        }
    }
    else
    {
        void* data = mesh->unkB8;
        switch (code)
        {
        case 0x100:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTOperatorC_2(mesh, data, inputMesh, bufferOut);
            break;
        case 0x110:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTOperatorC(mesh, data, inputMesh, bufferOut);
            break;
        case 0x111:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_SIMDComponent_IgnoreComponent(mesh, data, inputMesh, bufferOut);
            break;
        default:
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_FloatComponent(mesh, data, inputMesh, bufferOut);
            break;
        }
    }

    context->Push(str_Et);
}
