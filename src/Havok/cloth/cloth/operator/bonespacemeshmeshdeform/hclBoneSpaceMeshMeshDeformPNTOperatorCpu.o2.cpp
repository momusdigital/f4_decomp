// Functions of Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/Member40_Object.h"
#include "enums/hclOperatorType.h"

// @f4 0x141eb5930  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTOperatorCpu.cpp:15
namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_ctor_hclBoneSpaceMeshMeshDeformPNTOperatorCpu {
// Bone-space mesh mesh deform operator, PNT variant. Builds the operator: it runs the
// hclBoneSpaceMeshMeshDeformOperator base with kind 0x1C, installs this operator's own
// vtable, clears the two caches that follow the base, and labels the named object the base
// carries at +0x10.
// src: RTTI (this function is what stores ??_7hclBoneSpaceMeshMeshDeformPNTOperator@@6B@, and
// the executable carries the complete-object locator for the same class name)

struct hclBoneSpaceMeshMeshDeformPNTOperator;

extern "C" {

// Runs the hclBoneSpaceMeshMeshDeformOperator base of an operator.
void hclBoneSpaceMeshMeshDeformOperator_ctor(hclBoneSpaceMeshMeshDeformPNTOperator* self, uint32_t kind);

// Gives the named object an operator label.
void hkStringPtr_operator_assign_char(void* named, const char* label);

// const hclBoneSpaceMeshMeshDeformPNTOperator::`vftable'
extern unsigned char hclBoneSpaceMeshMeshDeformPNTOperator_vftable;
}

struct hclBoneSpaceMeshMeshDeformPNTOperator
{
    void*         vftable;      // 0x00
    uint32_t      m_memSizeAndRefCount;     // 0x08 set by the base
    uint32_t      field_0C;     // 0x0C set by the base
    unsigned char named[0x88];  // 0x10 named object held by the operator base
    uint64_t      m_localPNTs_m_data;     // 0x98
    uint32_t      m_localPNTs_m_size;     // 0xA0
    uint32_t      m_localPNTs_m_capacityAndFlags;     // 0xA4
    uint64_t      m_localUnpackedPNTs_m_data;     // 0xA8
    uint32_t      m_localUnpackedPNTs_m_size;     // 0xB0
    uint32_t      m_localUnpackedPNTs_m_capacityAndFlags;     // 0xB4
};

hclBoneSpaceMeshMeshDeformPNTOperator* hclBoneSpaceMeshMeshDeformPNTOperator_ctor(hclBoneSpaceMeshMeshDeformPNTOperator* self)
{
    hclBoneSpaceMeshMeshDeformOperator_ctor(self, HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_PNT);

    // Installed before anything else of this operator is touched: from here on the object
    // dispatches as a PNT operator while the rest of it is still being filled in.
    void*& table = self->vftable;
    table = &hclBoneSpaceMeshMeshDeformPNTOperator_vftable;

    self->m_localPNTs_m_capacityAndFlags = 0x80000000;
    self->m_localPNTs_m_data = 0;

    // This one is cleared here: the label's text is taken straight after it, and the two caches
    // that follow it are cleared after that.
    uint32_t& clearedA0 = self->m_localPNTs_m_size;
    clearedA0 = 0;

    self->m_localUnpackedPNTs_m_data = 0;
    self->m_localUnpackedPNTs_m_size = 0;
    self->m_localUnpackedPNTs_m_capacityAndFlags = 0x80000000;

    hkStringPtr_operator_assign_char(self->named, "Bone-Space Mesh Mesh Deform Operator (PNT)");
    return self;
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_ctor_hclBoneSpaceMeshMeshDeformPNTOperatorCpu

// @f4 0x141eb59a0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTOperatorCpu.cpp:20
namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_dtor {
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

struct hclBoneSpaceMeshMeshDeformPNTOperator {
    const void* vtable;     // 0x00
    uint8_t blockAlloc[0x90];
    HeapArray m_localPNTs;   // 0x98
    HeapArray m_localUnpackedPNTs;    // 0xa8
};

extern const char hclBoneSpaceMeshMeshDeformPNTOperator_vftable;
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

void hclBoneSpaceMeshMeshDeformPNTOperator_dtor(hclBoneSpaceMeshMeshDeformPNTOperator* self)
{
    self->vtable = &hclBoneSpaceMeshMeshDeformPNTOperator_vftable;
    Release(&self->m_localUnpackedPNTs, 768);
    Release(&self->m_localPNTs, 512);
    hclBoneSpaceMeshMeshDeformOperator_dtor((Operator*)self);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_dtor

// @f4 0x141eb5a60  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTOperatorCpu.cpp:25
class hclBoneSpaceMeshMeshDeformPNTOperator;

unsigned int hclBoneSpaceMeshMeshDeformPNTOperator_spuElfsSupported(const hclBoneSpaceMeshMeshDeformPNTOperator*)
{
    return 0x1u;
}

// @f4 0x141eb5a70  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTOperatorCpu.cpp:30
void hclBoneSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclBoneSpaceMeshMeshDeformPNTOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclBoneSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141eb5a90  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTOperatorCpu.cpp:99
namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_getBufferUsage {
struct hclBoneSpaceMeshMeshDeformPNTOperator;

struct hclBoneSpaceMeshMeshDeformPNTOperator
{
	char pad00[0x20];
	unsigned int m_inputBufferIdx;
	unsigned int m_outputBufferIdx;
	char pad28[0x18];
	Member40_Object k40;
};

void hclBufferUsageTracker_flagTrianglesRead(unsigned __int64, unsigned int);
void hclBufferUsageTracker_flagAllVerticesRead(unsigned __int64, unsigned int, unsigned int);
void hclBoneSpaceDeformer_flagVerticesWritten(void*, unsigned __int64, unsigned int, unsigned int);

void hclBoneSpaceMeshMeshDeformPNTOperator_getBufferUsage(hclBoneSpaceMeshMeshDeformPNTOperator* apThis, unsigned __int64 tracker)
{
	hclBufferUsageTracker_flagTrianglesRead(tracker, apThis->m_inputBufferIdx);
	hclBufferUsageTracker_flagAllVerticesRead(tracker, apThis->m_inputBufferIdx, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, tracker, apThis->m_outputBufferIdx, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, tracker, apThis->m_outputBufferIdx, 1);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, tracker, apThis->m_outputBufferIdx, 2);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_getBufferUsage

// @f4 0x141eb5b20  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTOperatorCpu.cpp:46
namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_executeCpu {
struct Object;
struct Object2;
struct hclBuffer;
struct hclBoneSpaceMeshMeshDeformPNTOperator;

struct Object
{
    bool pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    const char* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct hclBuffer
{
    uint8_t pad0[0x20];
    signed char m20;
    int8_t pad21[0x27];
    signed char m48;
    int8_t pad49[0x17];
    signed char m60;
};

struct hclBoneSpaceMeshMeshDeformPNTOperator
{
    uint8_t pad0[0x98];
    void* m_localPNTs_m_data;
    int m_localPNTs_m_size;
    uint8_t pada4[0x4];
    void* m_localUnpackedPNTs_m_data;
    void hclBoneSpaceMeshMeshDeformPNTOperator_executeCpu(void* apArg2, hclBuffer* apArg3);
};

extern int hkMonitorStream_m_instance;
extern unsigned char str_Et[];
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);
void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_FloatComponent(void*, void*, void*, void*);
void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_IgnoreComponent(void*, void*, void*, void*);
void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMesh(void*, void*, void*, void*);
void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMesh_2(void*, void*, void*, void*);
void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_FloatComponent(void*, void*, void*, void*);
void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_SIMDComponent_IgnoreComponent(void*, void*, void*, void*);
void hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTOperatorCpu(void*, void*, void*, void*);
void hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTOperatorCpu_2(void*, void*, void*, void*);

void hclBoneSpaceMeshMeshDeformPNTOperator::hclBoneSpaceMeshMeshDeformPNTOperator_executeCpu(void* inputMesh, hclBuffer* bufferOut)
{
    Object* __restrict result = TlsGetValue(hkMonitorStream_m_instance);
    if (result->m8 < result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtBone-Space Mesh Mesh Deform (PNT)";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    auto t1 = bufferOut->m60;
    auto t2 = bufferOut->m48;
    uint32_t value = (((t2) & 1) << 4u) + (((&bufferOut->m20)[0] & 1) << 8) + (1 & t1);
    if (this->m_localPNTs_m_size > 0) {
        void* value8 = this->m_localPNTs_m_data;
        switch (value)
        {
        case 0x100: hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMesh_2(this, value8, inputMesh, bufferOut); break;
        case 0x110: hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMesh(this, value8, inputMesh, bufferOut); break;
        case 0x111: hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_IgnoreComponent(this, value8, inputMesh, bufferOut); break;
        default: hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_FloatComponent(this, value8, inputMesh, bufferOut); break;
        }
    } else {
        void* value12 = this->m_localUnpackedPNTs_m_data;
        switch (value)
        {
        case 0x100: hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTOperatorCpu_2(this, value12, inputMesh, bufferOut); break;
        case 0x110: hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTOperatorCpu(this, value12, inputMesh, bufferOut); break;
        case 0x111: hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_SIMDComponent_IgnoreComponent(this, value12, inputMesh, bufferOut); break;
        default: hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_FloatComponent(this, value12, inputMesh, bufferOut); break;
        }
    }
    if (result->m8 < result->m18)
    {
        result->m8->m0 = (const char*)str_Et;
        Object2* value16 = result->m8;
        value16->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value16->m10;
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_executeCpu
