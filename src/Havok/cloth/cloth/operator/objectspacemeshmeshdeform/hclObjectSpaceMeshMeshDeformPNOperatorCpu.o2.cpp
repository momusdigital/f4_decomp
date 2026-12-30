// Functions of Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "types/hclBuffer.h"
#include "types/hclBufferUsage.h"

// @f4 0x141eb87c0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNOperatorCpu.cpp:15
extern "C" {
    extern void* hclObjectSpaceMeshMeshDeformPNOperator_vftable[];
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
        vtbl = hclObjectSpaceMeshMeshDeformPNOperator_vftable;
    }
};

struct LocalOp : public Mid {
    Arr a1;
    Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    LocalOp();
};

LocalOp::LocalOp() : Mid(0x1f) {
    hkStringPtr_operator_assign_char(nameSlot, "Object-Space Mesh Mesh Deform Operator (PN)");
}

// @f4 0x141eb8830  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNOperatorCpu.cpp:20
namespace ns_hclObjectSpaceMeshMeshDeformPNOperator_dtor {
struct Operator;

// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

// A heap block of items; the top bit of capacity marks storage that must not be freed.
struct HeapArray {
    void* items;            // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

struct hclObjectSpaceMeshMeshDeformPNOperator {
    const void* vtable;     // 0x00
    uint8_t blockAlloc[0xa0];
    HeapArray m_localPNs;   // 0xa8
    HeapArray m_localUnpackedPNs;    // 0xb8
};

extern const char hclObjectSpaceMeshMeshDeformPNOperator_vftable;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hclObjectSpaceMeshMeshDeformOperator_dtor(Operator*);

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

static inline void Release(HeapArray* array, uint32_t stride)
{
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->bufFree(array->items, (capacity & 0x3fffffff) * stride);
    array->items = 0;
    array->capacity = 0x80000000;
}

void hclObjectSpaceMeshMeshDeformPNOperator_dtor(hclObjectSpaceMeshMeshDeformPNOperator* self)
{
    self->vtable = &hclObjectSpaceMeshMeshDeformPNOperator_vftable;
    Release(&self->m_localUnpackedPNs, 512);
    Release(&self->m_localPNs, 256);
    hclObjectSpaceMeshMeshDeformOperator_dtor((Operator*)self);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPNOperator_dtor

// @f4 0x141eb88f0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNOperatorCpu.cpp:25
class hclObjectSpaceMeshMeshDeformPNOperator;

unsigned int hclObjectSpaceMeshMeshDeformPNOperator_spuElfsSupported(const hclObjectSpaceMeshMeshDeformPNOperator*)
{
    return 1u;
}

// @f4 0x141eb8900  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNOperatorCpu.cpp:30
void hclObjectSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclObjectSpaceMeshMeshDeformPNOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclObjectSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141eb8920  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNOperatorCpu.cpp:91
namespace ns_hclObjectSpaceMeshMeshDeformPNOperator_getBufferUsage {
void hclBufferUsageTracker_flagTrianglesRead(void* context, uint32_t buffer);
void hclBufferUsageTracker_flagAllVerticesRead(void* context, uint32_t buffer, uint32_t flags);
void hclObjectSpaceDeformer_flagVerticesWritten(void* deformer, void* context, uint32_t buffer, uint32_t pass);

// src: RTTI
class hclObjectSpaceMeshMeshDeformPNOperator
{
public:
    void getBufferUsage(void* context);

    uint8_t  unk00[0x20];
    uint32_t inputBuffer;  // 0x20
    uint32_t outputBuffer; // 0x24
    uint8_t  unk28[0x28];
    uint8_t  deformer[0x10]; // 0x50
};

// Virtual slot 7: prepares the input buffer, then runs both deform passes into the output buffer.
void hclObjectSpaceMeshMeshDeformPNOperator::getBufferUsage(void* tracker)
{
    hclBufferUsageTracker_flagTrianglesRead(tracker, inputBuffer);
    hclBufferUsageTracker_flagAllVerticesRead(tracker, inputBuffer, hclBufferUsage::COMPONENT_POSITION);
    hclObjectSpaceDeformer_flagVerticesWritten(deformer, tracker, outputBuffer, hclBufferUsage::COMPONENT_POSITION);
    hclObjectSpaceDeformer_flagVerticesWritten(deformer, tracker, outputBuffer, hclBufferUsage::COMPONENT_NORMAL);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPNOperator_getBufferUsage

// @f4 0x141eb8990  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNOperatorCpu.cpp:45
namespace ns_hclObjectSpaceMeshMeshDeformPNOperator_executeCpu {
extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char str_Et[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_time;
    unsigned int m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuffer* tls, const char* name)
{
    TimerEntry*& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (unsigned int)stamp;
        current = current + 1;
    }
}

namespace hclObjectSpaceDeformer
{
    struct LocalBlockPN;
    struct LocalBlockUnpackedPN;
}

namespace hclNSObjectSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
    struct IgnoreComponent;
}


class hclObjectSpaceMeshMeshDeformOperator
{
    char m_baseData[168];

protected:
    template <class A, class B, class C, class D, class E, class F>
    void _executeCpu(A const*, hclBuffer const&, hclBuffer const&) const;
};

template <class T>
struct BlockArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};


class hclObjectSpaceMeshMeshDeformPNOperator : public hclObjectSpaceMeshMeshDeformOperator
{
public:
    BlockArray<hclObjectSpaceDeformer::LocalBlockPN> m_localPNs;
    BlockArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN> m_localUnpackedPNs;

    void executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const;
};

// src: PC_PDB_2019 0x141eb8990
void hclObjectSpaceMeshMeshDeformPNOperator::executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, "TtObject-Space Mesh Mesh Deform (PN)");

    int component = ((const char*)&bufferOut)[0x20];
    component &= 1;
    int normal = ((const char*)&bufferOut)[0x48];
    normal &= 1;
    component = (component << 4) + normal;

    if (m_localPNs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }

    timer_begin(tls, str_Et);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPNOperator_executeCpu
