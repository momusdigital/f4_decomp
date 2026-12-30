// Functions of Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTBOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ContainerAllocator.h"
#include "shared/HeapAllocator.h"

// @f4 0x141ebac60  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent {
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

struct hclObjectSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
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
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclObjectSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(hclObjectSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(&owner->field_50, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent

// @f4 0x141ebadf0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes {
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

struct hclObjectSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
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
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclObjectSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes(hclObjectSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT(&owner->field_50, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes

// @f4 0x141ebaf80  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes_2 {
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

struct hclObjectSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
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
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclObjectSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_2(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes_2(hclObjectSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_2(&owner->field_50, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes_2

// @f4 0x141ebb110  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes_3 {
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

struct hclObjectSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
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
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclObjectSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_3(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes_3(hclObjectSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_3(&owner->field_50, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes_3

// @f4 0x141ebb2a0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes_4 {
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

struct hclObjectSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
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
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclObjectSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_4(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes_4(hclObjectSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_4(&owner->field_50, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceMes_4

// @f4 0x141ebb430  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent {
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

struct hclObjectSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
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
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclObjectSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(hclObjectSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(&owner->field_50, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent

// @f4 0x141ebb5c0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator {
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

struct hclObjectSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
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
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclObjectSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator(hclObjectSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu(&owner->field_50, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator

// @f4 0x141ebb750  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator_2 {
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

struct hclObjectSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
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
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclObjectSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_2(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator_2(hclObjectSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_2(&owner->field_50, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator_2

// @f4 0x141ebb8e0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator_3 {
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

struct hclObjectSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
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
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclObjectSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_3(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator_3(hclObjectSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_3(&owner->field_50, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator_3

// @f4 0x141ebba70  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator_4 {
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

struct hclObjectSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t count;
    uint8_t pad_3c[0x14];
    uint8_t field_50;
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
void hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclObjectSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, LocalArray* array);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_4(void* owner, void* first, Element* data, Target* target);

void hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator_4(hclObjectSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->count;
    if (count == 0) {
        count = inputMesh->count;
    }
    if (inputMesh->count != 0) {
        LocalArray triangleTransforms(count);
        triangleTransforms.size = count;
        hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->field_c0, &triangleTransforms);
        hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_4(&owner->field_50, currentBlendValues, triangleTransforms.data, outputMesh);
    }
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_executeCpu_hclObjectSpaceMeshMeshDeformPNTBOperator_4
