// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141dfdbf0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTBOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclObjectSpaceMeshMeshDeformPNTBOperator;

struct hclObjectSpaceMeshMeshDeformPNTBOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator(hclObjectSpaceMeshMeshDeformPNTBOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator

// @f4 0x141dfdc90  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTBOperator.h:65
// The default constructor of hclObjectSpaceMeshMeshDeformPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (33).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTBOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPNTBOperator();
};

hclObjectSpaceMeshMeshDeformPNTBOperator::hclObjectSpaceMeshMeshDeformPNTBOperator()
{
    type = 33;
}

// @f4 0x141dfdcd0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockPNTB {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hclObjectSpaceDeformer_LocalBlockPNTB(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockPNTB

// @f4 0x141dfdd30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedPNTB {
class hkMemoryAllocator {
public:
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* memory, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The container heap allocator.  src: modding community (hkContainerHeapAllocator::s_alloc)
inline hkMemoryAllocator& ContainerAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct LocalBlockUnpackedPNTB {
    uint8_t bytes[0x400];
};

// A Havok-style array.  src: modding community (hkArray)
struct Block1KArray {
    LocalBlockUnpackedPNTB* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not owned.
void hkArray_dtor_LocalBlockUnpackedPNTB(Block1KArray* array) {
    array->size = 0;
    if ((array->capacityAndFlags & 0x80000000) == 0) {
        ContainerAllocator().bufFree(array->data, (array->capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(LocalBlockUnpackedPNTB)));
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedPNTB

// @f4 0x141dfddc0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTBOperator.h:21
namespace ns_hclObjectSpaceMeshMeshDeformPNTBOperator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct Block;

// Per-thread handler of blocks.
class hkMemoryAllocator
{
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void Handle(Block* block, uint32_t tag);
};

// Thread-local context: handler at 0x58.
struct ThreadContext
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* handler;  // 0x58
};

// A block with an optional 16-bit tag at 0x0a (0xffff = none).
struct Block
{
    uint8_t unk00[0x0a];
    uint16_t tag;  // 0x0a
};

// Passes the block to this thread's handler, using its own tag when it has one.
void hclObjectSpaceMeshMeshDeformPNTBOperator_operator_delete(Block* p, uint64_t nbytes)
{
    if (p->tag != 0xffff)
        nbytes = p->tag;
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->handler->Handle(p, static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPNTBOperator_operator_delete

// @f4 0x141dfde10
namespace ns_hclObjectSpaceMeshMeshDeformPNTBOperator_scalar_deleting_dtor {
void hclObjectSpaceMeshMeshDeformPNTBOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceMeshMeshDeformPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceMeshMeshDeformPNTBOperator(void* object, uint32_t flags) {
    hclObjectSpaceMeshMeshDeformPNTBOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 200 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPNTBOperator_scalar_deleting_dtor

// @f4 0x141dfde70  Havok/common/base/container/array/hkarray.inl:169
// Memory allocator interface; slot 4 frees a buffer of a given size.
class BufferAllocator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void FreeBuffer(void* buffer, int size);
};

// A 0x200-byte element.
struct LargeElement
{
    uint8_t data[0x200];
};

// Dynamic array; bit 31 of the capacity word marks storage it does not own.
struct LargeElementArray
{
    LargeElement* data;
    int size;              // 0x08
    int capacityAndFlags;  // 0x0c

    void hkArrayBase_hclObjectSpaceDeformer_LocalBlockPNTB_clearAndDeallocate(BufferAllocator* allocator);
};

// Empties the array and releases its storage when owned, leaving it with no buffer.
void LargeElementArray::hkArrayBase_hclObjectSpaceDeformer_LocalBlockPNTB_clearAndDeallocate(BufferAllocator* allocator)
{
    size = 0;
    if ((capacityAndFlags & 0x80000000) == 0)
        allocator->FreeBuffer(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(LargeElement));
    data = 0;
    capacityAndFlags = 0x80000000;
}

// @f4 0x141dfded0  Havok/common/base/container/array/hkarray.inl:169
class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct Element
{
    char bytes[1024];
};

struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArrayBase_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedPNTB(hkDataAllocator& alloc);

    Element* m_data;          // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

void hkArray::hkArrayBase_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedPNTB(hkDataAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// @f4 0x141dfdf50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockPNTB {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockPNTB(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockPNTB

// @f4 0x141dfdfb0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedPNTB {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct LocalBlockUnpackedPNTB { char data[1024]; };

struct Arr
{
    LocalBlockUnpackedPNTB* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArray_clearAndDeallocate_LocalBlockUnpackedPNTB();
};

void Arr::hkArray_clearAndDeallocate_LocalBlockUnpackedPNTB()
{
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(LocalBlockUnpackedPNTB));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedPNTB

// @f4 0x142b0ced0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTBOperatorReflection.cpp:62
extern const char hclObjectSpaceMeshMeshDeformPNTBOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPNTBOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceMeshMeshDeformPNTBOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPNTBOperatorClass, "hclObjectSpaceMeshMeshDeformPNTBOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 200, 0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0cf40  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTBOperatorReflection.cpp:104
extern const char* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo;
extern const char* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_scopedName;
extern void* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_finishLoadedObjectFunction;
extern void* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_size;
void* getVtablehclObjectSpaceMeshMeshDeformPNTBOperator();
void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator(void* apObject);
void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator(void* apObject);

void init_hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo()
{
	void* pType = getVtablehclObjectSpaceMeshMeshDeformPNTBOperator();
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo = "hclObjectSpaceMeshMeshDeformPNTBOperator";
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_scopedName = "!hclObjectSpaceMeshMeshDeformPNTBOperator";
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator;
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator;
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_vtable = pType;
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_size = 0xc8;
}
