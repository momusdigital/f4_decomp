// Functions of Havok/cloth/cloth/classes/reflections/hclSimpleMeshBoneDeformOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "shared/ValueBuffer.h"
#include "havok_base.h"

// @f4 0x141e00d30  Havok/cloth/cloth/classes/reflections/hclSimpleMeshBoneDeformOperatorReflection.cpp:69
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimpleMeshBoneDeformOperatorTriangleBonePair()
{
}

// @f4 0x141e00d80  Havok/cloth/cloth/classes/reflections/hclSimpleMeshBoneDeformOperatorReflection.cpp:126
namespace ns_cleanupLoadedObjecthclSimpleMeshBoneDeformOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclSimpleMeshBoneDeformOperator;

struct hclSimpleMeshBoneDeformOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimpleMeshBoneDeformOperator(hclSimpleMeshBoneDeformOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclSimpleMeshBoneDeformOperator

// @f4 0x141e00df0  Havok/cloth/cloth/operator/meshbonedeform/hclSimpleMeshBoneDeformOperator.h:101
// The default constructor of hclSimpleMeshBoneDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (17).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    hclSimpleMeshBoneDeformOperator();
    virtual ~hclSimpleMeshBoneDeformOperator();
};

hclSimpleMeshBoneDeformOperator::hclSimpleMeshBoneDeformOperator()
{
    type = 17;
}

// @f4 0x141e00e30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclSimpleMeshBoneDeformOperator {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_hclSimpleMeshBoneDeformOperator(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_hclSimpleMeshBoneDeformOperator

// @f4 0x141e00f60  Havok/cloth/cloth/operator/meshbonedeform/hclSimpleMeshBoneDeformOperator.h:28
namespace ns_hclSimpleMeshBoneDeformOperator_operator_delete {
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
void hclSimpleMeshBoneDeformOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclSimpleMeshBoneDeformOperator_operator_delete

// @f4 0x141e00fb0
namespace ns_hclSimpleMeshBoneDeformOperator_scalar_deleting_dtor {
void hclSimpleMeshBoneDeformOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimpleMeshBoneDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimpleMeshBoneDeformOperator(void* object, uint32_t flags) {
    hclSimpleMeshBoneDeformOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 72 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclSimpleMeshBoneDeformOperator_scalar_deleting_dtor

// @f4 0x141e01010  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hclSimpleMeshBoneDeformOperator {
typedef float Element;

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
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hclSimpleMeshBoneDeformOperator(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_hclSimpleMeshBoneDeformOperator(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hclSimpleMeshBoneDeformOperator

// @f4 0x141e01080  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclSimpleMeshBoneDeformOperator {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclSimpleMeshBoneDeformOperator(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclSimpleMeshBoneDeformOperator

// @f4 0x142b0e340  Havok/cloth/cloth/classes/reflections/hclSimpleMeshBoneDeformOperatorReflection.cpp:110
extern unsigned char hclSimpleMeshBoneDeformOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclSimpleMeshBoneDeformOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimpleMeshBoneDeformOperatorClass()
{
    hkClass_ctor(hclSimpleMeshBoneDeformOperatorClass, "hclSimpleMeshBoneDeformOperator", hclOperatorClass, 72, 0, 0, 0, 0, hclSimpleMeshBoneDeformOperatorClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b0e3b0  Havok/cloth/cloth/classes/reflections/hclSimpleMeshBoneDeformOperatorReflection.cpp:59
extern unsigned char hclSimpleMeshBoneDeformOperator_TriangleBonePairClass_Members[];
extern unsigned char hclSimpleMeshBoneDeformOperatorTriangleBonePairClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimpleMeshBoneDeformOperatorTriangleBonePairClass()
{
    hkClass_ctor(hclSimpleMeshBoneDeformOperatorTriangleBonePairClass, "hclSimpleMeshBoneDeformOperatorTriangleBonePair", 0, 4, 0, 0, 0, 0, hclSimpleMeshBoneDeformOperator_TriangleBonePairClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b0e410  Havok/cloth/cloth/classes/reflections/hclSimpleMeshBoneDeformOperatorReflection.cpp:152
extern const void* hclSimpleMeshBoneDeformOperatorTypeInfo;
extern const void* hclSimpleMeshBoneDeformOperatorTypeInfo_m_scopedName;
extern void (*hclSimpleMeshBoneDeformOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclSimpleMeshBoneDeformOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclSimpleMeshBoneDeformOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclSimpleMeshBoneDeformOperatorTypeInfo_m_size;
extern char str_hclSimpleMeshBoneDeformOperator[];
extern char str_hclSimpleMeshBoneDeformOperator_2[];
void* getVtablehclSimpleMeshBoneDeformOperator();
void finishLoadedObjecthclSimpleMeshBoneDeformOperator();
void cleanupLoadedObjecthclSimpleMeshBoneDeformOperator();

void init_hclSimpleMeshBoneDeformOperatorTypeInfo()
{
	void* pResult = getVtablehclSimpleMeshBoneDeformOperator();
	hclSimpleMeshBoneDeformOperatorTypeInfo = str_hclSimpleMeshBoneDeformOperator;
	hclSimpleMeshBoneDeformOperatorTypeInfo_m_scopedName = str_hclSimpleMeshBoneDeformOperator_2;
	hclSimpleMeshBoneDeformOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclSimpleMeshBoneDeformOperator;
	hclSimpleMeshBoneDeformOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclSimpleMeshBoneDeformOperator;
	hclSimpleMeshBoneDeformOperatorTypeInfo_m_vtable = pResult;
	hclSimpleMeshBoneDeformOperatorTypeInfo_m_size = 0x48;
}
