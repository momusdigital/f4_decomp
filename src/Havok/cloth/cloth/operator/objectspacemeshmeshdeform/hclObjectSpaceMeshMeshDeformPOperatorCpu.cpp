// Functions of Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141eb7d30  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPOperatorCpu.cpp:15
extern "C" {
    extern void* hclObjectSpaceMeshMeshDeformPOperator_vftable[];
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
        vtbl = hclObjectSpaceMeshMeshDeformPOperator_vftable;
    }
};

struct LocalOp : public Mid {
    Arr a1;
    Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    LocalOp();
};

LocalOp::LocalOp() : Mid(0x1e) {
    hkStringPtr_operator_assign_char(nameSlot, "Object-Space Mesh Mesh Deform Operator (P)");
}

// @f4 0x141eb7da0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPOperatorCpu.cpp:20
namespace ns_hclObjectSpaceMeshMeshDeformPOperator_dtor {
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

struct hclObjectSpaceMeshMeshDeformPOperator {
    const void* vtable;     // 0x00
    uint8_t blockAlloc[0xa0];
    HeapArray m_localPs;   // 0xa8
    HeapArray m_localUnpackedPs;    // 0xb8
};

extern const char hclObjectSpaceMeshMeshDeformPOperator_vftable;
extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hclObjectSpaceMeshMeshDeformOperator_dtor(hclObjectSpaceMeshMeshDeformPOperator* self);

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

void hclObjectSpaceMeshMeshDeformPOperator_dtor(hclObjectSpaceMeshMeshDeformPOperator* self)
{
    self->vtable = &hclObjectSpaceMeshMeshDeformPOperator_vftable;
    Release(&self->m_localUnpackedPs, 256);
    Release(&self->m_localPs, 128);
    hclObjectSpaceMeshMeshDeformOperator_dtor(self);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPOperator_dtor

// @f4 0x141eb7e60  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPOperatorCpu.cpp:25
class hclObjectSpaceMeshMeshDeformPOperator;

unsigned int hclObjectSpaceMeshMeshDeformPOperator_spuElfsSupported(const hclObjectSpaceMeshMeshDeformPOperator*)
{
    return 0x1u;
}

// @f4 0x141eb7e70  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPOperatorCpu.cpp:30
void hclObjectSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclObjectSpaceMeshMeshDeformPOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclObjectSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141eb7e90  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPOperatorCpu.cpp:82
struct Object;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	char pad28[0x28];
	Member50_Object k50;
};

void hclBufferUsageTracker_flagTrianglesRead(unsigned __int64, unsigned int);
void hclBufferUsageTracker_flagAllVerticesRead(unsigned __int64, unsigned int, unsigned int);
void hclObjectSpaceDeformer_flagVerticesWritten(void*, unsigned __int64, unsigned int, unsigned int);

void hclObjectSpaceMeshMeshDeformPOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclBufferUsageTracker_flagTrianglesRead(auiArg1, apThis->u20);
	hclBufferUsageTracker_flagAllVerticesRead(auiArg1, apThis->u20, 0);
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k50, auiArg1, apThis->u24, 0);
}

// @f4 0x141eb7ee0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPOperatorCpu.cpp:45
namespace ns_hclObjectSpaceMeshMeshDeformPOperator_executeCpu {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long tlsIndex);

extern const char str_Et[];  // "Et"
extern const char str_TtObject_Space_Mesh_Mesh_Deform_P[];  // "TtObject-Space Mesh Mesh Deform (P)"
extern unsigned hkMonitorStream_m_instance;

struct hclBuffer {
    char pad[0x20];
    uint8_t m_flags;
};

struct hclObjectSpaceMeshMeshDeformPOperator {
    char pad[0xa8];
    void* m_localPs_data;              // 0xa8
    int32_t m_localPs_size;            // 0xb0
    char pad2[0x4];
    void* m_localUnpackedPs_data;      // 0xb8
};

extern "C" {
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockP_PackedBlockData_FloatComponent(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockP_PackedBlockData_SIMDComponent(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedP_UnpackedBlockData_FloatComponent(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedP_UnpackedBlockData_SIMDComponent(hclObjectSpaceMeshMeshDeformPOperator* pOperator, void* pData, const hclBuffer* pInputMesh, const hclBuffer* pBufferOut);
}

void __fastcall hclObjectSpaceMeshMeshDeformPOperator_executeCpu(
    hclObjectSpaceMeshMeshDeformPOperator* pOperator,
    const hclBuffer* inputMesh,
    const hclBuffer* bufferOut)  // src: PDB 1.10.155 (hclObjectSpaceMeshMeshDeformPOperator::executeCpu)
{
    unsigned long slotID = hkMonitorStream_m_instance;
    unsigned __int64* pValue = (unsigned __int64*)TlsGetValue(slotID);
    unsigned __int64 cursor = pValue[1];

    if (cursor < pValue[3]) {
        *(unsigned __int64*)cursor = (unsigned __int64)str_TtObject_Space_Mesh_Mesh_Deform_P;
        uint32_t timeLow = (uint32_t)__rdtsc();
        *(uint32_t*)(cursor + 8) = timeLow;
        pValue[1] = cursor + 16;
    }

    if (pOperator->m_localPs_size > 0) {
        void* pData = pOperator->m_localPs_data;
        if (bufferOut->m_flags & 1) {
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockP_PackedBlockData_SIMDComponent(pOperator, pData, inputMesh, bufferOut);
        } else {
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockP_PackedBlockData_FloatComponent(pOperator, pData, inputMesh, bufferOut);
        }
    } else {
        void* pData = pOperator->m_localUnpackedPs_data;
        if (bufferOut->m_flags & 1) {
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedP_UnpackedBlockData_SIMDComponent(pOperator, pData, inputMesh, bufferOut);
        } else {
            hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedP_UnpackedBlockData_FloatComponent(pOperator, pData, inputMesh, bufferOut);
        }
    }

    unsigned __int64 cursor2 = pValue[1];
    if (cursor2 < pValue[3]) {
        *(unsigned __int64*)cursor2 = (unsigned __int64)str_Et;
        *(uint32_t*)(cursor2 + 8) = (uint32_t)__rdtsc();
        pValue[1] = cursor2 + 16;
    }
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPOperator_executeCpu
