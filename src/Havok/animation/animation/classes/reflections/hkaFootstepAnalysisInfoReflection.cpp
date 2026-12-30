// Functions of Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkRefObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkClass.h"
#include "types/hkaFootstepAnalysisInfo.h"

// @f4 0x141e12b70  Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection.cpp:81
namespace ns_finishLoadedObjecthkaFootstepAnalysisInfo {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkaFootstepAnalysisInfo_ctor(void* apThis);

void finishLoadedObjecthkaFootstepAnalysisInfo(void* p)
{
	if (p)
		hkaFootstepAnalysisInfo_ctor(p);
}
}   // namespace ns_finishLoadedObjecthkaFootstepAnalysisInfo

// @f4 0x141e12b90  Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection.cpp:87
namespace ns_cleanupLoadedObjecthkaFootstepAnalysisInfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkaFootstepAnalysisInfo;

struct hkaFootstepAnalysisInfo
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaFootstepAnalysisInfo(hkaFootstepAnalysisInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaFootstepAnalysisInfo

// @f4 0x141e12ba0  Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection.cpp:91
namespace ns_getVtablehkaFootstepAnalysisInfo {
// src: PC_PDB_2019 0x141e12ba0


class hkaFootstepAnalysisInfo
{
public:
    hkaFootstepAnalysisInfo(hkFinishLoadedObjectFlag flag);

private:
    uint8_t m_body[0xc8];
};

const void* getVtablehkaFootstepAnalysisInfo()
{
    hkaFootstepAnalysisInfo u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkaFootstepAnalysisInfo

// @f4 0x141e12bd0  Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection.cpp:149
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkaFootstepAnalysisInfoContainer_vftable;

void finishLoadedObjecthkaFootstepAnalysisInfoContainer(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkaFootstepAnalysisInfoContainer_vftable;
    }
}

// @f4 0x141e12bf0  Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection.cpp:155
namespace ns_cleanupLoadedObjecthkaFootstepAnalysisInfoContainer {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkaFootstepAnalysisInfoContainer;

struct hkaFootstepAnalysisInfoContainer
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaFootstepAnalysisInfoContainer(hkaFootstepAnalysisInfoContainer* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaFootstepAnalysisInfoContainer

// @f4 0x141e12c00  Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection.cpp:159
namespace ns_getVtablehkaFootstepAnalysisInfoContainer {
extern unsigned char hkaFootstepAnalysisInfoContainer_vftable[];

void* getVtablehkaFootstepAnalysisInfoContainer()
{
    return hkaFootstepAnalysisInfoContainer_vftable;
}
}   // namespace ns_getVtablehkaFootstepAnalysisInfoContainer

// @f4 0x141e12c10  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkaFootstepAnalysisInfo {
// hkArrayUtil_destruct_hkRefPtr_hkaFootstepAnalysisInfo: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkaFootstepAnalysisInfo(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkaFootstepAnalysisInfo<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkaFootstepAnalysisInfo

// @f4 0x141e12cc0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkaFootstepAnalysisInfo_hkContainerHeapAllocator_dtor {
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


// src: PC_PDB_2019 0x141e12cc0
template <>
hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkaFootstepAnalysisInfo_hkContainerHeapAllocator_dtor

// @f4 0x141e12da0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkaFootstepAnalysisInfo_dtor {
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
}   // namespace ns_hkRefPtr_hkaFootstepAnalysisInfo_dtor

// @f4 0x141e12e30  Havok/animation/animation/motionanalysis/hkaFootstepAnalysisInfo.h:76
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaFootstepAnalysisInfoContainer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e12e80
namespace ns_hkRefPtr_hkaFootstepAnalysisInfo_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141e12e80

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
}   // namespace ns_hkRefPtr_hkaFootstepAnalysisInfo_scalar_deleting_dtor

// @f4 0x141e12ef0
namespace ns_hkaFootstepAnalysisInfoContainer_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkaFootstepAnalysisInfoContainer_dtor(hkReferencedObject* self);

void* hkaFootstepAnalysisInfoContainer_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkaFootstepAnalysisInfoContainer_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkaFootstepAnalysisInfoContainer_scalar_deleting_dtor

// @f4 0x141e12f50  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkaFootstepAnalysisInfo_clearAndDeallocate {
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

// src: PC_PDB_2019 0x141e12f50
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
}   // namespace ns_hkArrayBase_hkRefPtr_hkaFootstepAnalysisInfo_clearAndDeallocate

// @f4 0x141e13020  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkaFootstepAnalysisInfo_clear {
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

// src: PC_PDB_2019 0x141e13020
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkaFootstepAnalysisInfo_clear

// @f4 0x141e130d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkaFootstepAnalysisInfo {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};



template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void clearAndDeallocate();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x141e130d0
template <>
void hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(m_data, m_size);
    m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_clearAndDeallocate_hkaFootstepAnalysisInfo

// @f4 0x142b13f80  Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection.cpp:71
namespace ns_init_hkaFootstepAnalysisInfoClass {
extern unsigned char hkaFootstepAnalysisInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaFootstepAnalysisInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaFootstepAnalysisInfoClass()
{
    hkClass_ctor(hkaFootstepAnalysisInfoClass, "hkaFootstepAnalysisInfo", hkReferencedObjectClass_2, 208, 0, 0, 0, 0, hkaFootstepAnalysisInfoClass_Members, 14, 0, 0, 0, 1);
}
}   // namespace ns_init_hkaFootstepAnalysisInfoClass

// @f4 0x142b13ff0  Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection.cpp:139
extern unsigned char hkaFootstepAnalysisInfoContainerClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaFootstepAnalysisInfoContainerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaFootstepAnalysisInfoContainerClass()
{
    hkClass_ctor(hkaFootstepAnalysisInfoContainerClass, "hkaFootstepAnalysisInfoContainer", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkaFootstepAnalysisInfoContainerClass_Members, 1, 0, 0, 0, 1);
}

// @f4 0x142b14060  Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection.cpp:181
namespace ns_init_hkaFootstepAnalysisInfoContainerTypeInfo {
extern const char* hkaFootstepAnalysisInfoContainerTypeInfo;
extern const char* hkaFootstepAnalysisInfoContainerTypeInfo_m_scopedName;
extern void* hkaFootstepAnalysisInfoContainerTypeInfo_m_finishLoadedObjectFunction;
extern void* hkaFootstepAnalysisInfoContainerTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkaFootstepAnalysisInfoContainerTypeInfo_m_vtable;
extern unsigned __int64 hkaFootstepAnalysisInfoContainerTypeInfo_m_size;
void* getVtablehkaFootstepAnalysisInfoContainer();
void finishLoadedObjecthkaFootstepAnalysisInfoContainer(void* apObject);
void cleanupLoadedObjecthkaFootstepAnalysisInfoContainer(void* apObject);

void init_hkaFootstepAnalysisInfoContainerTypeInfo()
{
	void* pType = getVtablehkaFootstepAnalysisInfoContainer();
	hkaFootstepAnalysisInfoContainerTypeInfo = "hkaFootstepAnalysisInfoContainer";
	hkaFootstepAnalysisInfoContainerTypeInfo_m_scopedName = "!hkaFootstepAnalysisInfoContainer";
	hkaFootstepAnalysisInfoContainerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaFootstepAnalysisInfoContainer;
	hkaFootstepAnalysisInfoContainerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaFootstepAnalysisInfoContainer;
	hkaFootstepAnalysisInfoContainerTypeInfo_m_vtable = pType;
	hkaFootstepAnalysisInfoContainerTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkaFootstepAnalysisInfoContainerTypeInfo

// @f4 0x142b140c0  Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection.cpp:113
extern const void* hkaFootstepAnalysisInfoTypeInfo;
extern const void* hkaFootstepAnalysisInfoTypeInfo_m_scopedName;
extern void (*hkaFootstepAnalysisInfoTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkaFootstepAnalysisInfoTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkaFootstepAnalysisInfoTypeInfo_m_vtable;
extern unsigned __int64 hkaFootstepAnalysisInfoTypeInfo_m_size;
extern char str_hkaFootstepAnalysisInfo[];
extern char str_hkaFootstepAnalysisInfo_2[];
void* getVtablehkaFootstepAnalysisInfo();
void finishLoadedObjecthkaFootstepAnalysisInfo();
void cleanupLoadedObjecthkaFootstepAnalysisInfo();

void init_hkaFootstepAnalysisInfoTypeInfo()
{
	void* pResult = getVtablehkaFootstepAnalysisInfo();
	hkaFootstepAnalysisInfoTypeInfo = str_hkaFootstepAnalysisInfo;
	hkaFootstepAnalysisInfoTypeInfo_m_scopedName = str_hkaFootstepAnalysisInfo_2;
	hkaFootstepAnalysisInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaFootstepAnalysisInfo;
	hkaFootstepAnalysisInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaFootstepAnalysisInfo;
	hkaFootstepAnalysisInfoTypeInfo_m_vtable = pResult;
	hkaFootstepAnalysisInfoTypeInfo_m_size = 0xd0;
}
