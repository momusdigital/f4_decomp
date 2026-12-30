// Functions of bnet/ConfigurationEntry in the original source (src: PDB 1.10.155).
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
#include "shared/DispatchObject.h"

// @f4 0x1425e8f80
namespace bnet {

class ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor
{
public:
    ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor() throw();
    virtual ~ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor();

    char pad08[0x78];
};

class ConfigurationEntry : public ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor
{
public:
    ConfigurationEntry(uint64_t first, uint64_t second) throw();
    virtual ~ConfigurationEntry();

    uint64_t first;     // 0x80
    uint64_t second;    // 0x88
};

ConfigurationEntry::ConfigurationEntry(uint64_t first, uint64_t second) throw()
    : first(first), second(second)
{
}

}

// @f4 0x1425e9660
extern const char bnet_ConfigurationEntry_vftable[];
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(DispatchObject* self);

void bnet_ConfigurationEntry_dtor(DispatchObject* self)
{
    self->dispatch = bnet_ConfigurationEntry_vftable;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(self);
}

// @f4 0x1425ea400
char bnet_ConfigurationEntry_GetBooleanValue(void* self, char* out) { *out = 0; return 0; }

// @f4 0x1425ea420
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* bnet_ConfigurationEntry_GetDeleter(Obj* self) { return self->m_value; }

// @f4 0x1425ea450
float bnet_ConfigurationEntry_GetFloatValue(const void* context, unsigned char* value)
{
    *value = 0x0u;
    return 0.0f;
}

// @f4 0x1425ea4d0
int bnet_ConfigurationEntry_GetIntegerValue(void* self, char* out) { *out = 0; return 0; }

// @f4 0x1425ea510
int bnet_ConfigurationEntry_GetLongValue(void* self, char* out) { *out = 0; return 0; }

// @f4 0x1425ea550
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* bnet_ConfigurationEntry_GetName(Object* obj)
{
    return obj->field;
}

// @f4 0x1425ea5a0
extern const char str_empty[]; // ""

// Reasoned: a name provider with no name: empties the buffer and returns "".
struct bnet_ConfigurationEntry_GetStringValue_Provider
{
    const char* bnet_ConfigurationEntry_GetStringValue(char* buffer) const;
};

const char* bnet_ConfigurationEntry_GetStringValue_Provider::bnet_ConfigurationEntry_GetStringValue(char* buffer) const
{
    buffer[0] = 0;
    return str_empty;
}

// @f4 0x1425eaac0
// Always false (a trivial override).
bool bnet_ConfigurationEntry_SetValue_int()
{
    return false;
}

// @f4 0x1425eaad0
// Always false (a trivial override).
bool bnet_ConfigurationEntry_SetValue_float()
{
    return false;
}

// @f4 0x1425eaae0
// Always false (a trivial override).
bool bnet_ConfigurationEntry_SetValue_char()
{
    return false;
}

// @f4 0x1425eaaf0
// Always false (a trivial override).
bool bnet_ConfigurationEntry_SetValue_int64()
{
    return false;
}

// @f4 0x1425eab00
// Always false (a trivial override).
bool bnet_ConfigurationEntry_SetValue_bool()
{
    return false;
}
