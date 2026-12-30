// Functions of Havok/cloth/cloth/classes/reflections/hclTransitionConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e03d50  Havok/cloth/cloth/classes/reflections/hclTransitionConstraintSetReflection.cpp:72
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclTransitionConstraintSetPerParticle()
{
}

// @f4 0x141e03da0  Havok/cloth/cloth/classes/reflections/hclTransitionConstraintSetReflection.cpp:130
namespace ns_cleanupLoadedObjecthclTransitionConstraintSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclTransitionConstraintSet;

struct hclTransitionConstraintSet
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclTransitionConstraintSet(hclTransitionConstraintSet* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclTransitionConstraintSet

// @f4 0x141e03e10  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSet.h:181
// The default constructor of hclTransitionConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (8).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclTransitionConstraintSet : public hclConstraintSet {
public:
    hclTransitionConstraintSet();
    virtual ~hclTransitionConstraintSet();
};

hclTransitionConstraintSet::hclTransitionConstraintSet()
{
    type = 8;
}

// @f4 0x141e03e50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclTransitionConstraintSet {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct PerParticle {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    PerParticle* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor_hclTransitionConstraintSet();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_dtor_hclTransitionConstraintSet()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(PerParticle)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_dtor_hclTransitionConstraintSet

// @f4 0x141e03ed0  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSet.h:87
namespace ns_hclTransitionConstraintSet_operator_delete {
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
void hclTransitionConstraintSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclTransitionConstraintSet_operator_delete

// @f4 0x141e03f20
namespace ns_hclTransitionConstraintSet_scalar_deleting_dtor {
class hkMemoryAllocator
{
public:
    virtual void* BlockAlloc(int32_t size);
    virtual void* BufferAlloc(int32_t& size);
    virtual void BlockFree(void* block, int32_t size);
};

struct HavokThreadMemory
{
    uint8_t routerState[0x58];
    hkMemoryAllocator* heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hclTransitionConstraintSet
{
    const void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;
    uint8_t transitionState[0x20 - 0xc];
    void* constraints;
    uint32_t constraintCount;
    int32_t capacityAndFlags;
    uint8_t remainingState[0x48 - 0x30];

    void hclTransitionConstraintSet_dtor();
    hclTransitionConstraintSet* hclTransitionConstraintSet_scalar_deleting_dtor(uint32_t deleteFlags);
};

hclTransitionConstraintSet* hclTransitionConstraintSet::hclTransitionConstraintSet_scalar_deleting_dtor(uint32_t deleteFlags)
{
    hclTransitionConstraintSet_dtor();
    if (deleteFlags & 1)
    {
        const uint16_t storedSize = allocationSize;
        const int32_t size = storedSize == 0xffff ? sizeof(*this) : storedSize;
        HavokThreadMemory* memory = static_cast<HavokThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        memory->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace ns_hclTransitionConstraintSet_scalar_deleting_dtor

// @f4 0x141e03f80  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclTransitionConstraintSet_PerParticle_clearAndDeallocate {
// Empties a Havok array of 16-byte elements and gives its buffer back to the allocator (unless the buffer is not
// owned), leaving it with no storage.


struct PerParticle
{
	float x, y, z, w;
};

struct hkVector4Array
{
	void hkArrayBase_hclTransitionConstraintSet_PerParticle_clearAndDeallocate(hkMemoryAllocator* a_allocator);

	PerParticle* data;            // 00
	int32_t size;               // 08
	int32_t capacityAndFlags;   // 0C
};

void hkVector4Array::hkArrayBase_hclTransitionConstraintSet_PerParticle_clearAndDeallocate(hkMemoryAllocator* alloc)
{
	size = 0;
	if (capacityAndFlags >= 0)
		alloc->bufFree(data, (int32_t)((capacityAndFlags & 0x3FFFFFFF) * sizeof(PerParticle)));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclTransitionConstraintSet_PerParticle_clearAndDeallocate

// @f4 0x141e03ff0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclTransitionConstraintSet {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclTransitionConstraintSet(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclTransitionConstraintSet

// @f4 0x142b0f9d0  Havok/cloth/cloth/classes/reflections/hclTransitionConstraintSetReflection.cpp:114
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclTransitionConstraintSetClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclTransitionConstraintSetClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclTransitionConstraintSetClass()
{
    hkClass_ctor(hclTransitionConstraintSetClass, "hclTransitionConstraintSet", hclConstraintSetClass, 0x48,
                  0, 0, 0, 0, hclTransitionConstraintSetClass_Members, 6, 0, 0, 0, 1);
}

// @f4 0x142b0fa40  Havok/cloth/cloth/classes/reflections/hclTransitionConstraintSetReflection.cpp:62
namespace ns_init_hclTransitionConstraintSetPerParticleClass {
extern unsigned char hclTransitionConstraintSet_PerParticleClass_Members[];
extern unsigned char hclTransitionConstraintSetPerParticleClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclTransitionConstraintSetPerParticleClass()
{
    hkClass_ctor(hclTransitionConstraintSetPerParticleClass, "hclTransitionConstraintSetPerParticle", 0, 16, 0, 0, 0, 0, hclTransitionConstraintSet_PerParticleClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hclTransitionConstraintSetPerParticleClass

// @f4 0x142b0fab0  Havok/cloth/cloth/classes/reflections/hclTransitionConstraintSetReflection.cpp:156
extern const void* hclTransitionConstraintSetTypeInfo;
extern const void* hclTransitionConstraintSetTypeInfo_m_scopedName;
extern void (*hclTransitionConstraintSetTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclTransitionConstraintSetTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclTransitionConstraintSetTypeInfo_m_vtable;
extern unsigned __int64 hclTransitionConstraintSetTypeInfo_m_size;
extern char str_hclTransitionConstraintSet[];
extern char str_hclTransitionConstraintSet_2[];
void* getVtablehclTransitionConstraintSet();
void finishLoadedObjecthclTransitionConstraintSet();
void cleanupLoadedObjecthclTransitionConstraintSet();

void init_hclTransitionConstraintSetTypeInfo()
{
	void* pResult = getVtablehclTransitionConstraintSet();
	hclTransitionConstraintSetTypeInfo = str_hclTransitionConstraintSet;
	hclTransitionConstraintSetTypeInfo_m_scopedName = str_hclTransitionConstraintSet_2;
	hclTransitionConstraintSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclTransitionConstraintSet;
	hclTransitionConstraintSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclTransitionConstraintSet;
	hclTransitionConstraintSetTypeInfo_m_vtable = pResult;
	hclTransitionConstraintSetTypeInfo_m_size = 0x48;
}
