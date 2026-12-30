// Functions of Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include "shared/Member40_Object.h"
#include "types/hclBuffer.h"

// @f4 0x141eb4c50  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNOperatorCpu.cpp:15
extern "C" {
    extern void* hclBoneSpaceMeshMeshDeformPNOperator_vftable[];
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
        vtbl = hclBoneSpaceMeshMeshDeformPNOperator_vftable;
    }
};

struct LocalOp : public Mid {
    Arr a1;
    Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    LocalOp();
};

LocalOp::LocalOp() : Mid(0x1b) {
    hkStringPtr_operator_assign_char(nameSlot, "Bone-Space Mesh Mesh Deform Operator (PN)");
}

// @f4 0x141eb4cc0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNOperatorCpu.cpp:20
namespace ns_hclBoneSpaceMeshMeshDeformPNOperator_dtor {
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

struct hclBoneSpaceMeshMeshDeformPNOperator {
    const void* vtable;     // 0x00
    uint8_t blockAlloc[0x90];
    HeapArray m_localPNs;   // 0x98
    HeapArray m_localUnpackedPNs;    // 0xa8
};

extern const char hclBoneSpaceMeshMeshDeformPNOperator_vftable;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hclBoneSpaceMeshMeshDeformOperator_dtor(Operator*);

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

void hclBoneSpaceMeshMeshDeformPNOperator_dtor(hclBoneSpaceMeshMeshDeformPNOperator* self)
{
    self->vtable = &hclBoneSpaceMeshMeshDeformPNOperator_vftable;
    Release(&self->m_localUnpackedPNs, 512);
    Release(&self->m_localPNs, 384);
    hclBoneSpaceMeshMeshDeformOperator_dtor((Operator*)self);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNOperator_dtor

// @f4 0x141eb4d80  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNOperatorCpu.cpp:25
class hclBoneSpaceMeshMeshDeformPNOperator;

unsigned int hclBoneSpaceMeshMeshDeformPNOperator_spuElfsSupported(const hclBoneSpaceMeshMeshDeformPNOperator*)
{
    return 0x1u;
}

// @f4 0x141eb4d90  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNOperatorCpu.cpp:30
void hclBoneSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclBoneSpaceMeshMeshDeformPNOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclBoneSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141eb4db0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNOperatorCpu.cpp:90
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	char pad28[0x18];
	Member40_Object k40;
};

void hclBufferUsageTracker_flagTrianglesRead(unsigned __int64, unsigned int);
void hclBufferUsageTracker_flagAllVerticesRead(unsigned __int64, unsigned int, unsigned int);
void hclBoneSpaceDeformer_flagVerticesWritten(void*, unsigned __int64, unsigned int, unsigned int);

void hclBoneSpaceMeshMeshDeformPNOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclBufferUsageTracker_flagTrianglesRead(auiArg1, apThis->u20);
	hclBufferUsageTracker_flagAllVerticesRead(auiArg1, apThis->u20, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 1);
}

// @f4 0x141eb4e20  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNOperatorCpu.cpp:45
namespace ns_hclBoneSpaceMeshMeshDeformPNOperator_executeCpu {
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

namespace hclBoneSpaceDeformer
{
    struct LocalBlockPN;
    struct LocalBlockUnpackedPN;
}

namespace hclNSBoneSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
    struct IgnoreComponent;
}


class hclBoneSpaceMeshMeshDeformOperator
{
    char m_baseData[152];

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


class hclBoneSpaceMeshMeshDeformPNOperator : public hclBoneSpaceMeshMeshDeformOperator
{
public:
    BlockArray<hclBoneSpaceDeformer::LocalBlockPN> m_localPNs;
    BlockArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN> m_localUnpackedPNs;

    void executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const;
};

// src: PC_PDB_2019 0x141eb4e20
void hclBoneSpaceMeshMeshDeformPNOperator::executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, "TtBone-Space Mesh Mesh Deform (PN)");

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
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }

    timer_begin(tls, str_Et);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNOperator_executeCpu
