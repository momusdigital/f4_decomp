// Functions of bnet/ConfigurationVariable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <stdexcept>

// @f4 0x1425f08a0
// src: RTTI ConfigurationVariable<int> (vtable ??_7?$ConfigurationVariable@H@bnet@@6B@) and the assert text of ConfigurationVariable.h

// Stand-in declarations for the types this function needs; include/ does not define them yet.

extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* apMessage, const wchar_t* apFile, unsigned auiLine);

namespace bnet
{
// The shared count an entry hands to the observers that watch it.
struct SharedCount
{
    void* pVtbl;
    long iCount;   // 0x08
};

class ConfigurationEntry;

namespace _impl
{
template <class Subject>
class OneToManyObserver
{
public:
    explicit OneToManyObserver(Subject* apSubject);
    virtual ~OneToManyObserver();

    Subject* pSubject;       // 0x08
    SharedCount* pCount;     // 0x10
};
}

class ConfigurationEntry
{
public:
    virtual ~ConfigurationEntry();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual int GetIntValue(bool& arSuccess);   // 0x38

    unsigned char pad08[0x70];
    SharedCount* pCount;     // 0x78
};

void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_AddObserver(ConfigurationEntry* apEntry, _impl::OneToManyObserver<ConfigurationEntry>* apObserver);

class Configuration
{
public:
    static Configuration* GetInstance();
    ConfigurationEntry* FindEntry(const char* apName);
    ConfigurationEntry* GetEntry(const char* apName, int aiDefault, _impl::OneToManyObserver<ConfigurationEntry>* apObserver);

    unsigned char pad00[0x168];
    unsigned char kEntries;  // 0x168
};

ConfigurationEntry* bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_New(void* apEntries, const char* apName, int aiDefault);
void bnet_Configuration_Insert(Configuration* apConfiguration, ConfigurationEntry* apEntry);

// The entry of a name; made with the default value when the configuration has none.
inline ConfigurationEntry* Configuration::GetEntry(const char* apName, int aiDefault, _impl::OneToManyObserver<ConfigurationEntry>* apObserver)
{
    ConfigurationEntry* pEntry = FindEntry(apName);
    if (!pEntry)
    {
        pEntry = bnet_ConfigurationEntryPool_bnet_ConfigurationEntryInteger_int_New(&kEntries, apName, aiDefault);
        bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_AddObserver(pEntry, apObserver);
        bnet_Configuration_Insert(this, pEntry);
    }
    return pEntry;
}

namespace _impl
{
template <class Subject>
inline OneToManyObserver<Subject>::OneToManyObserver(Subject* apSubject) : pSubject(apSubject), pCount(apSubject->pCount)
{
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_AddObserver(pSubject, this);
    _InterlockedExchangeAdd(&pCount->iCount, 1);
}
}

template <class T>
class ConfigurationVariable : public _impl::OneToManyObserver<ConfigurationEntry>
{
public:
    ConfigurationVariable(const char* apName, T aDefault);
    virtual ~ConfigurationVariable();

    const char* pName;   // 0x18
    T value;             // 0x20
};

template <>
ConfigurationVariable<int>::ConfigurationVariable(const char* apName, int aDefault)
    : _impl::OneToManyObserver<ConfigurationEntry>(Configuration::GetInstance()->GetEntry(apName, aDefault, this)), pName(apName)
{
    bool success;
    value = Configuration::GetInstance()->GetEntry(apName, aDefault, this)->GetIntValue(success);
    if (!(success && "type conversion not supported"))
        _wassert(L"success && \"type conversion not supported\"",
                 L"c:\\projects\\tools\\bethesdanet\\current\\bnet-sdk-cpp\\src\\network\\../configuration/ConfigurationVariable.h", 26);
}
}

// @f4 0x1425f1d20
void bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_dtor();

void bnet_ConfigurationVariable_int_dtor(void)
{
    bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_dtor();
    return;
}

// @f4 0x1425f54b0
extern "C" const wchar_t str_success_type_conversion_not_2[];
extern "C" const wchar_t str_c_projects_tools_bethesdanet_cu[];
extern "C" void* imp_wassert;

struct VTable {
    uint64_t unk_field_1[7];
    int32_t (__fastcall* func38)(void* self, bool* out);
};

struct Object {
    VTable* vtable;
};

struct Target {
    uint64_t unk_field_2[4];
    int32_t unk20;
};

extern "C" void bnet_ConfigurationVariable_int_OnNotify(Target* self, Object* obj)
{
    bool result;
    int32_t value = obj->vtable->func38(obj, &result);
    self->unk20 = value;
    if (!result) {
        void (__stdcall* assertFn)(const wchar_t*, const wchar_t*, unsigned int) =
            reinterpret_cast<void (__stdcall*)(const wchar_t*, const wchar_t*, unsigned int)>(imp_wassert);
        assertFn(str_success_type_conversion_not_2, str_c_projects_tools_bethesdanet_cu, 0x21);
    }
}
