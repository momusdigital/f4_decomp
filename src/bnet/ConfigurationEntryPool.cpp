// Functions of bnet/ConfigurationEntryPool in the original source (src: PDB 1.10.155).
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

// @f4 0x1425e88a0
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_ctor {
// src: PDB 1.10.155

extern "C" void* bnet_impl_Memory_Deallocate;
extern "C" void* bnet_impl_Memory_Allocate;

struct Allocator {
    uint8_t unk00[0x10];
    Allocator() {}
};
Allocator* bnet_Allocator_ctor_uint64(Allocator* dst, void* a1, void* a2);
void bnet_Allocator_ctor(Allocator* dst, const Allocator* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase {
    virtual ~PoolBase();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase {
public:
    virtual ~FixedPool();
    Allocator alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator& a)
    {
        bnet_Allocator_ctor(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase {
    virtual ~ConfigPoolBase();
};
class ConfigurationEntryBoolean;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryBoolean, bool>::ConfigurationEntryPool()
    : pool(*bnet_Allocator_ctor_uint64(&Allocator(), &bnet_impl_Memory_Allocate, &bnet_impl_Memory_Deallocate))
{
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_ctor

// @f4 0x1425e8940
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_ctor {
// src: PDB 1.10.155

extern "C" void* bnet_impl_Memory_Deallocate;
extern "C" void* bnet_impl_Memory_Allocate;

struct Allocator {
    uint8_t unk00[0x10];
    Allocator() {}
};
Allocator* bnet_Allocator_ctor_uint64(Allocator* dst, void* a1, void* a2);
void bnet_Allocator_ctor(Allocator* dst, const Allocator* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase {
    virtual ~PoolBase();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase {
public:
    virtual ~FixedPool();
    Allocator alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator& a)
    {
        bnet_Allocator_ctor(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase {
    virtual ~ConfigPoolBase();
};
class ConfigurationEntryFloat;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryFloat, float>::ConfigurationEntryPool()
    : pool(*bnet_Allocator_ctor_uint64(&Allocator(), &bnet_impl_Memory_Allocate, &bnet_impl_Memory_Deallocate))
{
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_ctor

// @f4 0x1425e89e0
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_ctor {
// src: PDB 1.10.155

extern "C" void* bnet_impl_Memory_Deallocate;
extern "C" void* bnet_impl_Memory_Allocate;

struct Allocator {
    uint8_t unk00[0x10];
    Allocator() {}
};
Allocator* bnet_Allocator_ctor_uint64(Allocator* dst, void* a1, void* a2);
void bnet_Allocator_ctor(Allocator* dst, const Allocator* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase {
    virtual ~PoolBase();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase {
public:
    virtual ~FixedPool();
    Allocator alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator& a)
    {
        bnet_Allocator_ctor(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase {
    virtual ~ConfigPoolBase();
};
class ConfigurationEntryInteger;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryInteger, int>::ConfigurationEntryPool()
    : pool(*bnet_Allocator_ctor_uint64(&Allocator(), &bnet_impl_Memory_Allocate, &bnet_impl_Memory_Deallocate))
{
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_ctor

// @f4 0x1425e8a80
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_ctor {
// src: PDB 1.10.155

extern "C" void* bnet_impl_Memory_Deallocate;
extern "C" void* bnet_impl_Memory_Allocate;

struct Allocator {
    uint8_t unk00[0x10];
    Allocator() {}
};
Allocator* bnet_Allocator_ctor_uint64(Allocator* dst, void* a1, void* a2);
void bnet_Allocator_ctor(Allocator* dst, const Allocator* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase {
    virtual ~PoolBase();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase {
public:
    virtual ~FixedPool();
    Allocator alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator& a)
    {
        bnet_Allocator_ctor(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase {
    virtual ~ConfigPoolBase();
};
class ConfigurationEntryLong;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryLong, long long>::ConfigurationEntryPool()
    : pool(*bnet_Allocator_ctor_uint64(&Allocator(), &bnet_impl_Memory_Allocate, &bnet_impl_Memory_Deallocate))
{
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_ctor

// @f4 0x1425e8b20
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryString_char_ctor {
// src: PDB 1.10.155

extern "C" void* bnet_impl_Memory_Deallocate;
extern "C" void* bnet_impl_Memory_Allocate;

struct Allocator {
    uint8_t unk00[0x10];
    Allocator() {}
};
Allocator* bnet_Allocator_ctor_uint64(Allocator* dst, void* a1, void* a2);
void bnet_Allocator_ctor(Allocator* dst, const Allocator* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase {
    virtual ~PoolBase();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase {
public:
    virtual ~FixedPool();
    Allocator alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator& a)
    {
        bnet_Allocator_ctor(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase {
    virtual ~ConfigPoolBase();
};
class ConfigurationEntryString;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x1b0, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryString, const char*>::ConfigurationEntryPool()
    : pool(*bnet_Allocator_ctor_uint64(&Allocator(), &bnet_impl_Memory_Allocate, &bnet_impl_Memory_Deallocate))
{
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryString_char_ctor

// @f4 0x1425e9270
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_dtor {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* bnet_impl_IPool_vftable[];
extern void* bnet_IDynamicVariableDeleter_vftable[];

void bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_dtor(Object* apThis)
{
	apThis->pVtable8 = bnet_impl_IPool_vftable;
	apThis->pVtable = bnet_IDynamicVariableDeleter_vftable;
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_dtor

// @f4 0x1425e9290
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_dtor {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* bnet_impl_IPool_vftable[];
extern void* bnet_IDynamicVariableDeleter_vftable[];

void bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_dtor(Object* apThis)
{
	apThis->pVtable8 = bnet_impl_IPool_vftable;
	apThis->pVtable = bnet_IDynamicVariableDeleter_vftable;
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_dtor

// @f4 0x1425e92b0
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_dtor {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* bnet_impl_IPool_vftable[];
extern void* bnet_IDynamicVariableDeleter_vftable[];

void bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_dtor(Object* apThis)
{
	apThis->pVtable8 = bnet_impl_IPool_vftable;
	apThis->pVtable = bnet_IDynamicVariableDeleter_vftable;
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_dtor

// @f4 0x1425e92d0
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_dtor {
extern "C" {
    extern void* bnet_impl_IPool_vftable;
    extern void* bnet_IDynamicVariableDeleter_vftable;
}

struct TargetStruct {
    void* field_0x00;
    void* field_0x08;
};

void bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_dtor(TargetStruct* self) {
    void* pool_vtable = (void*)&bnet_impl_IPool_vftable;
    void* deleter_vtable = (void*)&bnet_IDynamicVariableDeleter_vftable;

    self->field_0x08 = pool_vtable;
    self->field_0x00 = deleter_vtable;
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_dtor

// @f4 0x1425e92f0
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryString_char_dtor {
extern "C" {
    extern void* bnet_impl_IPool_vftable;
    extern void* bnet_IDynamicVariableDeleter_vftable;
}

struct TargetStruct {
    void* field_0x00;
    void* field_0x08;
};

void bnet_ConfigurationEntryPool_bnet_ConfigurationEntryString_char_dtor(TargetStruct* self) {
    void* pool_vtable = (void*)&bnet_impl_IPool_vftable;
    void* deleter_vtable = (void*)&bnet_IDynamicVariableDeleter_vftable;

    self->field_0x08 = pool_vtable;
    self->field_0x00 = deleter_vtable;
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryString_char_dtor

// @f4 0x1425ea160
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_Delete {
struct VTable {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj {
    VTable* vtable;
    VTable* vtable2;
};

extern "C" void bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_Delete(Obj* self, Obj* other)
{
    VTable* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_Delete

// @f4 0x1425ea1a0
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_Delete {
struct VTable {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj {
    VTable* vtable;
    VTable* vtable2;
};

extern "C" void bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_Delete(Obj* self, Obj* other)
{
    VTable* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_Delete

// @f4 0x1425ea1e0
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_Delete {
struct VTable {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj {
    VTable* vtable;
    VTable* vtable2;
};

extern "C" void bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_Delete(Obj* self, Obj* other)
{
    VTable* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_Delete

// @f4 0x1425ea220
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_Delete {
struct VTable {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj {
    VTable* vtable;
    VTable* vtable2;
};

extern "C" void bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_Delete(Obj* self, Obj* other)
{
    VTable* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_Delete

// @f4 0x1425ea260
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryString_char_Delete {
struct VTable {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj {
    VTable* vtable;
    VTable* vtable2;
};

extern "C" void bnet_ConfigurationEntryPool_bnet_ConfigurationEntryString_char_Delete(Obj* self, Obj* other)
{
    VTable* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryString_char_Delete

// @f4 0x1425ea740
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_New {
extern void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(void*);
namespace bnet {
class EntryAllocator { public: virtual void* Allocate(); };
class IDynamicVariableDeleter { public: virtual ~IDynamicVariableDeleter(); EntryAllocator allocator; };
class __declspec(novtable) ConfigurationEntryStorage { public:  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; ConfigurationEntryStorage(){bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(this);} virtual ~ConfigurationEntryStorage(); };
class __declspec(novtable) ConfigurationEntry:public ConfigurationEntryStorage { public: const char* name; IDynamicVariableDeleter* deleter; ConfigurationEntry(const char* n,IDynamicVariableDeleter* d):name(n),deleter(d){} virtual ~ConfigurationEntry(){} };
class ConfigurationEntryBoolean:public ConfigurationEntry { public: bool value; ConfigurationEntryBoolean(const char* n,IDynamicVariableDeleter* d,bool v):ConfigurationEntry(n,d),value(v){} virtual ~ConfigurationEntryBoolean(){} };
}
bnet::ConfigurationEntryBoolean* bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_New(bnet::IDynamicVariableDeleter* factory,const char* name,bool value) {
 return new(factory->allocator.Allocate()) bnet::ConfigurationEntryBoolean(name,factory,value);
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryBoolean_bool_New

// @f4 0x1425ea7c0
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_New {
namespace bnet {

class ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor
{
public:
    ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor();
    virtual ~ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor();

    char pad08[0x78];
};

class ConfigurationEntry : public ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor
{
public:
    ConfigurationEntry(void* name, void* owner) : name(name), owner(owner) {}
    virtual ~ConfigurationEntry();

    void* name;     // 0x80
    void* owner;    // 0x88
};

class ConfigurationEntryFloat : public ConfigurationEntry
{
public:
    ConfigurationEntryFloat(void* name, void* owner, float value) : ConfigurationEntry(name, owner), value(value) {}
    virtual ~ConfigurationEntryFloat();

    float value;      // 0x90
};

class EntryAllocator
{
public:
    virtual void* Allocate();
};

class ConfigurationEntryFactory
{
public:
    virtual ~ConfigurationEntryFactory();
    ConfigurationEntryFloat* bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_New(void* name, float value);

    EntryAllocator allocator;       // 0x08
};

ConfigurationEntryFloat* ConfigurationEntryFactory::bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_New(void* name, float value)
{
    return new (allocator.Allocate()) ConfigurationEntryFloat(name, this, value);
}

}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryFloat_float_New

// @f4 0x1425ea850
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_New {
namespace bnet {

class ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor
{
public:
    ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor();
    virtual ~ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor();

    char pad08[0x78];
};

class ConfigurationEntry : public ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor
{
public:
    ConfigurationEntry(void* name, void* owner) : name(name), owner(owner) {}
    virtual ~ConfigurationEntry();

    void* name;     // 0x80
    void* owner;    // 0x88
};

class ConfigurationEntryInteger : public ConfigurationEntry
{
public:
    ConfigurationEntryInteger(void* name, void* owner, int value) : ConfigurationEntry(name, owner), value(value) {}
    virtual ~ConfigurationEntryInteger();

    int value;      // 0x90
};

class EntryAllocator
{
public:
    virtual void* Allocate();
};

class ConfigurationEntryFactory
{
public:
    virtual ~ConfigurationEntryFactory();
    ConfigurationEntryInteger* bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_New(void* name, int value);

    EntryAllocator allocator;       // 0x08
};

ConfigurationEntryInteger* ConfigurationEntryFactory::bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_New(void* name, int value)
{
    return new (allocator.Allocate()) ConfigurationEntryInteger(name, this, value);
}

}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_New

// @f4 0x1425ea8d0
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_New {
extern void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(void*);
namespace bnet {
class EntryAllocator { public: virtual void* Allocate(); };
class IDynamicVariableDeleter { public: virtual ~IDynamicVariableDeleter(); EntryAllocator allocator; };
class __declspec(novtable) ConfigurationEntryStorage { public:  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; ConfigurationEntryStorage(){bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(this);} virtual ~ConfigurationEntryStorage(); };
class __declspec(novtable) ConfigurationEntry:public ConfigurationEntryStorage { public: const char* name; IDynamicVariableDeleter* deleter; ConfigurationEntry(const char* n,IDynamicVariableDeleter* d):name(n),deleter(d){} virtual ~ConfigurationEntry(){} };
class ConfigurationEntryLong:public ConfigurationEntry { public: __int64 value; ConfigurationEntryLong(const char* n,IDynamicVariableDeleter* d,__int64 v):ConfigurationEntry(n,d),value(v){} virtual ~ConfigurationEntryLong(){} };
}
bnet::ConfigurationEntryLong* bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_New(bnet::IDynamicVariableDeleter* factory,const char* name,__int64 value) {
 return new(factory->allocator.Allocate()) bnet::ConfigurationEntryLong(name,factory,value);
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryLong_int64_New

// @f4 0x1425ea950
namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryString_char_New {
namespace bnet
{
class IDynamicVariableDeleter
{
};

struct ConfigurationEntryString
{
    ConfigurationEntryString(char* a, char const* b, IDynamicVariableDeleter* deleter);
};
}

struct Provider
{
    virtual void* allocate() { return nullptr; }
};

struct Pool
{
    uint64_t field0;
    Provider provider; // allocation source at offset 8
};

// bnet::ConfigurationEntryPool<bnet::ConfigurationEntryString,char*>::New(char*, char*)  // src: PDB 1.10.155
bnet::ConfigurationEntryString* bnet_ConfigurationEntryPool_bnet_ConfigurationEntryString_char_New(Pool* pool, char* a, char const* b)
{
    return new (pool->provider.allocate()) bnet::ConfigurationEntryString(a, b, (bnet::IDynamicVariableDeleter*)pool);
}
}   // namespace ns_bnet_ConfigurationEntryPool_bnet_ConfigurationEntryString_char_New
