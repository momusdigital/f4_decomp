// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/Alloc.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/Part.h"

// @f4 0x141dfcea0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator {
extern const void* hclOperator_vftable[];
extern const void* hclObjectSpaceMeshMeshDeformPNOperator_vftable[];

struct OperatorName
{
    void* value;
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(OperatorName* name) throw();

struct ClothOperator
{
    const void* dispatch;
    int32_t references;
    uint32_t memoryFlags;
    OperatorName name;
    uint32_t deformFlags;

    ClothOperator() throw()
    {
        dispatch = hclOperator_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(&name);
        dispatch = hclObjectSpaceMeshMeshDeformPNOperator_vftable;
        deformFlags = 0x1f;
    }
};

void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator(void* p)
{
    if (p)
        new (p) ClothOperator;
}
}   // namespace ns_finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator

// @f4 0x141dfcee0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclObjectSpaceMeshMeshDeformPNOperator;

struct hclObjectSpaceMeshMeshDeformPNOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator(hclObjectSpaceMeshMeshDeformPNOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator

// @f4 0x141dfcef0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNOperatorReflection.cpp:82
namespace ns_getVtablehclObjectSpaceMeshMeshDeformPNOperator {
// Havok class reflection: builds a throw-away instance in finish-loading mode on the stack and returns the
// vtable pointer it was given, so the registry can bind loaded objects to the class.


struct hkStringPtr
{
	const char* stringAndFlag;  // 00
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(hkStringPtr* a_string, hkFinishLoadedObjectFlag a_flag);

class hclOperator
{
public:
	hclOperator(hkFinishLoadedObjectFlag a_flag)
	{
		hkStringPtr_ctor_hkFinishLoadedObjectFlag(&name, a_flag);
	}

	virtual void getClassType();

	uint32_t memSizeAndFlags;  // 08
	hkStringPtr name;          // 10
	uint32_t operatorID;       // 18
	uint32_t type;             // 1C
};

class hclObjectSpaceMeshMeshDeformPNOperator : public hclOperator
{
public:
	hclObjectSpaceMeshMeshDeformPNOperator(hkFinishLoadedObjectFlag a_flag) :
		hclOperator(a_flag)
	{
	}

	virtual void getClassType();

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
	uint64_t m_localPNs_m_data;  // A8
	uint64_t unkB0;  // B0
	uint64_t m_localUnpackedPNs_m_data;  // B8
	uint64_t unkC0;  // C0
	uint64_t unkC8;  // C8
};

// src: Havok class reflection boilerplate (getVtable<class>), class from RTTI
const void* getVtablehclObjectSpaceMeshMeshDeformPNOperator()
{
	hkFinishLoadedObjectFlag flag;
	hclObjectSpaceMeshMeshDeformPNOperator u(flag);
	return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehclObjectSpaceMeshMeshDeformPNOperator

// @f4 0x141dfd060  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperator.h:105
namespace ns_hclObjectSpaceMeshMeshDeformOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclObjectSpaceMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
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
class hclObjectSpaceMeshMeshDeformOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformOperator();
    virtual ~hclObjectSpaceMeshMeshDeformOperator();
};

hclObjectSpaceMeshMeshDeformOperator::hclObjectSpaceMeshMeshDeformOperator()
{
    type = 0;
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfd0a0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNOperator.h:65
// The default constructor of hclObjectSpaceMeshMeshDeformPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (31).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclObjectSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPNOperator();
};

hclObjectSpaceMeshMeshDeformPNOperator::hclObjectSpaceMeshMeshDeformPNOperator()
{
    type = 31;
}

// @f4 0x141dfd0e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclObjectSpaceDeformer_FourBlendEntryBlock {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0xe0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_dtor_hclObjectSpaceDeformer_FourBlendEntryBlock

// @f4 0x141dfd150  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_LocalBlockPN {
// Empties a Havok array of 256-byte elements and gives its buffer back to the container heap allocator (unless the
// buffer is not owned), leaving it with no storage.

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* a_data, int32_t a_numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct LocalBlockPN
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
	uint64_t unkC0;  // C0
	uint64_t unkC8;  // C8
	uint64_t unkD0;  // D0
	uint64_t unkD8;  // D8
	uint64_t unkE0;  // E0
	uint64_t unkE8;  // E8
	uint64_t unkF0;  // F0
	uint64_t unkF8;  // F8
};

struct Element256Array
{
	void hkArray_dtor_LocalBlockPN();

	LocalBlockPN* data;           // 00
	int32_t size;               // 08
	int32_t capacityAndFlags;   // 0C
};

void Element256Array::hkArray_dtor_LocalBlockPN()
{
	size = 0;
	if (capacityAndFlags >= 0)
	{
		hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
		allocator->bufFree(data, (int32_t)((capacityAndFlags & 0x3FFFFFFF) * sizeof(LocalBlockPN)));
	}
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_LocalBlockPN

// @f4 0x141dfd1b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedPN {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedPN(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedPN

// @f4 0x141dfd210  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclObjectSpaceDeformer_OneBlendEntryBlock {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hclObjectSpaceDeformer_OneBlendEntryBlock(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclObjectSpaceDeformer_OneBlendEntryBlock

// @f4 0x141dfd270  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclObjectSpaceDeformer_ThreeBlendEntryBlock {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0xb0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_dtor_hclObjectSpaceDeformer_ThreeBlendEntryBlock

// @f4 0x141dfd2e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclObjectSpaceDeformer_TwoBlendEntryBlock {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hclObjectSpaceDeformer_TwoBlendEntryBlock(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclObjectSpaceDeformer_TwoBlendEntryBlock

// @f4 0x141dfd3a0
namespace ns_hclObjectSpaceDeformer_dtor {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* hkBaseObject_vftable[];struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};struct hclObjectSpaceDeformer{Array a,b,c,d,e;void hclObjectSpaceDeformer_dtor();};void hclObjectSpaceDeformer::hclObjectSpaceDeformer_dtor(){e.Clear(1);d.Clear(64);c.Clear(128);b.Clear(176);a.Clear(224);}
}   // namespace ns_hclObjectSpaceDeformer_dtor

// @f4 0x141dfd4e0  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperator.h:21
namespace ns_hclObjectSpaceMeshMeshDeformOperator_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclObjectSpaceMeshMeshDeformOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_operator_delete

// @f4 0x141dfd530  Havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformPNOperator.h:21
namespace ns_hclObjectSpaceMeshMeshDeformPNOperator_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclObjectSpaceMeshMeshDeformPNOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPNOperator_operator_delete

// @f4 0x141dfd580
namespace ns_hclObjectSpaceMeshMeshDeformOperator_scalar_deleting_dtor {
struct HavokAllocator;

struct HavokAllocatorDispatch
{
    void* (*allocateBlock)(HavokAllocator* allocator, int32_t size);
    void* (*allocateBuffer)(HavokAllocator* allocator, int32_t& size);
    void (*freeBlock)(HavokAllocator* allocator, void* block, int32_t size);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

struct HavokMemoryRouter
{
    HavokAllocator* allocatorSlots[11];
    HavokAllocator* heap;
};

struct hclObjectSpaceMeshMeshDeformOperator
{
    void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

void hclObjectSpaceMeshMeshDeformOperator_dtor(hclObjectSpaceMeshMeshDeformOperator* object);

hclObjectSpaceMeshMeshDeformOperator* hclObjectSpaceMeshMeshDeformOperator_scalar_deleting_dtor(hclObjectSpaceMeshMeshDeformOperator* object, uint32_t flags)
{
    hclObjectSpaceMeshMeshDeformOperator_dtor(object);
    if (flags & 1)
    {
        const uint16_t storedSize = object->allocationSize;
        int32_t size = 0xa8;
        if (storedSize != uint16_t(-1))
        {
            size = storedSize;
        }
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        HavokAllocator* allocator = router->heap;
        allocator->dispatch->freeBlock(allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_scalar_deleting_dtor

// @f4 0x141dfd5e0
namespace ns_hclObjectSpaceMeshMeshDeformPNOperator_scalar_deleting_dtor {
void hclObjectSpaceMeshMeshDeformPNOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceMeshMeshDeformPNOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceMeshMeshDeformPNOperator(void* object, uint32_t flags) {
    hclObjectSpaceMeshMeshDeformPNOperator_dtor(object);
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
}   // namespace ns_hclObjectSpaceMeshMeshDeformPNOperator_scalar_deleting_dtor

// @f4 0x141dfd640  Havok/common/base/container/array/hkarray.inl:169
struct BlockAllocator
{
    virtual void* Allocate(uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void Free(void* block, uint32_t bytes);
    virtual void* Resize(void* block, uint32_t oldBytes, uint32_t newBytes);
    virtual void FreeBuffer(void* block, uint32_t bytes);
};

struct ArrayStorage
{
    void* entries;
    uint32_t length;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_FourBlendEntryBlock(BlockAllocator* allocator);
};

void ArrayStorage::hkArrayBase_clearAndDeallocate_FourBlendEntryBlock(BlockAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    length = 0;
    if (capacity >= 0)
        allocator->FreeBuffer(entries, (static_cast<uint32_t>(capacity) & 0x3fffffffu) * 0xe0u);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}

// @f4 0x141dfd6a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclObjectSpaceDeformer_LocalBlockPN_clearAndDeallocate {
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_hclObjectSpaceDeformer_LocalBlockPN_clearAndDeallocate(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclObjectSpaceDeformer_LocalBlockPN_clearAndDeallocate

// @f4 0x141dfd700  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_LocalBlockUnpackedPN {
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate_LocalBlockUnpackedPN(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_LocalBlockUnpackedPN

// @f4 0x141dfd760  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclObjectSpaceDeformer_OneBlendEntryBlock_clearAndDeallocate {
struct OneBlendEntryBlock { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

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
    OneBlendEntryBlock* data;
    int count;
    int capacity;
    void hkArrayBase_hclObjectSpaceDeformer_OneBlendEntryBlock_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclObjectSpaceDeformer_OneBlendEntryBlock_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(OneBlendEntryBlock));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclObjectSpaceDeformer_OneBlendEntryBlock_clearAndDeallocate

// @f4 0x141dfd7c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_ThreeBlendEntryBlock {

// class key unknown (no RTTI)
class hclObjectSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct ThreeBlendEntryBlock {
        uint8_t data[0xB0];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclObjectSpaceDeformer::ThreeBlendEntryBlock)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_ThreeBlendEntryBlock

// @f4 0x141dfd820  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclObjectSpaceDeformer_TwoBlendEntryBlock_clearAndDeallocate {
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_hclObjectSpaceDeformer_TwoBlendEntryBlock_clearAndDeallocate(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclObjectSpaceDeformer_TwoBlendEntryBlock_clearAndDeallocate

// @f4 0x141dfd8e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_FourBlendEntryBlock {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0xe0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_FourBlendEntryBlock

// @f4 0x141dfd950  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockPN {
// Storage of a dynamic array: element pointer, element count, and capacity with flag bits in the top two bits.
// src: reasoned from the layout
struct BSTArrayStorage {
    void* data;
    uint32_t count;
    uint32_t capacityAndFlags;
};

// Global heap manager that owns the engine's allocation blocks. Only the fifth table entry is used here.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* Allocate(uint32_t size);
    virtual void Free(void* block, uint32_t size);
    virtual void bufAlloc();
    virtual void Release(void* block, uint32_t sizeKey);
};

extern void* hkContainerHeapAllocator_s_alloc;

// Empties the array and releases its block unless the top capacity bit is set.
void hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockPN(BSTArrayStorage* array)
{
    array->count = 0;
    if (!(array->capacityAndFlags & 0x80000000)) {
        uint32_t capacity = array->capacityAndFlags;
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->Release(array->data, (capacity & 0x3fffffff) * 256u);
    }
    array->data = nullptr;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockPN

// @f4 0x141dfd9b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedPN {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedPN(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedPN

// @f4 0x141dfda10  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_OneBlendEntryBlock {
struct hkMemoryAllocator
{
    virtual void ReserveSlot();
    virtual void CommitSlot();
    virtual void AllocateBlock();
    virtual void ResizeBlock();
    virtual void FreeBlock(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct EntryBuffer
{
    void* entries;
    uint32_t count;
    int32_t capacityFlags;

    void hkArray_clearAndDeallocate_hclObjectSpaceDeformer_OneBlendEntryBlock();
};

inline void FreeEntries(void* entries, uint32_t bytes)
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->FreeBlock(entries, bytes);
}

void EntryBuffer::hkArray_clearAndDeallocate_hclObjectSpaceDeformer_OneBlendEntryBlock()
{
    const int32_t flags = capacityFlags;
    count = 0;
    if (flags >= 0)
    {
        FreeEntries(entries, (flags & 0x3fffffff) * 64);
    }
    entries = 0;
    capacityFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_OneBlendEntryBlock

// @f4 0x141dfda70  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_ThreeBlendEntryBlock {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0xb0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_ThreeBlendEntryBlock

// @f4 0x141dfdae0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_TwoBlendEntryBlock {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclObjectSpaceDeformer_TwoBlendEntryBlock(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_TwoBlendEntryBlock

// @f4 0x142b0ce00  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNOperatorReflection.cpp:62
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclObjectSpaceMeshMeshDeformPNOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPNOperatorClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclObjectSpaceMeshMeshDeformPNOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPNOperatorClass, "hclObjectSpaceMeshMeshDeformPNOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 0xc8,
                  0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPNOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0ce70  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNOperatorReflection.cpp:104
uint64_t getVtablehclObjectSpaceMeshMeshDeformPNOperator(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char str_hclObjectSpaceMeshMeshDeformPNOperator[];
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_size;
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo;
extern unsigned char str_hclObjectSpaceMeshMeshDeformPNOperator_2[];
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_vtable;
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_scopedName;
extern unsigned char finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator[];
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_finishLoadedObjectFunction;
extern unsigned char cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator[];
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_cleanupLoadedObjectFunction;

uint64_t init_hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = getVtablehclObjectSpaceMeshMeshDeformPNOperator(arg1, arg2, arg3, arg4);
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_size = 0xc8;
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo = reinterpret_cast<uintptr_t>(str_hclObjectSpaceMeshMeshDeformPNOperator);
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_vtable = value1;
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_scopedName = reinterpret_cast<uintptr_t>(str_hclObjectSpaceMeshMeshDeformPNOperator_2);
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_finishLoadedObjectFunction = reinterpret_cast<uintptr_t>(finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator);
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_cleanupLoadedObjectFunction = reinterpret_cast<uintptr_t>(cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator);
    return value1;
}
