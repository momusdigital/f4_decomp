// Functions of Havok/cloth/cloth/classes/reflections/hclSkinOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141e01500  Havok/cloth/cloth/classes/reflections/hclSkinOperatorReflection.cpp:84
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSkinOperatorBoneInfluence()
{
}

// @f4 0x141e01550  Havok/cloth/cloth/classes/reflections/hclSkinOperatorReflection.cpp:153
namespace ns_cleanupLoadedObjecthclSkinOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclSkinOperator;

struct hclSkinOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSkinOperator(hclSkinOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclSkinOperator

// @f4 0x141e015c0  Havok/cloth/cloth/operator/skin/hclSkinOperator.h:173
// The default constructor of hclSkinOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (8).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclSkinOperator : public hclOperator {
public:
    hclSkinOperator();
    virtual ~hclSkinOperator();
};

hclSkinOperator::hclSkinOperator()
{
    type = 8;
}

// @f4 0x141e01600  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclSkinOperator_BoneInfluence_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hclSkinOperator_BoneInfluence_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hclSkinOperator_BoneInfluence_hkContainerHeapAllocator_dtor

// @f4 0x141e01680  Havok/cloth/cloth/operator/skin/hclSkinOperator.h:37
namespace ns_hclSkinOperator_operator_delete {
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
void hclSkinOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclSkinOperator_operator_delete

// @f4 0x141e016d0
namespace ns_hclSkinOperator_scalar_deleting_dtor {
void hclSkinOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSkinOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSkinOperator(void* object, uint32_t flags) {
    hclSkinOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 120 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclSkinOperator_scalar_deleting_dtor

// @f4 0x141e01730  Havok/common/base/container/array/hkarray.inl:169
typedef unsigned short Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, unsigned);
};
struct Array {
    Element* data;
    int count;
    unsigned capacity;
    void hkArrayBase_hclSkinOperator_BoneInfluence_clearAndDeallocate(Allocator* allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclSkinOperator_BoneInfluence_clearAndDeallocate(Allocator* allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator->ReturnMemory(data, (capacity & 0x3fffffff) * 2);
    data = 0;
    capacity = 0x80000000;
}

// @f4 0x141e017a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclSkinOperator {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclSkinOperator(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclSkinOperator

// @f4 0x142b0e810  Havok/cloth/cloth/classes/reflections/hclSkinOperatorReflection.cpp:74
extern unsigned char hclSkinOperator_BoneInfluenceClass_Members[];
extern unsigned char hclSkinOperatorBoneInfluenceClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSkinOperatorBoneInfluenceClass()
{
    hkClass_ctor(hclSkinOperatorBoneInfluenceClass, "hclSkinOperatorBoneInfluence", 0, 2, 0, 0, 0, 0, hclSkinOperator_BoneInfluenceClass_Members, 2, 0, 0, 0, 2);
}

// @f4 0x142b0e880  Havok/cloth/cloth/classes/reflections/hclSkinOperatorReflection.cpp:137
extern unsigned char hclSkinOperatorEnums[];
extern unsigned char hclSkinOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclSkinOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSkinOperatorClass()
{
    hkClass_ctor(hclSkinOperatorClass, "hclSkinOperator", hclOperatorClass, 120, 0, 0, hclSkinOperatorEnums, 1, hclSkinOperatorClass_Members, 16, 0, 0, 0, 4);
}

// @f4 0x142b0e8f0  Havok/cloth/cloth/classes/reflections/hclSkinOperatorReflection.cpp:179
extern const void* hclSkinOperatorTypeInfo;
extern const void* hclSkinOperatorTypeInfo_m_scopedName;
extern void (*hclSkinOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclSkinOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclSkinOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclSkinOperatorTypeInfo_m_size;
extern char str_hclSkinOperator[];
extern char str_hclSkinOperator_2[];
void* getVtablehclSkinOperator();
void finishLoadedObjecthclSkinOperator();
void cleanupLoadedObjecthclSkinOperator();

void init_hclSkinOperatorTypeInfo()
{
	void* pResult = getVtablehclSkinOperator();
	hclSkinOperatorTypeInfo = str_hclSkinOperator;
	hclSkinOperatorTypeInfo_m_scopedName = str_hclSkinOperator_2;
	hclSkinOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclSkinOperator;
	hclSkinOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclSkinOperator;
	hclSkinOperatorTypeInfo_m_vtable = pResult;
	hclSkinOperatorTypeInfo_m_size = 0x78;
}
