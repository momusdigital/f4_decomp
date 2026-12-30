// Functions of Havok/common/serialize/copier/hkObjectCopier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "havok_base.h"
#include "fields/hkObjectCopier.h"

// @f4 0x1419c8da0  Havok/common/serialize/copier/hkObjectCopier.cpp:43
extern uint8_t hkObjectCopier_vftable[];

uint64_t * hkObjectCopier_ctor(uint64_t *self,uint32_t *layoutIn,uint32_t *layoutOut,uint32_t flags)
{
  uint32_t value1;

  *(uint32_t *)(self + 1) = 0xffff0001;
  *self = reinterpret_cast<uint64_t>(hkObjectCopier_vftable);
  *(uint32_t *)(self + 2) = *layoutIn;
  value1 = *layoutOut;
  *(uint32_t *)(self + 3) = flags;
  *(uint32_t *)((int64_t)self + 0x14) = value1;
  *(bool *)&((fields::hkObjectCopier *)self)->m_byteSwap_m_bool =
       *(char *)&((fields::hkObjectCopier *)self)->m_layoutIn_m_rules_m_littleEndian != *(char *)&((fields::hkObjectCopier *)self)->m_layoutOut_m_rules_m_littleEndian;
  return self;
}

// @f4 0x1419c8de0  Havok/common/serialize/copier/hkObjectCopier.cpp:49
namespace ns_hkObjectCopier_dtor {
struct hkObjectCopier;

struct hkObjectCopier
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkObjectCopier_dtor(hkObjectCopier* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkObjectCopier_dtor

// @f4 0x1419c91d0  Havok/common/serialize/copier/hkObjectCopier.cpp:290
uint64_t hkObjectCopier_areMembersCompatible(uint64_t self,int64_t src,int64_t dst)
{
  if ((*(char *)(src + 0x18) == *(char *)(dst + 0x18)) &&
     ((*(char *)(src + 0x19) == *(char *)(dst + 0x19) ||
      (*(char *)(src + 0x18) == '\x18')))) {
    return 1;
  }
  return 0;
}

// @f4 0x1419cb090  Havok/common/serialize/copier/hkObjectCopier.cpp:86

// src: PC_PDB_2019 0x1419cb090
int objectCopier_calcCArraySize(const hkClassMember* member)
{
    if (member->getCstyleArraySize())
        return member->getCstyleArraySize();
    return 1;
}

// @f4 0x1419cb0c0  Havok/common/serialize/copier/hkObjectCopier.cpp:91
namespace ns_writeZeros {
class hkOArchive {
public:
    int writeRaw(const void* buf, int nbytes);
};

int writeZeros(hkOArchive& oa, int numZeros, hkArray<hkUint8>& zeroArray) {
    zeroArray.setSize(numZeros, 0);
    return oa.writeRaw(zeroArray.begin(), numZeros);
}
}   // namespace ns_writeZeros

// @f4 0x1419cb160  Havok/common/serialize/copier/hkObjectCopier.cpp:188
namespace ns_writeUlongArray {
class hkOArchive {
public:
    void writeArrayGeneric(const void* data, int elemSize, int count);
};

void writeUlongArray(hkOArchive& oa, int elemsize, int nelem, const hkUint64* startAddress) {
    if (elemsize == 8) {
        oa.writeArrayGeneric(startAddress, elemsize, nelem);
        return;
    }
    hkUint32* buf = hkAllocateStack<hkUint32>(nelem);
    for (int i = 0; i < nelem; ++i) {
        buf[i] = (hkUint32)startAddress[i];
    }
    oa.writeArrayGeneric(buf, elemsize, nelem);
    hkDeallocateStack<hkUint32>(buf, nelem);
}
}   // namespace ns_writeUlongArray

// @f4 0x1419cb460  Havok/common/serialize/copier/hkObjectCopier.cpp:674
namespace ns_saveCstring {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkResult
{
    hkResult() {}
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    int m_enum;
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

namespace hkString
{
    int strLen(const char* s);
}

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    static void copy(T* dest, const T* src, int count) { while (count--) *dest++ = *src++; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        copy(m_data + m_size, &t, 1);
        ++m_size;
    }
};


class hkOArchive
{
public:
    hkStreamWriter* getStreamWriter();
    int writeRaw(const void* buf, int nbytes);
};

struct hkObjectCopierFixup
{
    int m_fromOffset;
    int m_toOffset;
};

void objectCopierPadUp(hkStreamWriter* writer, int alignment);   // objectCopierPadUp

// src: PC_PDB_2019 0x1419cb460
hkResult saveCstring(const char* dataIn, int klassMemOffset, int extrasStart, hkOArchive& dataOut, hkArray<hkObjectCopierFixup>& fixups)
{
    objectCopierPadUp(dataOut.getStreamWriter(), 2);
    hkStreamWriter* writer = dataOut.getStreamWriter();
    hkObjectCopierFixup fixup;
    fixup.m_fromOffset = klassMemOffset;
    fixup.m_toOffset = extrasStart + writer->tell();
    fixups.pushBack(fixup);
    dataOut.writeRaw(dataIn, hkString::strLen(dataIn) + 1);
    hkResult result;
    result.m_enum = hkResult::HK_SUCCESS;
    return result;
}
}   // namespace ns_saveCstring

// @f4 0x1419cb600  Havok/common/serialize/copier/hkObjectCopier.cpp:35
int min2_int(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}

// @f4 0x1419cb610  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_RelArrayFixup_hkContainerTempAllocator_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_ctor

// @f4 0x1419cb630  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_RelArrayFixup_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_RelArrayFixup_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArrayBase_RelArrayFixup_ctor

// @f4 0x1419cb650  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_char_ctor_hkObjectCopier {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
template <typename T>
T* hkAllocateStack(int n, const char* what = 0) {
    (void)what;
    hkLifoAllocator& a = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(a.fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
template <class T>
class hkLocalArray : public hkArrayBase<T> {
public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};

// src: PC_PDB_2019 0x1419cb650
template hkLocalArray<char>::hkLocalArray(int capacity);
}   // namespace ns_hkLocalArray_char_ctor_hkObjectCopier

// @f4 0x1419cb700  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
namespace {
struct RelArrayFixup { uint64_t a, b, c, d, e; };
}

// hkArray<(anonymous namespace)::RelArrayFixup, hkContainerTempAllocator>::~hkArray
void hkArray_RelArrayFixup_hkContainerTempAllocator_dtor(hkArray<RelArrayFixup, hkContainerTempAllocator>* apArray) {
    apArray->~hkArray();
}
}   // namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_dtor

// @f4 0x1419cb820  Havok/common/serialize/copier/hkObjectCopier.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkObjectCopier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419cb880
namespace ns_hkObjectCopier_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkObjectCopier_dtor(hkReferencedObject* self);

void* hkObjectCopier_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkObjectCopier_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkObjectCopier_scalar_deleting_dtor

// @f4 0x1419cb8e0  Havok/common/base/container/array/hkarray.inl:169

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_RelArrayFixup_clearAndDeallocate(Buffer* buffer, hkMemoryAllocator* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->bufFree(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}

// @f4 0x1419cb930  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRelocationInfo_Finish_pushBack {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.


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

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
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

class hkRelocationInfo
{
public:
    struct Finish
    {
    public:
        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x1419cb930
template <>
void hkArrayBase<hkRelocationInfo::Finish>::_pushBack(hkMemoryAllocator& alloc, hkRelocationInfo::Finish const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkRelocationInfo::Finish)));
    hkArrayUtil::constructWithCopy<hkRelocationInfo::Finish>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_Finish_pushBack

// @f4 0x1419cb990  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRelocationInfo_Global_pushBack {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.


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

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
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

class hkRelocationInfo
{
public:
    struct Global
    {
    public:
        void* m_local_m_data;
        void* unk08;
        void* m_global_m_data;
        void* unk18;
    };
};

// src: PC_PDB_2019 0x1419cb990
template <>
void hkArrayBase<hkRelocationInfo::Global>::_pushBack(hkMemoryAllocator& alloc, hkRelocationInfo::Global const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkRelocationInfo::Global)));
    hkArrayUtil::constructWithCopy<hkRelocationInfo::Global>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_Global_pushBack

// @f4 0x1419cba00  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_RelArrayFixup_pushBack {
struct Object;
struct RelArrayFixup;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct RelArrayFixup
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_RelArrayFixup_pushBack(Object* apArg1, void* alloc, RelArrayFixup* t)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = t->m0;
        sub->m8 = t->m8;
        sub->m10 = t->m10;
        sub->m18 = t->m18;
        sub->m20 = t->m20;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_RelArrayFixup_pushBack

// @f4 0x1419cba80  Havok/common/serialize/serialize/hkRelocationInfo.h:120
class Allocator;
struct ElementArray;

union FirstValue
{
    uint32_t low;
    uint64_t full;
    uint8_t pad[16];
};

struct PairEntry
{
    uint64_t first;
    uint64_t second;
};

struct PairArray
{
    PairEntry* data;
    int32_t size;
    uint32_t capacity;
};

struct hkRelocationInfo
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_local_m_size;
    uint32_t m_local_m_capacityAndFlags;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t m_global_m_size;
    uint32_t m_global_m_capacityAndFlags;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t m_finish_m_size;
    uint32_t m_finish_m_capacityAndFlags;
    void addFinish(int first, uint64_t second);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,ElementArray*,uint32_t);

void hkRelocationInfo::addFinish(int first, uint64_t second)
{
    uint32_t capacity = m_finish_m_capacityAndFlags;
    PairArray* array = (PairArray*)&unk20;

    FirstValue key;
    key.low = first;

    if (array->size == (int32_t)(capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (ElementArray*)array, 0x10);

    PairEntry* entry = array->data + array->size;
    entry->first = key.full;
    entry->second = second;
    ++array->size;
}

// @f4 0x1419cbae0  Havok/common/serialize/serialize/hkRelocationInfo.h:114
namespace ns_hkRelocationInfo_addGlobal {
// Havok 2014.1 hkRelocationInfo.h
template<typename T, typename A> class hkStorageStringMap;

class hkRelocationInfo
{
public:
	struct Local
	{
		int m_fromOffset;
		int m_toOffset;
	};

	struct Global
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		Global(int f, void* ta, const hkClass* k, hkBool32 related)
			: m_fromOffset(f),
			  m_toAddress(ta),
			  m_toClass(k),
			  m_related(related)
		{
		}
		int m_fromOffset;
		void* m_toAddress;
		const hkClass* m_toClass;
		hkBool32 m_related;
	};

	struct Finish
	{
		int m_fromOffset;
		const char* m_className;
	};

	struct Import
	{
		int m_fromOffset;
		const char* m_identifier;
	};

	void addGlobal(int fromOffset, void* toAddr, const hkClass* klass, hkBool32 related);

	hkArray<Local> m_local;
	hkArray<Global> m_global;
	hkArray<Finish> m_finish;
	hkArray<Import> m_imports;
	hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

// src: PC_PDB_2019 0x1419cbae0
void hkRelocationInfo::addGlobal(int fromOffset, void* toAddr, const hkClass* klass, hkBool32 related)
{
	m_global.pushBack(Global(fromOffset, toAddr, klass, related));
}
}   // namespace ns_hkRelocationInfo_addGlobal

// @f4 0x1419cbb90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1419cbb90
// Real name: hkArray<`anonymous namespace'::RelArrayFixup,hkContainerTempAllocator>::clearAndDeallocate
// Original source file: Havok/Common/Serialize/Copier/hkObjectCopier.cpp
//
// Empties the fixup array: the used count goes to zero, the block goes back to the
// container temp allocator, and the array is left pointing at nothing with the
// "do not deallocate" flag set.

// The element the copier's fixup array holds (40 bytes).
namespace
{
	struct RelArrayFixup
	{
		int m_fromPointer;
		int m_toPointer;
		int m_objectIndex;
		int m_typeIndex;
		int m_count;
		int m_flags;
		int m_objectSize;
		int m_elementSize;
		int m_alignment;
		int m_padding;
	};
}

// The allocator interface the array hands its block back to.
class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p);
	virtual void* bufAlloc(int& reqSizeInBytes, int alignment);
	virtual void* bufRealloc(void* p, int& reqSizeInBytes, int alignment);
	virtual void free(void* p, int numBytes);
};

// The container temp allocator singleton; its vtable is the first word.
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// hkArrayBase: the block, the used count, and the capacity together with its flags.
struct hkArrayBase
{
	RelArrayFixup* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// Gives a block back, in bytes, to the allocator that supplied it.
static void deallocateArrayBlock(void* p, int numBytes, hkMemoryAllocator& alloc)
{
	alloc.free(p, numBytes);
}

void hkArray_RelArrayFixup_hkContainerTempAllocator_clearAndDeallocate(hkArrayBase* self)
{
	int capacityAndFlags = self->m_capacityAndFlags;
	self->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		deallocateArrayBlock(self->m_data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(RelArrayFixup),
			hkContainerTempAllocator_s_alloc);
	}
	self->m_data = 0;
	self->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1419cbc20  Havok/common/serialize/copier/hkObjectCopier.h:79
// src: PC_PDB_2019 0x1419cbc20  virtual hkClass const* hkObjectCopier::lookupClass(hkClass const& klass)
void* hkObjectCopier_lookupClass(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x1419cbc30  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_pushBack {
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

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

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

class hkRelocationInfo
{
public:
    struct Finish
    {
    public:
        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x1419cbc30
template <>
void hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::pushBack(hkRelocationInfo::Finish const& t)
{
    this->_pushBack(hkContainerHeapAllocator::get(), t);
}
}   // namespace ns_hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_pushBack

// @f4 0x1419cbc90  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_pushBack {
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

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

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

class hkRelocationInfo
{
public:
    struct Global
    {
    public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
    };
};

// src: PC_PDB_2019 0x1419cbc90
template <>
void hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::pushBack(hkRelocationInfo::Global const& t)
{
    this->_pushBack(hkContainerHeapAllocator::get(), t);
}
}   // namespace ns_hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_pushBack

// @f4 0x1419cbd00  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_pushBack {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct RelArrayFixup;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct RelArrayFixup
{
    void* memberIn; // +0x0
    void* memberOut; // +0x8
    void* m10; // +0x10
    void* pointer; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object*, int);

// src: PC_PDB_2019 names this hkArray<RelArrayFixup, hkContainerTempAllocator>::pushBack with RelArrayFixup in an
// anonymous namespace, which does not bind, so the placeholder stays
void hkArray_RelArrayFixup_hkContainerTempAllocator_pushBack(Object* apArg1, RelArrayFixup* e)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = e->memberIn;
        sub->m8 = e->memberOut;
        sub->m10 = e->m10;
        sub->m18 = e->pointer;
        sub->m20 = e->m20;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_pushBack
