// Functions of bnet/Configuration in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <assert.h>
#include <memory>
#include <stdarg.h>
#include <type_traits>
#include <cstdint>

// @f4 0x1425e8f00
namespace ns_bnet_Configuration_ctor {
// Default constructor of bnet's configuration store: five ConfigurationEntryPool members (their constructors are
// from the shared symbol map) after a loaded flag and four cleared fields.
// src: reasoned name (Configuration)
namespace bnet {
class ConfigurationEntryInteger; class ConfigurationEntryLong; class ConfigurationEntryFloat;
class ConfigurationEntryBoolean; class ConfigurationEntryString;
template <class Entry, class Value> class ConfigurationEntryPool {
public:
    ConfigurationEntryPool();
    ~ConfigurationEntryPool();
    char data[0x1f68];
};
}
struct ConfigurationHead {
    __int64 a, b, c, d;
    char unset[0x140];

    ConfigurationHead() : a(0), b(0), c(0), d(0) {}
    ~ConfigurationHead();
};

struct Configuration {
    bool loaded;
    ConfigurationHead head;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryInteger, int> ints;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryLong, __int64> longs;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryFloat, float> floats;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryBoolean, bool> bools;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryString, const char*> strings;
    Configuration();
};

Configuration::Configuration() : loaded(false)
{
}
}   // namespace ns_bnet_Configuration_ctor

// @f4 0x1425e95c0
namespace ns_bnet_Configuration_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x140];
    void* m168; // +0x168
    void* m170; // +0x170
    uint8_t pad178[0x1f58];
    void* m20d0; // +0x20d0
    void* m20d8; // +0x20d8
    uint8_t pad20e0[0x1f58];
    void* m4038; // +0x4038
    void* m4040; // +0x4040
    uint8_t pad4048[0x1f58];
    void* m5fa0; // +0x5fa0
    void* m5fa8; // +0x5fa8
    uint8_t pad5fb0[0x1f58];
    void* m7f08; // +0x7f08
    void* m7f10; // +0x7f10
};

extern unsigned char bnet_impl_IPool_vftable[];
extern unsigned char bnet_IDynamicVariableDeleter_vftable[];
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void bnet_Configuration_dtor(Object* apArg1)
{
    apArg1->m7f10 = bnet_impl_IPool_vftable;
    apArg1->m7f08 = bnet_IDynamicVariableDeleter_vftable;
    (&apArg1->m5fa8)[0] = bnet_impl_IPool_vftable;
    apArg1->m5fa0 = bnet_IDynamicVariableDeleter_vftable;
    (&apArg1->m4040)[0] = bnet_impl_IPool_vftable;
    apArg1->m4038 = bnet_IDynamicVariableDeleter_vftable;
    (&apArg1->m20d8)[0] = bnet_impl_IPool_vftable;
    apArg1->m20d0 = bnet_IDynamicVariableDeleter_vftable;
    (&apArg1->m170)[0] = bnet_impl_IPool_vftable;
    (&apArg1->m168)[0] = bnet_IDynamicVariableDeleter_vftable;
    if (apArg1->m8 != apArg1->m10)
    {
        apArg1->m10 = apArg1->m8;
    }
    void* value = apArg1->m8;
    apArg1->m20 = 0;
    if (value != 0)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(value);
        apArg1->m8 = 0;
        apArg1->m10 = 0;
        apArg1->m18 = 0;
    }
}
}   // namespace ns_bnet_Configuration_dtor

// @f4 0x1425ea2a0
namespace ns_bnet_Configuration_Find {
namespace bnet {
class ConfigurationEntry;
namespace _impl {
class SharedMutex;
template<class T> class OneToManyObserver;

template<class T> class StdAllocator;

// Member names are inferred. Local elements move to heap storage on overflow.
template<class T, size_t N, bool Grow = true, class Allocator = StdAllocator<T> >
class FixedVector {
public:
    T* heapFirst;
    T* heapLast;
    T* heapLimit;
    size_t count;
    T local[N];  // Inline elements used before the vector grows.

    T* begin() { return heapFirst != heapLast ? heapFirst : local; }
    T* end() { return heapFirst != heapLast ? heapFirst + count : local + count; }
};

template<class T> class OneToManyObservable {
public:
    virtual ~OneToManyObservable();
private:
    FixedVector<OneToManyObserver<T>*, 10> observers;  // Ten inline observer pointers.
    SharedMutex* mutex;
};
}

class ConfigurationEntry : public _impl::OneToManyObservable<ConfigurationEntry> {
    const char* name;
public:
    const char* GetName() const { return name; }
};

class Configuration {
public:
    ConfigurationEntry* FindEntry(const char* name);
private:
    bool needsSort;
    _impl::FixedVector<ConfigurationEntry*, 40> entries;  // Forty inline entry pointers.
};
}

int bnet_impl_StringUtil_Compare_char(const char*, const char*);
bool bnet_Configuration_IsSmallerSort(bnet::ConfigurationEntry*, bnet::ConfigurationEntry*);
// The out-of-line std::_Sort that std::sort calls; the symbol map does not bind it yet.
void std_Sort_ConfigurationEntry(bnet::ConfigurationEntry**, bnet::ConfigurationEntry**, ptrdiff_t,
                    bool (*)(bnet::ConfigurationEntry*, bnet::ConfigurationEntry*));

// src: reasoned from SetFloat looking up a configuration entry by name.
bnet::ConfigurationEntry* bnet::Configuration::FindEntry(const char* name)
{
    if (needsSort) {
        ConfigurationEntry** last = entries.end();
        ConfigurationEntry** first = entries.begin();
        std_Sort_ConfigurationEntry(first, last, last - first, bnet_Configuration_IsSmallerSort);
        needsSort = false;
    }

    ConfigurationEntry** found = std::lower_bound(entries.begin(), entries.end(), name,
        [](ConfigurationEntry* entry, const char* key) {
            return bnet_impl_StringUtil_Compare_char(entry->GetName(), key) < 0;
        });
    return found != entries.end() && bnet_impl_StringUtil_Compare_char((*found)->GetName(), name) == 0
        ? *found : 0;
}
}   // namespace ns_bnet_Configuration_Find

// @f4 0x1425ea490
extern "C" void* bnet_Configuration_m_instance;
extern "C" const wchar_t str_src_configuration_Configuration[];
extern "C" const wchar_t str_m_instance_nullptr_Config[];
extern "C" __declspec(dllimport) void __stdcall _wassert(const wchar_t*, const wchar_t*, unsigned int);

extern "C" void* bnet_Configuration_GetInstance()
{
    void* result = bnet_Configuration_m_instance;
    if (result == nullptr) {
        _wassert(str_m_instance_nullptr_Config, str_src_configuration_Configuration, 0x24);
        result = bnet_Configuration_m_instance;
    }
    return result;
}

// @f4 0x1425ea5f0
namespace ns_bnet_Configuration_Initialize {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_Configuration_ctor { public: _bnet_Configuration_ctor(); };
extern _bnet_Configuration_ctor* bnet_Configuration_m_instance;
void bnet_Configuration_Initialize() { bnet_Configuration_m_instance=new(bnet_impl_Memory_s_allocator(0xd520)) _bnet_Configuration_ctor; }
}   // namespace ns_bnet_Configuration_Initialize

// @f4 0x1425ea640
namespace ns_bnet_Configuration_Insert {
class Holder
{
public:
    void ReserveAndCopy(uint64_t count);

    uint64_t* begin;
    uint64_t* end;
    uint64_t unk10;
    uint64_t slots[0x29];
};

class Collector
{
public:
    void bnet_Configuration_Insert(uint64_t value);

    uint8_t active;
    Holder holder;
};

void std_vector_push_back_bnet_ConfigurationEntry_2(Holder* holder, uint64_t* value);

void Collector::bnet_Configuration_Insert(uint64_t value)
{
    Holder* h = &holder;
    active = 1;
    if (h->begin == h->end) {
        uint64_t n = h->slots[0] + 1;
        if (n > 0x28)
            h->ReserveAndCopy(n);
        else {
            uint64_t* slot = &h->slots[n];
            if (slot)
                *slot = value;
            ++h->slots[0];
            return;
        }
    }
    std_vector_push_back_bnet_ConfigurationEntry_2(h, &value);
    h->slots[0] = h->end - h->begin;
}
}   // namespace ns_bnet_Configuration_Insert

// @f4 0x1425ea6c0
int bnet_impl_StringUtil_Compare_char(const void* first, const void* second);

// Answers whether the object's value (+0x80) orders before the other value (bnet_impl_StringUtil_Compare_char is negative).
bool bnet_Configuration_IsSmallerFind(const char* object, const void* other)
{
    return bnet_impl_StringUtil_Compare_char(*reinterpret_cast<void* const*>(object + 0x80), other) < 0;
}

// @f4 0x1425ea6e0
namespace ns_bnet_Configuration_IsSmallerSort {
struct bnet_Configuration_IsSmallerSort_Key;
int32_t bnet_impl_StringUtil_Compare_char(bnet_Configuration_IsSmallerSort_Key* a, bnet_Configuration_IsSmallerSort_Key* b);

struct bnet_Configuration_IsSmallerSort_Item
{
    uint8_t            unk00[0x80];
    bnet_Configuration_IsSmallerSort_Key* key; // 0x80
};

// Reasoned: orders items by key (0x80).
bool bnet_Configuration_IsSmallerSort(const bnet_Configuration_IsSmallerSort_Item* a, const bnet_Configuration_IsSmallerSort_Item* b)
{
    return bnet_impl_StringUtil_Compare_char(a->key, b->key) < 0;
}
}   // namespace ns_bnet_Configuration_IsSmallerSort

// @f4 0x1425eac90
namespace ns_bnet_Configuration_SetVariable {
#undef NDEBUG

namespace bnet
{
class IDynamicVariableDeleter
{
public:
    virtual void Delete(void* apVariable);
};

class ConfigurationEntry
{
public:
    virtual ~ConfigurationEntry();
    virtual bool SetValue(const char* apValue);
};

class ConfigurationEntryString : public ConfigurationEntry
{
public:
    ConfigurationEntryString(char* apName, const char* apValue, IDynamicVariableDeleter* apDeleter);
};

class ConfigurationEntryAllocator
{
public:
    virtual void* Allocate();
    virtual void Free(void* apEntry);
};

template <class T, class V>
class ConfigurationEntryPool : public IDynamicVariableDeleter
{
public:
    T* Create(const char* apName, V aValue)
    {
        return new (kAllocator.Allocate()) T(const_cast<char*>(apName), aValue, this);
    }

    ConfigurationEntryAllocator kAllocator;
};

class Configuration
{
public:
    ConfigurationEntry* FindEntry(const char* apName);
    void bnet_Configuration_Insert(ConfigurationEntry* apEntry);
    void SetVariable(const char* apName, const char* apValue);

    char cUnk0000[0x7f08];
    ConfigurationEntryPool<ConfigurationEntryString, const char*> kStringPool;
};

// src: PDB symbol ?SetVariable@Configuration@bnet@@QEAAXPEBD0@Z; assert string "src\configuration\Configuration.cpp"
void Configuration::SetVariable(const char* apName, const char* apValue)
{
    ConfigurationEntry* pEntry = FindEntry(apName);
    if (pEntry)
    {
        bool success = pEntry->SetValue(apValue);
#line 86 "src\\configuration\\Configuration.cpp"
        assert(success && "type conversion not supported!");
    }
    else
    {
        bnet_Configuration_Insert(kStringPool.Create(apName, apValue));
    }
}
}
}   // namespace ns_bnet_Configuration_SetVariable

// @f4 0x1425ead40
namespace ns_bnet_Configuration_SetVariable_int {
extern const wchar_t str_success_type_conversion_not[];
extern const wchar_t str_src_configuration_Configuration[];

class ValueSlot {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool SetValue(uint32_t value);
};

struct SlotKey;
struct NewSlot;

struct SlotFactory {
    NewSlot* bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_New(const SlotKey* key, uint32_t value);
};

struct SlotRegistry {
    void bnet_Configuration_SetVariable_int(const SlotKey* key, uint32_t value);
    ValueSlot* bnet_Configuration_Find(const SlotKey* key);
    void bnet_Configuration_Insert(NewSlot* slot);

    uint8_t unk00[0x168];
    SlotFactory factory;
};

// Sets the slot for key to value, creating the slot when it does not exist.
void SlotRegistry::bnet_Configuration_SetVariable_int(const SlotKey* key, uint32_t value) {
    ValueSlot* slot = bnet_Configuration_Find(key);
    if (slot) {
        if (!slot->SetValue(value)) {
            _wassert(str_success_type_conversion_not, str_src_configuration_Configuration, 0x2c);
        }
    } else {
        bnet_Configuration_Insert(factory.bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_New(key, value));
    }
}
}   // namespace ns_bnet_Configuration_SetVariable_int

// @f4 0x1425eadd0
namespace ns_bnet_Configuration_SetVariable_float {
namespace bnet
{
    // src: RTTI (class bnet::ConfigurationEntry)
    class ConfigurationEntry
    {
    public:
        virtual ~ConfigurationEntry();
        virtual int GetType() const;                 // reasoned: slot 1
        virtual bool SetValue(float value);          // slot 2 (ConfigurationEntryFloat stores the value and returns true)
    };

    // src: RTTI (class bnet::ConfigurationEntryFloat)
    class ConfigurationEntryFloat : public ConfigurationEntry
    {
    };

    // src: RTTI (class bnet::ConfigurationEntryPool<ConfigurationEntryFloat, float>)
    template <class Entry, class Value>
    class ConfigurationEntryPool
    {
    public:
        // Takes an entry from the pool and builds it with the name and value.
        Entry* bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_New(char* name, Value value);
    };

    // The configuration: a table of named entries (src\configuration\Configuration.cpp, string in the exe).
    class Configuration
    {
    public:
        // Looks an entry up by name.
        ConfigurationEntry* bnet_Configuration_Find(char* name);
        // Appends an entry to the table.
        void bnet_Configuration_Insert(ConfigurationEntry* entry);

        void SetFloat(char* name, float value);

        char pad0[0x4038];
        ConfigurationEntryPool<ConfigurationEntryFloat, float> FloatPool;   // 0x4038
    };

    // src: reasoned (sets a float entry, creating it from the float pool when missing; assert text in the exe)
    void Configuration::SetFloat(char* name, float value)
    {
        ConfigurationEntry* entry = bnet_Configuration_Find(name);
        if (entry)
        {
            bool success = entry->SetValue(value);
            // The original source position of this check (src\configuration\Configuration.cpp, line 64; strings in the exe).
#line 64 "src\\configuration\\Configuration.cpp"
            assert(success && "type conversion not supported!");
        }
        else
        {
            bnet_Configuration_Insert(FloatPool.bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_New(name, value));
        }
    }
}
}   // namespace ns_bnet_Configuration_SetVariable_float

// @f4 0x1425eae60
namespace ns_bnet_Configuration_SetVariable_int64 {
extern "C" void* bnet_Configuration_Find(void* self);
extern "C" void* bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_New(void* self, void* a, void* b);
extern "C" void bnet_Configuration_Insert(void* self, void* a);
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* expr, const wchar_t* file, unsigned line);
extern "C" const wchar_t str_success_type_conversion_not;
extern "C" const wchar_t str_src_configuration_Configuration;

struct Cls {
    uint8_t unk00[0x20d0];
};

extern "C" void bnet_Configuration_SetVariable_int64(Cls* self, void* a, void* b)
{
    void* obj = bnet_Configuration_Find(self);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        bool r = reinterpret_cast<bool(*)(void*, void*)>(vtbl[3])(obj, b);
        if (!r) {
            _wassert(&str_success_type_conversion_not, &str_src_configuration_Configuration, 0x36);
        }
        return;
    }
    void* r = bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_New(reinterpret_cast<uint8_t*>(self) + 0x20d0, a, b);
    bnet_Configuration_Insert(self, r);
}
}   // namespace ns_bnet_Configuration_SetVariable_int64

// @f4 0x1425eaef0
namespace ns_bnet_Configuration_SetVariable_bool {
extern "C" void* bnet_Configuration_Find(void* self);
extern "C" void* bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_New(void* self, void* a, uint8_t b);
extern "C" void bnet_Configuration_Insert(void* self, void* a);
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* msg, const wchar_t* file, unsigned line);
extern "C" const wchar_t str_success_type_conversion_not;
extern "C" const wchar_t str_src_configuration_Configuration;

struct Cls {
    uint8_t unk00[0x5fa0];
    uint8_t unk5fa0[0x10];
};

extern "C" void bnet_Configuration_SetVariable_bool(Cls* self, void* a, uint8_t b)
{
    void* obj = bnet_Configuration_Find(self);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        bool r = reinterpret_cast<bool(*)(void*, uint8_t)>(vtbl[5])(obj, b);
        if (!r) {
            _wassert(&str_success_type_conversion_not, &str_src_configuration_Configuration, 0x4b);
        }
        return;
    }
    void* v = bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_New(&self->unk5fa0, a, b);
    bnet_Configuration_Insert(self, v);
}
}   // namespace ns_bnet_Configuration_SetVariable_bool

// @f4 0x1425eafb0
namespace ns_bnet_Configuration_Terminate {
struct ConfigurationEntry;
struct Configuration;

void bnet_Configuration_dtor(Configuration* self);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern Configuration* bnet_Configuration_m_instance;

// src: reasoned - per-entry callback interface reached through ConfigurationEntry::m_callback.
struct EntryCallback
{
    virtual void OnTerminate(ConfigurationEntry* entry);
};

// src: PDB 1.10.155 bnet::ConfigurationEntry
struct ConfigurationEntry
{
    char m_unknown[0x88];       // +0x00
    EntryCallback* m_callback;  // +0x88
};

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::ConfigurationEntry *, 40, 1, bnet::_impl::StdAllocator<bnet::ConfigurationEntry *>>
struct ConfigurationEntries
{
    ConfigurationEntry** m_first;       // +0x00 first element of the Dynamic block
    ConfigurationEntry** m_last;        // +0x08 one past the last live element of the Dynamic block
    ConfigurationEntry** m_capacityEnd; // +0x10 end of the Dynamic block
    unsigned __int64 m_count;           // +0x18 number of live entries
    ConfigurationEntry* m_fixed[40];    // +0x20 inline storage, used while no Dynamic block exists

    ConfigurationEntry** begin()
    {
        if (m_first == m_last)
            return m_fixed;
        return m_first;
    }

    ConfigurationEntry** end()
    {
        if (m_first != m_last)
            return m_first + m_count;
        return m_fixed + m_count;
    }
};

// src: PDB 1.10.155 bnet::Configuration
struct Configuration
{
    void** m_vtable;                 // +0x00
    ConfigurationEntries m_entries;  // +0x08

    void Terminate();
};

// src: PDB 1.10.155 bnet::Configuration::Terminate(void)
void Configuration::Terminate()
{
    ConfigurationEntry** it = bnet_Configuration_m_instance->m_entries.begin();
    ConfigurationEntry** last = bnet_Configuration_m_instance->m_entries.end();

    for (; it != last; ++it)
    {
        ConfigurationEntry* entry = *it;
        entry->m_callback->OnTerminate(entry);
    }

    Configuration* configuration = bnet_Configuration_m_instance;
    if (configuration)
    {
        bnet_Configuration_dtor(configuration);
        bnet_impl_detail_ToValue_ctor_helper(configuration);
    }
}
}   // namespace ns_bnet_Configuration_Terminate

// @f4 0x1425ee5d0
namespace ns_bnet_Configuration_FetchOrAddVariable_int {
struct Entry;
struct Pool { char data[8]; };

struct Cache
{
    char pad00[0x168];
    Pool pool;            // 0x168

    Entry* bnet_Configuration_Find(void* key);
    void bnet_Configuration_Insert(Entry* e);
    Entry* bnet_Configuration_FetchOrAddVariable_int(void* key, int a, void* b);
};

Entry* bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_New(Pool* pool, void* key, int a);
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_AddObserver(Entry* e, void* b);

Entry* Cache::bnet_Configuration_FetchOrAddVariable_int(void* key, int a, void* b)
{
    Entry* e = bnet_Configuration_Find(key);
    if (e)
        return e;
    e = bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_New(&pool, key, a);
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_AddObserver(e, b);
    bnet_Configuration_Insert(e);
    return e;
}
}   // namespace ns_bnet_Configuration_FetchOrAddVariable_int
