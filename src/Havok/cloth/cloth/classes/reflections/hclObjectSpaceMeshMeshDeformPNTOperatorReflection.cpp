// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "havok_base.h"
#include "types/hkBool.h"

// @f4 0x141dfe080  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclObjectSpaceMeshMeshDeformPNTOperator;

struct hclObjectSpaceMeshMeshDeformPNTOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator(hclObjectSpaceMeshMeshDeformPNTOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator

// @f4 0x141dfe120  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTOperator.h:65
// The default constructor of hclObjectSpaceMeshMeshDeformPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (32).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclObjectSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPNTOperator();
};

hclObjectSpaceMeshMeshDeformPNTOperator::hclObjectSpaceMeshMeshDeformPNTOperator()
{
    type = 32;
}

// @f4 0x141dfe160  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_LocalBlockPNT {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_LocalBlockPNT(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 384);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_LocalBlockPNT

// @f4 0x141dfe1c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedPNT {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedPNT(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 768);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedPNT

// @f4 0x141dfe250  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNTOperator.h:21
namespace ns_hclObjectSpaceMeshMeshDeformPNTOperator_operator_delete {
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
void hclObjectSpaceMeshMeshDeformPNTOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPNTOperator_operator_delete

// @f4 0x141dfe2a0
namespace ns_hclObjectSpaceMeshMeshDeformPNTOperator_scalar_deleting_dtor {
void hclObjectSpaceMeshMeshDeformPNTOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceMeshMeshDeformPNTOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceMeshMeshDeformPNTOperator(void* object, uint32_t flags) {
    hclObjectSpaceMeshMeshDeformPNTOperator_dtor(object);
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
}   // namespace ns_hclObjectSpaceMeshMeshDeformPNTOperator_scalar_deleting_dtor

// @f4 0x141dfe300  Havok/common/base/container/array/hkarray.inl:169
class hkArrayBase_hclObjectSpaceDeformer_LocalBlockPNT_clearAndDeallocate_Allocator {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Free(void* block, uint32_t size);
};

struct hkArrayBase_hclObjectSpaceDeformer_LocalBlockPNT_clearAndDeallocate_Buffer {
    void* data;
    uint32_t used;
    int32_t capacity;
};

// Releases the buffer's storage when it is heap-owned and resets it to the empty state.
void hkArrayBase_hclObjectSpaceDeformer_LocalBlockPNT_clearAndDeallocate(hkArrayBase_hclObjectSpaceDeformer_LocalBlockPNT_clearAndDeallocate_Buffer* buffer, hkArrayBase_hclObjectSpaceDeformer_LocalBlockPNT_clearAndDeallocate_Allocator* allocator)
{
    buffer->used = 0;
    if (buffer->capacity >= 0) {
        allocator->Free(buffer->data, (buffer->capacity & 0x3fffffff) * 0x180);
    }
    buffer->data = 0;
    buffer->capacity = 0x80000000;
}

// @f4 0x141dfe350  Havok/common/base/container/array/hkarray.inl:169

// class key unknown (no RTTI)
class hclObjectSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct LocalBlockUnpackedPNT {
        uint8_t data[0x300];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclObjectSpaceDeformer::LocalBlockUnpackedPNT)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// @f4 0x141dfe3c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockPNT {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockPNT(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 384);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockPNT

// @f4 0x141dfe420  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedPNT {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedPNT(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 768);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedPNT

// @f4 0x142b0cfa0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTOperatorReflection.cpp:62
extern const char hclObjectSpaceMeshMeshDeformPNTOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPNTOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceMeshMeshDeformPNTOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPNTOperatorClass, "hclObjectSpaceMeshMeshDeformPNTOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 200, 0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPNTOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0d010  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTOperatorReflection.cpp:104
extern const void* hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo;
extern const void* hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_m_scopedName;
extern void (*hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_m_size;
extern char str_hclObjectSpaceMeshMeshDeformPNTOperator[];
extern char str_hclObjectSpaceMeshMeshDeformPNTOperator_2[];
void* getVtablehclObjectSpaceMeshMeshDeformPNTOperator();
void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator();
void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator();

void init_hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceMeshMeshDeformPNTOperator();
	hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo = str_hclObjectSpaceMeshMeshDeformPNTOperator;
	hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_m_scopedName = str_hclObjectSpaceMeshMeshDeformPNTOperator_2;
	hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator;
	hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator;
	hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_m_vtable = pResult;
	hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_m_size = 0xc8;
}
