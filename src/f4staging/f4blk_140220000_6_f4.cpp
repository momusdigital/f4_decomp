// src/f4staging/f4blk_140220000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140226040
namespace f4m_140226040 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_14021d7d0(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_140226040(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_14021d7d0(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226040

// @f4 0x140226110
namespace f4m_140226110 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_1402175a0(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_140226110(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_1402175a0(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226110

// @f4 0x1402262b0
namespace f4m_1402262b0 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_14021b0a0(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_1402262b0(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_14021b0a0(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1402262b0

// @f4 0x140226380
namespace f4m_140226380 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_14021b750(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_140226380(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_14021b750(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226380

// @f4 0x140226450
namespace f4m_140226450 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_140210b60(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_140226450(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_140210b60(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226450

// @f4 0x140226520
namespace f4m_140226520 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_14021d440(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_140226520(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_14021d440(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226520

// @f4 0x1402265f0
namespace f4m_1402265f0 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_140204b30(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_1402265f0(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_140204b30(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1402265f0

// @f4 0x1402266c0
namespace f4m_1402266c0 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_14021b3e0(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_1402266c0(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_14021b3e0(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1402266c0

// @f4 0x140226790
namespace f4m_140226790 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct Container
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern Record* FUN_140080680(void* container, uint8_t kind);
extern int FUN_14023cc30(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~LockScope() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void FUN_140226790(Container* container, void* target, uint64_t key)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = FUN_140080680(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == key) {
                uint32_t value = entry->value;
                if (FUN_14023cc30(target, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140226790

// @f4 0x140226860
namespace f4m_140226860 {
class HandleManager;
class BGSKeyword;

template <uint32_t Bits1 = 21, uint32_t Bits2 = 5>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* prev = m_pObject;
            m_pObject = apObject;
            if (prev) {
                prev->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

class TESForm {
public:
    virtual void VFunc0();

    uint64_t m_field08;
    uint64_t m_field10;
    uint64_t m_field18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};

struct HandleEntry {
    uint32_t m_flags;
    uint32_t m_pad;
    BSHandleRefObject* m_object;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arOut) {
        uint32_t raw = arHandle.m_handle.m_handle;
        if (raw == 0) {
            arOut = 0;
            return arOut.m_pObject != 0;
        }
        uint32_t index = raw & 0x1fffff;
        uint32_t age = raw & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        T* obj = entry.m_object ? static_cast<T*>(entry.m_object) : 0;
        arOut = obj;
        uint32_t flags = entry.m_flags;
        if ((flags & (1u << 26)) == 0 || (flags & 0x3e00000) != age ||
            (static_cast<uint32_t>(arOut.m_pObject->m_uiRefCount) >> 11) != index) {
            arHandle.m_handle.m_handle = 0;
            arOut = 0;
        }
        return arOut.m_pObject != 0;
    }
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t m_threadID;
    uint32_t m_lockCount;
};

class BSAutoReadLock {
public:
    BSReadWriteLock* m_lock;

    BSAutoReadLock(BSReadWriteLock& arLock) : m_lock(&arLock) {
        m_lock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (m_lock) {
            m_lock->UnlockRead();
        }
    }
};

struct LinkedRefChild {
    BGSKeyword* m_keyword;
    BSPointerHandle<TESObjectREFR> m_ref;
    uint32_t m_pad;
};

class ExtraLinkedRefChildren : public BSExtraData {
public:
    uint32_t m_capacity;
    uint32_t m_pad1c;
    union {
        LinkedRefChild* m_heap;
        LinkedRefChild m_local[1];
    };
    uint32_t m_size;

    struct iterator {
        LinkedRefChild* m_ptr;
        iterator(LinkedRefChild* apPtr) : m_ptr(apPtr) {}
        LinkedRefChild& operator*() const { return *m_ptr; }
        LinkedRefChild* operator->() const { return m_ptr; }
        iterator& operator++() { ++m_ptr; return *this; }
        bool operator!=(const iterator& arRhs) const { return m_ptr != arRhs.m_ptr; }
    };

    LinkedRefChild* GetData() {
        return (m_capacity & 0x80000000u) ? m_local : m_heap;
    }

    iterator begin() {
        return iterator(m_size == 0 ? 0 : GetData());
    }

    iterator end() {
        return iterator(m_size == 0 ? 0 : GetData() + m_size);
    }
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aType) const;

    BSExtraData* m_head;
    BSExtraData** m_tail;
    void* m_presence;
};

namespace Workshop {

void CheckBed(TESObjectREFR& arBed);

class RunBedChecksLinkedRefChildVisitor {
public:
    void operator()(TESObjectREFR& arRef) {
        CheckBed(arRef);
    }
};

} // namespace Workshop

class ExtraDataList {
public:
    uint64_t m_refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;

    template <class TFunc>
    void ForEachLinkedRefChild(TFunc& arFunc, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x140226860
template <>
void ExtraDataList::ForEachLinkedRefChild<Workshop::RunBedChecksLinkedRefChildVisitor>(
    Workshop::RunBedChecksLinkedRefChildVisitor& arFunc,
    BGSKeyword* apKeyword)
{
    ExtraLinkedRefChildren* pExtra;
    {
        BSAutoReadLock lock(ExtraRWLock);
        pExtra = static_cast<ExtraLinkedRefChildren*>(ExtraData.GetExtraData(0x51));
    }
    if (pExtra) {
        ExtraLinkedRefChildren::iterator it = pExtra->begin();
        ExtraLinkedRefChildren::iterator last = pExtra->end();
        for (ExtraLinkedRefChildren::iterator& cursor = it; cursor != last; ++cursor) {
            if (cursor->m_keyword == apKeyword) {
                BSPointerHandle<TESObjectREFR> handle = cursor->m_ref;
                NiPointer<TESObjectREFR> spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spRef);
                if (spRef) {
                    arFunc(*spRef);
                }
            }
        }
    }
}
}   // namespace f4m_140226860
