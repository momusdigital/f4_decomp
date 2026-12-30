// Functions of Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ContainerAllocator.h"
#include "shared/HeapAllocator.h"

// @f4 0x141eb5d00  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_FloatComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x4];
    uint8_t field_40;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNT_PackedBlockData_FloatComponent_IgnoreComponent(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_FloatComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNT_PackedBlockData_FloatComponent_IgnoreComponent(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_FloatComponent

// @f4 0x141eb5e90  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_IgnoreComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x4];
    uint8_t field_40;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_IgnoreComponent(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_IgnoreComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_IgnoreComponent(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_IgnoreComponent

// @f4 0x141eb6020  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMesh {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x4];
    uint8_t field_40;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTOperato(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMesh(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTOperato(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMesh

// @f4 0x141eb61b0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMesh_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x4];
    uint8_t field_40;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTOperato_2(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMesh_2(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTOperato_2(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMesh_2

// @f4 0x141eb6340  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_FloatComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x4];
    uint8_t field_40;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNT_UnpackedBlockData_FloatComponent(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_FloatComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNT_UnpackedBlockData_FloatComponent(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_FloatComponent

// @f4 0x141eb64d0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_SIMDComponent_IgnoreComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x4];
    uint8_t field_40;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNT_UnpackedBlockData_SIMDComponent_IgnoreComponent(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_SIMDComponent_IgnoreComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNT_UnpackedBlockData_SIMDComponent_IgnoreComponent(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNT_UnpackedBlockData_SIMDComponent_IgnoreComponent

// @f4 0x141eb6660  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTOperatorCpu {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x4];
    uint8_t field_40;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTOperatorCpu(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTOperatorCpu(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTOperatorCpu(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTOperatorCpu

// @f4 0x141eb67f0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTOperatorCpu_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t count;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t field_c0;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x4];
    uint8_t field_40;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTOperatorCpu_2(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTOperatorCpu_2(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTOperatorCpu_2(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTOperatorCpu_2
