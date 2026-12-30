// Functions of gamebryo/corelibs/nimain/NiDefaultAVObjectPalette in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "NiObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/NiStream.h"
#include "NiObjectNET.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"

// @f4 0x141bbfb10  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:30
namespace ns_NiDefaultAVObjectPalette_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
protected:
    NiObject();

public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;
class NiAVObjectPalette;
extern "C" void NiAVObjectPalette_CopyMembers(void* self, void* other, void* stream);
extern "C" void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(void* self);

class NiAVObjectPalette : public NiObject
{
public:
    NiAVObjectPalette() : NiObject() {}
    virtual void LinkObjectNiStream();
};

extern char BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject[];

class NiAVObject;
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    __forceinline NiDefaultAVObjectPalette() : NiAVObjectPalette()
    {
        unsigned cap = 1;
        unsigned i = 31;
        for (;;)
        {
            if (i-- == 0)
                break;
            cap += cap;
            if (cap < 0x25)
                continue;
            break;
        }

        void* dat = BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject;
        f28 = cap;
        m_kHash_uiFree = cap;
        m_kHash_pTerminator = dat;
        m_kHash_uiLastFree = cap;

        void* table = MemoryManager::Instance().Allocate(((size_t)cap * 3) << 3, 0, false);
        m_kHash_pTable = table;
        if (table)
        {
            unsigned n = f28;
            if (n)
            {
                unsigned char* p = (unsigned char*)table + 0x10;
                do
                {
                    *(void**)p = nullptr;
                    p += 0x18;
                } while (--n);
            }
        }
        m_pkScene = nullptr;
        NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(this);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    char pad16[12];
    unsigned f28;
    unsigned m_kHash_uiFree;
    unsigned m_kHash_uiLastFree;
    void* m_kHash_pTerminator;
    char pad48[8];
    void* m_kHash_pTable;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bbfb10
NiObject* NiDefaultAVObjectPalette::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    NiDefaultAVObjectPalette* clone = new NiDefaultAVObjectPalette;
    NiAVObjectPalette_CopyMembers(this, clone, &kCloning);
    return clone;
}
}   // namespace ns_NiDefaultAVObjectPalette_CreateClone

// @f4 0x141bbfc90  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:84
namespace ns_NiDefaultAVObjectPalette_LoadBinary {
class NiStream;

class BSFixedString
{
public:
    BSFixedString();
    explicit BSFixedString(const char* apText);
    ~BSFixedString();

    bool operator==(const BSFixedString& arOther) const
    {
        return m_kHandle == arOther.m_kHandle;
    }

    bool operator!=(const BSFixedString& arOther) const
    {
        return m_kHandle != arOther.m_kHandle;
    }

private:
    const void* m_kHandle;
};

class NiBinaryStream
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual size_t Read(void* apDestination, size_t auiSize);

private:
    size_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    void LoadCStringAsFixedString(BSFixedString& arString);
    NiObject* ResolveLinkID();

    NiBinaryStream* GetReader()
    {
        return m_pReader;
    }

private:
    unsigned char _pad0000[0x398];
    NiBinaryStream* m_pReader;
};

class NiAVObjectPalette
{
public:
    virtual void LoadBinary(NiStream& arStream);
};

class NiDefaultAVObjectPalette;

struct NiDefaultAVObjectPaletteVTable
{
    void* Unused[41];
    void (__fastcall* SetAVObject)(NiDefaultAVObjectPalette*, const BSFixedString&, NiAVObject*);
};

class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual void LoadBinary(NiStream& arStream) override;

private:
    unsigned char _pad0008[0x38];
    NiAVObject* m_pkScene;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

// Reads the scene link, a count-prefixed name/object table, and registers every valid pair.
// src: PC_PDB_2019 0x141bbfc90
void NiDefaultAVObjectPalette::LoadBinary(NiStream& stream)
{
    NiAVObjectPalette::LoadBinary(stream);
    m_pkScene = reinterpret_cast<NiAVObject*>(stream.ResolveLinkID());

    unsigned int uiCount = 0;
    NiBinaryStream* pReader = stream.GetReader();
    size_t uiRead = pReader->Read(&uiCount, sizeof(uiCount));
    *reinterpret_cast<size_t*>(reinterpret_cast<unsigned char*>(pReader) + sizeof(void*)) += uiRead;

    while (uiCount != 0)
    {
        --uiCount;

        BSFixedString fixed;
        stream.LoadCStringAsFixedString(fixed);
        NiAVObject* pObject = reinterpret_cast<NiAVObject*>(stream.ResolveLinkID());

        unsigned int uiInit = BSFixedString_QEmptyString_local_static_guard;
        if ((uiInit & 1) == 0)
        {
            uiInit |= 1;
            BSFixedString_QEmptyString_local_static_guard = uiInit;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }

        if (fixed != BSFixedString_QEmptyString_empty && pObject)
        {
            NiDefaultAVObjectPaletteVTable* pVTable =
                *reinterpret_cast<NiDefaultAVObjectPaletteVTable**>(this);
            pVTable->SetAVObject(this, fixed, pObject);
        }
    }
}
}   // namespace ns_NiDefaultAVObjectPalette_LoadBinary

// @f4 0x141bbfda0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:105
namespace ns_NiDefaultAVObjectPalette_LinkObject {

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct NiAVObject {
    void* vtbl;                 // +0x00
    unsigned int refCount;      // +0x08
    BSFixedString m_name;       // +0x10
};

// BSTScatterTableEntry<BSFixedString, NiAVObject*>
struct ObjEntry {
    BSFixedString key;          // +0x00
    NiAVObject* value;          // +0x08
    ObjEntry* next;             // +0x10
};

// BSTScatterTableEntry<BSFixedString, const char*>
struct NameEntry {
    BSFixedString key;          // +0x00
    const char* value;          // +0x08
    NameEntry* next;            // +0x10
};


extern unsigned char BSTScatterTableKernel_deadbeef_BSFixedString_char[];
void BSFixedString_ctor(BSFixedString*);
void BSFixedString_ctor_char(BSFixedString*, const char*);
void BSFixedString_ctor_2(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);
void BSFixedString_operator_assign(BSFixedString*, const BSFixedString*);
void BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(struct ObjTable*);
void NiAVObjectPalette_LinkObject(void*, NiStream&);

static inline unsigned int HashKey(const BSFixedString& key)
{
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key.pData, 0);
    return crc;
}

struct IterBase {
    ~IterBase() {}
};

template <class Entry>
struct TableIter : public IterBase {
    Entry* cur;
    Entry* end;
    TableIter(Entry* c, Entry* e) : cur(c), end(e) {}
    bool operator!=(const TableIter& o) const { return cur != o.cur; }
    TableIter& operator++() {
        do {
            ++cur;
        } while (cur < end && cur->next == 0);
        return *this;
    }
    Entry* operator->() const { return cur; }
};

template <class Entry>
static inline bool IsEmptySlot(Entry* p, Entry* end) {
    return p < end && p->next == 0;
}

// BSTScatterTableBase<BSFixedString, NiAVObject*>
struct ObjTable {
    unsigned int pad00;         // +0x00
    unsigned int capacity;      // +0x04
    unsigned int free;          // +0x08
    unsigned int good;          // +0x0c
    ObjEntry* sentinel;         // +0x10
    unsigned __int64 pad18;     // +0x18
    ObjEntry* entries;          // +0x20
};

struct NameTable;
void BSTScatterTableBase_dtor_BSFixedString_char(NameTable* t);

// BSTScatterTableKernel<BSFixedString, const char*>
struct NameTableKernel {
    unsigned int pad00;         // +0x00
    unsigned int capacity;      // +0x04
    unsigned int free;          // +0x08
    unsigned int good;          // +0x0c
    NameEntry* sentinel;        // +0x10
    unsigned __int64 pad18;     // +0x18
    NameEntry* entries;         // +0x20

    NameTableKernel() : capacity(0), free(0), good(0), sentinel((NameEntry*)BSTScatterTableKernel_deadbeef_BSFixedString_char), entries(0) {}
    bool BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor(NameEntry* table, unsigned int hash, const BSFixedString& key, const char* const& value, NoOpPreviousValueFunctor& functor);
};

// BSTScatterTableBase<BSFixedString, const char*>
struct NameTable : public NameTableKernel {
private:
    void BSTScatterTableBase_Rehash_BSFixedString_char();
public:
    inline bool SetAt(const BSFixedString& key, const char* const& value) {
        unsigned int hash = HashKey(key);
        NoOpPreviousValueFunctor functor;
        while (!this->BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor(this->entries, hash, key, value, functor))
            BSTScatterTableBase_Rehash_BSFixedString_char();
        return true;
    }
    inline TableIter<NameEntry> begin() {
        NameEntry* first = 0;
        NameEntry* last = 0;
        if (entries) {
            first = entries;
            last = entries + capacity;
            while (IsEmptySlot(first, last))
                ++first;
        }
        return TableIter<NameEntry>(first, last);
    }
    inline TableIter<NameEntry> end() {
        NameEntry* last;
        if (entries)
            last = entries + capacity;
        else
            last = 0;
        return TableIter<NameEntry>(last, 0);
    }
};

// BSTHashMap<BSFixedString, NiAVObject*, BSTDefaultScatterTable>
struct ObjHashMap {
    void* pad00;                // +0x00
    ObjTable table;             // +0x08
};

// BSTHashMap<BSFixedString, const char*, BSTDefaultScatterTable>
struct NameHashMap {
    void* pad00;                // +0x00
    NameTable table;            // +0x08
    inline bool SetAt(const BSFixedString& key, const char* const& value) {
        return table.SetAt(key, value);
    }
    inline TableIter<NameEntry> begin() { return table.begin(); }
    inline TableIter<NameEntry> end() { return table.end(); }
};

class NiDefaultAVObjectPalette {
public:
    virtual void LinkObject(NiStream& stream);

    unsigned int m_uiRefCount;  // +0x08
    ObjHashMap m_kHash;         // +0x10
    NiAVObject* m_pkScene;      // +0x40
};

static inline bool GetAtObj(ObjTable& table, const BSFixedString& key, NiAVObject*& outVal)
{
    ObjEntry* found = 0;
    unsigned int hash = HashKey(key);
    if (table.entries) {
        ObjEntry* e = &table.entries[hash & (table.capacity - 1)];
        if (e && e->next != 0) {
            do {
                if (e->key.pData == key.pData) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != table.sentinel);
        }
    }
    ObjEntry* t = 0;
    if (found)
        t = found;
    bool ok = (t != 0);
    if (ok)
        outVal = t->value;
    return ok;
}

static inline ObjEntry* GetFreeEntry(ObjTable& table)
{
    ObjEntry* freeEntry = 0;
    if (table.free) {
        do {
            table.good = (table.good - 1) & (table.capacity - 1);
            if (table.entries[table.good].next == 0)
                freeEntry = &table.entries[table.good];
        } while (!freeEntry);
        --table.free;
    }
    return freeEntry;
}

// src: PC_PDB_2019 0x141bbfda0
void NiDefaultAVObjectPalette::LinkObject(NiStream& stream)
{
    NiAVObjectPalette_LinkObject(this, stream);

    // Collect the keys whose object has since been renamed.
    NameHashMap swapThese;

    ObjTable& kHash = m_kHash.table;
    ObjEntry* it = 0;
    ObjEntry* itEnd = 0;
    if (kHash.entries) {
        it = kHash.entries;
        itEnd = kHash.entries + kHash.capacity;
        while (IsEmptySlot(it, itEnd))
            ++it;
    }
    ObjEntry* end;
    if (kHash.entries)
        end = kHash.entries + kHash.capacity;
    else
        end = 0;
    while (it != end) {
        BSFixedString key;
        BSFixedString_ctor(&key);
        NiAVObject* obj = 0;
        if (it) {
            BSFixedString_operator_assign(&key, &it->key);
            obj = it->value;
        }
        if (key.QString() && obj && obj->m_name.QString()
            && strcmp(key.QString(), obj->m_name.QString()) != 0) {
            swapThese.SetAt(key, obj->m_name.QString());
        }
        do {
            ++it;
        } while (it < itEnd && it->next == 0);
        BSFixedString_dtor(&key);
    }

    // Re-key each of them under the object's current name.
    for (TableIter<NameEntry> swapIt = swapThese.begin(), swapEnd = swapThese.end(); swapIt != swapEnd; ) {
        BSFixedString badKey;
        BSFixedString_ctor(&badKey);
        const char* gk = 0;
        NiAVObject* obj = 0;
        if (swapIt.cur) {
            BSFixedString_operator_assign(&badKey, &swapIt->key);
            gk = swapIt->value;
        }
        if (badKey.QString() && gk) {
            BSFixedString key;
            BSFixedString_ctor_char(&key, gk);

            // Look up the object under the old key.
            GetAtObj(kHash, badKey, obj);

            // Insert it under the new key.
            unsigned int hash = HashKey(key);
            for (;;) {
                ObjEntry* entries = kHash.entries;
                if (entries) {
                    unsigned int mask = kHash.capacity - 1;
                    ObjEntry* slot = &entries[hash & mask];
                    if (slot->next == 0) {
                        ObjEntry* sentinel = kHash.sentinel;
                        BSFixedString_ctor_2(&slot->key, &key);
                        slot->value = obj;
                        slot->next = sentinel;
                        --kHash.free;
                        break;
                    }
                    ObjEntry* e = slot;
                    do {
                        if (e->key.pData == key.pData) {
                            e->value = obj;
                            goto inserted;
                        }
                        e = e->next;
                    } while (e != kHash.sentinel);
                    ObjEntry* freeEntry = GetFreeEntry(kHash);
                    if (freeEntry) {
                        ObjEntry* home = &entries[HashKey(slot->key) & (kHash.capacity - 1)];
                        if (slot == home) {
                            ObjEntry* next = slot->next;
                            BSFixedString_ctor_2(&freeEntry->key, &key);
                            freeEntry->value = obj;
                            freeEntry->next = next;
                            slot->next = freeEntry;
                        } else {
                            while (home->next != slot)
                                home = home->next;
                            memcpy_s(freeEntry, sizeof(ObjEntry), slot, sizeof(ObjEntry));
                            home->next = freeEntry;
                            ObjEntry* sentinel = kHash.sentinel;
                            BSFixedString_ctor_2(&slot->key, &key);
                            slot->value = obj;
                            slot->next = sentinel;
                        }
                        break;
                    }
                }
                BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(&kHash);
            }
inserted:

            // Remove the old key.
            unsigned int removeHash = HashKey(badKey);
            if (kHash.entries) {
                ObjEntry* e = &kHash.entries[removeHash & (kHash.capacity - 1)];
                if (e->next != 0) {
                    ObjEntry* prev = 0;
                    do {
                        if (e->key.pData == badKey.pData)
                            goto found_rm;
                        prev = e;
                        e = e->next;
                    } while (e != kHash.sentinel);
                    goto removed;
                found_rm:
                    ObjEntry* next = e->next;
                    if (next == kHash.sentinel) {
                        if (prev)
                            prev->next = kHash.sentinel;
                        e->next = 0;
                        BSFixedString_dtor(&e->key);
                    } else {
                        e->next = 0;
                        BSFixedString_dtor(&e->key);
                        memcpy_s(e, sizeof(ObjEntry), next, sizeof(ObjEntry));
                        next->next = 0;
                    }
                    ++kHash.free;
                }
            }
removed:
            BSFixedString_dtor(&key);
        }
        ++swapIt;
        BSFixedString_dtor(&badKey);
    }
    BSTScatterTableBase_dtor_BSFixedString_char(&swapThese.table);
}

bool NameTableKernel::BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor(NameEntry* entries, unsigned int hash, const BSFixedString& key, const char* const& value, NoOpPreviousValueFunctor& functor)
{
    if (!entries)
        return false;
    unsigned int mask = capacity - 1;
    NameEntry* slot = &entries[hash & mask];
    if (slot->next == 0) {
        slot->key = key;
        slot->value = value;
        slot->next = sentinel;
        --free;
        return true;
    }
    NameEntry* e = slot;
    while (e->key.pData != key.pData) {
        e = e->next;
        if (e == sentinel) {
            if (free == 0)
                return false;
            NameEntry* fe = 0;
            unsigned int idx = good;
            do {
                idx = (idx - 1) & mask;
                good = idx;
                if (entries[idx].next == 0)
                    fe = &entries[idx];
            } while (!fe);
            --free;
            NameEntry* head = &entries[HashKey(slot->key) & mask];
            if (slot == head) {
                fe->key = key;
                fe->value = value;
                fe->next = slot->next;
                slot->next = fe;
            } else {
                NameEntry* p = head;
                while (p->next != slot)
                    p = p->next;
                *fe = *slot;
                p->next = fe;
                slot->key = key;
                slot->value = value;
                slot->next = sentinel;
            }
            return true;
        }
    }
    e->value = value;
    return true;
}

void NameTable::BSTScatterTableBase_Rehash_BSFixedString_char()
{
    unsigned int newCap = capacity ? capacity * 2 : 8;
    NameEntry* oldEntries = entries;
    unsigned int oldCap = capacity;
    entries = new NameEntry[newCap];
    capacity = newCap;
    free = newCap;
    good = 0;
    for (unsigned int i = 0; i < newCap; ++i)
        entries[i].next = 0;
    if (oldEntries) {
        for (unsigned int i = 0; i < oldCap; ++i) {
            if (oldEntries[i].next != 0) {
                NoOpPreviousValueFunctor f;
                BSTScatterTableKernel_SetAt_BSFixedString_char_NoOpPreviousValueFunctor(entries, HashKey(oldEntries[i].key), oldEntries[i].key, oldEntries[i].value, f);
            }
        }
        delete[] oldEntries;
    }
}

void BSTScatterTableBase_dtor_BSFixedString_char(NameTable* t)
{
    if (t->entries) {
        for (unsigned int i = 0; i < t->capacity; ++i) {
            if (t->entries[i].next != 0) {
                BSFixedString_dtor(&t->entries[i].key);
                t->entries[i].next = 0;
            }
        }
        for (unsigned int j = 0; j < t->capacity; ++j) {
            if (t->entries[j].value)
                t->entries[j].value = 0;
        }
        for (unsigned int k = 0; k < t->capacity; ++k)
            t->entries[k].next = 0;
        delete[] t->entries;
        t->entries = 0;
    }
    t->capacity = 0;
    t->free = 0;
    t->good = 0;
    t->sentinel = 0;
}
}   // namespace ns_NiDefaultAVObjectPalette_LinkObject

// @f4 0x141bc02d0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:157
namespace ns_NiDefaultAVObjectPalette_SaveBinary {
// src: PC_PDB_2019 0x141bc02d0

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { absoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
    size_t absoluteCurrentPos;
};

class NiStream;
struct NiStreamVTable
{
    void* preceding[11];
    void (*SaveLinkID)(NiStream*, NiObject*);
};
class NiStream
{
public:
    NiStreamVTable* vtable;
    void SaveLinkID(NiObject* object) { vtable->SaveLinkID(this, object); }
    void SaveCString(const char*);
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiAVObjectPalette : public NiObject
{
protected:
    void NiAVObjectPalette_SaveBinary(NiStream&);
};
class BSFixedString
{
    const char* data;
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
    const char* QString() const;
};
class BSTDefaultScatterTable;
template<class Key, class Value, class Policy> class BSTHashMap
{
public:
    struct Entry { Key key; Value value; Entry* next; };
    unsigned char prefix[12];
    unsigned int capacity, freeCount;
    unsigned char allocatorState[20];
    Entry* entries;
    class Iterator
    {
    public:
        Entry* current;
        Entry* limit;
        void SkipEmpty() { while (current < limit && !current->next) ++current; }
        void Advance() { do { ++current; } while (current < limit && !current->next); }
    };
    Iterator Begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.current = entries;
            it.limit = entries + capacity;
            do { if (it.current >= it.limit) break; if (it.current->next) break; ++it.current; } while (it.current >= it.current);
        }
        return it;
    }
    Entry* End() const { return entries ? entries + capacity : 0; }
};
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual void SaveBinary(NiStream& stream);
    BSTHashMap<BSFixedString, NiAVObject*, BSTDefaultScatterTable> m_kHash;
    NiAVObject* m_pkScene;
};
static_assert(sizeof(NiDefaultAVObjectPalette) == 72, "packet layout");

void NiDefaultAVObjectPalette::SaveBinary(NiStream& stream)
{
    NiAVObjectPalette::NiAVObjectPalette_SaveBinary(stream);
    stream.SaveLinkID(m_pkScene);
    unsigned int uiCount = m_kHash.capacity - m_kHash.freeCount;
    stream.m_pkOstr->Write(uiCount);
    if (uiCount)
    {
        auto it = m_kHash.Begin();
        auto* end = m_kHash.End();
        while (it.current != end)
        {
            BSFixedString key;
            NiAVObject* value = 0;
            if (it.current)
            {
                key = it.current->key;
                value = it.current->value;
            }
            stream.SaveCString(key.QString());
            stream.SaveLinkID(value);
            it.Advance();
        }
    }
}
}   // namespace ns_NiDefaultAVObjectPalette_SaveBinary

// @f4 0x141bc0400  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:180
namespace ns_NiDefaultAVObjectPalette_IsEqual {

namespace BSStringPool {
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& kString);

    BSStringPool::Entry* pData;
};


template<class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template<class Entry>
struct BSTScatterTableHeapAllocator
{
    unsigned __int64 uiPad;
    Entry* pEntries;
};

template<class Key, class Value>
class BSTDefaultScatterTable
{
public:
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;

    // forward iterator over the occupied slots
    struct Iterator
    {
        Iterator() : m_pCur(0), m_pEnd(0) {}
        Iterator(Entry* pCur, Entry* pEnd) : m_pCur(pCur), m_pEnd(pEnd) {}
        bool AtEmpty() const { return m_pCur < m_pEnd && !m_pCur->pNext; }
        Iterator& operator++()
        {
            do
            {
                ++m_pCur;
            } while (m_pCur < m_pEnd && !m_pCur->pNext);
            return *this;
        }
        bool operator!=(const Iterator& kOther) const { return m_pCur != kOther.m_pCur; }

        Entry* m_pCur;
        Entry* m_pEnd;
    };

    Iterator begin() const
    {
        Iterator kIter;
        if (m_kAllocator.pEntries)
        {
            kIter.m_pEnd = m_kAllocator.pEntries + m_uiCapacity;
            kIter.m_pCur = m_kAllocator.pEntries;
            while (kIter.AtEmpty())
                ++kIter.m_pCur;
        }
        return kIter;
    }
    Iterator end() const
    {
        if (m_kAllocator.pEntries)
        {
            Entry* pEnd = m_kAllocator.pEntries + m_uiCapacity;
            return Iterator(pEnd, pEnd);
        }
        return Iterator(0, 0);
    }
    unsigned int size() const { return m_uiCapacity - m_uiFree; }
    bool empty() const { return size() == 0; }

    unsigned int m_uiPad;
    unsigned int m_uiCapacity;
    unsigned int m_uiFree;
    unsigned int m_uiLastFree;
    Entry* m_pSentinel;
    BSTScatterTableHeapAllocator<Entry> m_kAllocator;
};

template<class Key, class Value, template<class, class> class Table>
class BSTHashMap
{
public:
    unsigned __int64 uiPad;
    Table<Key, Value> kTable;
};



class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual bool IsEqual(NiObject* pObject);

    unsigned __int64 uiRefCount;
};

class NiAVObjectPalette : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pObject);
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual NiAVObject* GetAVObject(const BSFixedString& kName);
};

class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual bool IsEqual(NiObject* pObject);

    BSTHashMap<BSFixedString, NiAVObject*, BSTDefaultScatterTable> m_kHash;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc0400
// src: Gamebryo 2.6 source NiDefaultAVObjectPalette.cpp NiDefaultAVObjectPalette::IsEqual
bool NiDefaultAVObjectPalette::IsEqual(NiObject* pObject)
{
    bool bEqual = false;
    if (NiAVObjectPalette::IsEqual(pObject))
    {
        NiDefaultAVObjectPalette* pkDest = static_cast<NiDefaultAVObjectPalette*>(pObject);
        // the game's test (+0x2e..+0x3a): it goes on only when the sizes DIFFER and this table is not empty (Gamebryo 2.6 has the opposite)
        if (pkDest->m_kHash.kTable.size() != m_kHash.kTable.size() && !m_kHash.kTable.empty())
        {
            BSTDefaultScatterTable<BSFixedString, NiAVObject*>::Iterator iter = m_kHash.kTable.begin();
            BSTDefaultScatterTable<BSFixedString, NiAVObject*>::Iterator end = m_kHash.kTable.end();
            bEqual = true;
            while (bEqual && iter != end)
            {
                BSFixedString key;
                if (iter.m_pCur)
                    key = iter.m_pCur->key;
                if (pkDest->GetAVObject(key) == 0)
                    bEqual = false;
                else
                    ++iter;
            }
        }
    }
    return bEqual;
}
}   // namespace ns_NiDefaultAVObjectPalette_IsEqual

// @f4 0x141bc0680  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:39
namespace ns_NiDefaultAVObjectPalette_ProcessClone {
class NiCloningProcess;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct NiRTTI;


extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void NiObject_ProcessClone(NiObject *self, NiCloningProcess &kCloning);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  static unsigned Hash(NiObject* key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  Node *Find(NiObject *const &key, unsigned hash) const {
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key, Hash(key));
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class BSFixedString {
    const char* data;
public:
    BSFixedString();
    ~BSFixedString();
};
extern class BSFixedString & BSFixedString_operator_assign(BSFixedString *self, class BSFixedString const & aRhs);
extern char const * BSFixedString_QString(BSFixedString const *self);
struct PaletteMap {
  struct Entry { BSFixedString name; NiAVObject* value; Entry* next; };
  void* allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Entry* sentinel;
  void* allocation;
  Entry* entries;
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    void operator++() { do { ++current; } while (isEmpty(current, limit)); }
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
  };
  Iterator end() const {
    Entry *last = entries ? entries + capacity : 0;
    Iterator it = {last, last};
    return it;
  }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
};


class NiAVObjectPalette : public NiObject {
public:
    virtual NiAVObject* GetAVObject(const BSFixedString&);
    virtual void SetAVObject(const BSFixedString&, NiAVObject*);
};
class NiDefaultAVObjectPalette : public NiAVObjectPalette {
public:
    PaletteMap m_kHash;
    NiAVObject* m_pkScene;
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141bc0680
void NiDefaultAVObjectPalette::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject_ProcessClone(this, kCloning);
    NiObject* clone = 0;
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(this), 0);
    NiCloningProcess::Node* entry = kCloning.Find(this, hash);
    if (entry)
        clone = entry->value;
    NiDefaultAVObjectPalette* dest = static_cast<NiDefaultAVObjectPalette*>(clone);
    if (m_pkScene) {
        kCloning.Lookup(m_pkScene, clone);
        dest->m_pkScene = static_cast<NiAVObject*>(clone);
    }
    if (!m_kHash.empty()) {
        PaletteMap::Iterator iter = m_kHash.begin();
        PaletteMap::Iterator end = m_kHash.end();
        while (iter != end) {
            BSFixedString key;
            NiAVObject* value = 0;
            if (iter.current) {
                BSFixedString_operator_assign(&key, iter.current->name);
                value = iter.current->value;
            }
            if (BSFixedString_QString(&key) && value) {
                NiObject* clonedValue;
                if (kCloning.Lookup(value, clonedValue))
                    dest->SetAVObject(key, static_cast<NiAVObject*>(clonedValue));
            }
            ++iter;
        }
    }
}
}   // namespace ns_NiDefaultAVObjectPalette_ProcessClone

// @f4 0x141bc1750  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.h:49
namespace ns_NiDefaultAVObjectPalette_dtor {
extern volatile long NiRefObject_ms_uiObjects; // NiRefObject's count of live objects

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    uint32_t m_uiRefCount;
};

// The member destroyed by NiDefaultAVObjectPalette's destructor.  src: reasoned
struct NiDefaultAVObjectPaletteMember {
    void* data;
};

// destructor of the member
void BSTScatterTableBase_dtor_BSFixedString_NiAVObject(NiDefaultAVObjectPaletteMember* member);

// src: RTTI (NiDefaultAVObjectPalette)
class NiDefaultAVObjectPalette : public NiRefObject {
public:
    virtual ~NiDefaultAVObjectPalette();
    uint8_t unk10[0x8];
    NiDefaultAVObjectPaletteMember member;
};

// src: RTTI (NiDefaultAVObjectPalette vtable, then NiRefObject's)
NiDefaultAVObjectPalette::~NiDefaultAVObjectPalette()
{
    BSTScatterTableBase_dtor_BSFixedString_NiAVObject(&member);
}
}   // namespace ns_NiDefaultAVObjectPalette_dtor
