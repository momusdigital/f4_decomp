// Functions of Havok/behavior/utilities/utils/hkbScriptAssetLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <math.h>
#include <intrin.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkObj.h"
#include "shared/hkStringMapOperations.h"
#include "havok_base.h"

// @f4 0x141a5dab0  Havok/behavior/utilities/utils/hkbScriptAssetLoader.cpp:25
namespace ns_hkbScriptAssetLoader_ctor {
// Vtable of the script asset loader.  src: PDB 1.10.155
extern "C" const unsigned char hkbScriptAssetLoader_vftable[];


// Constructs the cached hash map at +0x18.  src: PDB 1.10.155
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* map, hkStringMapOperations ops);

// Script asset loader object.  src: PDB 1.10.155
struct hkbScriptAssetLoader {
    const void* vtable;                // +0
    uint32_t m_memSizeAndRefCount;     // +8
    char pad00c[4];
    bool m_precompileScripts;          // +0x10
    char pad011[7];
    char m_scriptEntries[0x18];        // +0x18

    hkbScriptAssetLoader();
};

// Initializes the loader, its script map and the precompile flag.  src: PC_PDB_2019 0x141a5dab0
hkbScriptAssetLoader::hkbScriptAssetLoader()
{
    m_memSizeAndRefCount = 0xffff0001;
    vtable = hkbScriptAssetLoader_vftable;
    m_precompileScripts = true;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(m_scriptEntries, hkStringMapOperations());
}
}   // namespace ns_hkbScriptAssetLoader_ctor

// @f4 0x141a5daf0  Havok/behavior/utilities/utils/hkbScriptAssetLoader.cpp:29
namespace ns_hkbScriptAssetLoader_dtor {
struct hkbScriptAssetLoader;

struct hkbScriptAssetLoader
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkbScriptAssetLoader_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkbScriptAssetLoader_clearEntries(hkbScriptAssetLoader*);
void hkStorageStringMap_clear_hkbScriptAssetLoader(void*);

void* hkbScriptAssetLoader_dtor(hkbScriptAssetLoader* apArg1)
{
    apArg1->m0 = hkbScriptAssetLoader_vftable;
    hkbScriptAssetLoader_clearEntries(apArg1);
    hkStorageStringMap_clear_hkbScriptAssetLoader(&apArg1->m18);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbScriptAssetLoader_dtor

// @f4 0x141a5de40  Havok/behavior/utilities/utils/hkbScriptAssetLoader.cpp:72
namespace ns_hkbScriptAssetLoader_clearEntries {
class hkbScriptAssetLoader;
class hkbScriptAssetLoader {
public:
    virtual void clearEntries();
};

extern uint8_t * hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(uint8_t *);
void hkString_strFree_hkMemoryAllocator(char *, uint8_t *);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_clear(uint8_t *);
uint8_t * hkCachedHashMap_getIterator_hkContainerHeapAllocator(uint8_t *);
uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(uint8_t *, uint8_t *);
uint8_t * hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(uint8_t *, uint8_t *);
uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(uint8_t *, uint8_t *);
uint8_t * hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(uint8_t *, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

// src: PC_PDB_2019 0x141a5de40
void hkbScriptAssetLoader::clearEntries()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint8_t *v1;
    uint64_t _Var2;
    uint8_t * v3;
    char *key;

    this_00 = (uint8_t *)(self + 0x18);
    {
    uint8_t home_8;
    v1 = hkCachedHashMap_getIterator_hkContainerHeapAllocator(this_00);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(this_00,&home_8,v1);
    while (home_8 != (uint8_t)0x0) {
        _Var2 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(this_00,v1);
        *(uint32_t *)(_Var2 + 0x10) = 0;
        if ((int)*(uint32_t *)(_Var2 + 0x14) >= 0) {
            (*(void (**)(uint8_t * *, uint64_t, uint32_t))(hkContainerHeapAllocator_s_alloc + 0x20))(&hkContainerHeapAllocator_s_alloc,*(uint64_t *)(_Var2 + 8), *(uint32_t *)(_Var2 + 0x14) & 0x3fffffff);
        }
        *(uint64_t *)(_Var2 + 8) = 0;
        *(uint32_t *)(_Var2 + 0x14) = 0x80000000;
        hkStringPtr_dtor((uint8_t *)(_Var2 + 0x18));
        *(uint32_t *)(_Var2 + 0x10) = 0;
        if ((int)*(uint32_t *)(_Var2 + 0x14) >= 0) {
            (*(void (**)(uint8_t * *, uint64_t, uint32_t))(hkContainerHeapAllocator_s_alloc + 0x20))(&hkContainerHeapAllocator_s_alloc,*(uint64_t *)(_Var2 + 8), *(uint32_t *)(_Var2 + 0x14) & 0x3fffffff);
        }
        *(uint64_t *)(_Var2 + 8) = 0;
        *(uint32_t *)(_Var2 + 0x14) = 0x80000000;
        v3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        (*(void (**)(int64_t *, uint64_t, uint64_t))(**(int64_t **)((int64_t)v3 + 0x58) + 0x10))(*(int64_t **)((int64_t)v3 + 0x58),_Var2,0x20);
        v1 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(this_00,v1);
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(this_00,&home_8,v1);
    }
    }
    {
    uint8_t home_8;
    v1 = hkCachedHashMap_getIterator_hkContainerHeapAllocator(this_00);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(this_00,&home_8,v1);
    while (home_8 != (uint8_t)0x0) {
        key = (char *)hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(this_00,v1);
        hkString_strFree_hkMemoryAllocator(key,(uint8_t *)&hkContainerHeapAllocator_s_alloc);
        v1 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(this_00,v1);
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(this_00,&home_8,v1);
    }
    }
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_clear(this_00);
    return;
}
}   // namespace ns_hkbScriptAssetLoader_clearEntries

// @f4 0x141a5dfd0  Havok/behavior/utilities/utils/hkbScriptAssetLoader.cpp:67
struct Obj
{
    char pad[24];
    char f;
    void* hkbScriptAssetLoader_accessScriptEntries();
};

void* Obj::hkbScriptAssetLoader_accessScriptEntries()
{
    return &f;
}

// @f4 0x141a5dfe0
namespace ns_hkStorageStringMap_ctor_hkbScriptAssetLoader {
// src: PC_PDB_2019 0x141a5dfe0

struct hkContainerHeapAllocator
{
};

class hkbScriptAssetLoader
{
public:
    struct ScriptEntry
    {
    };
};

template<class T, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStorageStringMap();
};

template<class T, class Alloc>
hkStorageStringMap<T, Alloc>::hkStorageStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>;
}   // namespace ns_hkStorageStringMap_ctor_hkbScriptAssetLoader

// @f4 0x141a5e000  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_ctor_hkbScriptAssetLoader {
// src: PC_PDB_2019 0x141a5e000

struct hkContainerHeapAllocator
{
};

class hkbScriptAssetLoader
{
public:
    struct ScriptEntry
    {
    };
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_ctor_hkbScriptAssetLoader

// @f4 0x141a5e020  Havok/common/base/container/stringmap/hkstoragestringmap.h:25
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_clear_hkbScriptAssetLoader(void*);

void hkStorageStringMap_dtor_hkbScriptAssetLoader(void* apArg1)
{
    hkStorageStringMap_clear_hkbScriptAssetLoader(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}

// @f4 0x141a5e050
namespace ns_hkbScriptAssetLoader_ScriptEntry_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkStringPtr_dtor(void* obj);

struct ScriptEntry {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
    uint32_t unk18;
    uint32_t unk1c;
};

void hkbScriptAssetLoader_ScriptEntry_dtor(ScriptEntry* buffer)
{
    hkStringPtr_dtor(&buffer->unk18);

    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        reinterpret_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc).bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkbScriptAssetLoader_ScriptEntry_dtor

// @f4 0x141a5e0b0  Havok/behavior/utilities/utils/hkbScriptAssetLoader.h:26
namespace ns_hkbScriptAssetLoader_ScriptEntry_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbScriptAssetLoader_ScriptEntry_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace ns_hkbScriptAssetLoader_ScriptEntry_operator_new

// @f4 0x141a5e0e0  Havok/behavior/utilities/utils/hkbScriptAssetLoader.h:26
namespace ns_hkbScriptAssetLoader_ScriptEntry_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbScriptAssetLoader_ScriptEntry_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkbScriptAssetLoader_ScriptEntry_operator_delete

// @f4 0x141a5e120  Havok/behavior/utilities/utils/hkbScriptAssetLoader.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbScriptAssetLoader_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a5e170
namespace ns_hkbScriptAssetLoader_ScriptEntry_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);       // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkStringPtr
{
public:
    ~hkStringPtr() throw();
    const char* m_stringAndFlag;
};

class hkContainerCharArray
{
public:
    ~hkContainerCharArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    char* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbScriptAssetLoader
{
public:
    // src: PC_PDB_2019 0x141a5e170
    struct ScriptEntry
    {
        static void operator delete(void* p, size_t nbytes)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
        }

        void* hkbScriptAssetLoader_ScriptEntry_scalar_deleting_dtor(uint32_t flags);

        bool m_precompiled;                 // 0x00
        hkContainerCharArray m_content;     // 0x08
        hkStringPtr m_filePath;             // 0x18
    };
};

void* hkbScriptAssetLoader::ScriptEntry::hkbScriptAssetLoader_ScriptEntry_scalar_deleting_dtor(uint32_t flags)
{
    this->ScriptEntry::~ScriptEntry();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkbScriptAssetLoader_ScriptEntry_scalar_deleting_dtor

// @f4 0x141a5e200
namespace ns_hkbScriptAssetLoader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbScriptAssetLoader_dtor(void* self);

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
    hkbScriptAssetLoader_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbScriptAssetLoader_scalar_deleting_dtor

// @f4 0x141a5e280  Havok/common/base/container/stringmap/hkstoragestringmap.h:85
namespace ns_hkStorageStringMap_clear_hkbScriptAssetLoader {
class Dummy;
class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

namespace hkString
{
    void strFree(char* s, hkMemoryAllocator& a);
}

class hkbScriptAssetLoader
{
public:
    struct ScriptEntry;
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    void clear();
    Dummy* getIterator() const;
    Dummy* getNext(Dummy* it) const;
    uint64_t getKey(Dummy* it) const;
    hkBool isValid(Dummy* it) const;
    char data[24];
};

template <typename V, typename Alloc>
class hkStringMap
{
public:
    typedef Dummy* Iterator;
    Iterator getIterator() const { return m_map.getIterator(); }
    const char* getKey(Iterator i) const { return (const char*)m_map.getKey(i); }
    Iterator getNext(Iterator i) const { return m_map.getNext(i); }
    hkBool isValid(Iterator i) const { return m_map.isValid(i); }
    void clear() { m_map.clear(); }

    hkCachedHashMap<hkStringMapOperations, Alloc> m_map;
};

template <typename V, typename Alloc>
class hkStorageStringMap : public hkStringMap<V, Alloc>
{
public:
    void clear();
};

template <typename V, typename Alloc>
void hkStorageStringMap<V, Alloc>::clear()
{
    for (typename hkStringMap<V, Alloc>::Iterator i = this->getIterator(); this->isValid(i); i = this->getNext(i))
        hkString::strFree(const_cast<char*>(this->getKey(i)), hkContainerHeapAllocator().get());
    hkStringMap<V, Alloc>::clear();
}

// src: PC_PDB_2019 0x141a5e280
template void hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry*, hkContainerHeapAllocator>::clear();
}   // namespace ns_hkStorageStringMap_clear_hkbScriptAssetLoader

// @f4 0x141a5e370  Havok/common/base/container/stringmap/hkstoragestringmap.h:33
namespace ns_hkStorageStringMap_insert_hkbScriptAssetLoader {
extern char hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x1417c8ad0
class Dummy;

// src: PC_PDB_2019 0x141654ea0

// src: PC_PDB_2019 hkBool
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    struct Elem;

    // src: PC_PDB_2019 0x1417c8ee0
    void insert(unsigned __int64 key, unsigned __int64 val);
    // src: PC_PDB_2019 0x1417c8ad0
    Dummy* findKey(unsigned __int64 key) const;
    // src: PC_PDB_2019 0x1417c8d60
    unsigned __int64 getKey(Dummy* it) const;
    // src: PC_PDB_2019 0x1417c90b0
    hkBool isValid(Dummy* it) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> StringHashMap;

// src: PC_PDB_2019 0x141654ea0
namespace hkString {
char* strDup(const char* src, hkMemoryAllocator& alloc);
}

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(StringHashMap* map, Dummy* it, unsigned __int64 val);

struct Type;

// A string-keyed map: thin typed wrappers over the shared hash map.
struct StringMap {
    Dummy* findKey(const char* key) const { return map.findKey((unsigned __int64)key); }
    hkBool isValid(Dummy* it) const { return map.isValid(it); }
    const char* getKey(Dummy* it) const { return (const char*)map.getKey(it); }
    void setValue(Dummy* it, Type* val) { hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&map, it, (unsigned __int64)val); }
    void insert(const char* key, Type* val) { map.insert((unsigned __int64)key, (unsigned __int64)val); }

    StringHashMap map;
};

// A string map that owns copies of its keys.
struct StorageStringMap : StringMap {
};

// Sets the value stored under key, copying the key when it is new, and returns the stored key.
const char* hkStorageStringMap_insert_hkbScriptAssetLoader(StorageStringMap* self, const char* key, Type* val)
{
    Dummy* it = self->findKey(key);
    if (!self->isValid(it))
    {
        key = hkString::strDup(key, *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc);
        self->insert(key, val);
    }
    else
    {
        key = self->getKey(it);
        self->setValue(it, val);
    }
    return key;
}
}   // namespace ns_hkStorageStringMap_insert_hkbScriptAssetLoader

// @f4 0x141a5e420  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_isValid_hkbScriptAssetLoader(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
