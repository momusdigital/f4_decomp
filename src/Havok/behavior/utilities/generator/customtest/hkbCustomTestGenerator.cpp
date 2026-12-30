// Functions of Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <emmintrin.h>
#include "havok_base.h"
#include "shared/ConstructedObject.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/hkRefObj.h"
#include "fields/hkbCustomTestGeneratorSimpleTypes.h"

// @f4 0x141f49910  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:16
// Base constructor of the object.
void hkbReferencePoseGenerator_ctor_2(ConstructedObject* object);

extern const char hkbCustomTestGeneratorHiddenTypes_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hkbCustomTestGeneratorHiddenTypes_ctor(ConstructedObject* object)
{
    hkbReferencePoseGenerator_ctor_2(object);
    object->vtable = &hkbCustomTestGeneratorHiddenTypes_vftable;
    return object;
}

// @f4 0x141f49940  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:19
namespace ns_hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag {
struct hkbCustomTestGeneratorHiddenTypes;

struct hkbCustomTestGeneratorHiddenTypes
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGeneratorHiddenTypes_vftable[];
void hkbReferencePoseGenerator_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag(hkbCustomTestGeneratorHiddenTypes* apArg1)
{
    hkbReferencePoseGenerator_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbCustomTestGeneratorHiddenTypes_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f49970  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:25
namespace ns_hkbCustomTestGeneratorSimpleTypes_ctor {
struct hkbCustomTestGeneratorSimpleTypes;
struct Object2;

struct hkbCustomTestGeneratorSimpleTypes
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    unsigned char m_simpleHiddenTypeCopyStart; // +0xa8
    uint8_t pada9[0x7];
    void* m_simpleTypeCString; // +0xb0
    unsigned char mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    unsigned char mb8; // +0xb8
};

extern unsigned char hkbCustomTestGeneratorSimpleTypes_vftable[];
void hkStringPtr_ctor(void*);
void hkStringPtr_operator_assign(void*, void*);
void hkString_memCpy(void*, void*, int);
void hkbCustomTestGeneratorHiddenTypes_ctor(void*, void*);

void* hkbCustomTestGeneratorSimpleTypes_ctor(hkbCustomTestGeneratorSimpleTypes* apArg1, Object2* gen)
{
    hkbCustomTestGeneratorHiddenTypes_ctor(apArg1, gen);
    apArg1->m0 = hkbCustomTestGeneratorSimpleTypes_vftable;
    hkStringPtr_ctor(&apArg1->mb8);
    hkString_memCpy(&apArg1->m_simpleHiddenTypeCopyStart, &gen->ma8, 0x55);
    apArg1->m_simpleTypeCString = gen->mb0;
    hkStringPtr_operator_assign(&apArg1->mb8, &gen->mb8);
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorSimpleTypes_ctor

// @f4 0x141f49a40  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:45
namespace ns_hkbCustomTestGeneratorComplexTypes_ctor {
struct hkbCustomTestGeneratorComplexTypes;
struct Object2;

class hkReferencedObject;
struct hkbCustomTestGeneratorComplexTypes
{
    void* m0; // +0x0
    uint8_t pad8[0xf8];
    void* m_complexTypeHkObjectPtr; // +0x100
    unsigned char m_complexHiddenTypeCopyStart; // +0x108
};

struct Object2
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
    unsigned char m108; // +0x108
};

extern unsigned char hkbCustomTestGeneratorComplexTypes_vftable[];
void hkString_memCpy(void*, void*, int);
void hkbCustomTestGeneratorSimpleTypes_ctor(void*, void*);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkbCustomTestGeneratorComplexTypes_ctor(hkbCustomTestGeneratorComplexTypes* apArg1, Object2* gen)
{
    hkbCustomTestGeneratorSimpleTypes_ctor(apArg1, gen);
    apArg1->m0 = hkbCustomTestGeneratorComplexTypes_vftable;
    if (gen->m100 != 0)
    {
        HkAddReference(gen->m100);
    }
    apArg1->m_complexTypeHkObjectPtr = gen->m100;
    hkString_memCpy(&apArg1->m_complexHiddenTypeCopyStart, &gen->m108, 0x69);
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorComplexTypes_ctor

// @f4 0x141f49ae0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:51
namespace ns_hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag {
struct hkbCustomTestGeneratorComplexTypes;

struct hkbCustomTestGeneratorComplexTypes
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGeneratorComplexTypes_vftable[];
void hkbCustomTestGeneratorSimpleTypes_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag(hkbCustomTestGeneratorComplexTypes* apArg1)
{
    hkbCustomTestGeneratorSimpleTypes_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbCustomTestGeneratorComplexTypes_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f4adc0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:104
namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor_hkFinishLoadedObjectFlag {
struct hkbCustomTestGeneratorNestedTypesBase;

struct hkbCustomTestGeneratorNestedTypesBase
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGeneratorNestedTypesBase_vftable[];
void hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbCustomTestGeneratorNestedTypesBase_ctor_hkFinishLoadedObjectFlag(hkbCustomTestGeneratorNestedTypesBase* apArg1)
{
    hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbCustomTestGeneratorNestedTypesBase_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f4b280  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:153
namespace ns_hkbCustomTestGeneratorBoneTypes_ctor_hkFinishLoadedObjectFlag {
struct hkbCustomTestGeneratorBoneTypes;

struct hkbCustomTestGeneratorBoneTypes
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGeneratorBoneTypes_vftable[];
void hkbCustomTestGeneratorNestedTypes_ctor(void*);

void* hkbCustomTestGeneratorBoneTypes_ctor_hkFinishLoadedObjectFlag(hkbCustomTestGeneratorBoneTypes* apArg1)
{
    hkbCustomTestGeneratorNestedTypes_ctor(apArg1);
    apArg1->m0 = hkbCustomTestGeneratorBoneTypes_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorBoneTypes_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f4b2b0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:167
extern uint8_t hkbCustomTestGeneratorAnnotatedTypes_vftable[];
extern void hkStringPtr_ctor(uint64_t);
extern void hkStringPtr_ctor_2(uint64_t, uint64_t);
extern void hkStringPtr_operator_assign(uint64_t, uint64_t);
extern void hkString_memCpy(uint64_t, uint64_t, uint64_t);
extern void hkbCustomTestGeneratorBoneTypes_ctor(void);

uint64_t * hkbCustomTestGeneratorAnnotatedTypes_ctor(uint64_t *self,int64_t gen)
{
  hkbCustomTestGeneratorBoneTypes_ctor();
  *self = reinterpret_cast<uint64_t>(hkbCustomTestGeneratorAnnotatedTypes_vftable);
  self[0xb8] = *(uint64_t *)(gen + 0x5c0);
  hkStringPtr_ctor_2((uint64_t)(self + 0xb9), (uint64_t)(gen + 0x5c8));
  self[0xba] = *(uint64_t *)(gen + 0x5d0);
  hkStringPtr_ctor_2((uint64_t)(self + 0xbb), (uint64_t)(gen + 0x5d8));
  self[0xbc] = *(uint64_t *)(gen + 0x5e0);
  hkStringPtr_ctor_2((uint64_t)(self + 0xbd), (uint64_t)(gen + 0x5e8));
  self[0xbe] = *(uint64_t *)(gen + 0x5f0);
  hkStringPtr_ctor_2((uint64_t)(self + 0xbf), (uint64_t)(gen + 0x5f8));
  hkStringPtr_ctor((uint64_t)(self + 0xca));
  hkStringPtr_ctor((uint64_t)(self + 0xcc));
  hkString_memCpy((uint64_t)(self + 0xc0), (uint64_t)(gen + 0x600), (uint64_t)(0x79));
  self[0xc9] = *(uint64_t *)(gen + 0x648);
  hkStringPtr_operator_assign((uint64_t)(self + 0xca), (uint64_t)(gen + 0x650));
  self[0xcb] = *(uint64_t *)(gen + 0x658);
  hkStringPtr_operator_assign((uint64_t)(self + 0xcc), (uint64_t)(gen + 0x660));
  return self;
}

// @f4 0x141f4b480  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:190
struct hkbCustomTestGeneratorAnnotatedTypes {
    virtual ~hkbCustomTestGeneratorAnnotatedTypes();
    hkbCustomTestGeneratorAnnotatedTypes(const hkbCustomTestGeneratorAnnotatedTypes& other);
};

class hkbCustomTestGenerator : public hkbCustomTestGeneratorAnnotatedTypes {
public:
    hkbCustomTestGenerator(const hkbCustomTestGenerator& other);
};

// src: RTTI (copy constructor of hkbCustomTestGenerator; base call targets 0x141f4b2b0)
hkbCustomTestGenerator::hkbCustomTestGenerator(const hkbCustomTestGenerator& other)
    : hkbCustomTestGeneratorAnnotatedTypes(other) {}

// @f4 0x141f4b4b0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:193
namespace ns_hkbCustomTestGenerator_ctor_hkFinishLoadedObjectFlag {
struct hkbCustomTestGenerator;

struct hkbCustomTestGenerator
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGenerator_vftable[];
void hkbCustomTestGeneratorAnnotatedTypes_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbCustomTestGenerator_ctor_hkFinishLoadedObjectFlag(hkbCustomTestGenerator* apArg1)
{
    hkbCustomTestGeneratorAnnotatedTypes_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbCustomTestGenerator_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f4b4e0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:196
namespace ns_hkbCustomTestGenerator_collectBindables {
struct hkbBindableCollector;
struct hkbCustomTestGenerator;
struct hkbBoneIndexArray;
struct hkbBoneWeightArray;

struct hkbBindableCollector
{
    virtual void collectBindable(void*);
};

struct hkbCustomTestGenerator
{
    uint8_t pad0[0x5a8];
    hkbBoneWeightArray* m_boneWeightArray; // +0x5a8
    hkbBoneIndexArray* m_boneIndexArray; // +0x5b0
};

struct hkbBoneIndexArray
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables(hkbBindableCollector*);
};

struct hkbBoneWeightArray
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables(hkbBindableCollector*);
};


void hkbCustomTestGenerator_collectBindables(hkbCustomTestGenerator* apArg1, hkbBindableCollector& collector)
{
    collector.collectBindable(apArg1);
    if (apArg1->m_boneIndexArray != 0)
    {
        apArg1->m_boneIndexArray->collectBindables(&collector);
    }
    if (apArg1->m_boneWeightArray != 0)
    {
        apArg1->m_boneWeightArray->collectBindables(&collector);
    }
}
}   // namespace ns_hkbCustomTestGenerator_collectBindables

// @f4 0x141f4b540  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:213
namespace ns_hkbCustomTestGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbCustomTestGenerator_ctor(uint64_t, uint64_t);

void hkbCustomTestGenerator_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x690));
  if (value1 == 0) {
    return;
  }
  hkbCustomTestGenerator_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbCustomTestGenerator_cloneNode

// @f4 0x141f4b580  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkbBindable {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkbBindable(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbBindable

// @f4 0x141f4b5c0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkbCustomIdSelector {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkbCustomIdSelector(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbCustomIdSelector

// @f4 0x141f4b600  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_bool {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual signed char* bufAlloc(int& count);
};

signed char* hkMemoryAllocator_bufAlloc_bool(hkMemoryAllocator* object, int& reqNumInOut)
{
    int count = reqNumInOut;
    signed char* result = object->bufAlloc(count);
    reqNumInOut = count;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_bool

// @f4 0x141f4b680  Havok/common/base/container/array/hkArrayUtil.inl:52
void hkbCustomTestGeneratorNestedTypesBase_ctor(unsigned __int64, unsigned __int64);

void hkArrayUtil_constructWithArray_hkbCustomTestGeneratorNestedTypesBase(unsigned __int64 apArg1, int apArg2, unsigned __int64 apArg3)
{
    if (apArg2 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg2;
        do
        {
            if (cur != 0)
            {
                hkbCustomTestGeneratorNestedTypesBase_ctor(cur, (apArg3 - apArg1) + cur);
            }
            cur = cur + 0x2c0;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}

// @f4 0x141f4b6d0  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbCustomIdSelector {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkbCustomIdSelector : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr<T>& rp) throw()
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    T* m_pntr;
};

namespace hkTrait { template <int N> struct TraitBool {}; }

struct hkArrayUtil
{
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f4b6d0
template <class T>
void hkArrayUtil::constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; i++)
        new (t + i) T(tcopy[i]);
}

template void hkArrayUtil::constructWithArray<hkRefPtr<hkbCustomIdSelector> >(hkRefPtr<hkbCustomIdSelector>*, int, const hkRefPtr<hkbCustomIdSelector>*, hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbCustomIdSelector

// @f4 0x141f4b730  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbModifier {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(
                         &m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

class hkbModifier : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }

private:
    T* m_pntr;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f4b730
template <>
void hkArrayUtil::constructWithArray<hkRefPtr<hkbModifier>>(
    hkRefPtr<hkbModifier>* t, int n,
    const hkRefPtr<hkbModifier>* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkRefPtr<hkbModifier>(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbModifier

// @f4 0x141f4b7a0  Havok/common/base/container/array/hkArrayUtil.inl:66
struct Element {
    virtual void unk00(int flags);
    char unk08[0x2c0 - 8];
};

void hkArrayUtil_destruct_hkbCustomTestGeneratorNestedTypesBase(Element* elements, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        elements[index].unk00(0);
    }
}

// @f4 0x141f4b800  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbCustomIdSelector {
// hkArrayUtil_destruct_hkRefPtr_hkbCustomIdSelector: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkbCustomIdSelector(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbCustomIdSelector<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbCustomIdSelector

// @f4 0x141f4b880  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbModifier {
// hkArrayUtil_destruct_hkRefPtr_hkbModifier: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkbModifier(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbModifier<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbModifier

// @f4 0x141f4bc80  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:157
namespace ns_hkbCustomTestGeneratorComplexTypes_ctor_2 {
extern const __m128 g_vectorfConstants_32_m128_f32_0;

template <class T> struct hkVal { T v; hkVal(T x) throw() : v(x) {} };

class hkbCustomTestGeneratorSimpleTypes
{
public:
    hkbCustomTestGeneratorSimpleTypes() throw();
    virtual ~hkbCustomTestGeneratorSimpleTypes();
    uint8_t pad08[0xf8];
};

class hkbCustomTestGeneratorComplexTypes : public hkbCustomTestGeneratorSimpleTypes
{
public:
    hkbCustomTestGeneratorComplexTypes();
    virtual ~hkbCustomTestGeneratorComplexTypes();

    hkVal<void*> m_complexTypeHkObjectPtr;       // 0x100
    bool m_complexHiddenTypeCopyStart;     // 0x108
    __m128 m_complexTypeHkQuaternion;      // 0x110
    __m128 m_complexTypeHkVector4;         // 0x120
    hkVal<int8_t> enumInt8;                       // 0x130
    hkVal<int16_t> enumInt16;
    hkVal<int32_t> enumInt32;
    hkVal<uint8_t> enumUint8;
    hkVal<uint16_t> enumUint16;
    hkVal<uint32_t> enumUint32;
    hkVal<int8_t> enumInt8Invalid;
    hkVal<int16_t> enumInt16Invalid;
    hkVal<int32_t> enumInt32Invalid;
    hkVal<uint8_t> enumUint8Invalid;
    hkVal<uint16_t> enumUint16Invalid;
    hkVal<uint32_t> enumUint32Invalid;
    hkVal<int8_t> flagsInt8;
    hkVal<int16_t> flagsInt16;
    hkVal<int32_t> flagsInt32;
    hkVal<uint8_t> flagsUint8;
    hkVal<uint16_t> flagsUint16;
    hkVal<uint32_t> flagsUint32;
    hkVal<int8_t> flagsInt8Invalid;
    hkVal<int16_t> flagsInt16Invalid;
    hkVal<int32_t> flagsInt32Invalid;
    hkVal<uint8_t> flagsUint8Invalid;
    hkVal<uint16_t> flagsUint16Invalid;
    hkVal<uint32_t> flagsUint32Invalid;
    bool m_complexHiddenTypeCopyEnd;       // 0x170
};

// src: PC_PDB_2019 0x141f4bc80
hkbCustomTestGeneratorComplexTypes::hkbCustomTestGeneratorComplexTypes()
    : m_complexTypeHkObjectPtr(0),
      enumInt8(0), enumInt16(0), enumInt32(0), enumUint8(0), enumUint16(0), enumUint32(0),
      enumInt8Invalid(7), enumInt16Invalid(7), enumInt32Invalid(7),
      enumUint8Invalid(7), enumUint16Invalid(7), enumUint32Invalid(7),
      flagsInt8(0), flagsInt16(0), flagsInt32(0), flagsUint8(0), flagsUint16(0), flagsUint32(0),
      flagsInt8Invalid(-1), flagsInt16Invalid(-1), flagsInt32Invalid(-1),
      flagsUint8Invalid(0xff), flagsUint16Invalid(0xffff), flagsUint32Invalid(0xffffffff)
{
    m_complexTypeHkQuaternion = g_vectorfConstants_32_m128_f32_0;
    m_complexTypeHkVector4 = _mm_setzero_ps();
}
}   // namespace ns_hkbCustomTestGeneratorComplexTypes_ctor_2

// @f4 0x141f4bd70  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:26
namespace ns_hkbCustomTestGeneratorHiddenTypes_ctor_2 {
struct hkbCustomTestGeneratorHiddenTypes;

struct hkbCustomTestGeneratorHiddenTypes
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGeneratorHiddenTypes_vftable[];
void hkbReferencePoseGenerator_ctor(void*);

void* hkbCustomTestGeneratorHiddenTypes_ctor_2(hkbCustomTestGeneratorHiddenTypes* apArg1)
{
    hkbReferencePoseGenerator_ctor(apArg1);
    apArg1->m0 = hkbCustomTestGeneratorHiddenTypes_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorHiddenTypes_ctor_2

// @f4 0x141f4bda0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:251
namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor_2 {
// src: PC_PDB_2019 0x141f4bda0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkbCustomIdSelector;
class hkbGenerator;
class hkbModifier;

struct hkbCustomTestGeneratorComplexTypes
{
public:
    hkbCustomTestGeneratorComplexTypes();
    virtual ~hkbCustomTestGeneratorComplexTypes();
    uint8_t pad08[0x178];
};

struct hkRefPtr_hkbGenerator
{
    hkRefPtr_hkbGenerator() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkbModifier
{
    hkRefPtr_hkbModifier() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkbCustomIdSelector
{
    hkRefPtr_hkbCustomIdSelector() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkArray_bool_hkContainerHeapAllocator
{
    hkArray_bool_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkBool_hkContainerHeapAllocator
{
    hkArray_hkBool_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_char_const_hkContainerHeapAllocator
{
    hkArray_char_const_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkStringPtr_hkContainerHeapAllocator
{
    hkArray_hkStringPtr_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_signed_char_hkContainerHeapAllocator
{
    hkArray_signed_char_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_int_hkContainerHeapAllocator
{
    hkArray_int_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_unsigned_char_hkContainerHeapAllocator
{
    hkArray_unsigned_char_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_unsigned_short_hkContainerHeapAllocator
{
    hkArray_unsigned_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_unsigned_int_hkContainerHeapAllocator
{
    hkArray_unsigned_int_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_float_hkContainerHeapAllocator
{
    hkArray_float_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbGenerator_hkContainerHeapAllocator
{
    hkArray_hkbGenerator_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_b575
{
    hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_b575() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbModifier_hkContainerHeapAllocator
{
    hkArray_hkbModifier_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllo_204a
{
    hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllo_204a() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbCustomIdSelector_hkContainerHeapAlloc_b2f2
{
    hkArray_hkbCustomIdSelector_hkContainerHeapAlloc_b2f2() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkRefPtr_hkbCustomIdSelector_hkContainer_b4ed
{
    hkArray_hkRefPtr_hkbCustomIdSelector_hkContainer_b4ed() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes
{
public:
    hkbCustomTestGeneratorNestedTypesBase();

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;   // 180
    hkRefPtr_hkbGenerator m_nestedTypeHkbGeneratorRefPtr;   // 188 hkRefPtr<hkbGenerator>
    hkbModifier* m_nestedTypeHkbModifierPtr;   // 190
    hkRefPtr_hkbModifier m_nestedTypeHkbModifierRefPtr;   // 198 hkRefPtr<hkbModifier>
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;   // 1A0
    hkRefPtr_hkbCustomIdSelector m_nestedTypeHkbCustomIdSelectorRefPtr;   // 1A8 hkRefPtr<hkbCustomIdSelector>
    hkArray_bool_hkContainerHeapAllocator m_nestedTypeArrayBool;   // 1B0 hkArray<bool,hkContainerHeapAllocator>
    hkArray_hkBool_hkContainerHeapAllocator m_nestedTypeArrayHkBool;   // 1C0 hkArray<hkBool,hkContainerHeapAllocator>
    hkArray_char_const_hkContainerHeapAllocator m_nestedTypeArrayCString;   // 1D0 hkArray<char const *,hkContainerHeapAllocator>
    hkArray_hkStringPtr_hkContainerHeapAllocator m_nestedTypeArrayHkStringPtr;   // 1E0 hkArray<hkStringPtr,hkContainerHeapAllocator>
    hkArray_signed_char_hkContainerHeapAllocator m_nestedTypeArrayHkInt8;   // 1F0 hkArray<signed char,hkContainerHeapAllocator>
    hkArray_short_hkContainerHeapAllocator m_nestedTypeArrayHkInt16;   // 200 hkArray<short,hkContainerHeapAllocator>
    hkArray_int_hkContainerHeapAllocator m_nestedTypeArrayHkInt32;   // 210 hkArray<int,hkContainerHeapAllocator>
    hkArray_unsigned_char_hkContainerHeapAllocator m_nestedTypeArrayHkUint8;   // 220 hkArray<unsigned char,hkContainerHeapAllocator>
    hkArray_unsigned_short_hkContainerHeapAllocator m_nestedTypeArrayHkUint16;   // 230 hkArray<unsigned short,hkContainerHeapAllocator>
    hkArray_unsigned_int_hkContainerHeapAllocator m_nestedTypeArrayHkUint32;   // 240 hkArray<unsigned int,hkContainerHeapAllocator>
    hkArray_float_hkContainerHeapAllocator m_nestedTypeArrayHkReal;   // 250 hkArray<float,hkContainerHeapAllocator>
    hkArray_hkbGenerator_hkContainerHeapAllocator m_nestedTypeArrayHkbGeneratorPtr;   // 260 hkArray<hkbGenerator *,hkContainerHeapAllocator>
    hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_b575 m_nestedTypeArrayHkbGeneratorRefPtr;   // 270 hkArray<hkRefPtr<hkbGenerator>,hkContainerHeapAllocator>
    hkArray_hkbModifier_hkContainerHeapAllocator m_nestedTypeArrayHkbModifierPtr;   // 280 hkArray<hkbModifier *,hkContainerHeapAllocator>
    hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllo_204a m_nestedTypeArrayHkbModifierRefPtr;   // 290 hkArray<hkRefPtr<hkbModifier>,hkContainerHeapAllocator>
    hkArray_hkbCustomIdSelector_hkContainerHeapAlloc_b2f2 m_nestedTypeArrayHkbCustomIdSelectorPtr;   // 2A0 hkArray<hkbCustomIdSelector *,hkContainerHeapAllocator>
    hkArray_hkRefPtr_hkbCustomIdSelector_hkContainer_b4ed m_nestedTypeArrayHkbCustomIdSelectorRefPtr;   // 2B0 hkArray<hkRefPtr<hkbCustomIdSelector>,hkContainerHeapAllocator>
};

hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase()
    : hkbCustomTestGeneratorComplexTypes(), m_nestedTypeHkbGeneratorPtr(0), m_nestedTypeHkbGeneratorRefPtr(), m_nestedTypeHkbModifierPtr(0), m_nestedTypeHkbModifierRefPtr(), m_nestedTypeHkbCustomIdSelectorPtr(0), m_nestedTypeHkbCustomIdSelectorRefPtr(), m_nestedTypeArrayBool(), m_nestedTypeArrayHkBool(), m_nestedTypeArrayCString(), m_nestedTypeArrayHkStringPtr(), m_nestedTypeArrayHkInt8(), m_nestedTypeArrayHkInt16(), m_nestedTypeArrayHkInt32(), m_nestedTypeArrayHkUint8(), m_nestedTypeArrayHkUint16(), m_nestedTypeArrayHkUint32(), m_nestedTypeArrayHkReal(), m_nestedTypeArrayHkbGeneratorPtr(), m_nestedTypeArrayHkbGeneratorRefPtr(), m_nestedTypeArrayHkbModifierPtr(), m_nestedTypeArrayHkbModifierRefPtr(), m_nestedTypeArrayHkbCustomIdSelectorPtr(), m_nestedTypeArrayHkbCustomIdSelectorRefPtr()
{
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor_2

// @f4 0x141f4bf80  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:62
extern uint8_t hkbCustomTestGeneratorSimpleTypes_vftable[];
extern void hkStringPtr_ctor(uint64_t);
extern void hkbReferencePoseGenerator_ctor(void);

uint64_t * hkbCustomTestGeneratorSimpleTypes_ctor_2(uint64_t *self)
{
  hkbReferencePoseGenerator_ctor();
  self[0x13] = 0;
  self[0x14] = 0;
  *(uint16_t *)((int64_t)self + 0xa9) = 0;
  self[0x16] = 0;
  *self = reinterpret_cast<uint64_t>(hkbCustomTestGeneratorSimpleTypes_vftable);
  hkStringPtr_ctor((uint64_t)(self + 0x17));
  *(uint8_t *)(self + 0x18) = 0;
  *(uint16_t *)&((fields::hkbCustomTestGeneratorSimpleTypes *)self)->m_simpleTypeHkInt16 = 0;
  *(uint32_t *)&((fields::hkbCustomTestGeneratorSimpleTypes *)self)->m_simpleTypeHkInt32 = 0;
  *(uint8_t *)(self + 0x19) = 0;
  ((fields::hkbCustomTestGeneratorSimpleTypes *)self)->m_simpleTypeHkUint16 = 0;
  *(uint64_t *)((int64_t)self + 0xcc) = 0;
  *(uint8_t *)(self + 0x1d) = 0;
  *(uint16_t *)&((fields::hkbCustomTestGeneratorSimpleTypes *)self)->m_simpleTypeHkInt16Clamp = 0;
  *(uint32_t *)&((fields::hkbCustomTestGeneratorSimpleTypes *)self)->m_simpleTypeHkInt32Clamp = 0;
  *(uint8_t *)(self + 0x1e) = 0;
  ((fields::hkbCustomTestGeneratorSimpleTypes *)self)->m_simpleTypeHkUint16Clamp = 0;
  *(uint64_t *)((int64_t)self + 0xf4) = 0;
  return self;
}

// @f4 0x141f4c030  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbCustomIdSelector_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f4c030)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbCustomIdSelector_hkContainerHeapAllocator_dtor

// @f4 0x141f4c090  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkbCustomTestGeneratorNestedTypesBase {
// src: PC_PDB_2019 0x141f4c090
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem
{
	virtual ~Elem();

	char m_pad[696];
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141f4c090
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<Elem, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_dtor_hkbCustomTestGeneratorNestedTypesBase

// @f4 0x141f4c140  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkbCustomIdSelector_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};


namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbCustomIdSelector : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f4c140
template <>
hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbCustomIdSelector_hkContainerHeapAllocator_dtor

// @f4 0x141f4c210  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};


namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbModifier : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f4c210
template <>
hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllocator_dtor

// @f4 0x141f4c320
namespace ns_hkbCustomTestGenerator_dtor {
struct hkbCustomTestGenerator;

struct hkbCustomTestGenerator
{
    uint8_t pad0[0x5c8];
    unsigned char m5c8; // +0x5c8
    uint8_t pad5c9[0xf];
    unsigned char m5d8; // +0x5d8
    uint8_t pad5d9[0xf];
    unsigned char m5e8; // +0x5e8
    uint8_t pad5e9[0xf];
    unsigned char m5f8; // +0x5f8
    uint8_t pad5f9[0x57];
    unsigned char m650; // +0x650
    uint8_t pad651[0xf];
    unsigned char m660; // +0x660
};

void hkStringPtr_dtor(void*);
void hkbCustomTestGeneratorBoneTypes_dtor(void*);

void hkbCustomTestGenerator_dtor(hkbCustomTestGenerator* apArg1)
{
    hkStringPtr_dtor(&apArg1->m660);
    hkStringPtr_dtor(&apArg1->m650);
    hkStringPtr_dtor(&apArg1->m5f8);
    hkStringPtr_dtor(&apArg1->m5e8);
    hkStringPtr_dtor(&apArg1->m5d8);
    hkStringPtr_dtor(&apArg1->m5c8);
    hkbCustomTestGeneratorBoneTypes_dtor(apArg1);
}
}   // namespace ns_hkbCustomTestGenerator_dtor

// @f4 0x141f4c380
namespace ns_hkbCustomTestGeneratorAnnotatedTypes_dtor {
struct hkbCustomTestGeneratorAnnotatedTypes;

struct hkbCustomTestGeneratorAnnotatedTypes
{
    uint8_t pad0[0x5c8];
    unsigned char m5c8; // +0x5c8
    uint8_t pad5c9[0xf];
    unsigned char m5d8; // +0x5d8
    uint8_t pad5d9[0xf];
    unsigned char m5e8; // +0x5e8
    uint8_t pad5e9[0xf];
    unsigned char m5f8; // +0x5f8
    uint8_t pad5f9[0x57];
    unsigned char m650; // +0x650
    uint8_t pad651[0xf];
    unsigned char m660; // +0x660
};

void hkStringPtr_dtor(void*);
void hkbCustomTestGeneratorBoneTypes_dtor(void*);

void hkbCustomTestGeneratorAnnotatedTypes_dtor(hkbCustomTestGeneratorAnnotatedTypes* apArg1)
{
    hkStringPtr_dtor(&apArg1->m660);
    hkStringPtr_dtor(&apArg1->m650);
    hkStringPtr_dtor(&apArg1->m5f8);
    hkStringPtr_dtor(&apArg1->m5e8);
    hkStringPtr_dtor(&apArg1->m5d8);
    hkStringPtr_dtor(&apArg1->m5c8);
    hkbCustomTestGeneratorBoneTypes_dtor(apArg1);
}
}   // namespace ns_hkbCustomTestGeneratorAnnotatedTypes_dtor

// @f4 0x141f4c3e0
namespace ns_hkbCustomTestGeneratorBoneTypes_dtor {
struct hkbCustomTestGeneratorBoneTypes;

class hkbBoneWeightArray;
class hkbBoneIndexArray;
struct hkbCustomTestGeneratorBoneTypes
{
    uint8_t pad0[0x5a8];
    hkbBoneWeightArray* m_boneWeightArray; // +0x5a8
    hkbBoneIndexArray* m_boneIndexArray; // +0x5b0
};

void hkbCustomTestGeneratorNestedTypes_dtor(hkbCustomTestGeneratorBoneTypes*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbCustomTestGeneratorBoneTypes_dtor(hkbCustomTestGeneratorBoneTypes* apArg1)
{
    if (apArg1->m_boneIndexArray != 0)
    {
        HkRemoveReference(apArg1->m_boneIndexArray);
    }
    (&apArg1->m_boneIndexArray)[0] = 0;
    if (apArg1->m_boneWeightArray != 0)
    {
        HkRemoveReference(apArg1->m_boneWeightArray);
    }
    apArg1->m_boneWeightArray = 0;
    hkbCustomTestGeneratorNestedTypes_dtor(apArg1);
}
}   // namespace ns_hkbCustomTestGeneratorBoneTypes_dtor

// @f4 0x141f4ccf0
namespace ns_hkbCustomTestGeneratorSimpleTypes_dtor {
struct hkbCustomTestGeneratorSimpleTypes;

struct hkbCustomTestGeneratorSimpleTypes
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void hkStringPtr_dtor(void*);
void hkbGenerator_dtor(void*);

void hkbCustomTestGeneratorSimpleTypes_dtor(hkbCustomTestGeneratorSimpleTypes* apArg1)
{
    hkStringPtr_dtor(&apArg1->mb8);
    hkbGenerator_dtor(apArg1);
}
}   // namespace ns_hkbCustomTestGeneratorSimpleTypes_dtor

// @f4 0x141f4cd20  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:499
namespace ns_hkbCustomTestGenerator_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbCustomTestGenerator_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbCustomTestGenerator_operator_new

// @f4 0x141f4cd70  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:499
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCustomTestGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f4cdc0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:349
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCustomTestGeneratorAnnotatedTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f4ce10  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:298
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCustomTestGeneratorBoneTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f4ce60  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:130
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCustomTestGeneratorComplexTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f4ceb0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCustomTestGeneratorHiddenTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f4cf00  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:285
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCustomTestGeneratorNestedTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f4cf50  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:249
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCustomTestGeneratorNestedTypesBase_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f4cfa0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.h:38
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCustomTestGeneratorSimpleTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f4cff0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_signed_char_hkContainerHeapAllocator_operator_assign {
// src: placeholder name hkArray_signed_char_hkContainerHeapAllocator_operator_assign (the real member is an hkArray<char> assignment; shape from local disassembly)
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree();
    virtual void *bufAlloc(int &numBytesInOut);
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocator { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkArrayStub {
    char *data; int size; int capacityAndFlags;
    hkArrayStub &hkArray_signed_char_hkContainerHeapAllocator_operator_assign(const hkArrayStub &other);
};
hkArrayStub &hkArrayStub::hkArray_signed_char_hkContainerHeapAllocator_operator_assign(const hkArrayStub &a)
{
    if ((capacityAndFlags & 0x3fffffff) < a.size) {
        if (capacityAndFlags >= 0)
            static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufFree(data, capacityAndFlags & 0x3fffffff);
        int bytes = a.size;
        data = (char *)static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufAlloc(bytes);
        capacityAndFlags = bytes;
    }
    int n = a.size;
    size = n;
    char *dst = data;
    const char *src = a.data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace ns_hkArray_signed_char_hkContainerHeapAllocator_operator_assign

// @f4 0x141f4d090  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_operator_assign {

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141f4d090
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_operator_assign

// @f4 0x141f4d140  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkbCustomIdSelector_hkContainerHeapAllocator_operator_assign {

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141f4d140
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkbCustomIdSelector_hkContainerHeapAllocator_operator_assign

// @f4 0x141f4d330  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_hkbCustomIdSelector {
class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkResult {
    enum Result {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };
    Result m_enum;
    hkResult() {}
    hkResult(Result r) : m_enum(r) {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElems, int sizeElem);

    template <typename T>
    static __forceinline void constructWithArray(T* t, int n, const T* tcopy) {
        for (int i = 0; i < n; ++i) {
            ::new ((t + i)) T(tcopy[i]);
        }
    }

    template <typename T>
    static __forceinline void destruct(T* t, int n) {
        for (int i = n - 1; i >= 0; --i) {
            t[i].~T();
        }
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual const void* getClassType() const { return 0; }
    virtual void calcContentStatistics() const {}
    virtual void deleteThisReferencedObject() const {}

    union {
        struct {
            mutable uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile uint32_t m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
    }

    void removeReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
        if ((newVal & 0xffff) == 0) {
            deleteThisReferencedObject();
        }
    }
};

class hkbCustomIdSelector : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr() : m_pntr(0) {}
    __forceinline hkRefPtr(T* ptr) : m_pntr(ptr) {
        if (m_pntr) m_pntr->addReference();
    }
    __forceinline hkRefPtr(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        m_pntr = other.m_pntr;
    }
    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline hkRefPtr& operator=(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
        return *this;
    }

    T* get() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    T& operator*() const { return *m_pntr; }
};

struct hkContainerHeapAllocator {};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int newCapacity = 2 * capacity;
            int newSize = n < newCapacity ? newCapacity : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult(hkResult::HK_SUCCESS);
    }

    static __forceinline void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& src) {
        const int oldSize = m_size;
        const int newSize = src.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;

        _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, src.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize, src.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141f4d330
template <>
hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>&
hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::operator=(
    const hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>& a)
{
    this->copyFromArray(hkContainerHeapAllocator_s_alloc, a);
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkbCustomIdSelector

// @f4 0x141f4d540  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllocator_operator_assign {
// Array copy-assignment for a vector of counted references.  // src: PC_PDB_2019 0x141f4d540
// src: Havok Content Tools 2012.1.0

typedef volatile long LockedLong;

struct hkResult {
    int m_enum;
    hkResult() : m_enum(0) {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};

class hkMemoryAllocator {
public:
    unsigned char m_reserved[8];
};

struct hkContainerHeapAllocator {
    unsigned char m_reserved[1];
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int itemSize);
};

union hkRefCountBits {
    uint32_t m_raw;
    struct {
        uint16_t m_lo;
        uint16_t m_hi;
    } m_words;
    struct {
        unsigned m_count : 16;
        unsigned m_flags : 16;
    } m_bits;
};

class hkbModifier {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void getClassType() = 0;
    virtual void releaseObject() = 0;
    hkRefCountBits m_refCount;
};

inline void addRefInline(hkbModifier* obj)
{
    if (obj == nullptr || obj->m_refCount.m_words.m_hi == 0)
        return;
    for (;;) {
        const uint32_t oldValue = obj->m_refCount.m_raw;
        hkRefCountBits next;
        next.m_raw = oldValue;
        ++next.m_bits.m_count;
        const uint32_t newValue = next.m_raw;
        if ((uint32_t)_InterlockedCompareExchange(
                (LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
            return;
    }
}

inline void removeRefInline(hkbModifier* obj)
{
    if (obj == nullptr || obj->m_refCount.m_words.m_hi == 0)
        return;
    uint32_t newValue;
    for (;;) {
        const uint32_t oldValue = obj->m_refCount.m_raw;
        hkRefCountBits next;
        next.m_raw = oldValue;
        --next.m_bits.m_count;
        newValue = next.m_raw;
        if ((uint32_t)_InterlockedCompareExchange(
                (LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
            break;
    }
    if ((uint16_t)newValue == 0)
        obj->releaseObject();
}

template <class T>
class hkRefPtr {
public:
    T* m_ptr;
    hkRefPtr& operator=(const hkRefPtr& other);
};

template <class T>
inline hkRefPtr<T>& hkRefPtr<T>::operator=(const hkRefPtr& other)
{
    hkbModifier* const newObj = other.m_ptr;
    if (newObj != nullptr && newObj->m_refCount.m_words.m_hi != 0) {
        for (;;) {
            const uint32_t oldValue = newObj->m_refCount.m_raw;
            hkRefCountBits next;
            next.m_raw = oldValue;
            ++next.m_bits.m_count;
            const uint32_t newValue = next.m_raw;
            if ((uint32_t)_InterlockedCompareExchange(
                    (LockedLong*)&newObj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
                break;
        }
    }
    hkbModifier* const oldObj = m_ptr;
    if (oldObj != nullptr && oldObj->m_refCount.m_words.m_hi != 0) {
        uint32_t newValue;
        for (;;) {
            const uint32_t oldValue = oldObj->m_refCount.m_raw;
            hkRefCountBits next;
            next.m_raw = oldValue;
            --next.m_bits.m_count;
            newValue = next.m_raw;
            if ((uint32_t)_InterlockedCompareExchange(
                    (LockedLong*)&oldObj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
                break;
        }
        if ((uint16_t)newValue == 0)
            oldObj->releaseObject();
    }
    m_ptr = other.m_ptr;
    return *this;
}

template <class T, class A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacity;
    hkArray& operator=(const hkArray& a);
};

hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>&
hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int srcSize = a.m_size;
    const int oldSize = m_size;
    const int common = srcSize > oldSize ? oldSize : srcSize;
    int capacity = m_capacity & 0x3fffffff;
    if (capacity < srcSize) {
        int requested = srcSize;
        if (requested < capacity + capacity)
            requested = capacity + capacity;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, requested, (int)sizeof(hkRefPtr<hkbModifier>));
    }

    hkRefPtr<hkbModifier>* const base = m_data + srcSize;
    const int toDestroy = oldSize - srcSize;
    for (int k = toDestroy - 1; k >= 0; --k) {
        hkRefPtr<hkbModifier>* const slot = &base[k];
        removeRefInline(slot->m_ptr);
        slot->m_ptr = nullptr;
    }

    const hkRefPtr<hkbModifier>* const src = a.m_data;
    hkRefPtr<hkbModifier>* const dst = m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];

    const hkRefPtr<hkbModifier>* const newSrc = a.m_data + common;
    hkRefPtr<hkbModifier>* const newDst = m_data + common;
    const int extra = srcSize - common;
    for (int i = 0; i < extra; ++i) {
        hkRefPtr<hkbModifier>* const target = newDst + i;
        if (target == nullptr)
            continue;
        hkbModifier* const newObj = newSrc[i].m_ptr;
        if (newObj != nullptr && newObj->m_refCount.m_words.m_hi != 0)
            addRefInline(newObj);
        target->m_ptr = newSrc[i].m_ptr;
    }

    m_size = srcSize;
    return *this;
}
}   // namespace ns_hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllocator_operator_assign

// @f4 0x141f4d750  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkBool_hkContainerHeapAllocator_operator_assign {
// src: placeholder name hkArray_hkBool_hkContainerHeapAllocator_operator_assign (the real member is an hkArray<char> assignment; shape from local disassembly)
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree();
    virtual void *bufAlloc(int &numBytesInOut);
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocator { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkArrayStub {
    char *data; int size; int capacityAndFlags;
    hkArrayStub &hkArray_hkBool_hkContainerHeapAllocator_operator_assign(const hkArrayStub &other);
};
hkArrayStub &hkArrayStub::hkArray_hkBool_hkContainerHeapAllocator_operator_assign(const hkArrayStub &a)
{
    if ((capacityAndFlags & 0x3fffffff) < a.size) {
        if (capacityAndFlags >= 0)
            static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufFree(data, capacityAndFlags & 0x3fffffff);
        int bytes = a.size;
        data = (char *)static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufAlloc(bytes);
        capacityAndFlags = bytes;
    }
    int n = a.size;
    size = n;
    char *dst = data;
    const char *src = a.data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace ns_hkArray_hkBool_hkContainerHeapAllocator_operator_assign

// @f4 0x141f4d7f0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_bool_hkContainerHeapAllocator_operator_assign {
// src: placeholder name hkArray_bool_hkContainerHeapAllocator_operator_assign (the real member is an hkArray<char> assignment; shape from local disassembly)
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree();
    virtual void *bufAlloc(int &numBytesInOut);
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocator { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkArrayStub {
    char *data; int size; int capacityAndFlags;
    hkArrayStub &hkArray_bool_hkContainerHeapAllocator_operator_assign(const hkArrayStub &other);
};
hkArrayStub &hkArrayStub::hkArray_bool_hkContainerHeapAllocator_operator_assign(const hkArrayStub &a)
{
    if ((capacityAndFlags & 0x3fffffff) < a.size) {
        if (capacityAndFlags >= 0)
            static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufFree(data, capacityAndFlags & 0x3fffffff);
        int bytes = a.size;
        data = (char *)static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufAlloc(bytes);
        capacityAndFlags = bytes;
    }
    int n = a.size;
    size = n;
    char *dst = data;
    const char *src = a.data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace ns_hkArray_bool_hkContainerHeapAllocator_operator_assign

// @f4 0x141f4d890  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkbModifier_operator_assign_hkbCustomTestGenerator {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f4d890)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbModifier_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbModifier_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbModifier_operator_assign_hkbCustomTestGenerator

// @f4 0x141f4d930  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkbVariableBindingSet_operator_assign_hkbCustomTestGenerator {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f4d930)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbVariableBindingSet_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbVariableBindingSet_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbVariableBindingSet_operator_assign_hkbCustomTestGenerator

// @f4 0x141f4d9d0
namespace ns_hkbBindable_operator_assign {
// A behavior object whose properties can be bound to variables: its binding set, the cached bindable children and
// two state flags. Assignment copies the reference-counted base and every member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkbVariableBindingSet : public hkReferencedObject
{
};

class hkbBindable : public hkReferencedObject
{
public:
    hkbBindable& operator=(const hkbBindable& other);

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, ContainerHeap> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// src: PC_PDB_2019 0x141f4d9d0
hkbBindable& hkbBindable::operator=(const hkbBindable& other)
{
    hkReferencedObject::operator=(other);
    m_variableBindingSet = other.m_variableBindingSet;
    m_cachedBindables = other.m_cachedBindables;
    m_areBindablesCached = other.m_areBindablesCached;
    m_hasEnableChanged = other.m_hasEnableChanged;
    return *this;
}
}   // namespace ns_hkbBindable_operator_assign

// @f4 0x141f4db10
namespace ns_hkbCustomTestGeneratorComplexTypes_operator_assign {
typedef void (*Callback1V)(void *);
extern void hkbCustomTestGeneratorSimpleTypes_operator_assign(void);
struct __declspec(align(16)) Pair32 { uint64_t first; uint64_t second; uint64_t third; uint64_t fourth; };

int64_t hkbCustomTestGeneratorComplexTypes_operator_assign(int64_t argument1,int64_t argument2)
{
  uint32_t value1;
  int64_t value2;
  int64_t *value3;
  uint32_t value5;

  hkbCustomTestGeneratorSimpleTypes_operator_assign();
  value2 = *(int64_t *)(argument2 + 0x100);
  if ((value2 != 0) && (*(short *)(value2 + 10) != 0)) {
    do {
      value1 = *(uint32_t *)(value2 + 8);
    } while (_InterlockedCompareExchange((long *)((uint32_t *)(value2 + 8)), (long)((value1 + 1 ^ value1) & 0xffff ^ value1), (long)(value1)) != (long)(value1));
  }
  value3 = *(int64_t **)(argument1 + 0x100);
  if ((value3 != (int64_t *)0x0) && (*(short *)((int64_t)value3 + 10) != 0)) {
    do {
      value1 = *(uint32_t *)(value3 + 1);
      value5 = (value1 - 1 ^ value1) & 0xffff ^ value1;
    } while (_InterlockedCompareExchange((long *)((uint32_t *)(value3 + 1)), (long)(value5), (long)(value1)) != (long)(value1));
    if ((short)value5 == 0) {
      ((Callback1V)(*(uint64_t *)(*value3 + 0x18)))(value3);
    }
  }
  *(uint64_t *)(argument1 + 0x100) = *(uint64_t *)(argument2 + 0x100);
  *(uint8_t *)(argument1 + 0x108) = *(uint8_t *)(argument2 + 0x108);
  *(Pair32 *)(argument1 + 0x110) = *(Pair32 *)(argument2 + 0x110);
  *(uint8_t *)(argument1 + 0x130) = *(uint8_t *)(argument2 + 0x130);
  *(uint16_t *)(argument1 + 0x132) = *(uint16_t *)(argument2 + 0x132);
  *(uint32_t *)(argument1 + 0x134) = *(uint32_t *)(argument2 + 0x134);
  *(uint8_t *)(argument1 + 0x138) = *(uint8_t *)(argument2 + 0x138);
  *(uint16_t *)(argument1 + 0x13a) = *(uint16_t *)(argument2 + 0x13a);
  *(uint32_t *)(argument1 + 0x13c) = *(uint32_t *)(argument2 + 0x13c);
  *(uint8_t *)(argument1 + 0x140) = *(uint8_t *)(argument2 + 0x140);
  *(uint16_t *)(argument1 + 0x142) = *(uint16_t *)(argument2 + 0x142);
  *(uint32_t *)(argument1 + 0x144) = *(uint32_t *)(argument2 + 0x144);
  *(uint8_t *)(argument1 + 0x148) = *(uint8_t *)(argument2 + 0x148);
  *(uint16_t *)(argument1 + 0x14a) = *(uint16_t *)(argument2 + 0x14a);
  *(uint32_t *)(argument1 + 0x14c) = *(uint32_t *)(argument2 + 0x14c);
  *(uint8_t *)(argument1 + 0x150) = *(uint8_t *)(argument2 + 0x150);
  *(uint16_t *)(argument1 + 0x152) = *(uint16_t *)(argument2 + 0x152);
  *(uint32_t *)(argument1 + 0x154) = *(uint32_t *)(argument2 + 0x154);
  *(uint8_t *)(argument1 + 0x158) = *(uint8_t *)(argument2 + 0x158);
  *(uint16_t *)(argument1 + 0x15a) = *(uint16_t *)(argument2 + 0x15a);
  *(uint32_t *)(argument1 + 0x15c) = *(uint32_t *)(argument2 + 0x15c);
  *(uint8_t *)(argument1 + 0x160) = *(uint8_t *)(argument2 + 0x160);
  *(uint16_t *)(argument1 + 0x162) = *(uint16_t *)(argument2 + 0x162);
  *(uint32_t *)(argument1 + 0x164) = *(uint32_t *)(argument2 + 0x164);
  *(uint8_t *)(argument1 + 0x168) = *(uint8_t *)(argument2 + 0x168);
  *(uint16_t *)(argument1 + 0x16a) = *(uint16_t *)(argument2 + 0x16a);
  *(uint32_t *)(argument1 + 0x16c) = *(uint32_t *)(argument2 + 0x16c);
  *(uint8_t *)(argument1 + 0x170) = *(uint8_t *)(argument2 + 0x170);
  return argument1;
}
}   // namespace ns_hkbCustomTestGeneratorComplexTypes_operator_assign

// @f4 0x141f4dd20
namespace ns_hkbCustomTestGeneratorHiddenTypes_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
    unsigned char m90; // +0x90
    unsigned char m91; // +0x91
    unsigned char m92; // +0x92
};

struct Object2
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
    unsigned char m90; // +0x90
    unsigned char m91; // +0x91
    unsigned char m92; // +0x92
};

void hkbGenerator_operator_assign(void*, void*);

void* hkbCustomTestGeneratorHiddenTypes_operator_assign(Object2* apArg1, Object* apArg2)
{
    hkbGenerator_operator_assign(apArg1, apArg2);
    apArg1->m88 = apArg2->m88;
    apArg1->m90 = apArg2->m90;
    apArg1->m91 = apArg2->m91;
    apArg1->m92 = apArg2->m92;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorHiddenTypes_operator_assign

// @f4 0x141f4ef30
extern void hkStringPtr_operator_assign(uint64_t, uint64_t);
extern void hkbGenerator_operator_assign(void);

int64_t hkbCustomTestGeneratorSimpleTypes_operator_assign(int64_t argument1,int64_t argument2)
{
  hkbGenerator_operator_assign();
  *(uint64_t *)(argument1 + 0x88) = *(uint64_t *)(argument2 + 0x88);
  *(uint8_t *)(argument1 + 0x90) = *(uint8_t *)(argument2 + 0x90);
  *(uint8_t *)(argument1 + 0x91) = *(uint8_t *)(argument2 + 0x91);
  *(uint8_t *)(argument1 + 0x92) = *(uint8_t *)(argument2 + 0x92);
  *(uint64_t *)(argument1 + 0x98) = *(uint64_t *)(argument2 + 0x98);
  *(uint64_t *)(argument1 + 0xa0) = *(uint64_t *)(argument2 + 0xa0);
  *(uint8_t *)(argument1 + 0xa8) = *(uint8_t *)(argument2 + 0xa8);
  *(uint8_t *)(argument1 + 0xa9) = *(uint8_t *)(argument2 + 0xa9);
  *(uint8_t *)(argument1 + 0xaa) = *(uint8_t *)(argument2 + 0xaa);
  *(uint64_t *)(argument1 + 0xb0) = *(uint64_t *)(argument2 + 0xb0);
  hkStringPtr_operator_assign((uint64_t)(argument1 + 0xb8), (uint64_t)(argument2 + 0xb8));
  *(uint8_t *)(argument1 + 0xc0) = *(uint8_t *)(argument2 + 0xc0);
  *(uint16_t *)(argument1 + 0xc2) = *(uint16_t *)(argument2 + 0xc2);
  *(uint32_t *)(argument1 + 0xc4) = *(uint32_t *)(argument2 + 0xc4);
  *(uint8_t *)(argument1 + 200) = *(uint8_t *)(argument2 + 200);
  *(uint16_t *)(argument1 + 0xca) = *(uint16_t *)(argument2 + 0xca);
  *(uint32_t *)(argument1 + 0xcc) = *(uint32_t *)(argument2 + 0xcc);
  *(uint32_t *)(argument1 + 0xd0) = *(uint32_t *)(argument2 + 0xd0);
  *(uint8_t *)(argument1 + 0xd4) = *(uint8_t *)(argument2 + 0xd4);
  *(uint16_t *)(argument1 + 0xd6) = *(uint16_t *)(argument2 + 0xd6);
  *(uint32_t *)(argument1 + 0xd8) = *(uint32_t *)(argument2 + 0xd8);
  *(uint8_t *)(argument1 + 0xdc) = *(uint8_t *)(argument2 + 0xdc);
  *(uint16_t *)(argument1 + 0xde) = *(uint16_t *)(argument2 + 0xde);
  *(uint32_t *)(argument1 + 0xe0) = *(uint32_t *)(argument2 + 0xe0);
  *(uint32_t *)(argument1 + 0xe4) = *(uint32_t *)(argument2 + 0xe4);
  *(uint8_t *)(argument1 + 0xe8) = *(uint8_t *)(argument2 + 0xe8);
  *(uint16_t *)(argument1 + 0xea) = *(uint16_t *)(argument2 + 0xea);
  *(uint32_t *)(argument1 + 0xec) = *(uint32_t *)(argument2 + 0xec);
  *(uint8_t *)(argument1 + 0xf0) = *(uint8_t *)(argument2 + 0xf0);
  *(uint16_t *)(argument1 + 0xf2) = *(uint16_t *)(argument2 + 0xf2);
  *(uint32_t *)(argument1 + 0xf4) = *(uint32_t *)(argument2 + 0xf4);
  *(uint32_t *)(argument1 + 0xf8) = *(uint32_t *)(argument2 + 0xf8);
  *(uint8_t *)(argument1 + 0xfc) = *(uint8_t *)(argument2 + 0xfc);
  return argument1;
}

// @f4 0x141f4f110
extern void hkStringPtr_operator_assign(uint64_t, uint64_t);
extern void hkbBindable_operator_assign(void);

int64_t hkbGenerator_operator_assign(int64_t argument1,int64_t argument2)
{
  hkbBindable_operator_assign();
  *(uint64_t *)(argument1 + 0x30) = *(uint64_t *)(argument2 + 0x30);
  hkStringPtr_operator_assign((uint64_t)(argument1 + 0x38), (uint64_t)(argument2 + 0x38));
  *(uint16_t *)(argument1 + 0x40) = *(uint16_t *)(argument2 + 0x40);
  *(uint8_t *)(argument1 + 0x42) = *(uint8_t *)(argument2 + 0x42);
  *(uint8_t *)(argument1 + 0x43) = *(uint8_t *)(argument2 + 0x43);
  *(uint64_t *)(argument1 + 0x48) = *(uint64_t *)(argument2 + 0x48);
  *(uint32_t *)(argument1 + 0x50) = *(uint32_t *)(argument2 + 0x50);
  *(uint32_t *)(argument1 + 0x54) = *(uint32_t *)(argument2 + 0x54);
  *(uint32_t *)(argument1 + 0x58) = *(uint32_t *)(argument2 + 0x58);
  *(uint32_t *)(argument1 + 0x5c) = *(uint32_t *)(argument2 + 0x5c);
  *(uint32_t *)(argument1 + 0x60) = *(uint32_t *)(argument2 + 0x60);
  *(uint32_t *)(argument1 + 100) = *(uint32_t *)(argument2 + 100);
  *(uint32_t *)(argument1 + 0x68) = *(uint32_t *)(argument2 + 0x68);
  *(uint32_t *)(argument1 + 0x6c) = *(uint32_t *)(argument2 + 0x6c);
  *(uint32_t *)(argument1 + 0x70) = *(uint32_t *)(argument2 + 0x70);
  *(uint32_t *)(argument1 + 0x74) = *(uint32_t *)(argument2 + 0x74);
  *(uint64_t *)(argument1 + 0x78) = *(uint64_t *)(argument2 + 0x78);
  *(uint8_t *)(argument1 + 0x80) = *(uint8_t *)(argument2 + 0x80);
  *(uint8_t *)(argument1 + 0x81) = *(uint8_t *)(argument2 + 0x81);
  *(uint8_t *)(argument1 + 0x82) = *(uint8_t *)(argument2 + 0x82);
  *(uint8_t *)(argument1 + 0x83) = *(uint8_t *)(argument2 + 0x83);
  return argument1;
}

// @f4 0x141f4f1e0
namespace ns_hkbNode_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned short m40; // +0x40
    unsigned char m42; // +0x42
    unsigned char m43; // +0x43
    uint8_t pad44[0x4];
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned short m40; // +0x40
    unsigned char m42; // +0x42
    unsigned char m43; // +0x43
    uint8_t pad44[0x4];
    void* m48; // +0x48
};

void hkStringPtr_operator_assign(void*, void*);
void hkbBindable_operator_assign(void*, void*);

void* hkbNode_operator_assign(Object2* apArg1, Object* apArg2)
{
    hkbBindable_operator_assign(apArg1, apArg2);
    apArg1->m30 = apArg2->m30;
    hkStringPtr_operator_assign(&apArg1->m38, &apArg2->m38);
    apArg1->m40 = apArg2->m40;
    apArg1->m42 = apArg2->m42;
    apArg1->m43 = apArg2->m43;
    apArg1->m48 = apArg2->m48;
    return apArg1;
}
}   // namespace ns_hkbNode_operator_assign

// @f4 0x141f4f240
namespace ns_hkbReferencePoseGenerator_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};

struct Object2
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};

void hkbGenerator_operator_assign(void*, void*);

void* hkbReferencePoseGenerator_operator_assign(Object2* apArg1, Object* apArg2)
{
    hkbGenerator_operator_assign(apArg1, apArg2);
    apArg1->m88 = apArg2->m88;
    return apArg1;
}
}   // namespace ns_hkbReferencePoseGenerator_operator_assign

// @f4 0x141f4f280
namespace ns_hkRefPtr_hkbCustomIdSelector_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f4f280

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkbCustomIdSelector_scalar_deleting_dtor

// @f4 0x141f4f2f0
namespace ns_hkRefPtr_hkbModifier_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f4f2f0
// hkRefPtr<hkbModifier>::`scalar deleting destructor'(unsigned int)
//
// The pointer hkRefPtr holds is a Havok referenced object: its vtable slot at +0x18 deletes it,
// and the dword at +8 packs the 16-bit reference count under the object's memory size and flags.
// Releasing the reference drops the count and, when it reaches zero, asks the object to delete itself.

class hkbModifier
{
public:
    virtual ~hkbModifier();
    virtual const void* getClassType() const;   // +0x08
    virtual int getReferenceCount() const;      // +0x10
    virtual void deleteThis();                  // +0x18

    union
    {
        uint32_t m_referenceCountWord;          // +0x08
        struct
        {
            uint16_t m_referenceCount;          // low half: the count
            uint16_t m_memSizeAndFlags;         // high half: zero for objects that are not counted
        };
    };
};

struct hkRefPtr
{
    hkbModifier* m_pntr;
};

void* hkRefPtr_hkbModifier_scalar_deleting_dtor(hkRefPtr* self, unsigned int flags)
{
    hkbModifier* pntr = self->m_pntr;
    if (pntr != 0 && pntr->m_memSizeAndFlags != 0)
    {
        uint32_t oldValue;
        uint32_t newValue;
        do
        {
            oldValue = pntr->m_referenceCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        }
        while (_InterlockedCompareExchange((long*)&pntr->m_referenceCountWord,
                                           (long)newValue, (long)oldValue) != (long)oldValue);
        if ((uint16_t)newValue == 0)
            pntr->deleteThis();
    }
    self->m_pntr = 0;
    return self;
}
}   // namespace ns_hkRefPtr_hkbModifier_scalar_deleting_dtor

// @f4 0x141f4f4c0
namespace ns_hkbCustomTestGeneratorBoneTypes_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCustomTestGeneratorBoneTypes_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbCustomTestGeneratorBoneTypes_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x5c0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCustomTestGeneratorBoneTypes_scalar_deleting_dtor

// @f4 0x141f4f520
namespace ns_hkbCustomTestGeneratorComplexTypes_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCustomTestGeneratorComplexTypes_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbCustomTestGeneratorComplexTypes_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x180 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCustomTestGeneratorComplexTypes_scalar_deleting_dtor

// @f4 0x141f4f580
namespace ns_hkbCustomTestGeneratorHiddenTypes_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbGenerator_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCustomTestGeneratorHiddenTypes_scalar_deleting_dtor

// @f4 0x141f4f5e0
namespace ns_hkbCustomTestGeneratorNestedTypes_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCustomTestGeneratorNestedTypes_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbCustomTestGeneratorNestedTypes_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x590 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypes_scalar_deleting_dtor

// @f4 0x141f4f640
namespace ns_hkbCustomTestGeneratorNestedTypesBase_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCustomTestGeneratorNestedTypesBase_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbCustomTestGeneratorNestedTypesBase_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x2c0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_scalar_deleting_dtor

// @f4 0x141f4f6a0
namespace ns_hkbCustomTestGeneratorSimpleTypes_scalar_deleting_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* p);
void hkbGenerator_dtor(void* p);

struct TlsHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t id);
};

struct hkbCustomTestGeneratorSimpleTypes {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t id;
};

hkbCustomTestGeneratorSimpleTypes* hkbCustomTestGeneratorSimpleTypes_scalar_deleting_dtor(hkbCustomTestGeneratorSimpleTypes* object, int flags)
{
    hkStringPtr_dtor((char*)object + 0xb8);
    hkbGenerator_dtor(object);

    if (flags & 1) {
        uint32_t id = 0x100;
        uint16_t raw = object->id;
        if (raw != 0xffff)
            id = raw;

        TlsHolder* holder = (TlsHolder*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* tls = (hkMemoryAllocator*)holder->unk58;
        tls->blockFree(object, id);
    }

    return object;
}
}   // namespace ns_hkbCustomTestGeneratorSimpleTypes_scalar_deleting_dtor

// @f4 0x141f4f710  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbCustomIdSelector_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbCustomIdSelector_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbCustomIdSelector_clearAndDeallocate

// @f4 0x141f4f770  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbCustomTestGeneratorNestedTypesBase_clearAndDeallocate {
// src: PC_PDB_2019 0x141f4f770
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct hkbCustomTestGeneratorNestedTypesBase
{
	virtual ~hkbCustomTestGeneratorNestedTypesBase();

	char m_pad[696];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f4f770
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>;
}   // namespace ns_hkArrayBase_hkbCustomTestGeneratorNestedTypesBase_clearAndDeallocate

// @f4 0x141f4f820  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkbCustomIdSelector_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f4f820
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbCustomIdSelector_clearAndDeallocate

// @f4 0x141f4f8f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkbModifier_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f4f8f0
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbModifier_clearAndDeallocate

// @f4 0x141f4f9c0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbCustomTestGeneratorNestedTypesBase_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkbCustomTestGeneratorNestedTypesBase_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x2C0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbCustomTestGeneratorNestedTypesBase_reserve

// @f4 0x141f4fa10  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkRefPtr_hkbCustomIdSelector_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkRefPtr_hkbCustomIdSelector_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbCustomIdSelector_reserve

// @f4 0x141f4fa60  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkRefPtr_hkbModifier_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkRefPtr_hkbModifier_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbModifier_reserve

// @f4 0x141f4fac0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbCustomTestGeneratorNestedTypesBase_clear {
struct hkbCustomTestGeneratorNestedTypesBase
{
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    char pad08[0x2b8];
};

template <class T>
class hkArrayBase
{
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f4fac0
template <>
void hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::clear()
{
    hkbCustomTestGeneratorNestedTypesBase* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkbCustomTestGeneratorNestedTypesBase();
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkbCustomTestGeneratorNestedTypesBase_clear

// @f4 0x141f4fb30  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkbCustomIdSelector_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f4fb30
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbCustomIdSelector_clear

// @f4 0x141f4fbe0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkbModifier_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f4fbe0
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbModifier_clear

// @f4 0x141f4fc90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbCustomIdSelector_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141f4fc90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbCustomIdSelector_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f4fcf0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbCustomTestGeneratorNestedTypesBase {
// src: PC_PDB_2019 0x141f4fcf0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem
{
	virtual ~Elem();

	char m_pad[696];
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141f4fcf0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<Elem, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_hkbCustomTestGeneratorNestedTypesBase

// @f4 0x141f4fda0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbCustomIdSelector {
// src: PDB 1.10.155
struct hkbCustomIdSelector
{
	virtual void destructorSlot();
	virtual void firstVirtualTableFunction();
	virtual const void* getClassType();
	virtual void deleteThisReferencedObject();
	unsigned int m_memSizeAndRefCount;
};

// src: PDB 1.10.155
struct hkRefPtrSelector
{
	hkbCustomIdSelector* m_pntr;
};

// src: PDB 1.10.155
struct hkArraySelector
{
	hkRefPtrSelector* m_data;
	int m_size;
	int m_capacityAndFlags;
};

extern "C" unsigned __int64 hkContainerHeapAllocator_s_alloc;

void hkArray_clearAndDeallocate_hkbCustomIdSelector(hkArraySelector* self)
{
	hkRefPtrSelector* data = self->m_data;
	__int64 index = self->m_size - 1;
	while (index >= 0)
	{
		hkRefPtrSelector* element = &data[index];
		hkbCustomIdSelector* object = element->m_pntr;
		if (object != nullptr && (unsigned short)(object->m_memSizeAndRefCount >> 16) != 0)
		{
			unsigned int oldValue;
			unsigned int newValue;
			for (;;)
			{
				oldValue = object->m_memSizeAndRefCount;
				newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffffu);
				if (_InterlockedCompareExchange((long*)&object->m_memSizeAndRefCount,
					(long)newValue, (long)oldValue) == (long)oldValue)
					break;
			}
			if ((unsigned short)newValue == 0)
				object->deleteThisReferencedObject();
		}
		element->m_pntr = nullptr;
		--index;
	}
	unsigned int capacity = (unsigned int)self->m_capacityAndFlags;
	self->m_size = 0;
	if ((int)capacity >= 0)
	{
		unsigned int byteCount = (capacity & 0x3fffffffu) * 8;
		unsigned __int64* vtable = (unsigned __int64*)hkContainerHeapAllocator_s_alloc;
		((void(__fastcall*)(void*, void*, unsigned int))vtable[4])(&hkContainerHeapAllocator_s_alloc, self->m_data, byteCount);
	}
	self->m_data = nullptr;
	self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbCustomIdSelector

// @f4 0x141f4fe70  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllocator_clearAndDeallocate {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};




namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbModifier : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f4fe70
template <>
void hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbModifier>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f4ffd0  Havok/common/base/container/array/hkarray.inl:99
void hkbCustomTestGeneratorNestedTypesBase_operator_assign(unsigned __int64, unsigned __int64);

void hkArrayBase_hkbCustomTestGeneratorNestedTypesBase_copy(unsigned __int64 apArg1, unsigned __int64 apArg2, int apArg3)
{
    if (apArg3 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg3;
        do
        {
            hkbCustomTestGeneratorNestedTypesBase_operator_assign(cur, (apArg2 - apArg1) + cur);
            cur = cur + 0x2c0;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}

// @f4 0x141f50020  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkRefPtr_hkbCustomIdSelector_copy {
// src: PC_PDB_2019 0x141f50020

struct hkReferencedObject {
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = m_memSizeAndRefCount;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal + 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newVal, oldVal) == oldVal) {
                    break;
                }
            }
        }
    }

    void removeReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = m_memSizeAndRefCount;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        const_cast<hkReferencedObject*>(this)->destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    void operator=(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
};

void target(hkRefPtr* dst, const hkRefPtr* src, int32_t n) {
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbCustomIdSelector_copy

// @f4 0x141f500e0  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkRefPtr_hkbModifier_copy {
// src: PC_PDB_2019 0x141f500e0

struct hkReferencedObject {
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = m_memSizeAndRefCount;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal + 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newVal, oldVal) == oldVal) {
                    break;
                }
            }
        }
    }

    void removeReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = m_memSizeAndRefCount;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        const_cast<hkReferencedObject*>(this)->destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    void operator=(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
};

void target(hkRefPtr* dst, const hkRefPtr* src, int32_t n) {
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbModifier_copy

// @f4 0x141f50200  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_signed_char_copyFromArray {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<signed char>& hkArrayBase<signed char>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<signed char>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(signed char)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(signed char));
        m_data = static_cast<signed char*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(signed char));
    }
    int n = a.m_size;
    m_size = n;
    signed char* dst = m_data;
    const signed char* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArrayBase_signed_char_copyFromArray

// @f4 0x141f502a0  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkbBindable_copyFromArray {
// src: PC_PDB_2019 0x141f502a0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase* target(hkArrayBase* self, hkMemoryAllocator& alloc, const hkArrayBase& a) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < a.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = a.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = a.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = a.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkArrayBase_hkbBindable_copyFromArray

// @f4 0x141f50360  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkbCustomIdSelector_copyFromArray {
// src: PC_PDB_2019 0x141f50360

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase* target(hkArrayBase* self, hkMemoryAllocator& alloc, const hkArrayBase& a) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < a.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = a.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = a.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = a.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkArrayBase_hkbCustomIdSelector_copyFromArray

// @f4 0x141f50550  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkRefPtr_hkbCustomIdSelector_copyFromArray {

struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp) {
        const hkReferencedObject* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp) {
        const hkReferencedObject* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        const hkReferencedObject* old = m_pntr;
        if (old && old->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = old->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&old->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                old->deleteThis();
            }
        }
        m_pntr = rp.m_pntr;
    }
};

struct hkMemoryAllocator {
    void* vtbl;
};

extern "C" void hkArrayUtil_reserve(hkResult* outRes, hkMemoryAllocator& alloc, void* arr, int32_t numElem, int32_t sizeElem);

struct hkArrayBase {
    hkRefPtr* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& other);
};

// src: PC_PDB_2019 0x141f50550
hkArrayBase& hkArrayBase::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a) {
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t doubled = cap + cap;
        int32_t req = (newSize < doubled) ? doubled : newSize;
        hkResult res;
        hkArrayUtil_reserve(&res, alloc, this, req, (int32_t)sizeof(hkRefPtr));
    }
    hkRefPtr* destroyBase = m_data + newSize;
    for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
        destroyBase[i].~hkRefPtr();
    }
    const hkRefPtr* srcAssign = a.m_data;
    hkRefPtr* dstAssign = m_data;
    for (int32_t i = 0; i < minSize; ++i) {
        dstAssign[i] = srcAssign[i];
    }
    const hkRefPtr* src = a.m_data + minSize;
    hkRefPtr* dst = m_data + minSize;
    int32_t extra = newSize - minSize;
    for (int32_t i = 0; i < extra; ++i) {
        new (dst + i) hkRefPtr(src[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbCustomIdSelector_copyFromArray

// @f4 0x141f50750  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkRefPtr_hkbModifier_copyFromArray {

struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp) {
        const hkReferencedObject* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp) {
        const hkReferencedObject* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        const hkReferencedObject* old = m_pntr;
        if (old && old->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = old->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&old->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                old->deleteThis();
            }
        }
        m_pntr = rp.m_pntr;
    }
};

struct hkMemoryAllocator {
    void* vtbl;
};

extern "C" void hkArrayUtil_reserve(hkResult* outRes, hkMemoryAllocator& alloc, void* arr, int32_t numElem, int32_t sizeElem);

struct hkArrayBase {
    hkRefPtr* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& other);
};

// src: PC_PDB_2019 0x141f50750
hkArrayBase& hkArrayBase::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a) {
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t doubled = cap + cap;
        int32_t req = (newSize < doubled) ? doubled : newSize;
        hkResult res;
        hkArrayUtil_reserve(&res, alloc, this, req, (int32_t)sizeof(hkRefPtr));
    }
    hkRefPtr* destroyBase = m_data + newSize;
    for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
        destroyBase[i].~hkRefPtr();
    }
    const hkRefPtr* srcAssign = a.m_data;
    hkRefPtr* dstAssign = m_data;
    for (int32_t i = 0; i < minSize; ++i) {
        dstAssign[i] = srcAssign[i];
    }
    const hkRefPtr* src = a.m_data + minSize;
    hkRefPtr* dst = m_data + minSize;
    int32_t extra = newSize - minSize;
    for (int32_t i = 0; i < extra; ++i) {
        new (dst + i) hkRefPtr(src[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbModifier_copyFromArray

// @f4 0x141f50950  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkBool_copyFromArray {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
class hkBool { public: char m_bool; };
namespace hkTrait { template <bool B> struct TraitBool {}; }
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    static void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
protected:
    hkArrayBase<T>& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f50950
template <>
hkArrayBase<hkBool>& hkArrayBase<hkBool>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkBool>& a, hkTrait::TraitBool<true>) {
    if (getCapacity() < a.getSize()) {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * sizeof(hkBool));
        int n = a.getSize() * sizeof(hkBool);
        m_data = static_cast<hkBool*>(alloc.bufAlloc(n));
        m_capacityAndFlags = n / sizeof(hkBool);
    }
    m_size = a.getSize();
    copy(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArrayBase_hkBool_copyFromArray

// @f4 0x141f509f0  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_bool_copyFromArray {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x141f509f0
template <>
hkArrayBase<bool>& hkArrayBase<bool>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<bool>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<bool>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<bool>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArrayBase_bool_copyFromArray
