// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>
#include "shared/Part.h"
#include "havok_base.h"
#include "types/hkBool.h"

// @f4 0x141df5e80  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclBoneSpaceMeshMeshDeformPNOperator;

struct hclBoneSpaceMeshMeshDeformPNOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator(hclBoneSpaceMeshMeshDeformPNOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator

// @f4 0x141df6000  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperator.h:102
namespace ns_hclBoneSpaceMeshMeshDeformOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclBoneSpaceMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (0).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct hkStringPtr {
    hkStringPtr() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* m_stringAndFlag;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    hkStringPtr   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformOperator();
    virtual ~hclBoneSpaceMeshMeshDeformOperator();
};

hclBoneSpaceMeshMeshDeformOperator::hclBoneSpaceMeshMeshDeformOperator()
{
    type = 0;
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df6040  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNOperator.h:65
// The default constructor of hclBoneSpaceMeshMeshDeformPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (27).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclBoneSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
};

hclBoneSpaceMeshMeshDeformPNOperator::hclBoneSpaceMeshMeshDeformPNOperator()
{
    type = 27;
}

// @f4 0x141df6080  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclBoneSpaceDeformer_FourBlendEntryBlock {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Free(void* memory, uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void FreeBuffer(void* memory, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator* ShapeHeap()
{
    return &hkContainerHeapAllocator_s_alloc;
}

struct ShapeArray
{
    void* storage;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor_FourBlendEntryBlock();
};

void ShapeArray::hkArray_dtor_FourBlendEntryBlock()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        ShapeHeap()->FreeBuffer(storage, (capacityAndFlags & 0x3fffffff) * 48u);
    }
    storage = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclBoneSpaceDeformer_FourBlendEntryBlock

// @f4 0x141df60e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclBoneSpaceDeformer_LocalBlockPN_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hclBoneSpaceDeformer_LocalBlockPN_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 384);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hclBoneSpaceDeformer_LocalBlockPN_hkContainerHeapAllocator_dtor

// @f4 0x141df6140  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPN {
class hkMemoryAllocator;

class hkMemoryAllocator {
public:
    virtual void Unknown00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPN_Buffer {
    void* data;
    uint32_t used;
    int32_t capacity;
};

extern char hkContainerHeapAllocator_s_alloc;

// Releases the buffer's storage when it is heap-owned and resets it to the empty state.
void hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPN(hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPN_Buffer* buffer)
{
    buffer->used = 0;
    if (buffer->capacity >= 0) {
        ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->Free(buffer->data, (buffer->capacity & 0x3fffffff) * 512);
    }
    buffer->data = 0;
    buffer->capacity = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPN

// @f4 0x141df61a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclBoneSpaceDeformer_OneBlendEntryBlock {
// Base interface of the Havok memory system; only the virtuals up to bufFree
// matter for the array.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// Allocator that hands the request to the heap.  // src: PDB 1.10.155
struct hkContainerHeapAllocator : hkMemoryAllocator
{
	static hkContainerHeapAllocator s_alloc;
};

// Single bone-space blend entry; the buffer is freed in 64-byte blocks.
// src: PDB 1.10.155
struct OneBlendEntryBlock
{
	unsigned char m_pad[0x40];
};

// src: PDB 1.10.155
struct OneBlendEntryBlockArray
{
	OneBlendEntryBlock* m_data;   // 0x00
	int m_size;                   // 0x08
	int m_capacityAndFlags;       // 0x0C, top two bits carry flags
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// Empties the array and returns its buffer to the heap.  A negative capacity
// means the array still uses inplace storage, so only the bookkeeping is reset.
// src: PDB 1.10.155  hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock,
// hkContainerHeapAllocator>::~hkArray
void hkArray_dtor_hclBoneSpaceDeformer_OneBlendEntryBlock(OneBlendEntryBlockArray* array)
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	int capacityAndFlags = array->m_capacityAndFlags;

	array->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		allocator.bufFree(array->m_data, (capacityAndFlags & 0x3FFFFFFF) * 64);
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
	else
	{
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
}
}   // namespace ns_hkArray_dtor_hclBoneSpaceDeformer_OneBlendEntryBlock

// @f4 0x141df6200  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclBoneSpaceDeformer_ThreeBlendEntryBlock {
struct hkMemoryAllocator {
    virtual void Reserved0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* memory, int32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct ArrayEntry;

struct EntryArray {
    ArrayEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_dtor_ThreeBlendEntryBlock();
};

void EntryArray::hkArray_dtor_ThreeBlendEntryBlock()
{
    const int32_t entrySize = 48;
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Free(entries, (capacity & 0x3fffffff) * entrySize);
    }
    entries = nullptr;
    capacityAndFlags = INT_MIN;
}
}   // namespace ns_hkArray_dtor_hclBoneSpaceDeformer_ThreeBlendEntryBlock

// @f4 0x141df6260  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclBoneSpaceDeformer_TwoBlendEntryBlock {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor_hclBoneSpaceDeformer_TwoBlendEntryBlock();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkArray_dtor_hclBoneSpaceDeformer_TwoBlendEntryBlock()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 48u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclBoneSpaceDeformer_TwoBlendEntryBlock

// @f4 0x141df6320
namespace ns_hclBoneSpaceDeformer_dtor {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* hkBaseObject_vftable[];struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};struct hclBoneSpaceDeformer{Array a,b,c,d,e;void hclBoneSpaceDeformer_dtor();};void hclBoneSpaceDeformer::hclBoneSpaceDeformer_dtor(){e.Clear(1);d.Clear(64);c.Clear(48);b.Clear(48);a.Clear(48);}
}   // namespace ns_hclBoneSpaceDeformer_dtor

// @f4 0x141df6460  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperator.h:21
namespace ns_hclBoneSpaceMeshMeshDeformOperator_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};



template<typename T> class hkThreadLocalData;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclBoneSpaceMeshMeshDeformOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_operator_delete

// @f4 0x141df64b0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNOperator.h:21
namespace ns_hclBoneSpaceMeshMeshDeformPNOperator_operator_delete {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned hkMemoryRouter_s_memoryRouter;

// src: PDB 1.10.155
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned int numBytes);
};

// src: PDB 1.10.155
struct Router
{
    hkMemoryAllocator* m_allocators[12];
};

// hclBoneSpaceMeshMeshDeformPNOperator::operator delete  // src: PDB 1.10.155
void hclBoneSpaceMeshMeshDeformPNOperator_operator_delete(unsigned short* p, unsigned __int64 nbytes)
{
    unsigned short count = p[5];
    unsigned __int64 size = nbytes;
    if (count != 0xFFFF)
        size = count;

    Router* router = (Router*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    router->m_allocators[11]->blockFree(p, (unsigned int)size);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNOperator_operator_delete

// @f4 0x141df6500
namespace ns_hclBoneSpaceMeshMeshDeformOperator_scalar_deleting_dtor {
void hclBoneSpaceMeshMeshDeformOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 152 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_scalar_deleting_dtor

// @f4 0x141df6560
namespace ns_hclBoneSpaceMeshMeshDeformPNOperator_scalar_deleting_dtor {
void hclBoneSpaceMeshMeshDeformPNOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPNOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 184 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNOperator_scalar_deleting_dtor

// @f4 0x141df65c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclBoneSpaceDeformer_FourBlendEntryBlock_clearAndDeallocate {
// Clears the count and returns owned storage through the allocator.
struct hkMemoryAllocator {
 virtual void slot0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_hclBoneSpaceDeformer_FourBlendEntryBlock_clearAndDeallocate(hkMemoryAllocator& memory);
};
void Buffer::hkArrayBase_hclBoneSpaceDeformer_FourBlendEntryBlock_clearAndDeallocate(hkMemoryAllocator& alloc) {
 used=0;
 if((capacityFlags&0x80000000)==0) alloc.returnStorage(storage,(capacityFlags&0x3fffffff)*48);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_hclBoneSpaceDeformer_FourBlendEntryBlock_clearAndDeallocate

// @f4 0x141df6610  Havok/common/base/container/array/hkarray.inl:169

// class key unknown (no RTTI)
class hclBoneSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct LocalBlockPN {
        uint8_t data[0x180];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBoneSpaceDeformer::LocalBlockPN)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// @f4 0x141df6660  Havok/common/base/container/array/hkarray.inl:169
struct BlockAllocator {
    virtual void AllocateBlock();
    virtual void AllocateBlocks();
    virtual void GetAllocatedSize();
    virtual void ResizeBlock();
    virtual void FreeBlock(void* entries, uint32_t bytes);
};

struct BlockArray {
    void* entries;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArrayBase_hclBoneSpaceDeformer_LocalBlockUnpackedPN_clearAndDeallocate(BlockAllocator* allocator);
};

void BlockArray::hkArrayBase_hclBoneSpaceDeformer_LocalBlockUnpackedPN_clearAndDeallocate(BlockAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
        allocator->FreeBlock(entries, (capacity & 0x3fffffff) * 512u);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}

// @f4 0x141df66c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclBoneSpaceDeformer_OneBlendEntryBlock_clearAndDeallocate {
struct OneBlendEntryBlock { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    OneBlendEntryBlock* data;
    int count;
    int capacity;
    void hkArrayBase_hclBoneSpaceDeformer_OneBlendEntryBlock_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclBoneSpaceDeformer_OneBlendEntryBlock_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(OneBlendEntryBlock));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclBoneSpaceDeformer_OneBlendEntryBlock_clearAndDeallocate

// @f4 0x141df6720  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclBoneSpaceDeformer_ThreeBlendEntryBlock_clearAndDeallocate {
struct ThreeBlendEntryBlock { unsigned int values[12]; };
struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    ThreeBlendEntryBlock* data;
    int count;
    int capacity;
    void hkArrayBase_hclBoneSpaceDeformer_ThreeBlendEntryBlock_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_hclBoneSpaceDeformer_ThreeBlendEntryBlock_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(ThreeBlendEntryBlock));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclBoneSpaceDeformer_ThreeBlendEntryBlock_clearAndDeallocate

// @f4 0x141df6770  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclBoneSpaceDeformer_TwoBlendEntryBlock_clearAndDeallocate {
// Clears the count and returns owned storage through the allocator.
struct hkMemoryAllocator {
 virtual void slot0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_hclBoneSpaceDeformer_TwoBlendEntryBlock_clearAndDeallocate(hkMemoryAllocator& memory);
};
void Buffer::hkArrayBase_hclBoneSpaceDeformer_TwoBlendEntryBlock_clearAndDeallocate(hkMemoryAllocator& alloc) {
 used=0;
 if((capacityFlags&0x80000000)==0) alloc.returnStorage(storage,(capacityFlags&0x3fffffff)*48);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_hclBoneSpaceDeformer_TwoBlendEntryBlock_clearAndDeallocate

// @f4 0x141df6820  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_FourBlendEntryBlock {
// Havok memory allocator; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* memory, int sizeInBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A 0x30-byte array element.
struct FourBlendEntryBlock
{
    uint8_t itemData[0x30];
};

// hkArray: data, size, capacity with the "do not deallocate" flag in bit 31.
struct ItemArray
{
    FourBlendEntryBlock* data;
    int size;                 // 0x08
    int capacityAndFlags;     // 0x0c

    void hkArray_clearAndDeallocate_FourBlendEntryBlock();
};

// clearAndDeallocate: empties the array and frees its buffer unless it does not own it.
void ItemArray::hkArray_clearAndDeallocate_FourBlendEntryBlock()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(FourBlendEntryBlock)));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_FourBlendEntryBlock

// @f4 0x141df6880  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPN {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPN(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 384);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPN

// @f4 0x141df68e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPN {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPN(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPN

// @f4 0x141df6940  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_OneBlendEntryBlock {
// Base interface of the Havok memory system; only the virtuals up to bufFree
// matter for the array.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// Allocator that hands the request to the heap.  // src: PDB 1.10.155
struct hkContainerHeapAllocator : hkMemoryAllocator
{
	static hkContainerHeapAllocator s_alloc;
};

// Single bone-space blend entry; the buffer is freed in 64-byte blocks.
// src: PDB 1.10.155
struct OneBlendEntryBlock
{
	unsigned char m_pad[0x40];
};

// src: PDB 1.10.155
struct OneBlendEntryBlockArray
{
	OneBlendEntryBlock* m_data;   // 0x00
	int m_size;                   // 0x08
	int m_capacityAndFlags;       // 0x0C, top two bits carry flags
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// Empties the array and returns its buffer to the heap.  A negative capacity
// means the array still uses inplace storage, so only the bookkeeping is reset.
// src: PDB 1.10.155  hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock,
// hkContainerHeapAllocator>::clearAndDeallocate
void hkArray_clearAndDeallocate_hclBoneSpaceDeformer_OneBlendEntryBlock(OneBlendEntryBlockArray* array)
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	int capacityAndFlags = array->m_capacityAndFlags;

	array->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		allocator.bufFree(array->m_data, (capacityAndFlags & 0x3FFFFFFF) * 64);
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
	else
	{
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_OneBlendEntryBlock

// @f4 0x141df69a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_ThreeBlendEntryBlock {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_ThreeBlendEntryBlock(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_ThreeBlendEntryBlock

// @f4 0x141df6a00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_TwoBlendEntryBlock {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclBoneSpaceDeformer_TwoBlendEntryBlock(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_TwoBlendEntryBlock

// @f4 0x142b0b3e0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNOperatorReflection.cpp:62
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclBoneSpaceMeshMeshDeformPNOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNOperatorClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclBoneSpaceMeshMeshDeformPNOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNOperatorClass, "hclBoneSpaceMeshMeshDeformPNOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 0xb8,
                  0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0b450  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNOperatorReflection.cpp:104
extern const void* hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo;
extern const void* hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_scopedName;
extern void (*hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_size;
extern char str_hclBoneSpaceMeshMeshDeformPNOperator[];
extern char str_hclBoneSpaceMeshMeshDeformPNOperator_2[];
void* getVtablehclBoneSpaceMeshMeshDeformPNOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator();

void init_hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNOperator();
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo = str_hclBoneSpaceMeshMeshDeformPNOperator;
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_scopedName = str_hclBoneSpaceMeshMeshDeformPNOperator_2;
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator;
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator;
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_vtable = pResult;
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_m_size = 0xb8;
}
