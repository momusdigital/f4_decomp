// Functions of bnet/ConfigurationEntryString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <cstring>
#include <new>
#include <assert.h>

// @f4 0x1425e9150
// Bethesda.net growable string: an inline buffer that spills into a heap vector (layout as in Append 0x1425e9dc0).
struct DynFixedString
{
    DynFixedString(const char* str)
        : m_length(0)
    {
        m_local[0] = 0;
        m_heap.clear();
        bnet_impl_detail_FixedString_Append_char_256_1_0(str);
    }

    void Append(const char* str, size_t count);
    void bnet_impl_detail_FixedString_Append_char_256_1_0(const char* str);    // appends a NUL-terminated string (logs a null one)

    std::vector<char> m_heap;   // 00
    size_t m_length;            // 18
    char m_local[1];            // 20
};

// Seeds the observer list of a configuration entry (unbound base constructor).
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(void* entry);

namespace bnet
{
// src: RTTI (bnet::IDynamicVariableDeleter)
class IDynamicVariableDeleter;

// src: RTTI (bnet::ConfigurationEntry, derived from bnet::_impl::OneToManyObservable<ConfigurationEntry>);
// the observable base is set up by bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor.
class __declspec(novtable) ConfigurationEntry
{
public:
    ConfigurationEntry(char* name, IDynamicVariableDeleter* deleter)
    {
        bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(this);
        m_name = name;
        m_deleter = deleter;
    }
    virtual ~ConfigurationEntry();

    // OneToManyObservable<ConfigurationEntry> state (bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor sets 08-20 and 78)
    void* m_observersFirst;                 // 08
    void* m_observersLast;                  // 10
    void* m_observersEnd;                   // 18
    void* m_observerCount;                  // 20
    void* m_observerSlots[10];              // 28
    void* m_mutex;                          // 78 shared mutex (bnet::_impl::SharedMutex)
    char* m_name;                           // 80
    IDynamicVariableDeleter* m_deleter;     // 88
};

// src: RTTI (bnet::ConfigurationEntryString)
class ConfigurationEntryString : public ConfigurationEntry
{
public:
    ConfigurationEntryString(char* name, const char* value, IDynamicVariableDeleter* deleter);
    virtual ~ConfigurationEntryString();

    DynFixedString m_value;   // 90
};

// src: RTTI (class name), signature after its sibling ConfigurationEntryFloat(char*, float, IDynamicVariableDeleter*)
ConfigurationEntryString::ConfigurationEntryString(char* name, const char* value, IDynamicVariableDeleter* deleter)
    : ConfigurationEntry(name, deleter), m_value(value)
{
}
}

// @f4 0x1425e96b0
namespace ns_bnet_ConfigurationEntryString_dtor {
extern "C" void* bnet_ConfigurationEntry_vftable;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;
extern "C" void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(void* self);

struct ConfigurationEntry {
    void* vtable;
    uint8_t unk08[0x88];
    void* unk90;
    void* unk98;
    void* unkA0;
};

extern "C" void bnet_ConfigurationEntryString_dtor(ConfigurationEntry* self)
{
    void* p = self->unk90;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(p);
        self->unk90 = nullptr;
        self->unk98 = nullptr;
        self->unkA0 = nullptr;
    }
    self->vtable = &bnet_ConfigurationEntry_vftable;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(self);
}
}   // namespace ns_bnet_ConfigurationEntryString_dtor

// @f4 0x1425ea5b0
class ConfigurationEntryString;

// src: RTTI (slot 10 of bnet::ConfigurationEntryString's vtable); the function's name is not known. Reports that the
// entry has a value and returns its text: the heap block (+0x90) while one is in use, else the inline buffer at +0xB0.
const char* bnet_ConfigurationEntryString_GetStringValue(ConfigurationEntryString* object, bool* found)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    *found = true;
    const char* text = *reinterpret_cast<const char* const*>(bytes + 0x90);
    if (*reinterpret_cast<const char* const*>(bytes + 0xA0) == text) {
        return bytes + 0xB0;
    }
    return text;
}

// @f4 0x1425eac50
namespace ns_bnet_ConfigurationEntryString_SetValue {
struct Cursor;
void bnet_impl_detail_FixedString_Append_char_256_1_0(Cursor* cursor);

// A read cursor over a buffer.
struct Cursor
{
    void Rewind()
    {
        unk18 = NULL;
        unk20 = false;
        range.Reset();
        bnet_impl_detail_FixedString_Append_char_256_1_0(this);
    }

    // The buffer and the read position in it.
    struct Range
    {
        void Reset() { current = begin; }
        void* begin;   // 0x00
        void* current; // 0x08
    } range;
    void* unk10;
    void* unk18;   // 0x18
    bool  unk20;   // 0x20
};

struct Object;
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(Object* object);

struct Object
{
    bool bnet_ConfigurationEntryString_SetValue();

    uint8_t          unk00[0x90];
    Cursor cursor; // 0x90
};

bool Object::bnet_ConfigurationEntryString_SetValue()
{
    cursor.Rewind();
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(this);
    return true;
}
}   // namespace ns_bnet_ConfigurationEntryString_SetValue
