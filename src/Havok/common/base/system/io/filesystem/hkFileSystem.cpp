// Functions of Havok/common/base/system/io/filesystem/hkFileSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "shared/hkRefObj.h"

// @f4 0x1416de480  Havok/common/base/system/io/filesystem/hkFileSystem.cpp:51
struct PathHolder
{
    uint64_t unk00;
    const char* path;
};

const char* hkString_strRchr(const char* text, int character);

const char* hkFileSystem_Entry_getName(PathHolder* holder)
{
    const char* found = hkString_strRchr((const char*)((uintptr_t)holder->path & ~(uintptr_t)1), 0x2f);
    if (found != 0)
    {
        const char* p = found;
        do
        {
            ++p;
        } while (*p == '/');
        if (*p != 0)
            return p;
    }
    return (const char*)((uintptr_t)holder->path & ~(uintptr_t)1);
}

// @f4 0x1416de4f0  Havok/common/base/system/io/filesystem/hkFileSystem.cpp:70
namespace ns_hkFileSystem_Entry_setAll {


class hkFileSystem
{
public:
	typedef __int64 TimeStamp;

	class Entry
	{
	public:
		enum FlagValues {};
		void setAll(hkFileSystem* fs, const char* fullPath, hkFlags<FlagValues, unsigned int> flags, TimeStamp mt, __int64 sz);

		hkFileSystem* m_fs;                          // 00
		hkStringPtr m_path;                          // 08
		TimeStamp m_mtime;                           // 10
		__int64 m_size;                              // 18
		hkFlags<FlagValues, unsigned int> m_flags;   // 20
	};
};

// src: PC_PDB_2019 0x1416de4f0
void hkFileSystem::Entry::setAll(hkFileSystem* fs, const char* fullPath, hkFlags<FlagValues, unsigned int> flags, TimeStamp mt, __int64 sz)
{
	m_fs = fs;
	m_path = fullPath;
	m_flags = flags;
	m_mtime = mt;
	m_size = sz;
}
}   // namespace ns_hkFileSystem_Entry_setAll

// @f4 0x1416de540  Havok/common/base/system/io/filesystem/hkFileSystem.cpp:34
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t hkFileSystem_Entry_openReader(uint64_t *argument1,uint64_t argument2,uint32_t argument3)
{
  ((Callback4V)(*(uint64_t *)(*(int64_t *)*argument1 + 0x20)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument2), (uint64_t)(argument1[1] & 0xfffffffffffffffe), (uint64_t)(argument3));
  return argument2;
}

// @f4 0x1416de570  Havok/common/base/system/io/filesystem/hkFileSystem.cpp:39
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t hkFileSystem_Entry_openWriter(uint64_t *argument1,uint64_t argument2,uint32_t argument3)
{
  ((Callback4V)(*(uint64_t *)(*(int64_t *)*argument1 + 0x28)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument2), (uint64_t)(argument1[1] & 0xfffffffffffffffe), (uint64_t)(argument3));
  return argument2;
}

// @f4 0x1416de6a0  Havok/common/base/system/io/filesystem/hkFileSystem.cpp:97
namespace ns_hkFileSystem_Iterator_advance {
// src: PC_PDB_2019 0x1416de6a0

class hkFileSystem
{
public:
    struct Entry
    {
        hkStringPtr m_name;
        unsigned char m_pad[0x28 - sizeof(hkStringPtr)];
    };

    struct Impl : public hkReferencedObject
    {
        virtual bool getNext(Entry& entry);
    };

    class Iterator
    {
    public:
        bool advance();

        hkRefPtr<hkFileSystem> m_fs;
        const char* m_wildcard;
        hkRefPtr<Impl> m_impl;
        Entry m_entry;
        hkArray<hkStringPtr, hkContainerHeapAllocator> m_todo;
    };

    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void openReader();
    virtual void openWriter();
    virtual void remove();
    virtual void mkdir();
    virtual void stat();
    virtual hkRefNew<Impl> createIterator(const char* name, const char* wildcard);
};

// src: PC_PDB_2019 0x1416de6a0
bool hkFileSystem::Iterator::advance()
{
    for (;;)
    {
        if (m_impl.val())
        {
            if (m_impl->getNext(m_entry))
                return true;

            m_impl = (Impl*)0;
        }

        if (m_todo.getSize() == 0)
            return false;

        hkStringPtr& top = m_todo.back();
        m_impl = m_fs->createIterator(top.cString(), m_wildcard);

        m_todo.popBack(1);
    }
}
}   // namespace ns_hkFileSystem_Iterator_advance

// @f4 0x1416de7d0  Havok/common/base/system/io/filesystem/hkFileSystem.cpp:123
namespace ns_hkFileSystem_Iterator_nameAcceptable {
extern "C" char* hkString_endsWith(char* result, const char* str, const char* suffix);

typedef struct
{
    typedef struct
    {
        static bool nameAcceptable(const char* name, const char* wildcard);
    } Iterator;
} hkFileSystem;

bool hkFileSystem::Iterator::nameAcceptable(const char* name, const char* wildcard) // src: PC_PDB_2019 0x1416de7d0
{
    const char first = name[0];
    if (first == 0)
        return false;
    if (first == '.')
    {
        const char second = name[1];
        if (second == 0 || (second == '.' && name[2] == 0))
            return false;
    }
    if (wildcard == nullptr)
        return true;
    char result;
    return hkString_endsWith(&result, name, wildcard + 1)[0] != 0;
}
}   // namespace ns_hkFileSystem_Iterator_nameAcceptable

// @f4 0x1416dead0  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkStringPtr {
struct hkStringPtr {
    void* m_stringAndFlag;
};

void hkStringPtr_ctor_2(hkStringPtr* item, void* arg);

void hkArrayUtil_constructWithCopy_hkStringPtr(hkStringPtr* t, int n, void* tcopy)
{
    for (int i = 0; i < n; ++i) {
        if (t != 0) {
            hkStringPtr_ctor_2(t, tcopy);
        }
        ++t;
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkStringPtr

// @f4 0x1416deba0
namespace ns_hkFileSystem_Entry_ctor {
struct Entry;
struct Object2;

struct Entry
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void hkStringPtr_ctor_2(void*, void*);

void* hkFileSystem_Entry_ctor(Object2* apArg1, Entry* apArg2)
{
    apArg1->m0 = apArg2->m0;
    hkStringPtr_ctor_2(&apArg1->m8, &apArg2->m8);
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace ns_hkFileSystem_Entry_ctor

// @f4 0x1416debf0  Havok/common/base/system/io/filesystem/hkFileSystem.h:98
struct Container
{
    void* unk00;
    uint64_t unk08;
    void* unk10;
    int64_t unk18;
    uint32_t unk20;
};

void hkStringPtr_ctor(void* self);

Container* hkFileSystem_Entry_ctor_2(Container* self)
{
    self->unk00 = 0;
    hkStringPtr_ctor(&self->unk08);
    self->unk10 = 0;
    self->unk18 = -1;
    self->unk20 = 0;
    return self;
}

// @f4 0x1416dec40  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkFileSystem_Iterator_Impl_dtor {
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
}   // namespace ns_hkRefPtr_hkFileSystem_Iterator_Impl_dtor

// @f4 0x1416deca0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkFileSystem_dtor {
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
}   // namespace ns_hkRefPtr_hkFileSystem_dtor

// @f4 0x1416ded10
namespace ns_hkFileSystem_Iterator_dtor {
typedef volatile long LockedLong;
extern "C" void hkStringPtr_dtor(void* p);

union hkRefCountBits {
    uint32_t m_raw;
    struct { uint16_t m_lo; uint16_t m_hi; } m_words;
    struct { unsigned m_count : 16; unsigned m_flags : 16; } m_bits;
};

struct hkMemoryAllocator {
    virtual void slot0() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void deallocate(void* p, uint32_t bytes) = 0;
};
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[8];


struct hkReferencedObject {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void getClassType() = 0;
    virtual void destroy() = 0;
    hkRefCountBits m_refCount;
};

__forceinline void removeRef(hkReferencedObject* obj)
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
        if ((uint32_t)_InterlockedCompareExchange((LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
            break;
    }
    if ((uint16_t)newValue == 0)
        obj->destroy();
}

__forceinline void clearRefPtr(hkReferencedObject*& ptr)
{
    hkReferencedObject* const obj = ptr;
    if (obj != nullptr && obj->m_refCount.m_words.m_hi != 0) {
        uint32_t newValue;
        for (;;) {
            const uint32_t oldValue = obj->m_refCount.m_raw;
            hkRefCountBits next;
            next.m_raw = oldValue;
            --next.m_bits.m_count;
            newValue = next.m_raw;
            if ((uint32_t)_InterlockedCompareExchange((LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
                break;
        }
        if ((uint16_t)newValue == 0)
            obj->destroy();
    }
    ptr = nullptr;
}

template <int MASK, int ITEM_SIZE>
__forceinline void deallocateBlock(void* block, int capacity)
{
    const uint32_t bytes = (uint32_t)((capacity & MASK) * ITEM_SIZE);
    reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->deallocate(block, bytes);
}

struct hkArray {
    hkStringPtr* m_data;
    int m_size;
    int m_capacity;
    int getSize() const { return m_size; }
};

namespace hkFileSystem {
class Iterator {
public:
    ~Iterator();
    void* m_fs;
    const char* m_wildcard;
    hkReferencedObject* m_impl;
    unsigned char m_entry[40];
    hkArray m_todo;
};

// src: PC_PDB_2019 0x1416ded10
Iterator::~Iterator()
{
    hkStringPtr* const data = m_todo.m_data;
    for (int i = m_todo.getSize() - 1; i >= 0; --i) {
        hkStringPtr_dtor(&data[i]);
    }

    const int cap = m_todo.m_capacity;
    m_todo.m_size = 0;
    if (cap >= 0) {
        void* const block = m_todo.m_data;
        deallocateBlock<0x3fffffff, (int)sizeof(hkStringPtr)>(block, cap);
    }

    hkStringPtr* const entry = (hkStringPtr*)((unsigned char*)this + 0x20);
    m_todo.m_data = nullptr;
    m_todo.m_capacity = (int)0x80000000u;
    hkStringPtr_dtor(entry);

    clearRefPtr(m_impl);
    clearRefPtr((hkReferencedObject*&)m_fs);
}
}
}   // namespace ns_hkFileSystem_Iterator_dtor

// @f4 0x1416dee20  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.h:26
namespace ns_hkBufferedStreamReader_operator_new {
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

void hkBufferedStreamReader_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkBufferedStreamReader_operator_new

// @f4 0x1416dee50  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.h:25
namespace ns_hkBufferedStreamWriter_operator_new {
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

void hkBufferedStreamWriter_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkBufferedStreamWriter_operator_new

// @f4 0x1416dee80  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkFileSystem_Iterator_Impl_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1416dee80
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
}   // namespace ns_hkRefPtr_hkFileSystem_Iterator_Impl_operator_assign

// @f4 0x1416def10  Havok/common/base/types/hkrefptr.inl:97
struct hkRefNew_x { hkRefObj* m_pntr; };
struct hkRefPtr_x { hkRefObj* m_pntr; };
void hkRefPtr_hkFileSystem_Iterator_Impl_operator_assign(hkRefPtr_x* self, hkRefNew_x e)
{
    hkRefObj* old = self->m_pntr;
    if (old) {
        old->removeReference();
    }
    self->m_pntr = e.m_pntr;
}

// @f4 0x1416defa0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkFileSystem_Entry_pushBack {
struct Object;
struct Entry;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Entry
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void hkStringPtr_ctor_2(void*, void*);
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_hkFileSystem_Entry_pushBack(Object* apArg1, void* alloc, Entry* t)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, apArg1, 0x28);
    }
    Object3* value4 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = t->m0;
        hkStringPtr_ctor_2(&sub->m8, &t->m8);
        sub->m10 = t->m10;
        sub->m18 = t->m18;
        sub->m20 = t->m20;
        value4 = sub;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_hkFileSystem_Entry_pushBack

// @f4 0x1416df030  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkStringPtr_pushBack {
struct Item8;

struct Object {
    void* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayUtil_reserveMore(void* lock, Object* array, int32_t itemSize);
void hkStringPtr_ctor_2(Item8*,void*);

void hkArrayBase_hkStringPtr_pushBack(Object* array, void* alloc, void* t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 8);

    void* slot = (char*)array->items + (int64_t)array->size * 8;
    if (slot != 0)
        hkStringPtr_ctor_2((Item8*)slot, t);

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkStringPtr_pushBack

// @f4 0x1416df090  Havok/common/base/system/io/filesystem/hkFileSystem.h:214
namespace ns_hkFileSystem_DirectoryListing_addEntry {
struct DirectoryListing;
struct Entry;
struct Object3;

struct DirectoryListing
{
    void* m_entries_m_data; // +0x0
    int m_entries_m_size; // +0x8
    int m_entries_m_capacityAndFlags; // +0xc
    void addEntry(Entry* apArg2);
};

struct Entry
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_ctor_2(void*, void*);
void hkArrayUtil_reserveMore(void*, DirectoryListing*, int);

void DirectoryListing::addEntry(Entry* ent)
{
    if (m_entries_m_size == (m_entries_m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, 0x28);
    }
    Object3* value4 = (Object3*)((uint8_t*)m_entries_m_data + (__int64)m_entries_m_size * 40);
    if (((uint8_t*)m_entries_m_data + (__int64)m_entries_m_size * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)m_entries_m_data + (__int64)m_entries_m_size * 40);
        sub->m0 = ent->m0;
        hkStringPtr_ctor_2(&sub->m8, &ent->m8);
        sub->m10 = ent->m10;
        sub->m18 = ent->m18;
        sub->m20 = ent->m20;
        value4 = sub;
    }
    ++m_entries_m_size;
}
}   // namespace ns_hkFileSystem_DirectoryListing_addEntry

// @f4 0x1416df150  Havok/common/base/container/array/hkarray.inl:266
namespace ns_hkArrayBase_hkStringPtr_popBack {

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void popBack(int numToRemove);
};

// src: PC_PDB_2019 0x1416df150
template <>
void hkArrayBase<hkStringPtr>::popBack(int numToRemove)
{
    __int64 newSize = static_cast<__int64>(m_size) - numToRemove;
    hkStringPtr* p = m_data + newSize;
    for (int i = numToRemove - 1; i >= 0; --i)
    {
        p[i].~hkStringPtr();
    }
    m_size -= numToRemove;
}
}   // namespace ns_hkArrayBase_hkStringPtr_popBack

// @f4 0x1416df1b0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkFileSystem_Entry_hkContainerHeapAllocator_pushBack {
struct Object;
struct Entry;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Entry
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_ctor_2(void*, void*);
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_hkFileSystem_Entry_hkContainerHeapAllocator_pushBack(Object* apArg1, Entry* e)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x28);
    }
    Object3* value4 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = e->m0;
        hkStringPtr_ctor_2(&sub->m8, &e->m8);
        sub->m10 = e->m10;
        sub->m18 = e->m18;
        sub->m20 = e->m20;
        value4 = sub;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_hkFileSystem_Entry_hkContainerHeapAllocator_pushBack

// @f4 0x1416df240  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_pushBack {
struct Item8;
struct Object;

struct LocalObject {
    void* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,Object*,int32_t);
void hkStringPtr_ctor_2(Item8*,void*);

void hkArray_hkStringPtr_hkContainerHeapAllocator_pushBack(LocalObject* array, const void* e)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (Object*)array, 8);

    void* slot = (char*)array->items + (int64_t)array->size * 8;
    if (slot != 0)
        hkStringPtr_ctor_2((Item8*)slot, (void*)e);

    ++array->size;
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_pushBack

// @f4 0x142ae0c60  Havok/common/base/system/io/filesystem/hkFileSystem.cpp:168
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkFileSystem_m_next;
    extern float hkSingletonRegisterhkFileSystem;
}

void init_hkSingletonRegisterhkFileSystem() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkFileSystem_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkFileSystem;
}
