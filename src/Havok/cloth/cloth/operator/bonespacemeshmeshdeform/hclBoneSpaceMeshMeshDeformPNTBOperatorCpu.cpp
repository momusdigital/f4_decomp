// Functions of Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTBOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ContainerAllocator.h"
#include "shared/HeapAllocator.h"

// @f4 0x141eb6d90  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent {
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
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent

// @f4 0x141eb6f20  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes {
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
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes

// @f4 0x141eb70b0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_2 {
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
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_2(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_2(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_2

// @f4 0x141eb7240  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_3 {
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
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_3(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_2(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_3(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_3

// @f4 0x141eb73d0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_4 {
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
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_4(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_3(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_4(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_4

// @f4 0x141eb7560  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent {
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
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent

// @f4 0x141eb76f0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp {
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
void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp

// @f4 0x141eb7880  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_2 {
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
void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_2(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_2(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_2

// @f4 0x141eb7a10  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_3 {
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
void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_3(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_2(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_3(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_3

// @f4 0x141eb7ba0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_4 {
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
void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_4(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_3(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_4(&owner->field_40, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_4
