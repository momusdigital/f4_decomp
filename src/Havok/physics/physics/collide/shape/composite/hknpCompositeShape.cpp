// Functions of Havok/physics/physics/collide/shape/composite/hknpCompositeShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <algorithm>
#include <intrin.h>
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "shared/ByteBuffer.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "havok_base.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x1414e2d40  Havok/physics/physics/collide/shape/composite/hknpCompositeShape.cpp:19
namespace ns_hknpCompositeShape_ctor {
struct hknpCompositeShape;

struct hknpCompositeShape
{
    void* m0;
    unsigned int m_memSizeAndRefCount;
    uint8_t padc[0x4];
    __int64 m10;
    void* m_userData;
    hkRefCountedProperties* m_properties;
    uint8_t pad28[0x8];
    unsigned char m30;
    uint8_t pad31[0x27];
    unsigned int m_shapeTagCodecInfo;
};

extern unsigned char hknpCompositeShape_vftable[];
void hknpSparseCompactMap_unsigned_short_ctor(void*);

void* hknpCompositeShape_ctor(hknpCompositeShape* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_properties = 0;
    apArg1->m_userData = 0;
    apArg1->m10 = 0x2000000;
    apArg1->m0 = hknpCompositeShape_vftable;
    hknpSparseCompactMap_unsigned_short_ctor(&apArg1->m30);
    (&apArg1->m_shapeTagCodecInfo)[0] = 0xffffffff;
    (*(unsigned short*)&apArg1->m10) |= 4;
    return apArg1;
}
}   // namespace ns_hknpCompositeShape_ctor

// @f4 0x1414e2d90  Havok/physics/physics/collide/shape/composite/hknpCompositeShape.cpp:24
extern unsigned char hknpCompositeShapeClass[];

void* hknpCompositeShape_getClassType()
{
    return hknpCompositeShapeClass;
}

// @f4 0x1414e3020  Havok/physics/physics/collide/shape/composite/hknpSparseCompactMap.inl:18
// hknpSparseCompactMap<unsigned short>: maps a 16-bit primary key to an index and
// carries a secondary key alongside every value.
// src: PC_PDB_2019 0x1414e3020


template <typename T>
class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;      // 0x00
    unsigned int m_sencondaryKeyBits;     // 0x04
    hkArray<T> m_primaryKeyToIndex;       // 0x08
    hkArray<T> m_valueAndSecondaryKeys;   // 0x18

    hknpSparseCompactMap();
};

hknpSparseCompactMap<unsigned short>::hknpSparseCompactMap()
{
    m_secondaryKeyMask = 0xffffffff;
    m_sencondaryKeyBits = 0;
}

// @f4 0x1414e3050  Havok/common/base/container/string/hkStringBuf.inl:17
namespace ns_hkStringBuf_ctor_hknpCompositeShape {
// src: PC_PDB_2019 0x1414e3050

// The Havok in-place array and the string built on it are not part of the shared headers, so
// the part of them this constructor needs is declared here.


// An array whose first N elements live inside the object itself. The top bit of the capacity
// word says the storage is still the in-place one.
template <class T, int N, class Alloc>
class hkInplaceArray
{
public:
    hkInplaceArray(int aSize, const T& aFill)
    {
        m_capacityAndFlags = (int)(N | 0x80000000u);
        m_size = aSize;
        m_data = m_localStore;
        for (int i = 0; i < aSize; ++i)
            m_localStore[i] = aFill;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T m_localStore[N];          // 0x10
};

// A string that keeps short contents in the object and moves to the heap once it outgrows it.
class hkStringBuf
{
public:
    hkStringBuf();

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;   // 0x00
};

// An empty string: a single terminator in the in-place buffer.
hkStringBuf::hkStringBuf()
    : m_string(1, 0)
{
}
}   // namespace ns_hkStringBuf_ctor_hknpCompositeShape

// @f4 0x1414e3070  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_char_hkContainerTempAllocator_dtor_hknpCompositeShape {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

void hkArray_char_hkContainerTempAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_char_hkContainerTempAllocator_dtor_hknpCompositeShape

// @f4 0x1414e30d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpSparseCompactMapUtil_Entry_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hknpSparseCompactMapUtil_Entry_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hknpSparseCompactMapUtil_Entry_hkContainerHeapAllocator_dtor

// @f4 0x1414e3140  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_char_128_hkContainerTempAllocator_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

void hkInplaceArray_char_128_hkContainerTempAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_char_128_hkContainerTempAllocator_dtor

// @f4 0x1414e31a0
namespace ns_hkStringBuf_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
class hkStringBuf {
public:
    ~hkStringBuf();
    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x1414e31a0
hkStringBuf::~hkStringBuf() {
}
}   // namespace ns_hkStringBuf_dtor

// @f4 0x1414e3200  Havok/physics/physics/collide/shape/composite/hknpCompositeShape.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpCompositeShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1414e3270
namespace ns_hknpCompositeShape_scalar_deleting_dtor {
struct hknpCompositeShape
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t allocSize;
    uint8_t unk0c[0x24];
    uint64_t unk30;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* ptr, uint32_t size);
};

struct TlsBlock
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* allocator;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpSparseCompactMap_unsigned_short_dtor(void* member);
void hknpShape_dtor(hknpCompositeShape* object);

hknpCompositeShape* hknpCompositeShape_scalar_deleting_dtor(hknpCompositeShape* object, unsigned int deleteFlags)
{
    hknpSparseCompactMap_unsigned_short_dtor(&object->unk30);
    hknpShape_dtor(object);

    if (deleteFlags & 1)
    {
        uint32_t size = 0x60;
        if (object->allocSize != 0xffff)
            size = object->allocSize;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator->blockFree(object, size);
    }

    return object;
}
}   // namespace ns_hknpCompositeShape_scalar_deleting_dtor

// @f4 0x1414e32e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpSparseCompactMapUtil_Entry_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

void hkArrayBase_hknpSparseCompactMapUtil_Entry_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hknpSparseCompactMapUtil_Entry_clearAndDeallocate

// @f4 0x1414e3340  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpSparseCompactMapUtil_Entry_expandOne {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x1414e3340 (struct hknpSparseCompactMapUtil::Entry & hkArrayBase<struct hknpSparseCompactMapUtil::Entry>::_expandOne(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hknpSparseCompactMapUtil
{
public:
    struct Entry
    {
        uint8_t unknown000[0x8];
    };
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    return m_data[m_size++];
}

template hknpSparseCompactMapUtil::Entry& hkArrayBase<hknpSparseCompactMapUtil::Entry>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hknpSparseCompactMapUtil_Entry_expandOne

// @f4 0x1414e3390  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_unsigned_short_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_unsigned_short_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_unsigned_short_reserve

// @f4 0x1414e33e0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpSparseCompactMapUtil_Entry_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hknpSparseCompactMapUtil_Entry_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpSparseCompactMapUtil_Entry_reserve

// @f4 0x1414e3430  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_char_setSize_hknpCompositeShape {
struct Elem {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e3430
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_char_setSize_hknpCompositeShape

// @f4 0x1414e3700  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_char_hkContainerTempAllocator_clearAndDeallocate_hknpCompositeShape {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

void hkArray_char_hkContainerTempAllocator_clearAndDeallocate(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_char_hkContainerTempAllocator_clearAndDeallocate_hknpCompositeShape

// @f4 0x1414e3760  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpSparseCompactMapUtil {
// src: PC_PDB_2019 0x140060630 (twin 0x1414e3760)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpSparseCompactMapUtil

// @f4 0x1414e37c0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hknpSparseCompactMapUtil {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_expandOne_hknpSparseCompactMapUtil(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hknpSparseCompactMapUtil

// @f4 0x1414e3840  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[2];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1414e3840
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_reserve

// @f4 0x1414e38a0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hknpSparseCompactMapUtil_Entry_hkContainerHeapAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_hknpSparseCompactMapUtil_Entry_hkContainerHeapAllocator_reserve(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, &hkContainerHeapAllocator_s_alloc, (LocalHashTable*)table, size, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hknpSparseCompactMapUtil_Entry_hkContainerHeapAllocator_reserve

// @f4 0x1414e3900  Havok/common/base/container/string/hkStringBuf.inl:10
namespace ns_hkStringBuf_setLength {
struct hkStringBuf;

struct hkStringBuf
{
    void* m_string_m_data;
    int m_string_m_size;
    int m_string_m_capacityAndFlags;
    void setLength(int apArg2);
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, hkStringBuf*, int, int);

void hkStringBuf::setLength(int apArg2)
{
    int tmp;
    int newSize = apArg2 + 1;
    int capacity = m_string_m_capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        hkArrayUtil_reserve(&tmp, hkContainerTempAllocator_s_alloc, this, (newSize < doubled ? doubled : newSize), 1);
    }
    (&m_string_m_size)[0] = newSize;
    void* data = m_string_m_data;
    ((unsigned char*)data)[(__int64)apArg2] = 0;
}
}   // namespace ns_hkStringBuf_setLength

// @f4 0x1414e3970  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_char_hkContainerTempAllocator_setSize {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e3970 (void hkArray<char,struct hkContainerTempAllocator>::setSize(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;



struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void setSize(int n);
};

template <typename T, typename Allocator>
void hkArray<T, Allocator>::setSize(int size)
{
    hkArrayBase<T>::_setSize(AllocatorType().get(this), size);
}

template void hkArray<char, hkContainerTempAllocator>::setSize(int n);
}   // namespace ns_hkArray_char_hkContainerTempAllocator_setSize
