// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "havok_base.h"
#include "types/hkBool.h"

// @f4 0x141df6f90  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclBoneSpaceMeshMeshDeformPNTOperator;

struct hclBoneSpaceMeshMeshDeformPNTOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator(hclBoneSpaceMeshMeshDeformPNTOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator

// @f4 0x141df7030  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTOperator.h:66
// The default constructor of hclBoneSpaceMeshMeshDeformPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (28).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclBoneSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNTOperator();
};

hclBoneSpaceMeshMeshDeformPNTOperator::hclBoneSpaceMeshMeshDeformPNTOperator()
{
    type = 28;
}

// @f4 0x141df7070  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclBoneSpaceDeformer_LocalBlockPNT_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hclBoneSpaceDeformer_LocalBlockPNT_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hclBoneSpaceDeformer_LocalBlockPNT_hkContainerHeapAllocator_dtor

// @f4 0x141df70d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPNT {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPNT(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 768);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPNT

// @f4 0x141df7160  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTOperator.h:21
namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_operator_delete {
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
void hclBoneSpaceMeshMeshDeformPNTOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_operator_delete

// @f4 0x141df71b0
namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_scalar_deleting_dtor {
void hclBoneSpaceMeshMeshDeformPNTOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNTOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNTOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPNTOperator_dtor(object);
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
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTOperator_scalar_deleting_dtor

// @f4 0x141df7210  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclBoneSpaceDeformer_LocalBlockPNT_clearAndDeallocate {
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_hclBoneSpaceDeformer_LocalBlockPNT_clearAndDeallocate(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclBoneSpaceDeformer_LocalBlockPNT_clearAndDeallocate

// @f4 0x141df7270  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNT {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// class key unknown (no RTTI)
class hclBoneSpaceDeformer {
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
void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBoneSpaceDeformer::LocalBlockUnpackedPNT)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNT

// @f4 0x141df72e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPNT {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPNT(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPNT

// @f4 0x141df7340  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNT {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAlloc(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator* ArrayAllocator()
{
    return &hkContainerHeapAllocator_s_alloc;
}

struct RecordArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNT(RecordArray* records)
{
    int32_t capacityAndFlags = records->capacityAndFlags;
    records->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t capacity = static_cast<uint32_t>(capacityAndFlags) & 0x3fffffffu;
        ArrayAllocator()->BufferFree(records->data, static_cast<int32_t>(capacity * 0x300u));
    }
    records->data = 0;
    records->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNT

// @f4 0x142b0b580  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTOperatorReflection.cpp:62
extern const char hclBoneSpaceMeshMeshDeformPNTOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNTOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceMeshMeshDeformPNTOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNTOperatorClass, "hclBoneSpaceMeshMeshDeformPNTOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 184, 0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNTOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0b5f0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTOperatorReflection.cpp:104
extern const void* hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo;
extern const void* hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_m_scopedName;
extern void (*hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_m_size;
extern char str_hclBoneSpaceMeshMeshDeformPNTOperator[];
extern char str_hclBoneSpaceMeshMeshDeformPNTOperator_2[];
void* getVtablehclBoneSpaceMeshMeshDeformPNTOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator();

void init_hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNTOperator();
	hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo = str_hclBoneSpaceMeshMeshDeformPNTOperator;
	hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_m_scopedName = str_hclBoneSpaceMeshMeshDeformPNTOperator_2;
	hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator;
	hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator;
	hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_m_vtable = pResult;
	hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_m_size = 0xb8;
}
