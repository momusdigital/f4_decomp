// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

// @f4 0x141dfe4f0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclObjectSpaceMeshMeshDeformPOperator;

struct hclObjectSpaceMeshMeshDeformPOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator(hclObjectSpaceMeshMeshDeformPOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator

// @f4 0x141dfe590  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPOperator.h:65
// The default constructor of hclObjectSpaceMeshMeshDeformPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (30).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclObjectSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPOperator();
};

hclObjectSpaceMeshMeshDeformPOperator::hclObjectSpaceMeshMeshDeformPOperator()
{
    type = 30;
}

// @f4 0x141dfe5d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclObjectSpaceDeformer_LocalBlockP_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hclObjectSpaceDeformer_LocalBlockP_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hclObjectSpaceDeformer_LocalBlockP_hkContainerHeapAllocator_dtor

// @f4 0x141dfe630  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedP {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedP(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedP

// @f4 0x141dfe6c0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPOperator.h:21
namespace ns_hclObjectSpaceMeshMeshDeformPOperator_operator_delete {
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
void hclObjectSpaceMeshMeshDeformPOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPOperator_operator_delete

// @f4 0x141dfe710
namespace ns_hclObjectSpaceMeshMeshDeformPOperator_scalar_deleting_dtor {
// Scalar deleting destructor shape for the Havok cloth operator: runs the destructor and, when bit 0 of the flags is
// set, frees the block on the thread's Havok heap with the size recorded in the object (or the class size when the
// object has none recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;


struct hkMemoryRouter
{
	uint64_t unk00;  // 00
	uint64_t m_stack_m_impl;  // 08
	uint64_t unk10;  // 10
	uint64_t m_stack_m_cur;  // 18
	uint64_t m_stack_m_end;  // 20
	uint64_t m_stack_m_firstNonLifoEnd;  // 28
	uint64_t m_stack_m_cachedEmptySlab;  // 30
	uint64_t m_stack_m_slabAllocator;  // 38
	uint64_t m_stack_m_largeAllocator;  // 40
	uint64_t m_stack_m_internalAllocator;  // 48
	uint64_t m_temp;  // 50
	hkMemoryAllocator* heap;  // 58
};

class hclObjectSpaceMeshMeshDeformPOperator
{
public:
	void hclObjectSpaceMeshMeshDeformPOperator_dtor();
	hclObjectSpaceMeshMeshDeformPOperator* hclObjectSpaceMeshMeshDeformPOperator_scalar_deleting_dtor(uint32_t a_flags);

	virtual void Unk00();

	uint16_t referenceCount;   // 08
	uint16_t memSizeAndFlags;  // 0A
	uint32_t unk0C;            // 0C
	uint64_t m_name_m_stringAndFlag;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t m_inputTrianglesSubset_m_data;  // 30
	uint64_t unk38;  // 38
	uint64_t m_triangleFromMeshTransforms_m_data;  // 40
	uint64_t unk48;  // 48
	uint64_t m_objectSpaceDeformer_m_fourBlendEntries_m_data;  // 50
	uint64_t unk58;  // 58
	uint64_t m_objectSpaceDeformer_m_threeBlendEntries_m_data;  // 60
	uint64_t unk68;  // 68
	uint64_t m_objectSpaceDeformer_m_twoBlendEntries_m_data;  // 70
	uint64_t unk78;  // 78
	uint64_t m_objectSpaceDeformer_m_oneBlendEntries_m_data;  // 80
	uint64_t unk88;  // 88
	uint64_t m_objectSpaceDeformer_m_controlBytes_m_data;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t m_localPs_m_data;  // A8
	uint64_t unkB0;  // B0
	uint64_t m_localUnpackedPs_m_data;  // B8
	uint64_t unkC0;  // C0
};

// src: RTTI (hclObjectSpaceMeshMeshDeformPOperator, virtual slot 0)
hclObjectSpaceMeshMeshDeformPOperator* hclObjectSpaceMeshMeshDeformPOperator::hclObjectSpaceMeshMeshDeformPOperator_scalar_deleting_dtor(uint32_t a_flags)
{
	hclObjectSpaceMeshMeshDeformPOperator_dtor();
	if (a_flags & 1) {
		int size = memSizeAndFlags == 0xFFFF ? (int)sizeof(hclObjectSpaceMeshMeshDeformPOperator) : memSizeAndFlags;
		hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
		router->heap->blockFree(this, size);
	}
	return this;
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPOperator_scalar_deleting_dtor

// @f4 0x141dfe770  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclObjectSpaceDeformer_LocalBlockP_clearAndDeallocate {
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_hclObjectSpaceDeformer_LocalBlockP_clearAndDeallocate(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclObjectSpaceDeformer_LocalBlockP_clearAndDeallocate

// @f4 0x141dfe7d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_LocalBlockUnpackedP {
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate_LocalBlockUnpackedP(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_LocalBlockUnpackedP

// @f4 0x141dfe850  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockP {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockP(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockP

// @f4 0x141dfe8b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedP {
struct hkMemoryAllocator
{
    virtual void Reserved0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void FreeBlock(void* memory, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline void ReleaseBlock(void* memory, uint32_t bytes)
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->FreeBlock(memory, bytes);
}

struct HavokArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedP(HavokArray* array)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        const uint32_t capacity = capacityAndFlags & 0x3fffffffu;
        ReleaseBlock(array->data, capacity * 256);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedP

// @f4 0x142b0d070  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPOperatorReflection.cpp:62
extern const char hclObjectSpaceMeshMeshDeformPOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceMeshMeshDeformPOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPOperatorClass, "hclObjectSpaceMeshMeshDeformPOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 200, 0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0d0e0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPOperatorReflection.cpp:104
extern const void* hclObjectSpaceMeshMeshDeformPOperatorTypeInfo;
extern const void* hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_scopedName;
extern void (*hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_size;
extern char str_hclObjectSpaceMeshMeshDeformPOperator[];
extern char str_hclObjectSpaceMeshMeshDeformPOperator_2[];
void* getVtablehclObjectSpaceMeshMeshDeformPOperator();
void finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator();
void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator();

void init_hclObjectSpaceMeshMeshDeformPOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceMeshMeshDeformPOperator();
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo = str_hclObjectSpaceMeshMeshDeformPOperator;
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_scopedName = str_hclObjectSpaceMeshMeshDeformPOperator_2;
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator;
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator;
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_vtable = pResult;
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_size = 0xc8;
}
