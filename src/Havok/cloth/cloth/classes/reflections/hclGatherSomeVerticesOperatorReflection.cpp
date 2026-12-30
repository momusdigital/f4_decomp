// Functions of Havok/cloth/cloth/classes/reflections/hclGatherSomeVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141dfba60  Havok/cloth/cloth/classes/reflections/hclGatherSomeVerticesOperatorReflection.cpp:68
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclGatherSomeVerticesOperatorVertexPair()
{
}

// @f4 0x141dfbab0  Havok/cloth/cloth/classes/reflections/hclGatherSomeVerticesOperatorReflection.cpp:125
namespace ns_cleanupLoadedObjecthclGatherSomeVerticesOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclGatherSomeVerticesOperator;

struct hclGatherSomeVerticesOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclGatherSomeVerticesOperator(hclGatherSomeVerticesOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclGatherSomeVerticesOperator

// @f4 0x141dfbac0  Havok/cloth/cloth/classes/reflections/hclGatherSomeVerticesOperatorReflection.cpp:129
namespace ns_getVtablehclGatherSomeVerticesOperator {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclOperator_vftable[];
extern const void* const hclGatherSomeVerticesOperator_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclGatherSomeVerticesOperator()
{
    ConstraintSet u;
    u.vftable = hclOperator_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.name, 0);
    return hclGatherSomeVerticesOperator_vftable;
}
}   // namespace ns_getVtablehclGatherSomeVerticesOperator

// @f4 0x141dfbb20  Havok/cloth/cloth/operator/vertexgather/hclGatherSomeVerticesOperator.h:105
namespace ns_hclGatherSomeVerticesOperator_ctor_hkFinishLoadedObjectFlag {
struct hkStringPtr;
hkStringPtr* hkStringPtr_ctor_hkFinishLoadedObjectFlag(hkStringPtr* name);

struct hkStringPtr
{
    const char* m_stringAndFlag;

    hkStringPtr()
    {
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(this);
    }
};

class hclOperator
{
public:
    virtual ~hclOperator();

protected:
    uint32_t referenceState;
    hkStringPtr name;
    uint32_t operatorType;

    hclOperator() {}
};

class hclGatherSomeVerticesOperator : public hclOperator
{
public:
    hclGatherSomeVerticesOperator()
    {
        operatorType = 3;
    }

    hclGatherSomeVerticesOperator* hclGatherSomeVerticesOperator_ctor_hkFinishLoadedObjectFlag();
};

hclGatherSomeVerticesOperator* hclGatherSomeVerticesOperator::hclGatherSomeVerticesOperator_ctor_hkFinishLoadedObjectFlag()
{
    this->hclGatherSomeVerticesOperator::hclGatherSomeVerticesOperator();
    return this;
}
}   // namespace ns_hclGatherSomeVerticesOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfbb60  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclGatherSomeVerticesOperator {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hclGatherSomeVerticesOperator(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclGatherSomeVerticesOperator

// @f4 0x141dfbbd0  Havok/cloth/cloth/operator/vertexgather/hclGatherSomeVerticesOperator.h:34
namespace ns_hclGatherSomeVerticesOperator_dtor {
// Havok's memory allocator interface.  src: RTTI; layout: Havok SDK
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// The allocator Havok containers use (hkContainerHeapAllocator::s_alloc).  src: Havok SDK
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Returns a container buffer to the container allocator.  src: Havok SDK (hkContainerHeapAllocator)
inline void FreeBuffer(void* p, int numBytes) throw()
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->bufFree(p, numBytes);
}


void hkStringPtr_dtor(hkStringPtr* string) throw();



// A cloth operator.  src: RTTI; layout: Havok SDK
class hclOperator : public hkBaseObject {
public:
    virtual ~hclOperator() throw() {}

    uint32_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
    hkStringPtr m_name;
    uint32_t m_operatorID;
};

// src: RTTI
class hclGatherSomeVerticesOperator : public hclOperator {
public:
    virtual ~hclGatherSomeVerticesOperator() throw();

    hkArray<uint32_t> m_entries;
};

hclGatherSomeVerticesOperator::~hclGatherSomeVerticesOperator() throw()
{
}
}   // namespace ns_hclGatherSomeVerticesOperator_dtor

// @f4 0x141dfbc60  Havok/cloth/cloth/operator/vertexgather/hclGatherSomeVerticesOperator.h:27
namespace ns_hclGatherSomeVerticesOperator_operator_delete {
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
void hclGatherSomeVerticesOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclGatherSomeVerticesOperator_operator_delete

// @f4 0x141dfbcb0
namespace ns_hclGatherSomeVerticesOperator_scalar_deleting_dtor {
void hclGatherSomeVerticesOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclGatherSomeVerticesOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclGatherSomeVerticesOperator(void* object, uint32_t flags) {
    hclGatherSomeVerticesOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclGatherSomeVerticesOperator_scalar_deleting_dtor

// @f4 0x141dfbd10  Havok/common/base/container/array/hkarray.inl:169
typedef float Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclGatherSomeVerticesOperator_VertexPair_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclGatherSomeVerticesOperator_VertexPair_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}

// @f4 0x141dfbd80  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclGatherSomeVerticesOperator {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclGatherSomeVerticesOperator(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclGatherSomeVerticesOperator

// @f4 0x142b0c700  Havok/cloth/cloth/classes/reflections/hclGatherSomeVerticesOperatorReflection.cpp:109
extern unsigned char hclGatherSomeVerticesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclGatherSomeVerticesOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclGatherSomeVerticesOperatorClass()
{
    hkClass_ctor(hclGatherSomeVerticesOperatorClass, "hclGatherSomeVerticesOperator", hclOperatorClass, 64, 0, 0, 0, 0, hclGatherSomeVerticesOperatorClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b0c770  Havok/cloth/cloth/classes/reflections/hclGatherSomeVerticesOperatorReflection.cpp:151
extern const char* hclGatherSomeVerticesOperatorTypeInfo;
extern const char* hclGatherSomeVerticesOperatorTypeInfo_m_scopedName;
extern void* hclGatherSomeVerticesOperatorTypeInfo_m_finishLoadedObjectFunction;
extern void* hclGatherSomeVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclGatherSomeVerticesOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclGatherSomeVerticesOperatorTypeInfo_m_size;
void* getVtablehclGatherSomeVerticesOperator();
void finishLoadedObjecthclGatherSomeVerticesOperator(void* apObject);
void cleanupLoadedObjecthclGatherSomeVerticesOperator(void* apObject);

void init_hclGatherSomeVerticesOperatorTypeInfo()
{
	void* pType = getVtablehclGatherSomeVerticesOperator();
	hclGatherSomeVerticesOperatorTypeInfo = "hclGatherSomeVerticesOperator";
	hclGatherSomeVerticesOperatorTypeInfo_m_scopedName = "!hclGatherSomeVerticesOperator";
	hclGatherSomeVerticesOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclGatherSomeVerticesOperator;
	hclGatherSomeVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclGatherSomeVerticesOperator;
	hclGatherSomeVerticesOperatorTypeInfo_m_vtable = pType;
	hclGatherSomeVerticesOperatorTypeInfo_m_size = 0x40;
}

// @f4 0x142b0c7d0  Havok/cloth/cloth/classes/reflections/hclGatherSomeVerticesOperatorReflection.cpp:58
struct hkClass;
struct hkClassInterface;
struct hkClassEnum;
struct hkClassMember;
struct hkClassDefaults;
struct hkCustomAttributes;

extern hkClass hclGatherSomeVerticesOperatorVertexPairClass;
extern const hkClassMember hclGatherSomeVerticesOperator_VertexPairClass_Members[];
hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent, int objectSize,
                       const hkClassInterface* interfaces, int interfaceCount,
                       const hkClassEnum* enums, int enumCount,
                       const hkClassMember* members, int memberCount,
                       const hkClassDefaults* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, int version);

void init_hclGatherSomeVerticesOperatorVertexPairClass()
{
    hkClass_ctor(&hclGatherSomeVerticesOperatorVertexPairClass, "hclGatherSomeVerticesOperatorVertexPair", 0, 4,
                  0, 0, 0, 0, hclGatherSomeVerticesOperator_VertexPairClass_Members, 2, 0, 0, 0, 0);
}
