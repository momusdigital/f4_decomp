// Functions of Havok/cloth/cloth/classes/reflections/hclMeshMeshDeformOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>
#include "shared/ContainerAllocator.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141dfc6e0  Havok/cloth/cloth/classes/reflections/hclMeshMeshDeformOperatorReflection.cpp:106
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclMeshMeshDeformOperatorTriangleVertexPair()
{
}

// @f4 0x141dfc730  Havok/cloth/cloth/classes/reflections/hclMeshMeshDeformOperatorReflection.cpp:189
namespace ns_cleanupLoadedObjecthclMeshMeshDeformOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclMeshMeshDeformOperator;

struct hclMeshMeshDeformOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclMeshMeshDeformOperator(hclMeshMeshDeformOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclMeshMeshDeformOperator

// @f4 0x141dfc7b0  Havok/cloth/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperator.h:147
// The default constructor of hclMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (5).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclMeshMeshDeformOperator : public hclOperator {
public:
    hclMeshMeshDeformOperator();
    virtual ~hclMeshMeshDeformOperator();
};

hclMeshMeshDeformOperator::hclMeshMeshDeformOperator()
{
    type = 5;
}

// @f4 0x141dfc7f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclMeshMeshDeformOperator {

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline ContainerAllocator& GetAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A Havok-style array of 0x30-byte items: capacityAndFlags is negative when the storage is not owned.
struct Array
{
    void hkArray_dtor_hclMeshMeshDeformOperator();

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Empties the array and frees its storage.
void Array::hkArray_dtor_hclMeshMeshDeformOperator()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator().Free(data, (capacityAndFlags & 0x3FFFFFFF) * 0x30);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclMeshMeshDeformOperator

// @f4 0x141dfc860  Havok/cloth/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperator.h:34
namespace ns_hclMeshMeshDeformOperator_dtor {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl {
    void* reserved[4];
    void (*bufFree)(hkMemoryAllocator* allocator, void* p, int numBytes);
};

struct hkMemoryAllocator {
    hkMemoryAllocatorVtbl* vtbl;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


struct hkStringPtr {
    const char* m_stringAndFlag;
};

void hkStringPtr_dtor(hkStringPtr* string) throw();



class hclOperator : public hkReferencedObject
{
public:
    virtual ~hclOperator() { hkStringPtr_dtor(&m_name); }

    hkStringPtr m_name;
    uint32_t m_operatorID;
};

struct hclMeshMeshDeformTriangleVertexWeights {
    char data[0x30];
};

class hclMeshMeshDeformOperator : public hclOperator
{
public:
    virtual ~hclMeshMeshDeformOperator() throw();

    hkArray<uint16_t> m_inputTrianglesSubset;
    hkArray<hclMeshMeshDeformTriangleVertexWeights> m_triangleVertexPairs;
    hkArray<uint16_t> m_triangleVertexStartForVertex;
};

// src: RTTI hclMeshMeshDeformOperator
hclMeshMeshDeformOperator::~hclMeshMeshDeformOperator() throw()
{
}
}   // namespace ns_hclMeshMeshDeformOperator_dtor

// @f4 0x141dfc960  Havok/cloth/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperator.h:27
namespace ns_hclMeshMeshDeformOperator_operator_delete {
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
void hclMeshMeshDeformOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclMeshMeshDeformOperator_operator_delete

// @f4 0x141dfc9b0
namespace ns_hclMeshMeshDeformOperator_scalar_deleting_dtor {
void hclMeshMeshDeformOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclMeshMeshDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclMeshMeshDeformOperator(void* object, uint32_t flags) {
    hclMeshMeshDeformOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 104 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclMeshMeshDeformOperator_scalar_deleting_dtor

// @f4 0x141dfca10  Havok/common/base/container/array/hkarray.inl:169
struct HavokAllocator;
struct HavokAllocatorDispatch
{
    void (*allocatorMethods[4])();
    void (*freeBlock)(HavokAllocator*, void* memory, int32_t bytes);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

struct HavokBuffer
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate_hclMeshMeshDeformOperator(HavokBuffer* buffer, HavokAllocator* allocator)
{
    buffer->size = 0;
    const int32_t capacityAndFlags = buffer->capacityAndFlags;
    if (capacityAndFlags >= 0)
    {
        const int32_t capacity = capacityAndFlags & 0x3fffffff;
        allocator->dispatch->freeBlock(allocator, buffer->data, capacity * 0x30);
    }
    buffer->data = 0;
    buffer->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}

// @f4 0x141dfca70  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclMeshMeshDeformOperator {
struct TriangleVertexPair
{
    float transform[3][4];
};

struct PhysicsBuffer
{
    TriangleVertexPair* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct PhysicsAllocator;
struct PhysicsAllocatorDispatch
{
    void (*precedingMethods[4])();
    void (*FreeBlock)(PhysicsAllocator* allocator, void* allocation, int32_t byteCount);
};

struct PhysicsAllocator
{
    const PhysicsAllocatorDispatch* dispatch;
};

extern PhysicsAllocator hkContainerHeapAllocator_s_alloc;

void hkArray_clearAndDeallocate_hclMeshMeshDeformOperator(PhysicsBuffer* buffer)
{
    const int32_t capacityAndFlags = buffer->capacityAndFlags;
    buffer->count = 0;
    if (capacityAndFlags >= 0)
    {
        PhysicsAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->dispatch->FreeBlock(
            allocator, buffer->entries, (capacityAndFlags & 0x3fffffff) * sizeof(TriangleVertexPair));
    }
    buffer->entries = 0;
    buffer->capacityAndFlags = INT_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclMeshMeshDeformOperator

// @f4 0x142b0cb70  Havok/cloth/cloth/classes/reflections/hclMeshMeshDeformOperatorReflection.cpp:173
extern unsigned char hclMeshMeshDeformOperator_Default[];
extern unsigned char hclMeshMeshDeformOperatorEnums[];
extern unsigned char hclMeshMeshDeformOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclMeshMeshDeformOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hclMeshMeshDeformOperatorClass()
{
    hkClass_ctor(hclMeshMeshDeformOperatorClass, "hclMeshMeshDeformOperator", hclOperatorClass, 104, 0, 0, hclMeshMeshDeformOperatorEnums, 1, hclMeshMeshDeformOperatorClass_Members, 10, hclMeshMeshDeformOperator_Default, 0, 0, 2);
}

// @f4 0x142b0cbf0  Havok/cloth/cloth/classes/reflections/hclMeshMeshDeformOperatorReflection.cpp:134
extern uint64_t hclMeshMeshDeformOperatorScaleNormalBehaviourEnum;
extern uint64_t hclMeshMeshDeformOperatorClass_Members_7_m_enum;

// src: REASONED; Copies the static scalar value.
void init_hclMeshMeshDeformOperatorClass_Members() {
    hclMeshMeshDeformOperatorClass_Members_7_m_enum = hclMeshMeshDeformOperatorScaleNormalBehaviourEnum;
}

// @f4 0x142b0cc00  Havok/cloth/cloth/classes/reflections/hclMeshMeshDeformOperatorReflection.cpp:96
namespace ns_init_hclMeshMeshDeformOperatorTriangleVertexPairClass {
// init_hclMeshMeshDeformOperatorTriangleVertexPairClass: static initialiser for the reflection class record of
// hclMeshMeshDeformOperatorTriangleVertexPair (object size 0x30, 4 members, with defaults).

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern hkClassRecord hclMeshMeshDeformOperatorTriangleVertexPairClass;
extern unsigned char hclMeshMeshDeformOperator_TriangleVertexPairClass_Members[];
extern unsigned char hclMeshMeshDeformOperatorTriangleVertexPair_Default[];

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_hclMeshMeshDeformOperatorTriangleVertexPairClass()
{
    hkClass_ctor(&hclMeshMeshDeformOperatorTriangleVertexPairClass, "hclMeshMeshDeformOperatorTriangleVertexPair", 0, 0x30, 0, 0, 0, 0,
                  hclMeshMeshDeformOperator_TriangleVertexPairClass_Members, 4, hclMeshMeshDeformOperatorTriangleVertexPair_Default, 0, 0, 0);
}
}   // namespace ns_init_hclMeshMeshDeformOperatorTriangleVertexPairClass

// @f4 0x142b0cc70  Havok/cloth/cloth/classes/reflections/hclMeshMeshDeformOperatorReflection.cpp:215
extern const void* hclMeshMeshDeformOperatorTypeInfo;
extern const void* hclMeshMeshDeformOperatorTypeInfo_m_scopedName;
extern void (*hclMeshMeshDeformOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclMeshMeshDeformOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclMeshMeshDeformOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclMeshMeshDeformOperatorTypeInfo_m_size;
extern char str_hclMeshMeshDeformOperator[];
extern char str_hclMeshMeshDeformOperator_2[];
void* getVtablehclMeshMeshDeformOperator();
void finishLoadedObjecthclMeshMeshDeformOperator();
void cleanupLoadedObjecthclMeshMeshDeformOperator();

void init_hclMeshMeshDeformOperatorTypeInfo()
{
	void* pResult = getVtablehclMeshMeshDeformOperator();
	hclMeshMeshDeformOperatorTypeInfo = str_hclMeshMeshDeformOperator;
	hclMeshMeshDeformOperatorTypeInfo_m_scopedName = str_hclMeshMeshDeformOperator_2;
	hclMeshMeshDeformOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclMeshMeshDeformOperator;
	hclMeshMeshDeformOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclMeshMeshDeformOperator;
	hclMeshMeshDeformOperatorTypeInfo_m_vtable = pResult;
	hclMeshMeshDeformOperatorTypeInfo_m_size = 0x68;
}
