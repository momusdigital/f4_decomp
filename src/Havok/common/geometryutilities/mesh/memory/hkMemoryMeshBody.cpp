// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/StackAlloc.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkMeshVertexBuffer.h"
#include "types/hkMeshBoneIndexMapping.h"
#include "types/hkMeshShape.h"

// @f4 0x141ac2640  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkMeshVertexBuffer {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141ac2640)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkMeshVertexBuffer(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkMeshVertexBuffer

// @f4 0x141ac2690  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkMeshVertexBuffer {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks freed in reverse order of allocation just move the top back.
class hkLifoAllocator {
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

protected:
    void slowBlockFree(void* p, int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

class hkMeshVertexBuffer;

// src: PC_PDB_2019 0x141ac2690
template <typename TYPE>
void hkDeallocateStack(TYPE* ptr, int n)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    a.stack().fastBlockFree(ptr, (n * static_cast<int>(sizeof(TYPE)) + 127) & ~127);
}

template void hkDeallocateStack<hkMeshVertexBuffer*>(hkMeshVertexBuffer** ptr, int n);
}   // namespace ns_hkDeallocateStack_hkMeshVertexBuffer

// @f4 0x141ac2880  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkMeshVertexBuffer_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac2880)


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
}   // namespace ns_hkArray_hkMeshVertexBuffer_hkContainerHeapAllocator_dtor

// @f4 0x141ac29b0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkMeshShape_dtor_hkMemoryMeshBody {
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
}   // namespace ns_hkRefPtr_hkMeshShape_dtor_hkMemoryMeshBody

// @f4 0x141ac2a10  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkIndexedTransformSet_dtor {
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
}   // namespace ns_hkRefPtr_hkIndexedTransformSet_dtor

// @f4 0x141ac2a80  Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet.h:96
namespace ns_hkIndexedTransformSet_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t m_stack_m_impl;
    uint64_t unk10;
    uint64_t m_stack_m_cur;
    uint64_t m_stack_m_end;
    uint64_t m_stack_m_firstNonLifoEnd;
    uint64_t m_stack_m_cachedEmptySlab;
    uint64_t m_stack_m_slabAllocator;
    uint64_t m_stack_m_largeAllocator;
    uint64_t m_stack_m_internalAllocator;
    uint64_t m_temp;
    hkMemoryAllocator* m_heap;   // 58
};

class hkIndexedTransformSet : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141ac2a80 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkIndexedTransformSet::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkIndexedTransformSet_operator_new

// @f4 0x141ac2ab0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:30
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMemoryMeshBody_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ac2b00  Havok/common/geometryutilities/mesh/hkMeshBody.h:60
namespace ns_hkMeshBody_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMeshBody_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkMeshBody_operator_delete

// @f4 0x141ac2b50  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkMeshShape_operator_assign_hkMemoryMeshBody {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ac2b50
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
}   // namespace ns_hkRefPtr_hkMeshShape_operator_assign_hkMemoryMeshBody

// @f4 0x141ac2be0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkIndexedTransformSet_operator_assign {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ac2be0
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
}   // namespace ns_hkRefPtr_hkIndexedTransformSet_operator_assign

// @f4 0x141ac2cb0
namespace ns_hkMemoryMeshBody_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshBody_dtor(void* self);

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
    hkMemoryMeshBody_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryMeshBody_scalar_deleting_dtor

// @f4 0x141ac2d10
namespace ns_hkMeshBody_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMeshBody_scalar_deleting_dtor

// @f4 0x141ac2d70  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMeshVertexBuffer_clearAndDeallocate {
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

void hkArrayBase_hkMeshVertexBuffer_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkMeshVertexBuffer_clearAndDeallocate

// @f4 0x141ac2dd0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkMeshVertexBuffer_pushBack {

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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141ac2dd0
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

template void hkArrayBase<hkMeshVertexBuffer*>::_pushBack(hkMemoryAllocator& alloc, hkMeshVertexBuffer* const& t);
}   // namespace ns_hkArrayBase_hkMeshVertexBuffer_pushBack

// @f4 0x141ac2e20  Havok/common/base/container/array/hkarray.inl:76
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

LocalHashSlot* hkArrayBase_hkMeshVertexBuffer_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141ac2e70  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkMeshVertexBuffer_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ac2e70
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
}   // namespace ns_hkArrayBase_hkMeshVertexBuffer_setSize

// @f4 0x141ac2f00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkMeshVertexBuffer_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac2f00)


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
}   // namespace ns_hkArray_hkMeshVertexBuffer_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141ac2f60  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:73
// Empty stub: returns immediately without touching any state.
void hkMemoryMeshBody_completeUpdate_hkMatrix4f() {
}

// @f4 0x141ac2f70  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:72
// Empty stub: returns immediately without touching any state.
void hkMemoryMeshBody_completeUpdate() {
}

// @f4 0x141ac2f80  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkMeshVertexBuffer_getCapacity {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_hkMeshVertexBuffer_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkMeshVertexBuffer_getCapacity

// @f4 0x141ac2f90  Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet.h:126
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* hkIndexedTransformSet_getIndexMappings(Word50Holder* object)
{
    return &object->unk50;
}

// @f4 0x141ac2fa0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:67
namespace ns_hkMemoryMeshBody_getIndexMappings {
struct hkMemoryMeshBody;
struct hkIndexedTransformSet;

struct hkMemoryMeshBody
{
    uint8_t pad0[0x50];
    hkIndexedTransformSet* m_transformSet_m_pntr; // +0x50
};

struct hkIndexedTransformSet
{
    uint8_t pad0[0x50];
    hkMeshBoneIndexMapping* m_indexMappings_m_data; // +0x50
};


const hkMeshBoneIndexMapping* hkMemoryMeshBody_getIndexMappings(const hkMemoryMeshBody* apArg1)
{
    return apArg1->m_transformSet_m_pntr->m_indexMappings_m_data;
}
}   // namespace ns_hkMemoryMeshBody_getIndexMappings

// @f4 0x141ac2fb0  Havok/common/geometryutilities/mesh/hkMeshBody.h:105
namespace ns_hkMeshBody_getIndexMappings {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getIndexMappings();
};

int BGSActionData::hkMeshBody_getIndexMappings() {
    return 0;
}
}   // namespace ns_hkMeshBody_getIndexMappings

// @f4 0x141ac2fc0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:65
namespace ns_hkMemoryMeshBody_getIndexTransformNames {
struct hkMemoryMeshBody;
struct hkIndexedTransformSet;

struct hkMemoryMeshBody
{
    uint8_t pad0[0x50];
    hkIndexedTransformSet* m_transformSet; // +0x50
};

class hkStringPtr;
struct hkIndexedTransformSet
{
    uint8_t pad0[0x40];
    hkStringPtr* m_matricesNames_m_data; // +0x40
};


const hkStringPtr* hkMemoryMeshBody_getIndexTransformNames(const hkMemoryMeshBody* apArg1)
{
    return apArg1->m_transformSet->m_matricesNames_m_data;
}
}   // namespace ns_hkMemoryMeshBody_getIndexTransformNames

// @f4 0x141ac2fd0  Havok/common/geometryutilities/mesh/hkMeshBody.h:103
namespace ns_hkMeshBody_getIndexTransformNames {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getIndexTransformNames();
};

int BGSActionData::hkMeshBody_getIndexTransformNames() {
    return 0;
}
}   // namespace ns_hkMeshBody_getIndexTransformNames

// @f4 0x141ac2fe0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:63
namespace ns_hkMemoryMeshBody_getIndexTransformsOrder {
struct hkMemoryMeshBody;
struct hkIndexedTransformSet;

struct hkMemoryMeshBody
{
    uint8_t pad0[0x50];
    hkIndexedTransformSet* m_transformSet; // +0x50
};

struct hkIndexedTransformSet
{
    uint8_t pad0[0x30];
    void* m_matricesOrder_m_data; // +0x30
};


void* hkMemoryMeshBody_getIndexTransformsOrder(const hkMemoryMeshBody* apArg1)
{
    return apArg1->m_transformSet->m_matricesOrder_m_data;
}
}   // namespace ns_hkMemoryMeshBody_getIndexTransformsOrder

// @f4 0x141ac2ff0  Havok/common/geometryutilities/mesh/hkMeshBody.h:101
namespace ns_hkMeshBody_getIndexTransformsOrder {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getIndexTransformsOrder();
};

int BGSActionData::hkMeshBody_getIndexTransformsOrder() {
    return 0;
}
}   // namespace ns_hkMeshBody_getIndexTransformsOrder

// @f4 0x141ac3000  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:60
namespace ns_hkMemoryMeshBody_getIndexedInverseTransforms {
struct hkMemoryMeshBody;

class hkIndexedTransformSet;
struct hkMemoryMeshBody
{
    uint8_t pad0[0x50];
    hkIndexedTransformSet* m_transformSet; // +0x50
};

void hkIndexedTransformSet_getInverseMatrices(void*);

void hkMemoryMeshBody_getIndexedInverseTransforms(hkMemoryMeshBody* apArg1)
{
    hkIndexedTransformSet_getInverseMatrices(apArg1->m_transformSet);
}
}   // namespace ns_hkMemoryMeshBody_getIndexedInverseTransforms

// @f4 0x141ac3010  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:58
namespace ns_hkMemoryMeshBody_getIndexedTransforms {
struct hkMemoryMeshBody;

class hkIndexedTransformSet;
struct hkMemoryMeshBody
{
    uint8_t pad0[0x50];
    hkIndexedTransformSet* m_transformSet; // +0x50
};

void hkIndexedTransformSet_getMatrices(void*);

void hkMemoryMeshBody_getIndexedTransforms(hkMemoryMeshBody* apArg1)
{
    hkIndexedTransformSet_getMatrices(apArg1->m_transformSet);
}
}   // namespace ns_hkMemoryMeshBody_getIndexedTransforms

// @f4 0x141ac3020  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:39
namespace ns_hkMemoryMeshBody_getMeshShape {
class hkMeshShape;
struct hkMemoryMeshBody
{
    char pad[88];
    hkMeshShape* m_shape;
    const hkMeshShape* hkMemoryMeshBody_getMeshShape();
};

const hkMeshShape* hkMemoryMeshBody::hkMemoryMeshBody_getMeshShape()
{
    return m_shape;
}
}   // namespace ns_hkMemoryMeshBody_getMeshShape

// @f4 0x141ac3030  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:75
struct UnkObject {
    uint8_t unk00[0x70];
    uint64_t unk70;
};

uint64_t hkMemoryMeshBody_getName(UnkObject* obj)
{
    return obj->unk70 & ~1ull;
}

// @f4 0x141ac3040  Havok/common/geometryutilities/mesh/hkMeshBody.h:122
namespace ns_hkMeshBody_getName {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getName();
};

int BGSActionData::hkMeshBody_getName() {
    return 0;
}
}   // namespace ns_hkMeshBody_getName

// @f4 0x141ac3050  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:69
struct Inner {
    char pad00[0x58];
    uint32_t value;
};

struct Outer {
    char pad00[0x50];
    Inner* inner;
};

uint32_t hkMemoryMeshBody_getNumIndexMappings(Outer* object)
{
    Inner* inner = object->inner;
    if (inner == 0)
        return 0;
    return inner->value;
}

// @f4 0x141ac3060  Havok/common/geometryutilities/mesh/hkMeshBody.h:107
namespace ns_hkMeshBody_getNumIndexMappings {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getNumIndexMappings();
};

int BGSActionData::hkMeshBody_getNumIndexMappings() {
    return 0;
}
}   // namespace ns_hkMeshBody_getNumIndexMappings

// @f4 0x141ac3070  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:54
namespace ns_hkMemoryMeshBody_getNumIndexedTransforms {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkIndexedTransformSet
{
    uint8_t unknown000[0x18];
    uint32_t count;
};

struct hkMemoryMeshBody
{
    uint8_t unknown000[0x50];
    hkIndexedTransformSet* transformSet;
};

int hkMemoryMeshBody_getNumIndexedTransforms(hkMemoryMeshBody* object)
{
    hkIndexedTransformSet* transformSet = object->transformSet;
    if (transformSet != nullptr)
    {
        return transformSet->count;
    }
    return 0;
}
}   // namespace ns_hkMemoryMeshBody_getNumIndexedTransforms

// @f4 0x141ac3080  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkMeshVertexBuffer_getSize {
// src: PC_PDB_2019 0x141ac3080  int hkArrayBase<hkMeshVertexBuffer*>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkMeshVertexBuffer_getSize

// @f4 0x141ac3090  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:42
struct SourceData {
    uint8_t unknown000[0x10];
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
    __m128 unknown040;
};

void hkMemoryMeshBody_getTransform(SourceData* source, __m128* destination)
{
    destination[0] = source->unknown010;
    destination[1] = source->unknown020;
    destination[2] = source->unknown030;
    destination[3] = source->unknown040;
}

// @f4 0x141ac30b0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:51
namespace ns_hkMemoryMeshBody_getVertexBuffer {
// src: PC_PDB_2019 0x141ac30b0
// hkMemoryMeshBody::getVertexBuffer

class hkMeshVertexBuffer;
class hkIndexedTransformSet;

struct hkMatrix4f
{
    float m_values[16];
};




class hkMeshBody
{
public:
    virtual ~hkMeshBody();

private:
    void* m_userData;           // 0x08
};

class hkMemoryMeshBody : public hkMeshBody
{
public:
    virtual void reservedSlot();
    virtual hkMeshVertexBuffer* getVertexBuffer(int sectionIndex);

private:
    hkMatrix4f m_transform;                                                 // 0x10
    hkRefPtr<hkIndexedTransformSet> m_transformSet;                         // 0x50
    hkRefPtr<const hkMeshShape> m_shape;                                    // 0x58
    hkArray<hkMeshVertexBuffer*, hkContainerHeapAllocator> m_vertexBuffers; // 0x60
};

hkMeshVertexBuffer* hkMemoryMeshBody::getVertexBuffer(int sectionIndex)
{
    return m_vertexBuffers[sectionIndex];
}
}   // namespace ns_hkMemoryMeshBody_getVertexBuffer

// @f4 0x141ac30c0  Havok/common/base/container/array/hkarray.inl:236
namespace ns_hkArrayBase_hkMeshVertexBuffer_indexOf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkRemoteObjectServerSideListener;

template <typename T>
class hkArrayBase
{
public:
    T** m_data;
    int m_size;
    int m_capacityAndFlags;

    int indexOf(T* const& value, int startIdx, int endIdx) const;
};

int hkArrayBase_hkMeshVertexBuffer_indexOf(const hkArrayBase<hkRemoteObjectServerSideListener>* object, hkRemoteObjectServerSideListener* const& t, int startIdx, int endIdx)
{
    if (endIdx < 0)
        endIdx = object->m_size;

    int index = startIdx;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (object->m_data[i] == t)
            return i;
    }
    return -1;
}
}   // namespace ns_hkArrayBase_hkMeshVertexBuffer_indexOf

// @f4 0x141ac3100  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkMeshVertexBuffer_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkMeshVertexBuffer_hkContainerHeapAllocator_pushBack

// @f4 0x141ac3160  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:56
namespace ns_hkMemoryMeshBody_setIndexedTransforms {
struct hkMemoryMeshBody;

class hkIndexedTransformSet;
struct hkMemoryMeshBody
{
    uint8_t pad0[0x50];
    hkIndexedTransformSet* m_transformSet; // +0x50
};

void hkIndexedTransformSet_setMatrices(void*);

void hkMemoryMeshBody_setIndexedTransforms(hkMemoryMeshBody* apArg1)
{
    hkIndexedTransformSet_setMatrices(apArg1->m_transformSet);
}
}   // namespace ns_hkMemoryMeshBody_setIndexedTransforms

// @f4 0x141ac3170  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:76
namespace ns_hkMemoryMeshBody_setName {
struct hkMemoryMeshBody;

struct hkMemoryMeshBody
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void hkStringPtr_operator_assign_char(void*);

void hkMemoryMeshBody_setName(hkMemoryMeshBody* apArg1)
{
    hkStringPtr_operator_assign_char(&apArg1->m70);
}
}   // namespace ns_hkMemoryMeshBody_setName

// @f4 0x141ac3180  Havok/common/geometryutilities/mesh/hkMeshBody.h:125
// Empty stub: returns immediately without touching any state.
void hkMeshBody_setName() {
}

// @f4 0x141ac3190  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:48
namespace ns_hkMemoryMeshBody_setPickingData {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemoryMeshBody_setPickingData(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkMemoryMeshBody_setPickingData

// @f4 0x141ac31a0  Havok/common/geometryutilities/mesh/hkMeshBody.h:111
namespace ns_hkMeshBody_setPickingData {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMeshBody_setPickingData(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkMeshBody_setPickingData

// @f4 0x141ac31b0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkMeshVertexBuffer_hkContainerHeapAllocator_setSize {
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
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141ac31b0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkMeshVertexBuffer_hkContainerHeapAllocator_setSize

// @f4 0x141ac3210  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.h:45
// src: PDB 1.10.155 (names and layouts of this function and its classes)


class hkSimpleLocalFrame
{
public:
    uint8_t base[0x10];
    hkTransformf m_transform;
    uint8_t unknown050[0x30];
};

void hkMemoryMeshBody_setTransform(hkSimpleLocalFrame* object, const hkTransformf& transform)
{
    object->m_transform = transform;
}

// @f4 0x141ac3230  Havok/common/base/types/hkrefptr.inl:127
namespace ns_hkRefPtr_hkMeshShape_val_hkMemoryMeshBody {
// src: PC_PDB_2019 0x141ac3230
struct hkRefPtr_hkMeshShape_val_hkMemoryMeshBody
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkRefPtr_hkMeshShape_val_hkMemoryMeshBody::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkRefPtr_hkMeshShape_val_hkMemoryMeshBody

// @f4 0x141ac3240  Havok/common/base/types/hkrefptr.inl:127
namespace ns_hkRefPtr_hkIndexedTransformSet_val {
// src: PC_PDB_2019 0x141ac3240
struct hkRefPtr_hkIndexedTransformSet_val
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkRefPtr_hkIndexedTransformSet_val::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkRefPtr_hkIndexedTransformSet_val

// @f4 0x141ac3250  Havok/common/base/container/localarray/hklocalarray.h:48
namespace ns_hkLocalArray_hkMeshVertexBuffer_wasReallocated {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkLocalArray_hkMeshVertexBuffer_wasReallocated(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
}   // namespace ns_hkLocalArray_hkMeshVertexBuffer_wasReallocated
