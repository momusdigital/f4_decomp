// Functions of Havok/behavior/behavior/character/hkbCharacterSetup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkRefObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hkbCharacterSetup.h"
#include "types/hkCriticalSection.h"
#include "types/hkbSymbolIdMap.h"
#include "types/hkClass.h"

// @f4 0x141879250  Havok/behavior/behavior/character/hkbCharacterSetup.cpp:27
namespace ns_hkbCharacterSetup_setData {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbCharacterData : public hkReferencedObject
{
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    void setData(hkbCharacterData* data);

    uint64_t m_retargetingSkeletonMappers_m_data;
    uint64_t unk018;
    uint64_t m_animationSkeleton_m_pntr;
    uint64_t m_ragdollToAnimationSkeletonMapper_m_pntr;
    uint64_t m_animationToRagdollSkeletonMapper_m_pntr;
    uint64_t m_animationBindingSet_m_pntr;
    hkRefPtr<hkbCharacterData> m_data;
};

// src: PC_PDB_2019 0x141879250
void hkbCharacterSetup::setData(hkbCharacterData* data)
{
    m_data = data;
}
}   // namespace ns_hkbCharacterSetup_setData

// @f4 0x141879300  Havok/behavior/behavior/character/hkbCharacterSetup.cpp:32
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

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
            newVal = ((oldVal - 1) & 0xffff) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbCharacterSetup_setUnscaledSkeleton(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m48 != 0)
    {
        auto t1 = apArg1->m48;
        HkRemoveReference(t1);
    }
    apArg1->m48 = apArg2;
}

// @f4 0x1418794b0  Havok/behavior/behavior/character/hkbCharacterSetup.cpp:78
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkaMirroredSkeleton : public hkReferencedObject
{
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    void setMirroredSkeleton(hkaMirroredSkeleton* mirroredSkeleton);

    uint64_t m_retargetingSkeletonMappers_m_data;
    uint64_t unk018;
    uint64_t m_animationSkeleton_m_pntr;
    uint64_t m_ragdollToAnimationSkeletonMapper_m_pntr;
    uint64_t m_animationToRagdollSkeletonMapper_m_pntr;
    uint64_t m_animationBindingSet_m_pntr;
    uint64_t m_data_m_pntr;
    uint64_t m_unscaledAnimationSkeleton_m_pntr;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
};

// src: PC_PDB_2019 0x1418794b0
void hkbCharacterSetup::setMirroredSkeleton(hkaMirroredSkeleton* mirroredSkeleton)
{
    m_mirroredSkeleton = mirroredSkeleton;
}

// @f4 0x141879540  Havok/behavior/behavior/character/hkbCharacterSetup.cpp:83
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int64_t hkbCharacterSetup_getRetargetingSkeletonMapper(int64_t self,uint64_t sourceSkeletonName)
{
  int64_t retargetingSkeletonMappers_m_data;
  int strCmp;
  int index;
  int64_t index2;

  index = 0;
  if (0 < ((fields::hkbCharacterSetup *)self)->m_retargetingSkeletonMappers_m_size) {
    index2 = 0;
    do {
      retargetingSkeletonMappers_m_data = *(int64_t *)(index2 + *(int64_t *)&((fields::hkbCharacterSetup *)self)->m_retargetingSkeletonMappers_m_data);
      strCmp = (int)hkString_strCmp((uint64_t)(*(uint64_t *)(*(int64_t *)(retargetingSkeletonMappers_m_data + 0x10) + 0x10) & 0xfffffffffffffffe), (uint64_t)(sourceSkeletonName));
      if (strCmp == 0) {
        return retargetingSkeletonMappers_m_data;
      }
      index = index + 1;
      index2 = index2 + 8;
    } while (index < ((fields::hkbCharacterSetup *)self)->m_retargetingSkeletonMappers_m_size);
  }
  return 0;
}

// @f4 0x1418795d0  Havok/behavior/behavior/character/hkbCharacterSetup.cpp:97
namespace ns_hkbCharacterSetup_getCharacterPropertyIdMap {
class hkbSymbolIdMap;
struct hkbCharacterSetup
{
    char pad[88];
    hkbSymbolIdMap* m_characterPropertyIdMap;
    const hkbSymbolIdMap* hkbCharacterSetup_getCharacterPropertyIdMap();
};

const hkbSymbolIdMap* hkbCharacterSetup::hkbCharacterSetup_getCharacterPropertyIdMap()
{
    return m_characterPropertyIdMap;
}
}   // namespace ns_hkbCharacterSetup_getCharacterPropertyIdMap

// @f4 0x1418795e0  Havok/behavior/behavior/character/hkbCharacterSetup.cpp:102
namespace ns_hkbCharacterSetup_setCharacterPropertyIdMap {
class hkbCharacterSetup {
public:
    void setCharacterPropertyIdMap(hkbSymbolIdMap* characterPropertyIdMap);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_retargetingSkeletonMappers_m_data;
    uint64_t unk18;
    uint64_t m_animationSkeleton_m_pntr;
    uint64_t m_ragdollToAnimationSkeletonMapper_m_pntr;
    uint64_t m_animationToRagdollSkeletonMapper_m_pntr;
    uint64_t m_animationBindingSet_m_pntr;
    uint64_t m_data_m_pntr;
    uint64_t m_unscaledAnimationSkeleton_m_pntr;
    uint64_t m_mirroredSkeleton_m_pntr;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 58
};

// src: PC_PDB_2019 0x1418795e0
void hkbCharacterSetup::setCharacterPropertyIdMap(hkbSymbolIdMap* characterPropertyIdMap) {
    m_characterPropertyIdMap = characterPropertyIdMap;
}
}   // namespace ns_hkbCharacterSetup_setCharacterPropertyIdMap

// @f4 0x141879670  Havok/behavior/behavior/character/hkbCharacterSetup.cpp:116
namespace ns_hkbCharacterSetup_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141879670 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

struct hkRefPtr_hkaSkeleton_const
{
    hkRefPtr_hkaSkeleton_const() : unk00(0) {}

    uint64_t unk00;   // 00
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkbCharacterSetup(hkFinishLoadedObjectFlag);

    uint8_t m_retargetingSkeletonMappers[0x10];   // 10 hkArray<hkRefPtr<hkaSkeletonMapper const >,hkContainerHeapAllocator>
    uint8_t m_animationSkeleton[0x8];   // 20 hkRefPtr<hkaSkeleton const >
    uint8_t m_ragdollToAnimationSkeletonMapper[0x8];   // 28 hkRefPtr<hkaSkeletonMapper const >
    uint8_t m_animationToRagdollSkeletonMapper[0x8];   // 30 hkRefPtr<hkaSkeletonMapper const >
    uint8_t m_animationBindingSet[0x8];   // 38 hkRefPtr<hkbAnimationBindingSet>
    uint8_t m_data[0x8];   // 40 hkRefPtr<hkbCharacterData>
    hkRefPtr_hkaSkeleton_const m_unscaledAnimationSkeleton;   // 48 hkRefPtr<hkaSkeleton const >
    uint8_t m_mirroredSkeleton[0x8];   // 50 hkRefPtr<hkaMirroredSkeleton>
    uint8_t m_characterPropertyIdMap[0x8];   // 58 hkRefPtr<hkbSymbolIdMap>
    hkCriticalSection* m_criticalSection;   // 60
};

hkbCharacterSetup::hkbCharacterSetup(hkFinishLoadedObjectFlag flag)
    : m_unscaledAnimationSkeleton()
{
}
}   // namespace ns_hkbCharacterSetup_ctor_hkFinishLoadedObjectFlag

// @f4 0x141879690  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkaSkeletonMapper {
// hkArrayUtil_destruct_hkRefPtr_hkaSkeletonMapper: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkaSkeletonMapper(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkaSkeletonMapper<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkaSkeletonMapper

// @f4 0x141879800  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkaSkeletonMapper_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*bufFree)(hkMemoryAllocator* self, void* p, int numBytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void bufFree(void* p, int numBytes) { vtbl->bufFree(this, p, numBytes); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkxMaterial : public hkReferencedObject
{
};

struct hkRefPtr_hkxMaterial
{
    ~hkRefPtr_hkxMaterial()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    hkxMaterial* m_pntr;
};

struct hkArray_hkRefPtr_hkxMaterial
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_hkRefPtr_hkaSkeletonMapper_hkContainerHeapAllocator_dtor();

    hkRefPtr_hkxMaterial* m_data;   // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0C
};

void hkArray_hkRefPtr_hkxMaterial::hkArray_hkRefPtr_hkaSkeletonMapper_hkContainerHeapAllocator_dtor()
{
    hkRefPtr_hkxMaterial* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkRefPtr_hkxMaterial();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator_s_alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr_hkxMaterial));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hkRefPtr_hkaSkeletonMapper_hkContainerHeapAllocator_dtor

// @f4 0x1418798e0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkaSkeletonMapper_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkaSkeletonMapper_dtor

// @f4 0x141879940  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkaMirroredSkeleton_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkaMirroredSkeleton_dtor

// @f4 0x1418799a0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbCharacterData_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbCharacterData_dtor

// @f4 0x141879a00  Havok/animation/animation/animation/mirrored/hkaMirroredSkeleton.h:25
namespace ns_hkaMirroredSkeleton_operator_new {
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

void hkaMirroredSkeleton_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkaMirroredSkeleton_operator_new

// @f4 0x141879a40  Havok/behavior/behavior/character/hkbCharacterSetup.h:33
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterSetup_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141879a90  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkaMirroredSkeleton_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141879a90
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkaMirroredSkeleton_operator_assign

// @f4 0x141879b20  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbCharacterData_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141879b20
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbCharacterData_operator_assign

// @f4 0x141879c00
namespace ns_hkRefPtr_hkaSkeletonMapper_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141879c00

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
}   // namespace ns_hkRefPtr_hkaSkeletonMapper_scalar_deleting_dtor

// @f4 0x141879c70
namespace ns_hkbCharacterSetup_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacterSetup_dtor(void* self);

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
    hkbCharacterSetup_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterSetup_scalar_deleting_dtor

// @f4 0x141879cd0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkaSkeletonMapper_clearAndDeallocate {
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

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141879cd0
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
}   // namespace ns_hkArrayBase_hkRefPtr_hkaSkeletonMapper_clearAndDeallocate

// @f4 0x141879da0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkaSkeletonMapper_clear {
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

// src: PC_PDB_2019 0x141879da0
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkaSkeletonMapper_clear

// @f4 0x141879e50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkaSkeletonMapper {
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

class hkaSkeletonMapper : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141879e50
template <>
void hkArray<hkRefPtr<const hkaSkeletonMapper>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<const hkaSkeletonMapper>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkaSkeletonMapper

// @f4 0x141879f50  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkaMirroredSkeleton_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141879f50
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkaMirroredSkeleton_setAndDontIncrementRefCount
