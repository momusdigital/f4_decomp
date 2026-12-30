// Functions of Havok/common/scenedata/mesh/hkxMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkRefObj.h"
#include "types/hkxMeshSection.h"

// @f4 0x141a88040  Havok/common/scenedata/mesh/hkxMesh.cpp:14
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkxMesh_vftable[];

Object* hkxMesh_ctor(Object* apArg1)
{
    apArg1->m0 = hkxMesh_vftable;
    return apArg1;
}

// @f4 0x141a881d0  Havok/common/scenedata/mesh/hkxMesh.cpp:23
struct ItemList {
    uint64_t unk00;
    uint64_t unk08;
    void** items;
    int count;
};

void hkxMeshSection_collectVertexPositions(void* item, void* arg);

void hkxMesh_collectVertexPositions(ItemList* list, void* arg)
{
    for (int i = 0; i < list->count; ++i) {
        hkxMeshSection_collectVertexPositions(list->items[i], arg);
    }
}

// @f4 0x141a88480  Havok/common/scenedata/mesh/hkxMesh.cpp:71
namespace ns_hkxMesh_removeUserChannel {
class hkxMeshSection : public hkReferencedObject
{
public:
    uint8_t unk10[0x20];
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_userChannels;
};

class hkxMesh : public hkReferencedObject
{
public:
    void removeUserChannel(int userChannelIndex);

    hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator> m_sections;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_userChannelInfos;
};

// src: PC_PDB_2019 0x141a88480
void hkxMesh::removeUserChannel(int userChannelIndex)
{
    if (userChannelIndex >= 0 && userChannelIndex < m_userChannelInfos.getSize())
    {
        m_userChannelInfos.removeAt(userChannelIndex);
        for (int i = m_sections.getSize() - 1; i >= 0; --i)
            m_sections[i]->m_userChannels.removeAt(userChannelIndex);
    }
}
}   // namespace ns_hkxMesh_removeUserChannel

// @f4 0x141a88600  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkxMesh_UserChannelInfo {
// hkArrayUtil_destruct_hkRefPtr_hkxMesh_UserChannelInfo: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkxMesh_UserChannelInfo(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkxMesh_UserChannelInfo<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkxMesh_UserChannelInfo

// @f4 0x141a88680  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkxMeshSection {
// hkArrayUtil_destruct_hkRefPtr_hkxMeshSection: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkxMeshSection(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkxMeshSection<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkxMeshSection

// @f4 0x141a88740  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkxMesh_UserChannelInfo_hkContainerHeapAllocator_dtor {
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

class hkxMesh
{
public:
    class UserChannelInfo;
};

class hkxMesh::UserChannelInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a88740
template <>
hkArray<hkRefPtr<hkxMesh::UserChannelInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkxMesh_UserChannelInfo_hkContainerHeapAllocator_dtor

// @f4 0x141a88810  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkxMeshSection_hkContainerHeapAllocator_dtor {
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


// src: PC_PDB_2019 0x141a88810
template <>
hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkxMeshSection_hkContainerHeapAllocator_dtor

// @f4 0x141a88900  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkxMesh_UserChannelInfo_dtor {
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
}   // namespace ns_hkRefPtr_hkxMesh_UserChannelInfo_dtor

// @f4 0x141a88960  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkxMeshSection_dtor {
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
}   // namespace ns_hkRefPtr_hkxMeshSection_dtor

// @f4 0x141a889e0  Havok/common/scenedata/mesh/hkxMesh.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxMesh_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a88a80
namespace ns_hkRefPtr_hkxMesh_UserChannelInfo_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141a88a80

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
}   // namespace ns_hkRefPtr_hkxMesh_UserChannelInfo_scalar_deleting_dtor

// @f4 0x141a88af0
namespace ns_hkRefPtr_hkxMeshSection_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141a88af0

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
}   // namespace ns_hkRefPtr_hkxMeshSection_scalar_deleting_dtor

// @f4 0x141a88b60
namespace ns_hkxMesh_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;  // 58
};

// Thread-local slot that holds the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    // Upper half: allocation size (0xffff = use the static size); lower half: reference count.
    uint32_t m_memSizeAndRefCount;  // 08

    int GetAllocatedSize(int staticSize) const {
        uint16_t memSize = static_cast<uint16_t>(m_memSizeAndRefCount >> 16);
        return memSize == 0xffff ? staticSize : memSize;
    }
};

// Array storage {data, size, capacityAndFlags}; the element types are not needed here.
struct hkArrayStorage {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkxMesh : public hkReferencedObject {
public:
    virtual ~hkxMesh();
    void* hkxMesh_scalar_deleting_dtor(unsigned int flags);

    hkArrayStorage m_sections;          // 10
    hkArrayStorage m_userChannelInfos;  // 20
};

// hkxMesh::`scalar deleting destructor' (src: PC_PDB_2019 0x141a88b60)
void* hkxMesh::hkxMesh_scalar_deleting_dtor(unsigned int flags)
{
    this->hkxMesh::~hkxMesh();
    if (flags & 1) {
        int size = GetAllocatedSize(sizeof(hkxMesh));
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace ns_hkxMesh_scalar_deleting_dtor

// @f4 0x141a88bc0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkxMesh_UserChannelInfo_clearAndDeallocate {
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

// src: PC_PDB_2019 0x141a88bc0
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
}   // namespace ns_hkArrayBase_hkRefPtr_hkxMesh_UserChannelInfo_clearAndDeallocate

// @f4 0x141a88c90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkxMeshSection_clearAndDeallocate {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};


class hkxMeshSection : public hkReferencedObject {};


template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys the elements and frees the buffer unless the buffer is not the array's to free.  src: PC_PDB_2019 0x141a88c90
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    T* array = m_data;
    for (int i = m_size - 1; i >= 0; i--)
        array[i].~T();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkRefPtr<hkxMeshSection> >::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkRefPtr_hkxMeshSection_clearAndDeallocate

// @f4 0x141a88d60  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_hkGeometry_Triangle_insertAt {
class hkMemoryAllocator {};

class hkGeometry {
public:
    struct Triangle;
};

template <class T>
class hkArrayBase {
public:
    void _insertAt(hkMemoryAllocator& alloc, int index, const T* p, int numtoinsert);

    void _spliceInto(hkMemoryAllocator& alloc, int index, int count, const T* p, int numtoinsert);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int index, const T* p, int numtoinsert)
{
    _spliceInto(alloc, index, 0, p, numtoinsert);
}

// src: PC_PDB_2019 0x141a88d60
template void hkArrayBase<hkGeometry::Triangle>::_insertAt(hkMemoryAllocator& alloc, int index,
                                                            const hkGeometry::Triangle* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_insertAt

// @f4 0x141a88d80  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_hkVector4f_insertAt {
class hkMemoryAllocator;
class hkVector4f { public: float v[4]; };

template <class T> class hkArrayBase
{
public:
	void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert);
	void _insertAt(hkMemoryAllocator& alloc, int index, const T* p, int numtoinsert);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a88d80
template <>
void hkArrayBase<hkVector4f>::_insertAt(hkMemoryAllocator& alloc, int index, const hkVector4f* p, int numtoinsert)
{
	_spliceInto(alloc, index, 0, p, numtoinsert);
}
}   // namespace ns_hkArrayBase_hkVector4f_insertAt

// @f4 0x141a88da0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkxMaterial_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkxMaterial;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a88da0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkxMaterial*>::_pushBack(hkMemoryAllocator& alloc, hkxMaterial* const& t);
}   // namespace ns_hkArrayBase_hkxMaterial_pushBack

// @f4 0x141a88df0  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_hkGeometry_Triangle_spliceInto {


namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x141a88df0
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometry {
struct Triangle
{
    int m_a;
    int m_b;
    int m_c;
    int m_material;
};
}

template void hkArrayBase<hkGeometry::Triangle>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkGeometry::Triangle const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_spliceInto

// @f4 0x141a88ee0  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_hkVector4f_spliceInto {


namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x141a88ee0
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



template void hkArrayBase<hkVector4f>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkVector4f const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkVector4f_spliceInto

// @f4 0x141a88fb0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkxMesh_UserChannelInfo_clear {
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

// src: PC_PDB_2019 0x141a88fb0
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkxMesh_UserChannelInfo_clear

// @f4 0x141a89060  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkxMeshSection_clear {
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

// src: PC_PDB_2019 0x141a89060
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkxMeshSection_clear

// @f4 0x141a89110  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkxMesh {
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

class hkxMesh
{
public:
    class UserChannelInfo;
};

class hkxMesh::UserChannelInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a89110
template <>
void hkArray<hkRefPtr<hkxMesh::UserChannelInfo>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkxMesh::UserChannelInfo>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkxMesh

// @f4 0x141a891e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkxMeshSection {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator& hkContainerHeapAllocator_get() { return hkContainerHeapAllocator_s_alloc; }


class hkxMeshSection : public hkReferencedObject
{
};

struct hkRefPtr_hkxMeshSection
{
    hkxMeshSection* m_pntr;
    ~hkRefPtr_hkxMeshSection() throw()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
};

struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_clearAndDeallocate_hkxMeshSection();

    hkRefPtr_hkxMeshSection* m_data;    // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

void hkArray::hkArray_clearAndDeallocate_hkxMeshSection()
{
    hkRefPtr_hkxMeshSection* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkRefPtr_hkxMeshSection();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator_get().Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * 8);
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkxMeshSection

// @f4 0x141a89350  Havok/common/base/container/array/hkarray.h:355
// src: PC_PDB_2019 0x141a89350

// The heap allocator singleton the array helpers are handed.
extern char hkContainerHeapAllocator_s_alloc;

void hkArrayBase_hkGeometry_Triangle_insertAt(void* array, void* allocator, int i, const void* elements, int numElems);

void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_insertAt(void* array, int i, const void* elements, int numElems)
{
    hkArrayBase_hkGeometry_Triangle_insertAt(array, &hkContainerHeapAllocator_s_alloc, i, elements, numElems);
}

// @f4 0x141a89370  Havok/common/base/container/array/hkarray.h:355
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_insertAt {
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayBase_hkVector4f_insertAt(void* a_array, hkContainerHeapAllocator* a_allocator, int a_index, void* a_elements, int a_count);


// src: PC_PDB_2019 0x141a89370
struct hkArray {
  void insertAt(int i, hkVector4f const* a, int numElems);
};

void hkArray::insertAt(int i, hkVector4f const* a, int numElems)
{
  hkArrayBase_hkVector4f_insertAt(this, &hkContainerHeapAllocator_s_alloc, i, (void*)a, numElems);
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_insertAt

// @f4 0x141a89390  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkxMaterial_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkxMaterial_hkContainerHeapAllocator_pushBack
