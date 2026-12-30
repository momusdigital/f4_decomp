// Functions of Havok/behavior/behavior/character/hkbCharacterData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x14198d7f0  Havok/behavior/behavior/character/hkbCharacterData.cpp:34
namespace ns_hkbCharacterData_setStringData {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbCharacterStringData : public hkReferencedObject
{
};

class hkbCharacterData : public hkReferencedObject
{
public:
    void setStringData(hkbCharacterStringData* stringData);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t m_characterControllerSetup_m_rigidBodySetup_m_shapeSetup_m_fileName_m_stringAndFlag;
    uint64_t unk028;
    uint64_t m_characterControllerSetup_m_controllerCinfo_m_pntr;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t m_characterPropertyInfos_m_data;
    uint64_t unk078;
    uint64_t m_numBonesPerLod_m_data;
    uint64_t unk088;
    uint64_t m_characterPropertyValues_m_pntr;
    uint64_t m_footIkDriverInfo_m_pntr;
    uint64_t m_handIkDriverInfo_m_pntr;
    uint64_t m_aiControlDriverInfo_m_pntr;
    hkRefPtr<hkbCharacterStringData> m_stringData;
};

// src: PC_PDB_2019 0x14198d7f0
void hkbCharacterData::setStringData(hkbCharacterStringData* stringData)
{
    m_stringData = stringData;
}
}   // namespace ns_hkbCharacterData_setStringData

// @f4 0x14198d880  Havok/behavior/behavior/character/hkbCharacterData.cpp:39
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbMirroredSkeletonInfo : public hkReferencedObject
{
};

class hkbCharacterData : public hkReferencedObject
{
public:
    void setMirroredSkeletonInfo(hkbMirroredSkeletonInfo* mirroredSkeletonInfo);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t m_characterControllerSetup_m_rigidBodySetup_m_shapeSetup_m_fileName_m_stringAndFlag;
    uint64_t unk028;
    uint64_t m_characterControllerSetup_m_controllerCinfo_m_pntr;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t m_characterPropertyInfos_m_data;
    uint64_t unk078;
    uint64_t m_numBonesPerLod_m_data;
    uint64_t unk088;
    uint64_t m_characterPropertyValues_m_pntr;
    uint64_t m_footIkDriverInfo_m_pntr;
    uint64_t m_handIkDriverInfo_m_pntr;
    uint64_t m_aiControlDriverInfo_m_pntr;
    uint64_t m_stringData_m_pntr;
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
};

// src: PC_PDB_2019 0x14198d880
void hkbCharacterData::setMirroredSkeletonInfo(hkbMirroredSkeletonInfo* mirroredSkeletonInfo)
{
    m_mirroredSkeletonInfo = mirroredSkeletonInfo;
}

// @f4 0x14198db90  Havok/behavior/behavior/character/hkbCharacterData.cpp:44
struct Inner
{
    uint8_t unk00[0x28];
    int value;
};

struct Outer
{
    uint8_t unk00[0xb0];
    Inner* inner;
    uint8_t unk_b8[0x10];
    int limit;
};

int hkbCharacterData_getNumBoneAttachments(Outer* outer)
{
    Inner* inner = outer->inner;
    if (inner != 0)
    {
        int result = outer->limit;
        if (inner->value < result)
            result = inner->value;
        return result;
    }
    return 0;
}

// @f4 0x14198dbc0  Havok/behavior/behavior/character/hkbCharacterData.cpp:68
namespace ns_hkbCharacterData_ctor_hkFinishLoadedObjectFlag {
struct hkStringPtr { const char* m_stringAndFlag; };
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(hkStringPtr* self, hkFinishLoadedObjectFlag flag);

// src: PC_PDB_2019 0x14198dbc0 hkbCharacterData::hkbCharacterData
class hkbCharacterData {
public:
  virtual ~hkbCharacterData();
  char pad0[0x18];
  hkStringPtr m_name;               // 0x20
  char pad1[0xe4 - 0x28];
  uint16_t m_memSizeAndFlags;       // 0xe4
  hkbCharacterData(hkFinishLoadedObjectFlag flag);
};
hkbCharacterData::hkbCharacterData(hkFinishLoadedObjectFlag flag)
{
  hkStringPtr_ctor_hkFinishLoadedObjectFlag(&m_name, flag);
  if (flag.m_finishing) m_memSizeAndFlags = 2;
}
}   // namespace ns_hkbCharacterData_ctor_hkFinishLoadedObjectFlag

// @f4 0x14198de10  Havok/behavior/utilities/physics/hkbphysicsbasetypes.h:248
namespace ns_hkbCharacterControllerSetup_ctor_hkFinishLoadedObjectFlag {
struct hkbCharacterControllerSetup;

struct hkbCharacterControllerSetup
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbCharacterControllerSetup_ctor_hkFinishLoadedObjectFlag(hkbCharacterControllerSetup* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_hkbCharacterControllerSetup_ctor_hkFinishLoadedObjectFlag

// @f4 0x14198de30  Havok/behavior/utilities/physics/hkbphysicsbasetypes.h:247
extern void hkStringPtr_ctor(uint64_t);

uint32_t * hkbCharacterControllerSetup_ctor_hkbCharacterData(uint32_t *self)
{
  *self = 1;
  *(uint8_t *)(self + 1) = 0xff;
  self[2] = 0x3fd9999a;
  self[3] = 0x3ecccccd;
  hkStringPtr_ctor((uint64_t)(self + 4));
  *(uint8_t *)(self + 6) = 0;
  *(uint64_t *)(self + 8) = 0;
  return self;
}

// @f4 0x14198de70  Havok/behavior/utilities/physics/hkbphysicsbasetypes.h:230
namespace ns_hkbRigidBodySetup_ctor_hkFinishLoadedObjectFlag {
struct hkbRigidBodySetup;

struct hkbRigidBodySetup
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbRigidBodySetup_ctor_hkFinishLoadedObjectFlag(hkbRigidBodySetup* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_hkbRigidBodySetup_ctor_hkFinishLoadedObjectFlag

// @f4 0x14198de90  Havok/behavior/utilities/physics/hkbphysicsbasetypes.h:229
extern void hkStringPtr_ctor(uint64_t);

uint32_t * hkbRigidBodySetup_ctor_hkbCharacterData(uint32_t *self)
{
  *self = 1;
  *(uint8_t *)(self + 1) = 0xff;
  self[2] = 0x3fd9999a;
  self[3] = 0x3ecccccd;
  hkStringPtr_ctor((uint64_t)(self + 4));
  *(uint8_t *)(self + 6) = 0;
  return self;
}

// @f4 0x14198dee0  Havok/behavior/utilities/physics/hkbphysicsbasetypes.h:195
namespace ns_hkbShapeSetup_ctor_hkFinishLoadedObjectFlag {
struct hkbShapeSetup;

struct hkbShapeSetup
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbShapeSetup_ctor_hkFinishLoadedObjectFlag(hkbShapeSetup* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkbShapeSetup_ctor_hkFinishLoadedObjectFlag

// @f4 0x14198df00  Havok/behavior/utilities/physics/hkbphysicsbasetypes.h:194
namespace ns_hkbShapeSetup_ctor_hkbCharacterData {
struct hkbShapeSetup;

struct hkbShapeSetup
{
    int m_capsuleHeight; // +0x0
    int m_capsuleRadius; // +0x4
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m_type; // +0x10
};

void hkStringPtr_ctor(void*);

void* hkbShapeSetup_ctor_hkbCharacterData(hkbShapeSetup* apArg1)
{
    apArg1->m_capsuleHeight = 0x3fd9999a;
    apArg1->m_capsuleRadius = 0x3ecccccd;
    hkStringPtr_ctor(&apArg1->m8);
    apArg1->m_type = 0;
    return apArg1;
}
}   // namespace ns_hkbShapeSetup_ctor_hkbCharacterData

// @f4 0x14198df40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14198df40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_dtor

// @f4 0x14198dfa0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbVariableInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x14198dfa0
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
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14198dfa0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbVariableInfo_hkContainerHeapAllocator_dtor

// @f4 0x14198e020  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbCharacterStringData_dtor {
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
}   // namespace ns_hkRefPtr_hkbCharacterStringData_dtor

// @f4 0x14198e080  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbHandIkDriverInfo_dtor {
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
}   // namespace ns_hkRefPtr_hkbHandIkDriverInfo_dtor

// @f4 0x14198e0e0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbMirroredSkeletonInfo_dtor {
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
}   // namespace ns_hkRefPtr_hkbMirroredSkeletonInfo_dtor

// @f4 0x14198e140  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbVariableValueSet_dtor {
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
}   // namespace ns_hkRefPtr_hkbVariableValueSet_dtor

// @f4 0x14198e220  Havok/behavior/behavior/character/hkbCharacterData.h:41
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14198e290  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbCharacterStringData_operator_assign {
// src: PC_PDB_2019 0x14198e290

class hkbCharacterStringData {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void getClassType();
    virtual void DeleteThis();

    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

class CharacterStringDataPtr {
public:
    hkbCharacterStringData* m_pntr;
};

void hkRefPtr_hkbCharacterStringData_operator_assign(CharacterStringDataPtr* self, hkbCharacterStringData* e) {
    if (e && e->m_memSizeAndFlags != 0) {
        unsigned int* refCount = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(e) + 8);
        unsigned int oldValue;
        unsigned int newValue;
        do {
            oldValue = *refCount;
            newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(refCount),
                     static_cast<long>(newValue), static_cast<long>(oldValue)) !=
                 static_cast<long>(oldValue));
    }
    hkbCharacterStringData* old = self->m_pntr;
    if (old && old->m_memSizeAndFlags != 0) {
        unsigned int* refCount = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(old) + 8);
        unsigned int oldValue;
        unsigned int newValue;
        do {
            oldValue = *refCount;
            newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(refCount),
                     static_cast<long>(newValue), static_cast<long>(oldValue)) !=
                 static_cast<long>(oldValue));
        if (static_cast<unsigned short>(newValue) == 0)
            old->DeleteThis();
    }
    self->m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbCharacterStringData_operator_assign

// @f4 0x14198e320  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbMirroredSkeletonInfo_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14198e320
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
}   // namespace ns_hkRefPtr_hkbMirroredSkeletonInfo_operator_assign

// @f4 0x14198e3f0
namespace ns_hkbCharacterData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacterData_dtor(void* self);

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
    hkbCharacterData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterData_scalar_deleting_dtor

// @f4 0x14198e450  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMatrix4f_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14198e450)


struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkMatrix4f_clearAndDeallocate

// @f4 0x14198e4b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbVariableInfo_clearAndDeallocate {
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
        T* p = bufAlloc(numBytes);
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

class hkbVariableInfo
{
public:
    short m_role_m_role_m_storage;
    short m_role_m_flags_m_storage;
    short unk04;
};

// src: PC_PDB_2019 0x14198e4b0
template <>
void hkArrayBase<hkbVariableInfo>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkbVariableInfo>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbVariableInfo_clearAndDeallocate

// @f4 0x14198e520  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x14198e520)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x14198e580  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbVariableInfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x14198e580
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
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14198e580
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbVariableInfo_hkContainerHeapAllocator_clearAndDeallocate
