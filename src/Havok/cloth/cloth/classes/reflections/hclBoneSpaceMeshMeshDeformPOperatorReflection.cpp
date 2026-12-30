// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "havok_base.h"
#include "types/hkBool.h"

// @f4 0x141df7410  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclBoneSpaceMeshMeshDeformPOperator;

struct hclBoneSpaceMeshMeshDeformPOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator(hclBoneSpaceMeshMeshDeformPOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator

// @f4 0x141df74b0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPOperator.h:65
// The default constructor of hclBoneSpaceMeshMeshDeformPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (26).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclBoneSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPOperator();
};

hclBoneSpaceMeshMeshDeformPOperator::hclBoneSpaceMeshMeshDeformPOperator()
{
    type = 26;
}

// @f4 0x141df74f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclBoneSpaceDeformer_LocalBlockP_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hclBoneSpaceDeformer_LocalBlockP_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hclBoneSpaceDeformer_LocalBlockP_hkContainerHeapAllocator_dtor

// @f4 0x141df7550  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedP {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedP(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedP

// @f4 0x141df75e0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPOperator.h:21
namespace ns_hclBoneSpaceMeshMeshDeformPOperator_operator_delete {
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
void hclBoneSpaceMeshMeshDeformPOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPOperator_operator_delete

// @f4 0x141df7630
namespace ns_hclBoneSpaceMeshMeshDeformPOperator_scalar_deleting_dtor {
void hclBoneSpaceMeshMeshDeformPOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPOperator_dtor(object);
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
}   // namespace ns_hclBoneSpaceMeshMeshDeformPOperator_scalar_deleting_dtor

// @f4 0x141df7690  Havok/common/base/container/array/hkarray.inl:169
struct Element256
{
    unsigned char unknown000[0x100];
};

class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_hclBoneSpaceDeformer_LocalBlockP_clearAndDeallocate(MemoryAllocator& allocator);

    Element256* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_hclBoneSpaceDeformer_LocalBlockP_clearAndDeallocate(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element256));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}

// @f4 0x141df76f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclBoneSpaceDeformer_LocalBlockUnpackedP_clearAndDeallocate {
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_hclBoneSpaceDeformer_LocalBlockUnpackedP_clearAndDeallocate(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclBoneSpaceDeformer_LocalBlockUnpackedP_clearAndDeallocate

// @f4 0x141df7770  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockP {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockP(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockP

// @f4 0x141df77d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedP {
struct PhysicsArrayEntry;
struct HavokHeap;

struct HeapDispatch
{
    void* allocateBlock;
    void* freeBlock;
    void* allocateBuffer;
    void* freeBuffer;
    void (*releaseArray)(HavokHeap* heap, void* storage, int32_t bytes);
};

struct HavokHeap
{
    const HeapDispatch* dispatch;

    void ReleaseArray(void* storage, int32_t bytes)
    {
        dispatch->releaseArray(this, storage, bytes);
    }
};

extern HavokHeap hkContainerHeapAllocator_s_alloc;

struct PhysicsArray
{
    PhysicsArrayEntry* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedP();
};

void PhysicsArray::hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedP()
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        const int32_t elementBytes = 256;
        hkContainerHeapAllocator_s_alloc.ReleaseArray(data, (capacity & 0x3fffffff) * elementBytes);
    }
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedP

// @f4 0x142b0b650  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPOperatorReflection.cpp:62
extern const char hclBoneSpaceMeshMeshDeformPOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceMeshMeshDeformPOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPOperatorClass, "hclBoneSpaceMeshMeshDeformPOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 184, 0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0b6c0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPOperatorReflection.cpp:104
extern const void* hclBoneSpaceMeshMeshDeformPOperatorTypeInfo;
extern const void* hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_m_scopedName;
extern void (*hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_m_size;
extern char str_hclBoneSpaceMeshMeshDeformPOperator[];
extern char str_hclBoneSpaceMeshMeshDeformPOperator_2[];
void* getVtablehclBoneSpaceMeshMeshDeformPOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator();

void init_hclBoneSpaceMeshMeshDeformPOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPOperator();
	hclBoneSpaceMeshMeshDeformPOperatorTypeInfo = str_hclBoneSpaceMeshMeshDeformPOperator;
	hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_m_scopedName = str_hclBoneSpaceMeshMeshDeformPOperator_2;
	hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator;
	hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator;
	hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_m_vtable = pResult;
	hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_m_size = 0xb8;
}
